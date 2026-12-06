#include <windows.h>
#include <string.h>
#include "../cANSI.h"
#include <math.h>
#include <stdio.h>
#include <stdint.h>
#include <assert.h>
#include <conio.h>

#define UP 183
#define DOWN 184
#define LEFT 185
#define RIGHT 186

typedef struct {
    float rotateX;
    float rotateY;
    int color;
    int change_Times;
    _Bool change_Color;
    _Bool run;

}data;

_Bool non_blocking_control(data *user1) {
    // 设置控制台输入模式为非阻塞
    char ch = '/0';
    if (_kbhit()) {
        ch = _getch();
        if (ch == ESC ) {
            return 0; 
        }
        else if (ch == UP ) {
            user1->rotateX += 0.4f;
        }
        else if (ch == LEFT ) {
            user1->rotateY += 0.4f;
        }
        else if (ch == DOWN ) {
            user1->rotateX -= 0.4f;
        }
        else if (ch == RIGHT ) {
            user1->rotateY -= 
            0.4f;
        }
        else if (ch == 'c' || ch == 'C') {
            user1->change_Color = !user1->change_Color; // 切换颜色变化开关
        }
        
    }
    return 1;
}









/*
// 处理用户输入
static _Bool win_coordinates_Change(void) {
    static int counter = 0;
    static short prevC = 0; // 上一帧 C 键状态
    counter++;
    if (counter < 2) return true;  // 每2帧处理一次（可调整）

    counter = 0;

    if (GetAsyncKeyState('Q') & 0x8000) { user1.run = true; return false; }
    if (GetAsyncKeyState('W') & 0x8000) { user1.run = true; user1.rotateX += 0.4f; }
    else if (GetAsyncKeyState('A') & 0x8000) { user1.run = true; user1.rotateY += 0.4f;}
    else if (GetAsyncKeyState('S') & 0x8000) { user1.run = true; user1.rotateX -= 0.4f; }
    else if (GetAsyncKeyState('D') & 0x8000) { user1.run = true; user1.rotateY -= 0.4f; }
    else user1.run = false;
    short curC = (GetAsyncKeyState('C') & 0x8000) ? 1 : 0;
    if (curC && !prevC) { // 仅在按下边沿时切换
        user1.change_Color = !user1.change_Color;
    }
    prevC = curC;
    if (user1.change_Color == true) user1.run = true;
    return true;
}
    */