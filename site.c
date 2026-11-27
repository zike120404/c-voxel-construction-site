#include <stdio.h>
#include <string.h>
#include "site.h"

/* ---------- 内部工具 ---------- */

static void clear_grid(char g[GRID_H][GRID_W + 1], char bg)
{
    int y, x;
    for (y = 0; y < GRID_H; ++y) {
        for (x = 0; x < GRID_W; ++x) g[y][x] = bg;
        g[y][GRID_W] = '\0';
    }
}

static void put(char g[GRID_H][GRID_W + 1], int x, int y, char c)
{
    if (x >= 0 && x < GRID_W && y >= 0 && y < GRID_H) g[y][x] = c;
}

static void put_str(char g[GRID_H][GRID_W + 1], int x, int y, const char *s)
{
    while (*s) {
        put(g, x, y, *s++);
        ++x;
    }
}

/* ---------- 场景状态 ---------- */

void site_init(Site *s, int total_frames)
{
    s->frame = 0;
    s->total_frames = total_frames > 0 ? total_frames : 1;
    s->progress = 0;
    s->truck_x = 12;
    s->crane_trolley = 46;
    s->hook_length = 3;
    s->excavator_phase = 0;
    s->night = 0;
    s->trips = 0;
}

void site_step(Site *s)
{
    ++s->frame;
    s->progress = (s->frame * 100) / s->total_frames;
    if (s->progress > 100) s->progress = 100;

    /* 渣土车沿道路往返：右侧卸料后回到左侧挖掘机处 */
    s->truck_x = 9 + ((s->frame * 2) % 38);
    if (s->truck_x <= 10 && s->frame > 1) ++s->trips;

    /* 塔吊小车左右往复，吊钩随之升降 */
    {
        int t = s->frame % 24;
        s->crane_trolley = t < 12 ? 40 + t : 40 + (23 - t);
        s->hook_length = 2 + (t % 5);
    }

    s->excavator_phase = s->frame % 8;
    s->night = (s->frame / 12) % 2;   /* 每 12 帧昼夜交替 */
}

/* ---------- 场景绘制 ---------- */

static void draw_sky(char g[GRID_H][GRID_W + 1], const Site *s)
{
    char bg = s->night ? ' ' : '.';
    clear_grid(g, bg);
    if (s->night) {
        put(g, 5, 1, '*');  put(g, 17, 2, '*'); put(g, 29, 1, '*');
        put(g, 43, 2, '*'); put(g, 55, 1, '*'); put(g, 9, 3, '*');
        put(g, 36, 3, '*');
    } else {
        put(g, 52, 1, 'O');
    }
    /* 地面与道路 */
    {
        int x;
        for (x = 0; x < GRID_W; ++x) {
            put(g, x, 16, '=');
            put(g, x, 17, s->night ? ' ' : '_');
        }
    }
}

static void draw_pit(char g[GRID_H][GRID_W + 1], const Site *s)
{
    /* 基坑随进度逐渐被填平 */
    int filled = (s->progress * 4) / 100;   /* 0..4 */
    int y, x;
    for (y = 12; y <= 15; ++y) {
        for (x = 6; x <= 19; ++x) {
            if (y - 12 >= 4 - filled) put(g, x, y, '#');
            else put(g, x, y, '~');
        }
    }
    put_str(g, 7, 11, "PIT");
}

static void draw_building(char g[GRID_H][GRID_W + 1], const Site *s)
{
    /* 建筑主体：进度越高楼层越高（最高 6 层） */
    int floors = (s->progress * 6) / 100;
    int y, x;
    for (y = 0; y < floors; ++y) {
        int row = 14 - y;
        for (x = 28; x <= 36; ++x) {
            put(g, x, row, ((x == 28 || x == 36 || y == 0) ? '+' : '#'));
        }
        if (y % 2 == 0) { put(g, 30, row, ' '); put(g, 34, row, ' '); }
    }
    put_str(g, 27, 15, "BUILDING");
}

static void draw_excavator(char g[GRID_H][GRID_W + 1], const Site *s)
{
    int p = s->excavator_phase;   /* 0-7 */
    put_str(g, 2, 14, "[EX]");    /* 机身 */
    put(g, 3, 13, 'o'); put(g, 5, 13, 'o');
    /* 机械臂：挖掘 -> 回转 -> 卸载 */
    if (p < 4) {
        put(g, 7 + p, 13, '/');
        put(g, 8 + p, 12, '\\');
        put(g, 9 + p, 11, 'v');
    } else {
        put(g, 10 - (p - 4), 13, '-');
        put(g, 11 - (p - 4), 12, '\\');
        put(g, 12 - (p - 4), 11, 'o');
    }
}

static void draw_truck(char g[GRID_H][GRID_W + 1], const Site *s)
{
    int x = s->truck_x;
    put_str(g, x, 15, "####");
    put_str(g, x + 1, 14, "[==]");
    put(g, x, 16, 'o'); put(g, x + 3, 16, 'o');
}

static void draw_crane(char g[GRID_H][GRID_W + 1], const Site *s)
{
    int y, x;
    int tx = s->crane_trolley;
    for (y = 2; y <= 14; ++y) put(g, 49, y, '|');        /* 塔身 */
    for (x = 38; x <= 58; ++x) put(g, x, 2, '-');        /* 起重臂 */
    put(g, 49, 1, '^');
    put(g, tx, 2, '+');                                   /* 小车 */
    for (y = 3; y < 3 + s->hook_length; ++y) put(g, tx, y, '|');
    put(g, tx, 3 + s->hook_length, '*');                  /* 吊钩 + 物料 */
    put_str(g, 51, 4, "CRANE");
}

static void draw_workers(char g[GRID_H][GRID_W + 1], const Site *s)
{
    int k;
    for (k = 0; k < 3; ++k) {
        int x = 22 + ((s->frame / 2 + k * 10) % 30);
        put(g, x, 12, 'Y');
        put(g, x, 13, '|');
    }
}

/* ---------- 对外接口 ---------- */

void site_render(const Site *s)
{
    char g[GRID_H][GRID_W + 1];
    int y;

    draw_sky(g, s);
    draw_pit(g, s);
    draw_building(g, s);
    draw_excavator(g, s);
    draw_truck(g, s);
    draw_crane(g, s);
    draw_workers(g, s);

    printf("=== Frame %03d | %s | Progress %3d%% | Trips %d ===\n",
           s->frame, s->night ? "NIGHT" : "DAY  ", s->progress, s->trips);
    for (y = 0; y < GRID_H; ++y) printf("%s\n", g[y]);
    printf("\n");
}

void site_blueprint(void)
{
    printf("+------------------------------------------------------------+\n");
    printf("|  SITE BLUEPRINT  60 x 18 grid                              |\n");
    printf("|  [EX] excavator   ~ pit   # building   [==] truck          |\n");
    printf("|  CRANE tower      Y worker  = road     * hook / star       |\n");
    printf("|  Build: gcc -std=c99 -O2 -o voxel-site main.c site.c       |\n");
    printf("|  Run:   ./voxel-site --frames 30                           |\n");
    printf("+------------------------------------------------------------+\n");
}
