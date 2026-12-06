#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "../cANSI.h"

int main(){
#if defined(_WIN32)
    if (!init_ansi_support()) {
        fprintf(stderr, "Failed to initialize ANSI support on Windows.\n");
        return EXIT_FAILURE;
    }
    setUTF(); // 设置控制台为UTF-8编码
#endif
    fputs(RESET_ALL, stdout); // 重置颜色

    fputs("Welcome to the cANSI,\n现在我们来演示本库的部分基础功能,\n包含了前景色,背景色和RGB真彩色,\n值得注意的是,本库使用了AGPL_v3许可证,\n更加详细的使用说明请参阅README.md\n", stdout);
    fputs("按下enter键继续...", stdout);
    getchar();

    fputs(CLEAR_ALL, stdout); 
    puts("\n前景色\n");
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
    fputs("按下enter键继续...", stdout); 
    getchar(); 
    
    
    fputs(CLEAR_ALL, stdout); 
    puts("\n背景色\n");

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
    fputs("按下enter键继续...", stdout);
    getchar();
    fputs(CLEAR_ALL, stdout);

    puts("\n\nRGB真彩色,配合hsv_to_rgb\n");
    hsv_t hsv = {0, 100, 100}; // 初始HSV值
    rgb_t rgb = {0, 0, 0}; // 初始RGB值
    for (uint16_t i = 0; i < 360;++i) {
        hsv.h = i; // 仅改变色相，饱和度和明度保持不变
        rgb = hsv_to_rgb(hsv); // 将HSV转换为RGB
        printf("%s%3d ", fg_rgb(rgb.r, rgb.g, rgb.b).str,i);
        if((i + 1) % 10 == 0) putchar('\n');
        
    }
    fputs(RESET_ALL, stdout); // 重置颜色
    fputs("按下enter键继续...", stdout);
    getchar();
    
    return EXIT_SUCCESS;
}