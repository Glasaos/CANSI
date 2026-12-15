/*
 * Copyright (C) 2026 Glasaos
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License
 * as published by the Free Software Foundation, either version 3
 * of the License.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY.
 * See the LICENSE file for details.
 */
#include "cANSI.h"

#if defined(_WIN32)
#include <windows.h>

//将终端的输入输出设置为CP_UTF8编码,仅win平台
void setUTF(void) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}

//在 Windows 控制台上开启“ANSI 转义序列（VT100/VT220）支持
int init_ansi_support(void) {
    static int initialized = 0;
    if (initialized) return 1;

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return 0;

    DWORD dwMode = 0;
    if (!GetConsoleMode(hOut, &dwMode)) return 0;   // 获取当前模式（需要指针）

    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;   // 添加 VT 处理标志
    if (!SetConsoleMode(hOut, dwMode)) return 0;    // 设置新模式（直接传值）

    initialized = 1;
    return 1;
}

#endif

 /* ==================== 256 色支持 ==================== */


/* 前景 256 色 */
ansi_12_t fg_256(int color)
{
    if (color > 255)
        color = 255;
    else if (color < 0)
        color = 0;

    ansi_12_t buf;

    buf.str[0] = '\033';
    buf.str[1] = '[';
    buf.str[2] = '3';
    buf.str[3] = '8';
    buf.str[4] = ';';
    buf.str[5] = '5';
    buf.str[6] = ';';

    buf.str[7] = (char)('0' + ((color / 100) % 10));
    buf.str[8] = (char)('0' + ((color / 10) % 10));
    buf.str[9] = (char)('0' + (color % 10));

    buf.str[10] = 'm';
    buf.str[11] = '\0';

    return buf;
}
/* 背景 256 色 */
ansi_12_t bg_256(int color)
{
    if (color > 255)
        color = 255;
    else if (color < 0)
        color = 0;

    ansi_12_t buf;

    buf.str[0] = '\033';
    buf.str[1] = '[';
    buf.str[2] = '4';
    buf.str[3] = '8';
    buf.str[4] = ';';
    buf.str[5] = '5';
    buf.str[6] = ';';

    buf.str[7] = (char)('0' + ((color / 100) % 10));
    buf.str[8] = (char)('0' + ((color / 10) % 10));
    buf.str[9] = (char)('0' + (color % 10));

    buf.str[10] = 'm';
    buf.str[11] = '\0';

    return buf;
}



/* ==================== RGB 真彩色 ==================== */

/* 前景 RGB */
ansi_24_t fg_rgb(srgb_t rgb)
{
    int red = (int)(rgb.r);
    int green = (int)(rgb.g);
    int blue = (int)(rgb.b);

    if (red > 255)
        red = 255;
    else if (red < 0)
        red = 0;

    if (green > 255)
        green = 255;
    else if (green < 0)
        green = 0;

    if (blue > 255)
        blue = 255;
    else if (blue < 0)
        blue = 0;

    ansi_24_t buf;

    buf.str[0] = '\033';
    buf.str[1] = '[';
    buf.str[2] = '3';
    buf.str[3] = '8';
    buf.str[4] = ';';
    buf.str[5] = '2';
    buf.str[6] = ';';

    buf.str[7] = (char)('0' + ((red / 100) % 10));
    buf.str[8] = (char)('0' + ((red / 10) % 10));
    buf.str[9] = (char)('0' + (red % 10));

    buf.str[10] = ';';

    buf.str[11] = (char)('0' + ((green / 100) % 10));
    buf.str[12] = (char)('0' + ((green / 10) % 10));
    buf.str[13] = (char)('0' + (green % 10));

    buf.str[14] = ';';

    buf.str[15] = (char)('0' + ((blue / 100) % 10));
    buf.str[16] = (char)('0' + ((blue / 10) % 10));
    buf.str[17] = (char)('0' + (blue % 10));

    buf.str[18] = 'm';
    buf.str[19] = '\0';

    return buf;
}

/* 背景 RGB */
ansi_24_t bg_rgb(srgb_t rgb)
{
    int red = (int)(rgb.r);
    int green = (int)(rgb.g);
    int blue = (int)(rgb.b);

    if (red > 255)
        red = 255;
    else if (red < 0)
        red = 0;

    if (green > 255)
        green = 255;
    else if (green < 0)
        green = 0;

    if (blue > 255)
        blue = 255;
    else if (blue < 0)
        blue = 0;

    ansi_24_t buf;

    buf.str[0] = '\033';
    buf.str[1] = '[';
    buf.str[2] = '4';
    buf.str[3] = '8';
    buf.str[4] = ';';
    buf.str[5] = '2';
    buf.str[6] = ';';

    buf.str[7] = (char)('0' + ((red / 100) % 10));
    buf.str[8] = (char)('0' + ((red / 10) % 10));
    buf.str[9] = (char)('0' + (red % 10));

    buf.str[10] = ';';

    buf.str[11] = (char)('0' + ((green / 100) % 10));
    buf.str[12] = (char)('0' + ((green / 10) % 10));
    buf.str[13] = (char)('0' + (green % 10));

    buf.str[14] = ';';

    buf.str[15] = (char)('0' + ((blue / 100) % 10));
    buf.str[16] = (char)('0' + ((blue / 10) % 10));
    buf.str[17] = (char)('0' + (blue % 10));

    buf.str[18] = 'm';
    buf.str[19] = '\0';

    return buf;
}


/* ==================== 光标控制 ==================== */

/* 移动到指定行列 */
ansi_12_t cursor_pos(int row, int col)
{
    ansi_12_t buf;

    buf.str[0] = '\033';
    buf.str[1] = '[';

    buf.str[2] = (char)('0' + ((row / 100) % 10));
    buf.str[3] = (char)('0' + ((row / 10) % 10));
    buf.str[4] = (char)('0' + (row % 10));

    buf.str[5] = ';';

    buf.str[6] = (char)('0' + ((col / 100) % 10));
    buf.str[7] = (char)('0' + ((col / 10) % 10));
    buf.str[8] = (char)('0' + (col % 10));

    buf.str[9] = 'H';
    buf.str[10] = '\0';

    return buf;
}

/* 上移 n 行 */
ansi_8_t cursor_up(int n)
{
    assert(!(n <= 0 || n > 999));
    ansi_8_t buf = { 0 };

    buf.str[0] = '\033';
    buf.str[1] = '[';

    buf.str[2] = (char)('0' + ((n / 100) % 10));
    buf.str[3] = (char)('0' + ((n / 10) % 10));
    buf.str[4] = (char)('0' + (n % 10));

    buf.str[5] = 'A';
    buf.str[6] = '\0';

    return buf;
}


/* 下移 n 行 */
ansi_8_t cursor_down(int n)
{
    assert(!(n <= 0 || n > 999));
    ansi_8_t buf = { 0 };

    buf.str[0] = '\033';
    buf.str[1] = '[';

    buf.str[2] = (char)('0' + ((n / 100) % 10));
    buf.str[3] = (char)('0' + ((n / 10) % 10));
    buf.str[4] = (char)('0' + (n % 10));

    buf.str[5] = 'B';
    buf.str[6] = '\0';

    return buf;
}


/* 右移 n 列 */
ansi_8_t cursor_forward(int n)
{
    assert(!(n <= 0 || n > 999));
    ansi_8_t buf = { 0 };

    buf.str[0] = '\033';
    buf.str[1] = '[';

    buf.str[2] = (char)('0' + ((n / 100) % 10));
    buf.str[3] = (char)('0' + ((n / 10) % 10));
    buf.str[4] = (char)('0' + (n % 10));

    buf.str[5] = 'C';
    buf.str[6] = '\0';

    return buf;
}



/* 左移 n 列 */
ansi_8_t cursor_backward(int n)
{
    assert(!(n <= 0 || n > 999));
    ansi_8_t buf = { 0 };

    buf.str[0] = '\033';
    buf.str[1] = '[';

    buf.str[2] = (char)('0' + ((n / 100) % 10));
    buf.str[3] = (char)('0' + ((n / 10) % 10));
    buf.str[4] = (char)('0' + (n % 10));

    buf.str[5] = 'D';
    buf.str[6] = '\0';

    return buf;
}

/* ==================== HSV转sRGB ==================== */

srgb_t hsv_to_rgb(hsv_t hsv) {

    hsv.h = ((hsv.h % 360) + 360);
    hsv.h = hsv.h % 360;

    double h = (double)(hsv.h);
    double s = (double)(hsv.s) / 100.0;
    double v = (double)(hsv.v) / 100.0;
    double c = v * s;
    double x = c * (1 - fabs(fmod(h / 60.0, 2.0) - 1.0));

    srgb_t rgb;

    double r;
    double g;
    double b;
    if (h < 60.0) {
        r = c;
        g = x;
        b = 0.0;
    }
    else if (h < 120.0) {
        r = x;
        g = c;
        b = 0.0;
    }
    else if (h < 180.0) {
        r = 0.0;
        g = c;
        b = x;
    }
    else if (h < 240.0) {
        r = 0.0;
        g = x;
        b = c;
    }
    else if (h < 300.0) {
        r = x;
        g = 0.0;
        b = c;
    }
    else {
        r = c;
        g = 0.0;
        b = x;
    }
   double m = v - c;
    rgb.r = (uint8_t)((r + m) * 255.0);
    rgb.g = (uint8_t)((g + m) * 255.0);
    rgb.b = (uint8_t)((b + m) * 255.0);

    return rgb;
}

/* ==================== sRGB转HSV ==================== */
hsv_t rgb_to_hsv(srgb_t rgb) {
    double dr = (double)(rgb.r) / 255.0;
    double dg = (double)(rgb.g) / 255.0;    
    double db = (double)(rgb.b) / 255.0;

    double max = fmax(dr, fmax(dg, db));
    double min = fmin(dr, fmin(dg, db));
    double delta = max - min;

    hsv_t hsv;
    hsv.v = (uint16_t)(max * 100);

    if(delta == 0){
        hsv.h = 0;
        hsv.s = 0;
        } 
    else{
        hsv.s = (uint16_t)((delta / max) * 100);

        if(max == dr)hsv.h = (uint16_t)(60 * fmod(((dg - db) / delta), 6));
        else if(max == dg)hsv.h = (uint16_t)(60 * (((db - dr) / delta) + 2));
        else hsv.h = (uint16_t)(60 * (((dr - dg) / delta) + 4));
        }
        
    return hsv;



}

inline srgb_t hsb_to_rgb(hsb_t hsb) {
    return hsv_to_rgb((hsv_t){hsb.h, hsb.s, hsb.v});
}

inline hsb_t rgb_to_hsb(srgb_t rgb) {
    return rgb_to_hsv(rgb);
}


void srgb_to_linrgb(srgb_t srgb, linrgb_t *linrgb) {
    assert(linrgb != NULL);
    linrgb->r = (double)(srgb.r) / 255.0;
    linrgb->g = (double)(srgb.g) / 255.0;
    linrgb->b = (double)(srgb.b) / 255.0;
}


void linrgb_to_xyz(linrgb_t *linrgb,xyz_t *xyz){
    assert(linrgb!=NULL);
    assert(xyz!=NULL);
    
    xyz->x = (0.4124564*linrgb->r)+(0.3575761*linrgb->g)+(0.1804375*linrgb->b);
    xyz->y = (0.2126729*linrgb->r)+(0.7151522*linrgb->g)+(0.0721750*linrgb->b);
    xyz->z = (0.0193339*linrgb->r)+(0.1191920*linrgb->g)+(0.9503041*linrgb->b);
}

void srgb_to_xyz(srgb_t rgb,xyz_t *xyz){
    assert(xyz!=NULL);
    linrgb_t linrgb;
    linrgb_t *linrgb_p = &linrgb;
    srgb_to_linrgb(rgb,linrgb_p);
    linrgb_to_xyz(linrgb_p,xyz);
}