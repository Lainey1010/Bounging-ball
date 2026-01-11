#pragma once
#ifndef CONSTANTS_H
#define CONSTANTS_H
// 彻底简化颜色
#define GALAXY_BG RGB(10, 10, 30)    // 纯深空黑
#define STAR_COLOR RGB(200, 200, 255)// 蓝色星星
#define BALL_COLOR RGB(0, 200, 255)  // 亮蓝小球

// 窗口与单位转换
#define WIDTH 1000       // 窗口宽度
#define HEIGHT 400       // 游戏区域高度
#define UNIT_X 10        // x方向：1游戏单位 = 10像素
#define UNIT_Y 20        // y方向：1游戏单位 = 20像素

// 游戏边界，游戏单位
#define BOUNDARY_LEFT 0
#define BOUNDARY_RIGHT 100
#define BOUNDARY_TOP 0
#define BOUNDARY_BOTTOM 20

// 游戏参数
#define GAME_TIME 120    // 游戏时间（秒）
#define PADDLE_SPEED 0.5 // 短板移动速度（游戏单位/50ms）
#define BALL_RADIUS 7    // 小球半径（像素）

// 小球半径（由像素转化为游戏单位）
#define BALL_RADIUS_X (BALL_RADIUS / (double)UNIT_X)  // 0.5 游戏单位
#define BALL_RADIUS_Y (BALL_RADIUS / (double)UNIT_Y)  // 0.25 游戏单位
#define INIT_BALL_VX 0.03   // 对应1.5/50的基础速度
#define INIT_BALL_VY 0.03
// 补充小球初始位置（此前缺失的关键常量）
#define INIT_BALL_X 10.0    // 示例值，可根据游戏界面调整
#define INIT_BALL_Y 8.0     // 示例值，可根据游戏界面调整
#endif // CONSTANTS_H