#define NOMINMAX
#include "Game.h"
#include <conio.h>    
#include <stdio.h>    
#include <tchar.h>    
#include <ctime>     
#include <cmath>
#include <cctype>
#include <vector>
#include <algorithm>
#include <easyx.h>
#include <mmsystem.h>
#include <windows.h>
#pragma warning(disable:4996)
#pragma comment(lib, "winmm.lib")  

// 全局变量：背景音乐线程标记
bool g_bgmRunning = false;

// 星型结构体（Game.h 中需对应声明）
struct Star {
    double x, y;
    double speed;
    int size;
    int twinklePhase;
};

// 粒子结构体（Game.h 中需对应声明）
struct Particle {
    double x, y;
    double vx, vy;
    int life;
    COLORREF color;
};

// 背景音乐线程函数
unsigned int __stdcall BgmThread(void* param)
{
    g_bgmRunning = true;
    const wchar_t* bgmPath = L"C:\\Users\\Lainey\\source\\repos\\Bouncing ball\\x64\\Debug\\bgm.wav";
    wchar_t cmd[512];
    swprintf_s(cmd, _countof(cmd), L"open \"%s\" type waveaudio alias bgm", bgmPath);
    if (mciSendStringW(cmd, NULL, 0, NULL) != 0) {
        return 0;
    }

    while (g_bgmRunning)
    {
        if (mciSendStringW(L"play bgm from 0", NULL, 0, NULL) != 0) {
            break;
        }
        while (g_bgmRunning)
        {
            wchar_t status[64] = { 0 };
            mciSendStringW(L"status bgm mode", status, _countof(status), NULL);
            if (wcscmp(status, L"stopped") == 0)
                break;
            Sleep(100);
        }
    }

    mciSendStringW(L"stop bgm", NULL, 0, NULL);
    mciSendStringW(L"close bgm", NULL, 0, NULL);
    return 0;
}

// Game类构造函数
Game::Game() : paddles{ 1,2,3,4 }, score(0), isRunning(true), wantRestart(false),
showStartScreen(true), isPaused(false) {
    paddles[0].setSelected(true);
    startTime = time(NULL);
    initUI();
    ball.randomInit(); // 首次启动随机初始化小球
    initObstacles();   // 初始化障碍物
}

// 输入处理：空格键暂停/继续，优化按键逻辑
void Game::handleInput() {
    ExMessage msg;
    while (peekmessage(&msg)) {
        if (msg.message == WM_KEYDOWN) {
            // 开始界面：回车进入游戏、ESC退出
            if (showStartScreen) {
                if (msg.vkcode == VK_RETURN) {
                    showStartScreen = false;
                    startTime = time(NULL);
                }
                else if (msg.vkcode == VK_ESCAPE) {
                    isRunning = false;
                    wantRestart = false;
                }
                return;
            }

            // 游戏结束界面
            if (!isRunning) {
                if (msg.vkcode == VK_RETURN) {
                    wantRestart = true;
                }
                else if (msg.vkcode == VK_ESCAPE) {
                    wantRestart = false;
                }
                return;
            }

            // 游戏中：暂停/继续（空格）
            if (msg.vkcode == VK_SPACE) {
                isPaused = !isPaused; // 切换暂停状态
                return;
            }

            // 暂停时：仅响应空格（继续）、ESC（退出）
            if (isPaused) {
                if (msg.vkcode == VK_ESCAPE) {
                    isRunning = false;
                }
                return;
            }

            // 游戏中：正常操作
            switch (msg.vkcode) {
            case '1': case '2': case '3': case '4':
                for (auto& paddle : paddles) paddle.setSelected(false);
                paddles[msg.vkcode - '1'].setSelected(true);
                break;
            case VK_UP:
                for (auto& paddle : paddles)
                    if (paddle.isSelected) paddle.moveUp();
                break;
            case VK_DOWN:
                for (auto& paddle : paddles)
                    if (paddle.isSelected) paddle.moveDown();
                break;
            case VK_LEFT:
                for (auto& paddle : paddles)
                    if (paddle.isSelected) paddle.moveLeft();
                break;
            case VK_RIGHT:
                for (auto& paddle : paddles)
                    if (paddle.isSelected) paddle.moveRight();
                break;
            case VK_ESCAPE:
                isRunning = false;
                break;
            }
        }
    }
}

// 更新游戏状态：暂停时不更新任何逻辑
void Game::update() {
    if (isPaused) return;
    ball.updateCooldown();
    ball.move();
    const double ballX = ball.getX();
    const double ballY = ball.getY();
    const double ballLeft = ballX - BALL_RADIUS_X;
    const double ballRight = ballX + BALL_RADIUS_X;
    const double ballTop = ballY - BALL_RADIUS_Y;
    const double ballBottom = ballY + BALL_RADIUS_Y;

    // 边界碰撞：增加微小偏移，确保脱离边界
    if (ballLeft < BOUNDARY_LEFT) {
        ball.setX(BOUNDARY_LEFT + BALL_RADIUS_X + 0.1);
        ball.setVx(-ball.getBaseVx());
    }
    else if (ballRight > BOUNDARY_RIGHT) {
        ball.setX(BOUNDARY_RIGHT - BALL_RADIUS_X - 0.1);
        ball.setVx(-ball.getBaseVx());
    }
    if (ballTop < BOUNDARY_TOP) {
        ball.setY(BOUNDARY_TOP + BALL_RADIUS_Y + 0.1);
        ball.setVy(-ball.getBaseVy());
    }
    else if (ballBottom > BOUNDARY_BOTTOM) {
        ball.setY(BOUNDARY_BOTTOM - BALL_RADIUS_Y - 0.1);
        ball.setVy(-ball.getBaseVy());
    }
    checkObstacleCollision(); // 检测障碍物碰撞
    bool hit = false;

    // 挡板碰撞检测
    for (auto& paddle : paddles) {
        const int paddleId = paddle.getId();
        const double paddlePos = paddle.getPos();
        const double paddleLength = paddle.getLength();
        const double paddleWidth = 1.0;
        double padLeft, padRight, padTop, padBottom;

        // 不同方向挡板的边界计算
        if (paddleId == 1) { // 左挡板
            padLeft = 0.0;
            padRight = paddleWidth;
            padTop = paddlePos;
            padBottom = paddlePos + paddleLength;
        }
        else if (paddleId == 2) { // 右挡板
            padLeft = 99.0;
            padRight = 99.0 + paddleWidth;
            padTop = paddlePos;
            padBottom = paddlePos + paddleLength;
        }
        else if (paddleId == 3) { // 上挡板
            padLeft = paddlePos;
            padRight = paddlePos + paddleLength;
            padTop = 0.0;
            padBottom = paddleWidth;
        }
        else { // 下挡板
            padLeft = paddlePos;
            padRight = paddlePos + paddleLength;
            padTop = 19.0;
            padBottom = 19.0 + paddleWidth;
        }
        // 计算重叠量
        double overlapLeft = padRight - ballLeft;
        double overlapRight = ballRight - padLeft;
        double overlapTop = padBottom - ballTop;
        double overlapBottom = ballBottom - padTop;
        double minOverlap = std::min(
            std::min(overlapLeft, overlapRight),
            std::min(overlapTop, overlapBottom)
        );

        // AABB 粗碰撞检测（轴内必须重叠）
        bool isOverlapX = (ballRight > padLeft) && (ballLeft < padRight);// 判断X轴方向是否重叠
        bool isOverlapY = (ballBottom > padTop) && (ballTop < padBottom);//判断Y轴方向是否重叠
        if (!isOverlapX || !isOverlapY) continue;

        // 挡板碰撞：调整位置+反弹
        if (minOverlap == overlapLeft) {
            ball.setX(ballX + overlapLeft + 0.1);
            ball.setVx(-ball.getBaseVx());
        }
        else if (minOverlap == overlapRight) {
            ball.setX(ballX - overlapRight - 0.1);
            ball.setVx(-ball.getBaseVx());
        }
        else if (minOverlap == overlapTop) {
            ball.setY(ballY + overlapTop + 0.1);
            ball.setVy(-ball.getBaseVy());
        }
        else {
            ball.setY(ballY - overlapBottom - 0.1);
            ball.setVy(-ball.getBaseVy());
        }

        // 强制最小水平速度，避免小球竖直运动
        double currentBaseVx = ball.getBaseVx();
        const double MIN_VX = 0.02;
        if (fabs(currentBaseVx) < MIN_VX) {
            ball.setVx(currentBaseVx >= 0 ? MIN_VX : -MIN_VX);
        }

        // 碰撞计分+音效+粒子
        if (!hit && ball.canCollide()) {
            score++;
            ball.updateSpeedByScore(score);
            ball.startCooldown();
            hit = true;

            // 同步挡板速度
            double factor = ball.getSpeedFactor();
            for (auto& p : paddles) {
                p.setSpeedFactor(factor);
            }

            // 播放碰撞音效
            PlaySoundW(L"C:\\Users\\Lainey\\source\\repos\\Bouncing ball\\x64\\Debug\\collision.wav",
                NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);

            // 生成碰撞粒子
            int pixelX = (int)round(ball.getX() * UNIT_X);
            int pixelY = (int)round(ball.getY() * UNIT_Y);
            spawnCollisionParticles(pixelX, pixelY);
        }
    }

    // 小球出界判定
    if (!hit) {
        if (ballLeft < BOUNDARY_LEFT - 0.5 ||
            ballRight > BOUNDARY_RIGHT + 0.5 ||
            ballTop < BOUNDARY_TOP - 0.5 ||
            ballBottom > BOUNDARY_BOTTOM + 0.5) {
            isRunning = false;
        }
    }

    // 限时判定
    time_t currentTime = time(NULL);
    int elapsedTime = static_cast<int>(difftime(currentTime, startTime));
    if (elapsedTime >= GAME_TIME) isRunning = false;

    // 更新时间和分数文本
    int remainingTime = GAME_TIME - elapsedTime;
    swprintf_s(timeStr, _countof(timeStr), L"时间: %d:%02d", remainingTime / 60, remainingTime % 60);
    swprintf_s(scoreStr, _countof(scoreStr), L"分数: %d", score);
}

// 障碍碰撞逻辑
void Game::checkObstacleCollision() {
    if (!ball.canCollide()) return; // 碰撞冷却中不检测
    double ballX = ball.getX();
    double ballY = ball.getY();
    const double ballRadiusX = BALL_RADIUS_X;
    const double ballRadiusY = BALL_RADIUS_Y;
    const double ballLeft = ballX - ballRadiusX;
    const double ballRight = ballX + ballRadiusX;
    const double ballTop = ballY - ballRadiusY;
    const double ballBottom = ballY + ballRadiusY;

    for (auto& obs : obstacles) {
        if (!obs.isAlive()) continue;
        // 获取障碍物边界
        double obsLeft = obs.getX();
        double obsRight = obs.getX() + obs.getWidth();
        double obsTop = obs.getY();
        double obsBottom = obs.getY() + obs.getHeight();
        // 初步重叠检测
        bool isOverlapX = (ballRight > obsLeft && ballLeft < obsRight);
        bool isOverlapY = (ballBottom > obsTop && ballTop < obsBottom);
        if (!isOverlapX || !isOverlapY) continue;
        // 计算各方向重叠量
        double overlapLeft = ballRight - obsLeft;
        double overlapRight = obsRight - ballLeft;
        double overlapTop = ballBottom - obsTop;
        double overlapBottom = obsBottom - ballTop;
        // 分步计算最小重叠量
        double minOverlap = std::min(std::min(overlapLeft, overlapRight),
            std::min(overlapTop, overlapBottom));
        // 碰撞处理：调整位置+反弹
        if (minOverlap == overlapLeft) {
            ball.setX(ballX - overlapLeft - 0.01);
            ball.setVx(-ball.getBaseVx());
        }
        else if (minOverlap == overlapRight) {
            ball.setX(ballX + overlapRight + 0.01);
            ball.setVx(-ball.getBaseVx());
        }
        else if (minOverlap == overlapTop) {
            ball.setY(ballY - overlapTop - 0.01);
            ball.setVy(-ball.getBaseVy());
        }
        else {
            ball.setY(ballY + overlapBottom + 0.01);
            ball.setVy(-ball.getBaseVy());
        }

        // 强制最小水平速度
        const double MIN_VX = 0.02;
        double currentVx = ball.getBaseVx();
        if (fabs(currentVx) < MIN_VX) {
            ball.setVx(currentVx > 0 ? MIN_VX : -MIN_VX);
        }
        // 障碍物受击处理
        obs.hit();
        PlaySoundW(L"C:\\Users\\Lainey\\source\\repos\\Bouncing ball\\x64\\Debug\\obstacle_hit.wav",
            NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);

        ball.startCooldown(); // 启动碰撞冷却
        break; // 一次只处理一个碰撞
    }

    // 清理已销毁的障碍物
    obstacles.erase(
        std::remove_if(obstacles.begin(), obstacles.end(),
            [](const Obstacle& o) { return !o.isAlive(); }),
        obstacles.end()
    );
}

// 保存分数到文件
void Game::saveScore() {
    FILE* f = fopen("game_score.txt", "a");
    if (f) {
        time_t endTime = time(NULL);
        tm* tmInfo = localtime(&endTime);
        char buf[50];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tmInfo);
        fprintf(f, "时间:%s 得分:%d\n", buf, score);
        fclose(f);
    }
}

// 游戏主循环：优化暂停、重新开始、退出逻辑
void Game::run() {
    while (true) {
        // 1. 每轮游戏初始化
        initgraph(WIDTH, HEIGHT + 80);
        BeginBatchDraw();

        // 重置游戏状态
        resetGame();

        // 启动背景音乐线程
        HANDLE hBgmThread = (HANDLE)_beginthreadex(NULL, 0, BgmThread, NULL, 0, NULL);

        // 2. 本轮游戏主循环
        while (isRunning) {
            handleInput();
            if (showStartScreen) {
                drawStartScreen();
                FlushBatchDraw();
                Sleep(16);
                continue;
            }
            update();
            updateStars();
            updateParticles();
            draw();
            drawStars();
            drawParticles();
            FlushBatchDraw();
            Sleep(1);
        }

        // 3. 本轮游戏结束：清理资源
        g_bgmRunning = false;
        if (hBgmThread) {
            WaitForSingleObject(hBgmThread, 500);
            CloseHandle(hBgmThread);
        }
        saveScore(); // 保存分数

        // 4. 绘制结算界面
        cleardevice();
        drawBackgroundGradient();
        if (score >= 5) {
            drawVictoryScreen();
            PlaySoundW(L"C:\\Users\\Lainey\\source\\repos\\Bouncing ball\\x64\\Debug\\win.wav",
                NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
        }
        else {
            drawFailureScreen();
            PlaySoundW(L"C:\\Users\\Lainey\\source\\repos\\Bouncing ball\\x64\\Debug\\gameover.wav",
                NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
        }
        FlushBatchDraw();

        // 5. 等待玩家选择（回车/ESC）
        bool isQuit = false;
        while (true) {
            ExMessage msg;
            if (peekmessage(&msg, EM_KEY)) {
                if (msg.message == WM_KEYDOWN) {
                    if (msg.vkcode == VK_RETURN) { // 回车重新开始
                        isQuit = false;
                        break;
                    }
                    else if (msg.vkcode == VK_ESCAPE) { // ESC退出
                        isQuit = true;
                        break;
                    }
                }
            }
            Sleep(16);
        }

        // 6. 处理玩家选择
        EndBatchDraw();
        closegraph();

        if (isQuit) {
            break; // 退出游戏
        }
    }

    MessageBoxW(NULL, L"感谢游玩！", L"游戏结束", MB_OK);
}

// 重置游戏所有状态
void Game::resetGame() {
    score = 0;
    isRunning = true;
    showStartScreen = true;
    isPaused = false;
    wantRestart = false;

    ball.reset();               // 重置小球
    for (auto& p : paddles) {   // 重置挡板
        p.reset();
    }

    obstacles.clear();          // 清空旧障碍物
    initObstacles();            // 重新初始化障碍物
    initUI();                   // 重置星星和粒子
}

// 绘制游戏主界面
void Game::draw() {
    cleardevice();
    drawBackgroundGradient();

    // 绘制障碍物
    for (auto& obs : obstacles) {
        obs.draw();
    }

    // 绘制游戏边界
    setlinecolor(BALL_COLOR);
    rectangle(
        BOUNDARY_LEFT * UNIT_X,
        BOUNDARY_TOP * UNIT_Y,
        BOUNDARY_RIGHT * UNIT_X,
        BOUNDARY_BOTTOM * UNIT_Y
    );

    // 绘制小球和挡板
    ball.draw();
    for (int i = 0; i < 4; i++) paddles[i].draw();

    // 绘制UI文本
    int hudY = HEIGHT + 40;
    settextstyle(16, 0, _T("微软雅黑"));
    settextcolor(RGB(200, 200, 200));
    outtextxy(10, hudY, _T("操作: 1-4键切换短板, 方向键移动, 空格暂停/继续, ESC退出"));

    settextstyle(20, 0, _T("Consolas"));
    settextcolor(RGB(240, 240, 255));
    int centerX = WIDTH / 2;
    int timeY = hudY - 15;
    int scoreY = hudY + 15;

    outtextxy(centerX - 50, timeY, timeStr);
    outtextxy(centerX - 50, scoreY, scoreStr);
}

// 初始化UI（星星、粒子）
void Game::initUI() {
    stars.clear();
    particles.clear();
    srand((unsigned)time(NULL));

    // 生成星星
    for (int i = 0; i < 80; ++i) {
        Star s;
        s.x = rand() % WIDTH;
        s.y = rand() % HEIGHT;
        s.speed = 0.1 + (rand() % 30) / 100.0;
        s.size = 1 + rand() % 2;
        s.twinklePhase = rand() % 100;
        stars.push_back(s);
    }
}

// 绘制渐变背景
void Game::drawBackgroundGradient() {
    for (int y = 0; y < HEIGHT; ++y) {
        double t = (double)y / (double)HEIGHT;
        int r = (int)((1 - t) * 10 + t * 3);
        int g = (int)((1 - t) * 12 + t * 6);
        int b = (int)((1 - t) * 40 + t * 20);
        setlinecolor(RGB(r, g, b));
        setfillcolor(RGB(r, g, b));
        solidrectangle(0, y, WIDTH, y + 1);
    }
}

// 更新星星位置
void Game::updateStars() {
    for (auto& s : stars) {
        s.x -= s.speed;
        s.twinklePhase = (s.twinklePhase + 1) % 100;
        if (s.x < 0) s.x += WIDTH;
    }
}

// 绘制星星
void Game::drawStars() {
    for (auto& s : stars) {
        int tw = (s.twinklePhase % 50 < 25) ? 255 : 180;
        setfillcolor(RGB(tw, tw, 255));
        solidcircle((int)s.x, (int)s.y, s.size);
    }
}

// 生成碰撞粒子
void Game::spawnCollisionParticles(double px, double py) {
    for (int i = 0; i < 8; ++i) {
        Particle p;
        double ang = (rand() % 360) * 3.14159 / 180.0;
        double sp = 1.0 + (rand() % 100) / 50.0;
        p.vx = cos(ang) * sp;
        p.vy = sin(ang) * sp;
        p.x = px;
        p.y = py;
        p.life = 18 + rand() % 10;
        p.color = RGB(255, 220 - rand() % 80, 80);
        particles.push_back(p);
    }
}

// 更新粒子状态
void Game::updateParticles() {
    for (auto it = particles.begin(); it != particles.end();) {
        it->x += it->vx;
        it->y += it->vy;
        it->vy += 0.05; // 重力
        it->life--;
        if (it->life <= 0) it = particles.erase(it);
        else ++it;
    }
}

// 绘制粒子
void Game::drawParticles() {
    for (auto& p : particles) {
        int alpha = std::max(0, std::min(255, p.life * 14));
        setfillcolor(p.color);
        solidcircle((int)p.x, (int)p.y, std::max(1, p.life / 8));
    }
}
// 绘制开始界面
void Game::drawStartScreen() {
    drawBackgroundGradient();
    settextstyle(48, 0, _T("Segoe UI"));
    settextcolor(RGB(230, 230, 255));
    const wchar_t* title = L"Bouncing Ball";
    outtextxy(WIDTH / 2 - 200, HEIGHT / 2 - 80, title);
    settextstyle(20, 0, _T("Segoe UI"));
    settextcolor(RGB(200, 200, 220));
    outtextxy(WIDTH / 2 - 220, HEIGHT / 2 - 20, L"按回车开始，空格暂停/继续，ESC退出");
}

// 绘制胜利界面
void Game::drawVictoryScreen() {
    settextstyle(72, 0, _T("Segoe UI"));
    settextcolor(RGB(255, 215, 0));
    outtextxy(WIDTH / 2 - 200, HEIGHT / 2 - 50, _T("胜利!"));
    settextstyle(36, 0, _T("Segoe UI"));
    settextcolor(RGB(255, 255, 255));
    wchar_t scoreText[50];
    swprintf_s(scoreText, L"最终得分：%d", score);
    outtextxy(WIDTH / 2 - 100, HEIGHT / 2 + 30, scoreText);
}

// 绘制失败界面
void Game::drawFailureScreen() {
    drawBackgroundGradient();
    // 失败标题
    settextstyle(72, 0, _T("Segoe UI"));
    settextcolor(RGB(255, 100, 100));
    outtextxy(WIDTH / 2 - 240, HEIGHT / 2 - 80, _T("失败"));
    // 最终得分
    settextstyle(36, 0, _T("Segoe UI"));
    settextcolor(RGB(255, 255, 255));
    wchar_t scoreText[50];
    swprintf_s(scoreText, L"最终得分：%d", score);
    outtextxy(WIDTH / 2 - 120, HEIGHT / 2 + 30, scoreText);
    // 失败提示
    settextstyle(20, 0, _T("Segoe UI"));
    settextcolor(RGB(255, 150, 150));
    outtextxy(WIDTH / 2 - 150, HEIGHT / 2 + 80, _T("得分未达5分"));
}

// 初始化障碍物）
void Game::initObstacles(int count) {
    obstacles.clear();
    Obstacle obs1(20, 8, 5, 3);
    Obstacle obs2(70, 12, 6, 4);
    obstacles.push_back(obs1);
    obstacles.push_back(obs2);
}