#include "Ball.h"
#include <easyx.h>
#include <random>
#include "constants.h"
static std::mt19937_64 rng(std::random_device{}());
// 构造函数：初始化速度系数为1.0
Ball::Ball(double x, double y, double vx, double vy, int initRadius)
    : x(x), y(y), vx(vx), vy(vy), radius(initRadius),
    isInCooldown(false), remainingCooldownFrames(0),
    speedFactor(1.0) { // 初始速度系数为1.0
}
//计算分数对应的速度系数（每3分提升一档）
double Ball::calculateSpeedFactor(int score) {
    if (score < 3) {
        return 1.0;
    }
    else if (score < 6) {
        return 1.2;
    }
    else if (score < 9) {
        return 1.4;
    }
    else {
        // 9分及以上封顶为1.6
        return 1.6;
    }
}
void Ball::updateSpeedByScore(int score) {
    // 只在分数变化时调用
    speedFactor = calculateSpeedFactor(score);
}
void Ball::randomInit() {
    //随机位置
    std::uniform_real_distribution<double> distX(
        BOUNDARY_LEFT + 2 * BALL_RADIUS_X,
        BOUNDARY_RIGHT - 2 * BALL_RADIUS_X
    );
    std::uniform_real_distribution<double> distY(
        BOUNDARY_TOP + 2 * BALL_RADIUS_Y,
        BOUNDARY_BOTTOM - 2 * BALL_RADIUS_Y
    );
    this->x = distX(rng);
    this->y = distY(rng);

    //随机角度（避免水平/垂直）
    double angle;
    std::uniform_real_distribution<double> distAngle(0, 2 * 3.1415926);
    // 循环生成角度，直到避开水平/垂直±15°区间
    do {
        angle = distAngle(rng);
        // 将弧度转换为角度（0~360°）
        double angleDeg = angle * 180 / 3.1415926;
        // 计算角度与最近的90°倍数的差值（判断是否接近水平/垂直）
        double diff = fmod(angleDeg, 90);
        // 避开：diff < 15°（接近水平/垂直） 或 diff > 75°（等价于 <15°）
    } while (fmod(angle * 180 / 3.1415926, 90) < 15 || fmod(angle * 180 / 3.1415926, 90) > 75);
    // 基础速度
    double speed = 1.5 / 50; 
    this->vx = speed * cos(angle);
    this->vy = speed * sin(angle);

    //重置状态
    this->isInCooldown = false;
    this->remainingCooldownFrames = 0;
    this->speedFactor = 1.0;
}

void Ball::move() {
    x += getVx();
    y += getVy();
}

void Ball::draw() {
    setfillcolor(BALL_COLOR);
    int pixelX = (int)round(x * UNIT_X);
    int pixelY = (int)round(y * UNIT_Y);
    solidcircle(pixelX, pixelY, radius);
}
// 每帧更新冷却状态：剩余冷却帧递减，到0则退出冷却
void Ball::updateCooldown() {
    if (isInCooldown) {
        remainingCooldownFrames--;
        if (remainingCooldownFrames <= 0) {
            isInCooldown = false;
        }
    }
}

void Ball::startCooldown() {
    isInCooldown = true;
    remainingCooldownFrames = COLLISION_COOLDOWN;
}

bool Ball::canCollide() const { return !isInCooldown; }
//重置（游戏重启 / 失败时调用）
void Ball::reset() {
    x = INIT_BALL_X;// 回到初始X坐标（常量）
    y = INIT_BALL_Y;// 回到初始Y坐标（常量）
    vx = INIT_BALL_VX;      // 重置baseVx
    vy = INIT_BALL_VY;      // 重置baseVy
    speedFactor = 1.0;      
    isInCooldown = false;
}
