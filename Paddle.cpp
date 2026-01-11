#include "Paddle.h"

// 构造函数：根据ID初始化长度和初始位置
Paddle::Paddle(int id) : id(id), speed(PADDLE_SPEED), isSelected(false) {
    if (id == 1 || id == 2) 
    {  // 左右短板（垂直方向）
        length = 2;  // 长度为2行高（游戏单位）
        pos = BOUNDARY_BOTTOM / 2;  // 初始在中间
    }
    else 
    {  // 上下短板（水平方向）
        length = 10;  // 长度为10字符长（游戏单位）
        pos = (BOUNDARY_RIGHT - length) / 2;  // 初始在中间
    }
}

// 左右短板上移（限制边界）
void Paddle::moveUp() {
    if (id == 1 || id == 2) {  // 仅左右板可上下移动
        pos -= speed;
        if (pos < BOUNDARY_TOP) pos = BOUNDARY_TOP;
    }
}

// 左右短板下移（限制边界）
void Paddle::moveDown() {
    if (id == 1 || id == 2) {
        pos += speed;
        if (pos + length > BOUNDARY_BOTTOM) pos = BOUNDARY_BOTTOM - length;
    }
}

// 上下短板左移（限制边界）
void Paddle::moveLeft() {
    if (id == 3 || id == 4) {  // 仅上下板可左右移动
        pos -= speed;
        if (pos < BOUNDARY_LEFT) pos = BOUNDARY_LEFT;
    }
}

// 上下短板右移（限制边界）
void Paddle::moveRight() {
    if (id == 3 || id == 4) {
        pos += speed;
        if (pos + length > BOUNDARY_RIGHT) pos = BOUNDARY_RIGHT - length;
    }
}

// 重置挡板到初始状态
void Paddle::reset() {
    isSelected = (id == 1);  // 默认选中1号挡板
    speed = PADDLE_SPEED;    // 重置速度为初始值
    // 重置位置到初始居中
    if (id == 1 || id == 2) {
        pos = BOUNDARY_BOTTOM / 2;
    }
    else {
        pos = (BOUNDARY_RIGHT - length) / 2;
    }
}
// 绘制短板
void Paddle::draw() {
// 选中时为深紫色，未选中为白色
    setfillcolor(isSelected ? RGB(102, 0, 153) : WHITE);//easyx图形库函数
    if (id == 1) {  // 左短板（x=0处，垂直矩形）
        solidrectangle(
            BOUNDARY_LEFT * UNIT_X,
            (int)(pos * UNIT_Y),
            (BOUNDARY_LEFT + 1) * UNIT_X,  // 宽度1个游戏单位（10像素）
            (int)((pos + length) * UNIT_Y)
        );//solidrectangle绘制填充矩形
    }
    else if (id == 2) {  // 右短板（x=100处）
        solidrectangle(
            (BOUNDARY_RIGHT - 1) * UNIT_X,
            (int)(pos * UNIT_Y),
            BOUNDARY_RIGHT * UNIT_X,
            (int)((pos + length) * UNIT_Y)
        );
    }
    else if (id == 3) {  // 上短板（y=0处，水平矩形）
        solidrectangle(
            (int)(pos * UNIT_X),
            BOUNDARY_TOP * UNIT_Y,
            (int)((pos + length) * UNIT_X),
            (BOUNDARY_TOP + 1) * UNIT_Y  // 高度1个游戏单位（20像素）
        );
    }
    else if (id == 4) {  // 下短板（y=20处）
        solidrectangle(
            (int)(pos * UNIT_X),
            (BOUNDARY_BOTTOM - 1) * UNIT_Y,
            (int)((pos + length) * UNIT_X),
            BOUNDARY_BOTTOM * UNIT_Y
        );

    }
}

