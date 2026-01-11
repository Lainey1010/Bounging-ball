#pragma once
#ifndef GAME_H
#define GAME_H
#include <vector>
#include "Ball.h"
#include "Paddle.h"
#include <time.h>
#include <string>
#include "constants.h"
#include <windows.h>
#include <mmsystem.h>
#include <process.h>
#include "Obstacle.h"
extern bool g_bgmRunning;
unsigned int __stdcall BgmThread(void* param);

class Game {
public:
    Game();
    void run();
    void checkObstacleCollision(); 
    void initObstacles(int count = 3);  
private:
    struct Star {
        double x, y;
        double speed;
        int size;
        int twinklePhase;
    };
    struct Particle {
        double x, y;
        double vx, vy;
        int life;
        int color;
    };
    // 障碍物列表
    std::vector<Obstacle> obstacles;
    Ball ball;
    Paddle paddles[4];
    int score;
    time_t startTime;
    bool isRunning;          // 游戏是否运行（未结束）
    bool isPaused = false;   // 暂停状态
    wchar_t timeStr[20];// 缓存格式化后的剩余时间字符串
    wchar_t scoreStr[20];// 缓存格式化后的当前得分字符串
    std::vector<Star> stars;// 存储背景星星特效的容器
    std::vector<Particle> particles;// 存储碰撞粒子特效的容器
    bool showStartScreen = true;// 开始界面显示标记
    bool wantRestart;// 玩家重启意愿标记
    void initUI();// 初始化UI相关资源（生成星星、清空粒子容器）
    void drawBackgroundGradient();// 绘制渐变效果的游戏背景
    void updateStars(); // 更新背景星星的位置和闪烁相位
    void drawStars();// 绘制所有背景星星特效
    void spawnCollisionParticles(double px, double py);// 在指定坐标生成碰撞粒子特效
    void updateParticles();// 更新粒子的位置
    void drawParticles();// 绘制活粒子特效
    void drawStartScreen(); // 绘制游戏开始界面
    void drawVictoryScreen();// 绘制胜利结算界面
    void drawFailureScreen();// 绘制失败结算界面
    void handleInput();// 处理玩家键盘输入
    void update();
    void draw();
    void saveScore();
    void resetGame();// 重置游戏所有状态到初始值（用于重新开始游戏）
};

#endif // GAME_H