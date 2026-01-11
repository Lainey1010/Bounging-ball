#pragma once
#ifndef PADDLE_H
#define PADDLE_H
#include "constants.h"
#include "Ball.h"
#include <graphics.h>
class Paddle {
private:
    int id;             // 短板ID：1-左、2-右、3-上、4-下
    double pos;         // 位置（左右板：y坐标；上下板：x坐标）
    double length;      // 长度（左右板：2个行高；上下板：10个字符长）
    double speed;       // 移动速度
public: 
      //按球速度系数更新挡板速度
    void setSpeedFactor(double factor) {
        speed = PADDLE_SPEED * factor;
    }
    // 重置挡板状态
    void reset();
    double getSpeed() const { return speed; }
    double getPos() const { return pos; }
    double getLength() const { return length; }
    int getId() const { return id; }               // 获取短板ID
     Paddle(int id); // 构造函数：初始化ID、长度、初始位置
     bool isSelected;    // 是否被选中
    void moveUp();    // 上下移动（仅左右板可用）
    void moveDown();  // 上下移动（仅左右板可用）
    void moveLeft();  // 左右移动（仅上下板可用）
    void moveRight(); // 左右移动（仅上下板可用）
    void draw();// 绘制短板
    void setSelected(bool selected) { isSelected = selected; } // 设置是否被选中
};

#endif // PADDLE_H