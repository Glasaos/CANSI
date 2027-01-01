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

#include "color_format.h"
#include "vt100_define.h"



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

//为了使用不同的协议而使用两套api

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



//TODO:可能未来的拓展


#if defined(__cplusplus)
}
#endif

#endif /* CANSI_H */

