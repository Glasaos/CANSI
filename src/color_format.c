#include "../include/color_format.h"
#include <math.h>
#include <assert.h>
#include <stddef.h>
/* ==================== HSV转sRGB ==================== */

srgb_t hsv_to_srgb(hsv_t hsv) {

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

#define COLOR_EPS 1e-6f

static inline int16_t int16max(int16_t a,int16_t b){
    if(a<b)return b;
    else if(a>b)return a;
    return a;
}

static inline int16_t int16min(int16_t a,int16_t b){
    if(a<b)return a;
    else if(a>b)return b;
    return a;
}

/* ==================== sRGB转HSV ==================== */
hsv_t srgb_to_hsv(srgb_t rgb) {
    double dr = (double)(rgb.r) / 255.0;
    double dg = (double)(rgb.g) / 255.0;    
    double db = (double)(rgb.b) / 255.0;
/*
    double dmax = fmax(dr, fmax(dg, db));
    double dmin = fmin(dr, fmin(dg, db));
    double delta = max - min;
*/
    double dmax = fmax(dr, fmax(dg, db));
    int16_t max = int16max((int16_t)(rgb.r),(int16_t)(int16max(rgb.g,rgb.b)));
    int16_t min = int16min((int16_t)(rgb.r),(int16_t)(int16min(rgb.g,rgb.b)));
    int16_t delta = max - min;

    hsv_t hsv;
    hsv.v = (uint8_t)(dmax * 100);

    if(delta == 0){
        hsv.h = 0;
        hsv.s = 0;
        } 
    else{
        hsv.s = (uint8_t)((delta / max) * 100);

        if(max == rgb.r)hsv.h = (uint16_t)(60 * fmod(((dg - db) / delta), 6));
        else if(max == rgb.g)hsv.h = (uint16_t)(60 * (((db - dr) / delta) + 2));
        else hsv.h = (uint16_t)(60 * (((dr - dg) / delta) + 4));
        }
        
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