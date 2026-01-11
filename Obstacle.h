#pragma once
#include "constants.h"
#include <easyx.h>
//障碍物类
class Obstacle {
private:
    double x, y;
    double width, height;
    int hp;
    bool m_isAlive;
public:
    // 构造：位置和大小
    Obstacle(double ax, double ay, double aw = 3.0, double ah = 3.0, int ahp = 2)
        : x(ax), y(ay), width(aw), height(ah), hp(ahp), m_isAlive(true) {
    }
    // 获取位置和大小的方法
    double getX() const { return x; }
    double getY() const { return y; }
    double getWidth() const { return width; }
    double getHeight() const { return height; }
   //碰撞检测（小球与障碍物是否重叠）
    bool checkCollision(double ballX, double ballY, double ballRadius) {
        if (!m_isAlive) return false;// 已销毁的障碍物不检测碰撞
        double ballLeft = ballX - ballRadius;
        double ballRight = ballX + ballRadius;
        double ballTop = ballY - ballRadius;
        double ballBottom = ballY + ballRadius;
        double obsLeft = x;
        double obsRight = x + width;
        double obsTop = y;
        double obsBottom = y + height;
        return (ballRight > obsLeft && ballLeft < obsRight &&
            ballBottom > obsTop && ballTop < obsBottom);
    }
    bool hit() {
        if (!m_isAlive) return false;
        hp--;
        if (hp <= 0) {
            m_isAlive = false;
            return true;
        }
        return false;
    }
    void draw() {
        if (!m_isAlive) return;
        int pixelX = (int)(x * UNIT_X);
        int pixelY = (int)(y * UNIT_Y);
        int pixelW = (int)(width * UNIT_X);
        int pixelH = (int)(height * UNIT_Y);
        if (hp >= 2) setfillcolor(RGB(255, 100, 100));
        else setfillcolor(RGB(200, 50, 50));
        solidrectangle(pixelX, pixelY, pixelX + pixelW, pixelY + pixelH);
    }

    bool isAlive() const { return m_isAlive; }
    void setAlive(bool alive) { m_isAlive = alive; }
};