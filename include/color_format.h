#ifndef COLOR_FORMAT_H
#define COLOR_FORMAT_H
#include <stdint.h>

//最常用的rgb颜色编码,IEC 61966-2-1:1999规范
typedef struct {
    uint8_t r;//0x00~0xFF,红色
    uint8_t g;//0x00~0xFF,绿色
    uint8_t b;//0x00~0xFF,蓝色
    //int8_t a;//阿尔法通道,定义域-0x80~0x7F内自定义(目前没必要:wq)
}srgb_t;

//线性RGB颜色空间结构体
typedef struct {
    double r;//0.00~1.00
    double g;//0.00~1.00
    double b;//0.00~1.00
}linrgb_t;

//HSV颜色空间结构体
typedef struct {
    uint16_t h;//0~360,色相
    uint8_t s;//0~100,饱和度
    uint8_t v;//0~100,明度
} hsv_t;
//HSV颜色空间结构体别名
typedef struct {
    uint16_t h;//0~360,色相
    uint8_t s;//0~100,饱和度
    uint8_t b;//0~100,明度
} hsb_t;

typedef struct {
    double x;//0~1(注意double不是完全精确的)
    double y;//0~1
    double z;//0~1
}xyz_t;

// CIE 1931 XYZ颜色空间结构体
typedef struct {
    int8_t l;//0~100(推荐值,非强制) 
    int8_t a;//-0x80~0x7F(工程上推荐是-86~98)
    int8_t b;//-0x80~0x7F(工程上推荐是-108~94)
}lab_t;

/* ==================== HSV(HSB)转sRGB ==================== */

srgb_t hsv_to_srgb(hsv_t hsv);
//ih为0~360
//is和iv为0~100
srgb_t hsb_to_srgb(hsb_t hsb);

/* ==================== sRGB转HSV(HSB) ==================== */
hsv_t srgb_to_hsv(srgb_t rgb);
//ih为0~360
//is和iv为0~100
hsb_t srgb_to_hsb(srgb_t rgb);

/* ==================== sRGB转linRBG ==================== */
void srgb_to_linrgb(srgb_t srgb, linrgb_t *linrgb);
//linrgb的rgb的定义域为0~1,double类型

/* ==================== linRGB转xyz ==================== */
void linrgb_to_xyz(linrgb_t *linrgb,xyz_t *xyz);

/* ==================== 整合sRGB转xyz ==================== */
void srgb_to_xyz(srgb_t rgb,xyz_t *xyz);

/* ==================== xyz转lab ==================== */
void xyz_to_lab(xyz_t *xyz,lab_t *lab);

/* ==================== 整合sRGB转lab ==================== */
void srgb_to_lab(srgb_t rgb,lab_t *lab);

#endif/*COLOR_FORMAT_H*/
