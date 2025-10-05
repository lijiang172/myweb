#include <easyx.h>
#include <conio.h>
#include <time.h>
#include <math.h>
#include <stdlib.h>
#include <iostream>
#include <string>

using namespace std;

const int WIDTH = 800;
const int HEIGHT = 600;

// 心形粒子结构
struct HeartParticle {
    double x, y;
    double size;
    COLORREF color;
    double speed;
};

const int PARTICLE_COUNT = 300;
HeartParticle particles[PARTICLE_COUNT];

// 心形函数
void drawHeart(double scale, double offsetX, double offsetY, COLORREF color) {
    setlinecolor(color);
    setlinestyle(PS_SOLID, 2);

    double prevX = 0, prevY = 0;
    bool first = true;

    for (double t = 0; t <= 6.283; t += 0.05) {
        // 心形参数方程
        double x = 16 * pow(sin(t), 3);
        double y = 13 * cos(t) - 5 * cos(2 * t) - 2 * cos(3 * t) - cos(4 * t);

        x = x * scale + offsetX;
        y = -y * scale + offsetY;

        if (first) {
            first = false;
        }
        else {
            line((int)prevX, (int)prevY, (int)x, (int)y);
        }
        prevX = x;
        prevY = y;
    }
}

void initParticles() {
    for (int i = 0; i < PARTICLE_COUNT; i++) {
        particles[i].x = WIDTH / 2 + (rand() % 100 - 50);
        particles[i].y = HEIGHT / 2 + (rand() % 100 - 50);
        particles[i].size = 1 + (rand() % 5);
        particles[i].speed = 0.5 + (rand() % 100) * 0.01;

        // 随机粉色系颜色
        int r = 200 + rand() % 55;
        int g = 100 + rand() % 100;
        int b = 150 + rand() % 105;
        particles[i].color = RGB(r, g, b);
    }
}

void updateParticles() {
    for (int i = 0; i < PARTICLE_COUNT; i++) {
        // 粒子向四周扩散
        double angle = atan2(particles[i].y - HEIGHT / 2, particles[i].x - WIDTH / 2);
        particles[i].x += cos(angle) * particles[i].speed;
        particles[i].y += sin(angle) * particles[i].speed;

        // 如果粒子飞出屏幕，重新初始化
        if (particles[i].x < 0 || particles[i].x > WIDTH ||
            particles[i].y < 0 || particles[i].y > HEIGHT) {
            particles[i].x = WIDTH / 2 + (rand() % 100 - 50);
            particles[i].y = HEIGHT / 2 + (rand() % 100 - 50);
        }
    }
}

void drawParticles() {
    for (int i = 0; i < PARTICLE_COUNT; i++) {
        setfillcolor(particles[i].color);
        solidcircle((int)particles[i].x, (int)particles[i].y, (int)particles[i].size);
    }
}

int main() {
    initgraph(WIDTH, HEIGHT);
    srand((unsigned)time(NULL));

    // 先显示文字
    setbkcolor(BLACK);
    cleardevice();

    // 设置文字样式
    settextcolor(RGB(255, 182, 193));
    settextstyle(24, 0, _T("宋体"));

    // 显示文字
    const wchar_t* text1 = L"致姜纯——友谊不需要句子，我们就是最好的证明";
    const wchar_t* text2 = L"浪漫的不只是爱情，还有一起长大的好朋友";

    int text1_width = textwidth(text1);
    int text2_width = textwidth(text2);

    outtextxy((WIDTH - text1_width) / 2, HEIGHT / 2 - 30, text1);
    outtextxy((WIDTH - text2_width) / 2, HEIGHT / 2 + 10, text2);

    // 提示按任意键继续
    settextcolor(WHITE);
    settextstyle(16, 0, _T("宋体"));
    outtextxy(WIDTH / 2 - 100, HEIGHT - 50, L"按任意键查看心形动画...");

    FlushBatchDraw();
    _getch();

    initParticles();

    while (!_kbhit()) {
        cleardevice();

        // 绘制背景心形
        drawHeart(8, WIDTH / 2, HEIGHT / 2, RGB(80, 0, 40));
        drawHeart(6, WIDTH / 2, HEIGHT / 2, RGB(120, 0, 60));
        drawHeart(4, WIDTH / 2, HEIGHT / 2, RGB(160, 0, 80));

        // 更新和绘制粒子
        updateParticles();
        drawParticles();

        // 绘制前景心形
        drawHeart(10, WIDTH / 2, HEIGHT / 2, RGB(255, 105, 180));

        FlushBatchDraw();
        Sleep(50);
    }

    closegraph();
    return 0;
}