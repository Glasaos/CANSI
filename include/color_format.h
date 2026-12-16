#ifndef CILIR_FORMAT_H
#define COLOR_FORMAT
#include <stdint.h>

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
#endif