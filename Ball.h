#pragma once
#ifndef BALL_H
#define BALL_H
#include <cmath>
#include "constants.h"
// 碰撞冷却帧数
#define COLLISION_COOLDOWN 5
class Ball {
private:
    double x, y;       // 位置
    double vx, vy;     // 速度
    double speedFactor; // 速度系数（默认1.0）
    int radius;        // 小球半径
    // 碰撞冷却，避免同一碰撞重复计分
    bool isInCooldown;
    int remainingCooldownFrames;// 剩余冷却帧数
    // 计算当前分数对应的速度系数
    double calculateSpeedFactor(int score);
public:
    // 构造函数，初始化半径和冷却状态
    Ball(double initX = 5, double initY = 0,
        double initVx = 1.0 / 50, double initVy = 1.0 / 50,
        int initRadius = BALL_RADIUS);
    // 随机初始化位置和方向
    void randomInit();
    void move();
    void reset();
    void draw(); // 绘制
    void updateCooldown();//每帧更新碰撞冷却 
    void startCooldown();// 启动碰撞冷却
    //获取速度系数的接口
    double getSpeedFactor() const { return speedFactor; }
    //根据分数更新速度系数
    void updateSpeedByScore(int score);
    //判断是否可碰撞（冷却外）
    bool canCollide()const;
    double getX() const { return x; }
    double getY() const { return y; }
    void setX(double newX) { x = newX; }
    void setY(double newY) { y = newY; }
    // 返回实际速度（基础速度 × 系数）
    double getVx() const { return vx * speedFactor; }
    double getVy() const { return vy * speedFactor; }
    // 获取基础速度的接口（仅碰撞反向时使用）
    double getBaseVx() const { return vx; }
    double getBaseVy() const { return vy; }
    void setVx(double v) { vx = v; }
    void setVy(double v) { vy = v; }
};
#endif // BALL_H