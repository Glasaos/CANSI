#include "../include/cANSI.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
//待开发
typedef struct{//存像素
    srgb_t rgb;
    char the_char[4];//记住,最后一个是\0
    map_t *map;
    int x;
    int y;
    int num;//存对应的一维矩阵坐标
}pixel_t;

typedef struct{
    int h;
    int w;
    srgb_t *matrix;
}map_t;

map_t* new_map(int h,int w){//创建新的画布
    assert(w>1);
    assert(h>1);
    map_t *the_map = NULL;
    the_map = malloc(sizeof(map_t));
    if(the_map == NULL){
        fputs("Error:Mamory allocatipn failed.",stderr);
        return NULL;
    }
    srgb_t *matrix = NULL;
    matrix = malloc(sizeof(srgb_t*)*h*w);
    if(matrix == NULL){
        fputs("Error:Mamory allocatipn failed.",stderr);
        free(the_map);
        return NULL;
    }
    the_map->h = h;
    the_map->w = w;
    return the_map;

}

_Bool coord_to_index(pixel_t *the_pixel,map_t *the_map){//从二维矩阵坐标映射到一维数组
    assert(the_map != NULL);
    assert(the_pixel != NULL);
    if( ((the_pixel->x) > the_map->w-1)||
        ((the_pixel->y) > the_map->h-1)||
        ((the_pixel->x) < 0)||
        ((the_pixel->y) < 0)){
        the_pixel->num = -1;
        return 1;
    }
    the_pixel->num = (int)((((double)(the_map->h) - the_pixel->y - 1.0) * (double)(the_map->w)) + (the_pixel->x + 1.0) - 1.0);
    return 1;
}

_Bool write_in_map(pixel_t *the_pixel,map_t *the_map){//将像素写入map
    assert(the_map != NULL);
    assert(the_pixel != NULL);
    assert(the_pixel->map == the_map);
    if(the_pixel == -1)return 0;
    *((the_map->matrix)+(the_pixel->num)) = the_pixel->rgb;
    return 1;
}

_Bool fill_map(map_t *the_map,srgb_t color){//将整个图片填满这个颜色
    assert(the_map != NULL);
    for(int i = 0;i < ((the_map->h)*(the_map->w));++i){
        *((the_map->matrix)+i) = color;
    }
    return 1;

}