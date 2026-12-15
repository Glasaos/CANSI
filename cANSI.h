/*
 * 编码: UTF-8 无 BOM（本文件含中文注释）
 * gcc / clang: 默认按 UTF-8 读取，无需额外参数
 * MSVC: 必须加 /utf-8，否则报 C4819 并可能误解码中文
 * 本项目不加 BOM: BOM 会污染 #include 链，部分工具处理不干净
 *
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

#ifndef CANSI_H
#define CANSI_H

#if defined(__cplusplus)
extern "C" {
#endif

/* ==================== Windows 兼容性支持 ==================== */
#if defined(_WIN32)
#include <windows.h>
/**
 * 初始化 Windows 控制台以支持 ANSI 转义序列。
 * 在 Windows 10+ 的终端中需要调用一次，以启用虚拟终端处理。
 * 返回 1 表示成功，0 表示失败。
 */

 // 设置控制台为UTF-8编码，确保正确显示非ASCII字符

void setUTF(void);

int init_ansi_support(void);


#else
/* 非 Windows 系统通常直接支持 ANSI，定义为空宏 */
#define init_ansi_support() (1)
#endif

#include <math.h>
#include <string.h>
#include <stdint.h>
#include <assert.h>



/* ==================== 属性控制（字符串字面量） ==================== */
/* 基本属性控制 */
#define RESET_ALL   "\033[0m"     // 重置所有属性
#define BOLD        "\033[1m"     // 加粗/高亮
#define DIM         "\033[2m"     // 暗淡
#define ITALIC      "\033[3m"     // 斜体
#define UNDERLINE   "\033[4m"     // 下划线
#define BLINK       "\033[5m"     // 闪烁
#define REVERSE     "\033[7m"     // 反显（前景背景互换）
#define HIDDEN      "\033[8m"     // 隐藏
#define STRIKE      "\033[9m"     // 删除线

/* 属性取消（单独关闭某个属性）*/
#define BOLD_OFF       "\033[21m"     // 关闭加粗（注意：21不是标准，有些终端不支持）
#define ITALIC_OFF     "\033[23m"     // 关闭斜体
#define UNDERLINE_OFF  "\033[24m"     // 关闭下划线
#define BLINK_OFF      "\033[25m"     // 关闭闪烁
#define REVERSE_OFF    "\033[27m"     // 关闭反显
#define HIDDEN_OFF     "\033[28m"     // 关闭隐藏
#define STRIKE_OFF     "\033[29m"     // 关闭删除线

/* ==================== 标准前景色（字符串字面量） ==================== */
/* 常用前景颜色 */
#define ST_BLACK        "\033[30m"  // 黑色
#define ST_RED          "\033[31m"  // 红色
#define ST_GREEN        "\033[32m"  // 绿色
#define ST_YELLOW       "\033[33m"  // 黄色
#define ST_BLUE         "\033[34m"  // 蓝色
#define ST_MAGENTA      "\033[35m"  // 洋红
#define ST_CYAN         "\033[36m"  // 青色
#define ST_WHITE        "\033[37m"  // 白色
#define ST_DEFAULT      "\033[39m"  // 默认

/* 前景亮色（BRIGHT）*/
#define ST_GRAY         "\033[90m"  // 亮黑（灰）
#define ST_BRIGHT_RED   "\033[91m"  // 亮红
#define ST_BRIGHT_GREEN "\033[92m"  // 亮绿
#define ST_BRIGHT_YELLOW "\033[93m" // 亮黄
#define ST_BRIGHT_BLUE  "\033[94m"  // 亮蓝
#define ST_BRIGHT_MAGENTA "\033[95m" // 亮洋红
#define ST_BRIGHT_CYAN  "\033[96m"  // 亮青
#define ST_BRIGHT_WHITE "\033[97m"  // 亮白

/* ==================== 标准背景色（字符串字面量） ==================== */
/* 背景色 - 标准颜色 */
#define BG_BLACK    "\033[40m"     // 黑色背景
#define BG_RED      "\033[41m"     // 红色背景
#define BG_GREEN    "\033[42m"     // 绿色背景
#define BG_YELLOW   "\033[43m"     // 黄色背景
#define BG_BLUE     "\033[44m"     // 蓝色背景
#define BG_MAGENTA  "\033[45m"     // 洋红背景
#define BG_CYAN     "\033[46m"     // 青色背景
#define BG_WHITE    "\033[47m"     // 白色背景

/* 背景色 - 亮色 */
#define BG_BRIGHT_BLACK    "\033[100m"   // 亮黑背景
#define BG_BRIGHT_RED      "\033[101m"   // 亮红背景
#define BG_BRIGHT_GREEN    "\033[102m"   // 亮绿背景
#define BG_BRIGHT_YELLOW   "\033[103m"   // 亮黄背景
#define BG_BRIGHT_BLUE     "\033[104m"   // 亮蓝背景
#define BG_BRIGHT_MAGENTA  "\033[105m"   // 亮洋红背景
#define BG_BRIGHT_CYAN     "\033[106m"   // 亮青背景
#define BG_BRIGHT_WHITE    "\033[107m"   // 亮白背景

/* ==================== 清屏（字符串字面量） ==================== */
/* 清除屏幕序列 */
#define CLEAR_ALL           "\033[2J"     // 清除整个屏幕
#define CLEAR_TO_START      "\033[1J"     // 清除从光标到屏幕开头
#define CLEAR_TO_END        "\033[0J"     // 清除从光标到屏幕末尾
#define CLEAR_LINE          "\033[K"      // 清除从光标到行尾
#define CLEAR_LINE_TO_START "\033[1K"     // 清除从光标到行首
#define CLEAR_LINE_ALL      "\033[2K"     // 清除整行
#define CURSOR_SAVE         "\033[s"      // 保存光标位置 
#define CURSOR_RESTORE      "\033[u"      // 恢复光标位置
#define CURSOR_HIDE         "\033[?25l"   // 隐藏光标
#define CURSOR_SHOW         "\033[?25h"   // 显示光标

/* ==================== 字符串拼接结构体类型定义 ==================== */

typedef struct{
    char str[8]; 
}ansi_8_t;

/*                                                   
 * cursor_up:光标上移                                
 * cursor_down:光标下移                               
 * cursor_forward:光标右移                            
 * cursor_backward:光标左移                           
 * 传入int需要在(0-999)                               
 */                                          
typedef struct{
    char str[12]; 
}ansi_12_t;

/*                                                  
 * fg_256:前景色,传入int需要在(0-255)                  
 * bg_256:背景色,传入int需要在(0-255)                  
 * cursor_pos:移动到指定行列                          
 * 传入int row行, int col列                          
 *                                                  
 */
typedef struct{
    char str[24]; 
}ansi_24_t;

/*                                                  
 * fg_rgb:前景RGB,传入int red,green,blue需要在(0-255) 
 * bg_rgb:背景RGB,传入int red,green,blue需要在(0-255)                                                 
 *
 */

//最常用的rgb颜色编码,IEC 61966-2-1:1999规范
typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
}srgb_t;

//线性RGB颜色空间结构体
typedef struct {
    double r;
    double g;
    double b;
}linrgb_t;

//HSV颜色空间结构体
typedef struct {
    uint16_t h;
    uint16_t s;
    uint16_t v;
}hsv_t;

typedef struct {
    uint16_t h;
    uint16_t s;
    uint16_t v;
}hsb_t;

typedef hsb_t hsv_t;

typedef struct {
    double h;
    double s;
    double l;
}hsl_t;

typedef struct {
    double x;
    double y;
    double z;
}xyz_t;

// CIE 1931 XYZ颜色空间结构体
typedef struct {
    int8_t l;
    int8_t a;
    int8_t b;
}lab_t;


 /* 前景 256 色 */
ansi_12_t fg_256(int color);

/* 背景 256 色 */
ansi_12_t bg_256(int color);

/* ==================== RGB 真彩色 ==================== */

/* 前景 RGB */
ansi_24_t fg_rgb(srgb_t rgb);

/* 背景 RGB */
ansi_24_t bg_rgb(srgb_t rgb);


/* ==================== 光标控制 ==================== */

/* 移动到指定行列 */
ansi_12_t cursor_pos(int row, int col);

/* 上移 n 行 */
ansi_8_t cursor_up(int n);

/* 下移 n 行 */
ansi_8_t cursor_down(int n);

/* 右移 n 列 */
ansi_8_t cursor_forward(int n);

/* 左移 n 列 */
ansi_8_t cursor_backward(int n);


/* 复合字面量宏 (需要C99 起) */
/* 注意:如果需要处理后的字符串，请使用strcpy等直接拷贝数据的方式 */
/* 通常来说，复合字面量宏版本建议直接打印 */

/* ==================== 辅助宏：将整数转换为固定三位的字符 ==================== */
/* 用于手动构造 ANSI 转义序列中的数字部分，生成三位数字（带前导零） */
#define _DIGIT_100(n)  ( (char)( ((n) / 100) % 10 + '0' ) )
#define _DIGIT_10(n)   ( (char)( ((n) / 10)  % 10 + '0' ) )
#define _DIGIT_1(n)    ( (char)( (n) % 10 + '0' ))

/* ==================== 256 色支持（复合字面量，固定三位数字） ==================== */
/* 前景256色，例如：printf("%sHello", FG_256(196)); */
/*color必须在(0-255)*/
#define FG_256(color) \
    ((const char[12]){ \
        '\033', '[', '3', '8', ';', '5', ';', \
        _DIGIT_100(color), _DIGIT_10(color), _DIGIT_1(color), \
        'm', '\0' \
    })

/* 背景256色，例如：printf("%sHello", BG_256(196)); */
#define BG_256(color) \
    ((const char[12]){ \
        '\033', '[', '4', '8', ';', '5', ';', \
        _DIGIT_100(color), _DIGIT_10(color), _DIGIT_1(color), \
        'm', '\0' \
    })

/* ==================== RGB 真彩色支持（复合字面量，每个分量固定三位） ==================== */
/* 前景RGB真彩色，例如：printf("%sHello", FG_RGB(255,128,0)); */
#define FG_RGB(red, green, blue) \
    ((const char[24]){ \
        '\033', '[', '3', '8', ';', '2', ';', \
        _DIGIT_100(red), _DIGIT_10(red), _DIGIT_1(red), ';', \
        _DIGIT_100(green), _DIGIT_10(green), _DIGIT_1(green), ';', \
        _DIGIT_100(blue), _DIGIT_10(blue), _DIGIT_1(blue), \
        'm', '\0' \
    })

/* 背景RGB真彩色，例如：printf("%sHello", BG_RGB(255,128,0)); */
#define BG_RGB(red, green, blue) \
    ((const char[24]){ \
        '\033', '[', '4', '8', ';', '2', ';', \
        _DIGIT_100(red), _DIGIT_10(red), _DIGIT_1(red), ';', \
        _DIGIT_100(green), _DIGIT_10(green), _DIGIT_1(green), ';', \
        _DIGIT_100(blue), _DIGIT_10(blue), _DIGIT_1(blue), \
        'm', '\0' \
    })

/* ==================== 光标控制（复合字面量） ==================== */
/* 光标移动到左上角 */
#define CURSOR_HOME         "\033[H"

/* 移动到指定行列，例如：printf("%s", CURSOR_POS(10, 20)); */
#define CURSOR_POS(row, col) \
    ((const char[16]){ \
        '\033', '[', \
        _DIGIT_100(row), _DIGIT_10(row), _DIGIT_1(row), ';', \
        _DIGIT_100(col), _DIGIT_10(col), _DIGIT_1(col), \
        'H', '\0' \
    })

/* 上移 n 行 */
#define CURSOR_UP(n) \
    ((const char[8]){ \
        '\033', '[', \
        _DIGIT_100(n), _DIGIT_10(n), _DIGIT_1(n), \
        'A', '\0' \
    })

/* 下移 n 行 */
#define CURSOR_DOWN(n) \
    ((const char[8]){ \
        '\033', '[', \
        _DIGIT_100(n), _DIGIT_10(n), _DIGIT_1(n), \
        'B', '\0' \
    })

/* 右移 n 列 */
#define CURSOR_FORWARD(n) \
    ((const char[8]){ \
        '\033', '[', \
        _DIGIT_100(n), _DIGIT_10(n), _DIGIT_1(n), \
        'C', '\0' \
    })

/* 左移 n 列 */
#define CURSOR_BACKWARD(n) \
    ((const char[8]){ \
        '\033', '[', \
        _DIGIT_100(n), _DIGIT_10(n), _DIGIT_1(n), \
        'D', '\0' \
    })




/* ==================== 其他 ==================== */
/* ASCII 转义字符的数值 */
#define ESC 27  //返回
#define ENQ 5   //询问
//TODO:可能未来的拓展

/* ==================== HSV(HSB)转sRGB ==================== */

srgb_t hsv_to_rgb(hsv_t hsv);
//ih为0~360
//is和iv为0~100
srgb_t hsb_to_rgb(hsb_t hsb);

/* ==================== sRGB转HSV(HSB) ==================== */
hsv_t rgb_to_hsv(srgb_t rgb);
//ih为0~360
//is和iv为0~100
hsb_t rgb_to_hsb(srgb_t rgb);

/* ==================== sRGB转linRBG ==================== */
void srgb_to_linrgb(srgb_t srgb, linrgb_t *linrgb);
//linrgb的rgb的定义域为0~1,double类型

/* ==================== linRGB转xyz ==================== */
void linrgb_to_xyz(linrgb_t *linrgb,xyz_t *xyz);

#if defined(__cplusplus)
}
#endif

#endif /* CANSI_H */

