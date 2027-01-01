#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "../include/cANSI.h"


static void  fg_256_show(void);
static void bg_256_show(void);
static void fg_rgb_show(void);
static void hsv_show(void);

int main(void){
#if defined(_WIN32)
    if (!init_ansi_support()) {
        fprintf(stderr, "Failed to initialize ANSI support on Windows.\n");
        return EXIT_FAILURE;
    }
    setUTF(); // 设置控制台为UTF-8编码
#endif
    fputs(RESET_ALL, stdout); // 重置颜色
    fputs(CLEAR_ALL, stdout); 
    fputs(CURSOR_HOME,stdout);
    fputs("Welcome to the cANSI,\n现在我们来演示本库的部分基础功能,\n包含了前景色,背景色和RGB真彩色,\n值得注意的是,本库使用了AGPL_v3许可证,\n更加详细的使用说明请参阅README.md\n", stdout);
    fputs("按下enter键继续...", stdout);
    getchar();
    fputs(CLEAR_ALL, stdout); 
    fputs(CURSOR_HOME, stdout);

    fputs("推荐全屏使用,否则可能会出现显示不全的情况\n", stdout);
    fputs("按下enter键继续...", stdout);
    getchar();
    fputs(CLEAR_ALL, stdout);
    fputs(CURSOR_HOME,stdout);
    

    fg_256_show();
    fputs("按下enter键继续...", stdout); 
    getchar();   
    fputs(CLEAR_ALL, stdout); 
    fputs(CURSOR_HOME,stdout);
    bg_256_show();
    fputs("按下enter键继续...", stdout);
    getchar();
    fputs(CLEAR_ALL, stdout);

    fputs(CURSOR_HOME,stdout);
    fg_rgb_show();
    fputs("Warning! Photosensitive epilepsy patients, please do not watch. You can press q\\Q then enter or ctrl c to exit.\n警告!光敏性癫痫患者请勿观看,可以按下q\\Q然后enter或者ctrl+c退出!\n按下enter键继续...", stdout);
    fputs("如果画面出现闪烁,请尝试提高分辨率,减小字体大小等操作.",stdout);
    int ch = getchar();
    if(ch == 'q' || ch == 'Q'){
        fputs(CLEAR_ALL, stdout);
        return EXIT_SUCCESS;
    }
    fputs(CLEAR_ALL,stdout);
    hsv_show();
    fputs(CLEAR_ALL,stdout);
    fputs(RESET_ALL, stdout); // 重置颜色

    return EXIT_SUCCESS;
}

static void fg_256_show(void){
        fputs("\n前景色\n", stdout);
        for(uint8_t i = 0; i < 0xFF; ++i){
        
            printf("%s%3d ", FG_256(i), i);

            if((i + 1) % 0x10 == 0) putchar('\n');
        //边界检查
            if(i == 0xFE){
                ++i;
                printf("%s%3d ", FG_256(i), i);
                putchar('\n');
                break;
            }
        }
        fputs(RESET_ALL, stdout); // 重置颜色

}

static void bg_256_show(void){
    fputs("\n背景色\n",stdout);

    for(uint8_t i = 0; i < 0xFF; ++i){
        
        printf("%s%3d ", BG_256(i), i);

        if((i + 1) % 0x10 == 0) {
            fputs(RESET_ALL, stdout); // 重置颜色
            putchar('\n');
        }
        //边界检查
        if(i == 0xFE){
            ++i;
            printf("%s%3d ", BG_256(i), i);
            fputs(RESET_ALL, stdout); // 重置颜色
            putchar('\n');
            break;
        }

    }
    fputs(RESET_ALL, stdout); // 重置颜色
}

static void fg_rgb_show(void){
    puts("\n\nRGB真彩色,配合hsv_to_rgb\n");
    hsv_t hsv = {0, 100, 100}; // 初始HSV值
    srgb_t rgb = {0, 0, 0}; // 初始RGB值
    for (uint16_t i = 0; i < 360;++i) {
        hsv.h = i; // 仅改变色相，饱和度和明度保持不变
        rgb = hsv_to_srgb(hsv); // 将HSV转换为RGB
        printf("%s%3d ", fg_rgb(rgb).str,i);
        if((i + 1) % 10 == 0) putchar('\n');
        
    }
    fputs(RESET_ALL, stdout); // 重置颜色
}


#define HEIGHT  50
#define WIDTH   100
#define FULL_BLOCK "\u2588"
#define UPPER_HALF_BLOCK "\u2580"

static void sleep_ms(long ms)
{
#ifdef _WIN32
    Sleep((DWORD)(ms));
#else
    long ns = ms * 1000000L;
#include <time.h>
    struct timespec req;
    req.tv_sec = 0;
    req.tv_nsec  = (long)ns;
    nanosleep(&req,NULL);
#endif
}
//它将来是paint.c.disabled的原型
static void hsv_show(void){ 
    size_t width_len = (3 + 19 + 19) * WIDTH+4+1; 
    //(前景色19+背景色19+UPPER_HALF_BLOCK3)*WIDTH+RESET_ALL4+\n1
    size_t map_len =  width_len * HEIGHT + 1;
    char *map;
    map = (char*)malloc(map_len*sizeof(map[0]));
    if(map == NULL){
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    map[map_len-1] = '\0';
    //每个像素点需要一个3字节的UPPER_HALF_BLOCK,分别19字节的前景色和背景色,最后一个是\0
    //每行倒数第二是RESET_ALL(4字节),每行最后一个是\n                                             1

    //首先,UPPER_HALF_BLOCK是固定位置，不变，先初始化
    //这里不能用"\u2588"，直接0xE2,0x96,0x80
    //初始化UPPER_HALF_BLOCK
    size_t p = 0;
    for(size_t i = 0;i<HEIGHT;++i){//高度
        for(size_t j = 0;j<WIDTH;++j){//宽度   
        p = (width_len * i )+ j*(19+19+3)+(19+19); // 每一个UPPER_HALF_BLOCK的起始位置
        map[p] = (char)0xE2;
        map[p+1] = (char)0x96;
        map[p+2] = (char)0x80;
        }
        map[(width_len * i)+width_len-5] = RESET_ALL[0]; //初始化RESET_ALL
        map[(width_len * i)+width_len-4] = RESET_ALL[1];
        map[(width_len * i)+width_len-3] = RESET_ALL[2];
        map[(width_len * i)+width_len-2] = RESET_ALL[3];
        map[(width_len * i)+width_len-1] = '\n';  //初始化'\n'
    }

    hsv_t hsv = {0,0,100};
    srgb_t rgb_fg = {0,0,0};
    srgb_t rgb_bg = {0,0,0};
//i是色相,0~360,也是每1帧
//j是高度,0~HEIGHT,同样跟明度绑定
//k是宽度,0~WIDTH,循环每一个像素点,跟饱和度绑定
//l是前景色字符串的索引,0~19
//m是背景色字符串的索引,0~19
    for(size_t i = 0;i<360;++i){
        hsv.h = (uint16_t)i;
        hsv.v = 100;
        for(size_t j = 0;j<HEIGHT;++j){
            hsv.s = 0;
            for(size_t k = 0;k<WIDTH;++k){
                rgb_fg = hsv_to_srgb(hsv);
                ansi_24_t fg_rgb_str = fg_rgb(rgb_fg);
                --hsv.v;
                rgb_bg = hsv_to_srgb(hsv);
                ansi_24_t bg_rgb_str = bg_rgb(rgb_bg);
                ++hsv.v;

                //写入数组
                size_t base = width_len * j + k * (19 + 19 + 3);
                for(size_t l = 0;fg_rgb_str.str[l]!='\0';++l){
                    map[base + l] = fg_rgb_str.str[l];
                }
                for(size_t m = 0;bg_rgb_str.str[m]!='\0';++m){
                    map[base + 19 + m] = bg_rgb_str.str[m];
                }
                ++hsv.s;

            }
            hsv.v-=2;

        } 
        fputs(CURSOR_HOME, stdout);
        fputs(map, stdout);
        fflush(stdout);
        sleep_ms(16);
    }
   
     free(map);
}   


