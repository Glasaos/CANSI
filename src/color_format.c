#include "../include/color_format.h"
#include <math.h>
#include <assert.h>
#include <stddef.h>
/* ==================== HSV转sRGB ==================== */

srgb_t hsv_to_srgb(hsv_t hsv) {

//转起来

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


static inline uint8_t uint8max(uint8_t a,uint8_t b){
    if(a<b)return b;
    else if(a>b)return a;
    return a;
}

static inline uint8_t uint8min(uint8_t a,uint8_t b){
    if(a<b)return a;
    else if(a>b)return b;
    return a;
}

/* ==================== sRGB转HSV ==================== */
hsv_t srgb_to_hsv(srgb_t rgb) {
    hsv_t hsv;
    uint8_t ui8max =  uint8max(uint8max(rgb.r,rgb.g),rgb.b);
    /*uint8_t ui8min = uint8min(uint8min(rgb.r,rgb.g),rgb.b);*/ //ui8min自始至终只用过一次
    uint8_t ui8delta = ui8max - 
        uint8min(uint8min(rgb.r,rgb.g),rgb.b); //ui8delta经过推理100%在0x00~0xFF


//h色相,0~360,uint16_t
    int16_t i16h = 0;//可能出现的负值，中转,后面必然被赋值
    if(ui8delta == 0){
        i16h = 0;
    }
    else if(ui8max == rgb.r){
        i16h = (int16_t)(((int32_t)(rgb.g - rgb.b) * 60) / (int32_t)ui8delta);
        if (i16h < 0) i16h += 360;                       /* 品红 -60 -> 300 */  
    }
    else if(ui8max == rgb.g){
        i16h = (int16_t)(((((int32_t)rgb.b - (int32_t)rgb.r) * 60) / (int32_t)ui8delta) + (60*2));
    }
    else if(ui8max == rgb.b){
         i16h = (int16_t)(((((int32_t)rgb.r - (int32_t)rgb.g) * 60) / (int32_t)ui8delta) + (60*4));
    }
hsv.h = (uint16_t)(i16h);


//s,饱和度,0~100

    if(ui8delta == 0){
        hsv.s = 0;
    }
    else if(ui8delta != 0){
        hsv.s = (uint8_t)((((uint32_t)(ui8delta) * 100 )+ (ui8max / 2)) / ui8max);
    }
//v,明度，0~100
    hsv.v = (uint8_t)((ui8max * 100) / 255);
    return hsv;

}

/* ==================== HSB ==================== */

inline srgb_t hsb_to_srgb(hsb_t hsb) {
    hsv_t hsv = {hsb.h, hsb.s, hsb.b};
    return hsv_to_srgb(hsv);
}

inline hsb_t srgb_to_hsb(srgb_t rgb) {
    hsb_t hsb;
    hsv_t hsv = srgb_to_hsv(rgb);
    hsb.h = hsv.h;
    hsb.s = hsv.s;
    hsb.b = hsv.v;
    return hsb;
}



/* ==================== sRGB转线性RGB ==================== */

void srgb_to_linrgb(srgb_t srgb, linrgb_t *linrgb_p) {
    assert(linrgb_p != NULL);

    double cr = (double)(srgb.r)/255.0;
    double cg = (double)(srgb.g)/255.0;
    double cb = (double)(srgb.b)/255.0;

    if(cr<=0.04045)linrgb_p->r = cr/12.92;
    else if(cr>0.04045)linrgb_p->r = pow((cr+0.055)/1.055,2.4);

    if(cg<=0.04045)linrgb_p->g = cg/12.92;
    else if(cg>0.04045)linrgb_p->g = pow((cg+0.055)/1.055,2.4);

    if(cb<=0.04045)linrgb_p->b = cb/12.92;
    else if(cb>0.04045)linrgb_p->b = pow((cb+0.055)/1.055,2.4);

}

/* ==================== 线性RGB转xyz ==================== */

void linrgb_to_xyz(linrgb_t *linrgb,xyz_t *xyz){
    assert(linrgb!=NULL);
    assert(xyz!=NULL);
    
    xyz->x = (0.4124564*linrgb->r)+(0.3575761*linrgb->g)+(0.1804375*linrgb->b);
    xyz->y = (0.2126729*linrgb->r)+(0.7151522*linrgb->g)+(0.0721750*linrgb->b);
    xyz->z = (0.0193339*linrgb->r)+(0.1191920*linrgb->g)+(0.9503041*linrgb->b);
}

/* ==================== sRGB转xyz整合 ==================== */

void srgb_to_xyz(srgb_t rgb,xyz_t *xyz){
    assert(xyz!=NULL);

    linrgb_t linrgb;
    linrgb_t *linrgb_p = &linrgb;
    srgb_to_linrgb(rgb,linrgb_p);
    linrgb_to_xyz(linrgb_p,xyz);
}

/* ==================== xyz转lab ==================== */


#define EPS     0.00885645167903563
#define KAPPA   903.296296296296296
#define XN      0.95047             //使用srgb_to_xyz()传入为(255,255,255)的srgb_t类型获得
#define YN      1.00000
#define ZN      1.08883

static double f(double t){
    assert(t>=0.0);

    if(t>EPS){
        return pow(t,(1.0/3.0));
    }
    //t>=0 and t<=pow 
    return (KAPPA * t + 16.0) / 116.0;

}
void xyz_to_lab(xyz_t *xyz,lab_t *lab){
    assert(xyz!=NULL);
    assert(lab!=NULL);
    
    double x = f(xyz->x/XN);
    double y = f(xyz->y/YN);
    double z = f(xyz->z/ZN);

    double l = (116.0*y)-16.0;
    double a = 500.0*(x-y);
    double b = 200*(y-z);

    lab->l = (int8_t)lround(l);
    lab->a = (int8_t)lround(a);
    lab->b = (int8_t)lround(b);

}

/* ==================== 整合sRGB转lab ==================== */
void srgb_to_lab(srgb_t rgb,lab_t *labp){
    assert(labp!=NULL);
    xyz_t xyz;
    srgb_to_xyz(rgb,&xyz);
    xyz_to_lab(&xyz,labp);
}
