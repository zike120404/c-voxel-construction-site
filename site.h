#ifndef SITE_H
#define SITE_H

/* 体素工地终端模拟器 - 场景模块头文件 */

#define GRID_W 60
#define GRID_H 18

typedef struct {
    int frame;          /* 当前帧号，从 1 开始 */
    int total_frames;   /* 总帧数 */
    int progress;       /* 工程进度 0-100 */
    int truck_x;        /* 渣土车横坐标 */
    int crane_trolley;  /* 塔吊小车横坐标 */
    int hook_length;    /* 吊钩缆绳长度 */
    int excavator_phase;/* 挖掘机动作相位 0-7 */
    int night;          /* 0=白天 1=夜晚 */
    int trips;          /* 已完成运输车次 */
} Site;

void site_init(Site *s, int total_frames);
void site_step(Site *s);
void site_render(const Site *s);
void site_blueprint(void);

#endif
