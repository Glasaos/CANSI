#include <math.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#if defined(_WIN32)
#include <windows.h>
#endif
#include "../cANSI.h"


int main(void);

static _Bool win_coordinates_Change(void);

typedef struct donut_data{
    float rotateX;
    float rotateY;
    int color;
    int change_Times;
    _Bool change_Color;
    _Bool run;

}data;

data user1 = {.rotateX = 0,
                   .rotateY = 0,
                   .color = 0,
                   .change_Times = 0,
                   .change_Color = true,
                   .run = true
};

rgb_t rgb_c;

#define MAP_HEIGHT 80
#define MAP_WIDTH 22
#define MAP (MAP_HEIGHT * MAP_WIDTH)



int main(void) {
#if defined(_WIN32)
    if (!init_ansi_support()) {
        MessageBox(NULL, TEXT("Warning! Your terminal doesn't support ANSI/VT100"), TEXT("Warning"), MB_OK | MB_ICONWARNING);
    }
    setUTF();
#endif
    // 旋转角度

    // 球体参数角度
    float theta, phi;
    int bufferIndex;

    float depthBuffer[MAP];     //深度缓冲区 - 用于解决遮挡问题
    char charBuffer[MAP];       // 字符缓冲区 - 存储要显示的ASCII字符

    // 清屏并隐藏光标
    fputs(CLEAR_ALL,stdout);
    fflush(stdout);
    fputs(CURSOR_HIDE,stdout);
    fflush(stdout);

    while (true) {
        // 初始化缓冲区
        // 1760 = 80列 × 22行
        memset(charBuffer, ' ', sizeof(charBuffer));        // 用空格填充(ASCII 32 = 空格)
        memset(depthBuffer, 0, MAP * 4);                    // 清零深度缓冲 (1760 × 4字节)
        float sinRotateX = sinf(user1.rotateX);
        float cosRotateX = cosf(user1.rotateX);

        float cosRotateY = cosf(user1.rotateY);
        float sinRotateY = sinf(user1.rotateY);

        // 遍历球体表面的所有点
        // phi: 俯仰角 (0 到 2π)
        for (phi = 0; phi < 6.28f; phi += 0.07f) {

            float cosPhi = cosf(phi);
            float sinPhi = sinf(phi);
            // theta: 方位角 (0 到 2π)
            for (theta = 0; theta < 6.28f; theta += 0.02f) {
                // 基础三角函数计算
                float sinTheta = sinf(theta);
                // 计算球体上点的3D位置
                float sphereRadius = cosPhi + 2.0f;  // 稍微调整球体形状

                // 计算距离倒数 (用于透视投影)
                // 1/(z坐标 + 5) - 加5使距离为正
                float inverseDistance = 1.0f / (sinTheta * sphereRadius * sinRotateX +
                    sinPhi * cosRotateX + 5.0f);

                // 更多三角函数
                float cosTheta = cosf(theta);
             
                // 临时变量 - 用于旋转计算
                float temp = sinTheta * sphereRadius * cosRotateX - sinPhi * sinRotateX;

                // 3D转2D投影
                int screenX = (int)(40 + 30 * inverseDistance *
                    (cosTheta * sphereRadius * cosRotateY - temp * sinRotateY));
                int screenY = (int)(12 + 15 * inverseDistance *
                    (cosTheta * sphereRadius * sinRotateY + temp * cosRotateY));

                // 计算在缓冲区中的位置
                int bufferPosition = screenX + 80 * screenY;

                // 计算亮度 (表面法线点积)
                int brightness = (int)(8 * ((sinPhi * sinRotateX - sinTheta * cosPhi * cosRotateX) *
                    cosRotateY - sinTheta * cosPhi * sinRotateX -
                    sinPhi * cosRotateX - cosTheta * cosPhi * sinRotateY));

                // 深度测试和字符选择
                // 只在屏幕内且当前点更近时绘制
                if ((screenY < MAP_WIDTH) && (screenY > 0)          && 
                    (screenX > 0)         && (screenX < MAP_HEIGHT) &&
                    (inverseDistance > depthBuffer[bufferPosition])
                    ) {       
                    depthBuffer[bufferPosition] = inverseDistance;

                    // 根据亮度选择字符 (越亮字符密度越高)
                    // 亮度范围: 0-11，对应字符: .,-~:;=!*#$@
                    charBuffer[bufferPosition] =
                        ".,-~:;=!*#$@"[brightness > 0 ? brightness : 0];
                }
            }
        }

        // 光标回到屏幕左上角
        fputs(CURSOR_HOME,stdout);
  
        if (user1.change_Color) {
            user1.color++;
            //if (user1.color > 100)user1.color = 0;
            user1.color  = user1.color %200;
			int colorS = abs(user1.color-100);   
            hsv_t hsv = {90, colorS, 100}; // 色相固定为90度，饱和度根据color变化，亮度固定为100%
            rgb_c = hsv_to_rgb(hsv);
            fputs(ST_RGB(rgb_c.r,rgb_c.g ,rgb_c.b ), stdout);
            fflush(stdout);
        }
    
        // 输出整个缓冲区
        for (bufferIndex = 0; bufferIndex < MAP; bufferIndex++) {
            // 每80个字符换行 (80列终端)
            putchar(bufferIndex % 80 ? charBuffer[bufferIndex] : '\n');

            // 每次输出完数组内所有字符，稍微增加旋转角度，使球体缓慢旋转

        }
        
        Sleep(32);
        if (!win_coordinates_Change()) {
            fputs(RESET_ALL, stdout);
            fflush(stdout);
            return EXIT_SUCCESS;
        }
        while (!user1.run){
            Sleep(100);
            win_coordinates_Change();
		}
    }

    fputs(RESET_ALL,stdout);
    fflush(stdout);
    return EXIT_SUCCESS;
}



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


