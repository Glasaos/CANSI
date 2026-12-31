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

static void sleep_ms(unsigned long ms)
{
#ifdef _WIN32
    Sleep((DWORD)ms);
#else
#include <errno.h>
    struct timespec ts;
    ts.tv_sec = (time_t)(ms / 1000);
    ts.tv_nsec = (long)(ms % 1000) * 1000000L;

    while (nanosleep(&ts, &ts) == -1 && errno == EINTR) {
    }
#endif
}

static void hsv_show(void){
    hsv_t hsv = {0,0,100};
    srgb_t rgb_st = {0,0,0};
    srgb_t rgb_bg = {0,0,0};

    fputs(CURSOR_HOME,stdout);
    fputs(CURSOR_SAVE,stdout);
    fputs(CURSOR_HIDE,stdout);
    for(int i = 0;i <360;++i){
        for(int j = 0;j<(HEIGHT);++j){
            for(int k = 0;k<(WIDTH);++k){
                rgb_st = hsv_to_srgb(hsv); 
                --hsv.v;
                rgb_bg = hsv_to_srgb(hsv);               
                fputs(fg_rgb(rgb_st).str,stdout);
                fputs(bg_rgb(rgb_bg).str,stdout);
                ++hsv.v;
                fputs(UPPER_HALF_BLOCK,stdout);
                
                ++hsv.s; 
            }
            hsv.s = 0;
            hsv.v-=2;            
            putchar('\n');
            fputs(RESET_ALL,stdout);
        }
        hsv.s = 0;
        hsv.v = 100;
        ++hsv.h;
        fputs(CURSOR_RESTORE,stdout);
        //fflush(stdout);
        sleep_ms(100000);
    }
    fputs(RESET_ALL, stdout); // 重置颜色
    

}   


