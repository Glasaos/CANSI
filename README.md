# cANSI

Copyright © 2026 Glasaos

This project is licensed under the GNU Affero General Public License v3.0.
See [LICENSE](./LICENSE) for details.

C99 编写的超轻量级彩色字符库,基于ANSI/VT100。

⚠️注意：README.md可能存在滞后性

## 目录/Table of contents

```text
│  .editorconfig
│  .gitignore
│  LICENSE
│  Makefile//构建脚本
│  README.md
│  configure//构建脚本
│
├─examples
│      main.c//展示与测试文件
│
├─include
│      cANSI.h//主文件，同时存在待分类与杂项
│      color_format.h//颜色格式转换
│      vt100_define.h//大量宏定义
│
└─src
        cANSI.c
        color_format.c
        paint.c//暂时弃用
```

## 特性/Characteristics

- **低依赖**：只要 C99 编译器和 支持彩色的 控制台
- **三模式**: 支持 标准,256色 和RGB 真彩色的前景色和背景色支持(取决于你的终端支持)
- **双实现**: 字符串的拼接提供了宏定义和函数两种
- **控制实现**: 支持更加灵活的终端字符控制
- **调色盘转换**: 提供了大量色彩格式转换的函数

## 许可/License

详情参考[LICENSE](./LICENSE)

## 用法/Usage

### Welcome to cANSI

cANSI 允许你使用更加方便的方式控制控制台的ANSI转义

在Windows平台，这就像是Win32提供的类似SetConsoleTextAttribute函数,依托于ANSI标准,使得cANSI完全有能力进行跨平台的开发
cANSI像是一个转义字符的字典,可以轻松的处理ANSI转义字符并提供给调用者

为了给予色彩方面的更多支持,cANSI提供了HSV(HSB)-> sRGB,sRGB -> HSV(HSB),sRGB -> XYZ,XYZ -> LAB的函数(未来会把他们的更多逆运算补上）,如果有更多的色彩支持的需求请尽管提出。

为了给予用户更好的兼容性,演示代码完全符合ISO/IEC 9899: 1999,并没有使用任何的gcc的拓展功能

### 快速入门/ABC

- 你最好拥有最基础的c(cpp)语言基础以及简单的编译器使用基础
- 打开你的文本编辑器
- 编写一个经典的Hello world！文件
- 记得#include cANSI.h和windows.h(如果你是Windows操作系统)
- 在printf函数前调用init_ansi_support函数初始化,成功了函数会返回1，反之是0，所以记得判断布尔值
- 如果返回0,试试使用第三方终端模拟器
- 然后将经典的printf("Hello world!");改为printf("%sHello world%s",ST_RED,RESET_ALL);
- 担心中文编码问题也可以顺便使用setUTF函数,加上printf("%s比赤色更鲜红的梦%s",ST_RED,RESET_ALL);
- 他们本质上仍然是字符串,自己使用的时候推荐使用fputs函数
- 编译的时候记得将cANSI.c提前编译为目标文件
- 通过编译后你就会惊喜的发现,Hello world以前景色为红色的状态被打印了出来
- 至此,你就完成了最简单的彩色终端程序的编写
- 我(Glasaos)仍然建议你将README.md全部至少看一遍

### 演示快速部署/Building

- 以Windows64位操作系统为例
- 准备windows10/11的计算机
- 准备好make,gcc（推荐使用Mingw64环境，但是clang和msvc也可以使用）,一个bash环境
- 在bash环境中，在Makefile文件的目录下运行以下命令
- ./configure (总之就是运行sh脚本，用（sh configure) 也可以试试)
- make all
- ./show.exe 即可运行演示程序(注意,在cmd中要使用.\show.exe,在gitbash中只能使用./show.exe,具体实现看情况)
- make clean 可以清理编译产物
- libcansi.a在build文件夹，有需要可以直接静态链接

### 代码拷贝出处/copying the source

cANSI中的函数几乎没有第三方库的依赖(除了Windows.h在winnt中是必须的，且是在main.c演示程序而非库本身)，你可以直接拷贝大部分的函文件在经过简单的修改后直接使用

#### Makefile

**NOTE:** 该方案目前已经支持Windows和部分Linux系统，Mac理论上可以使用，但是仍然在开发阶段，可能会出现不稳定的情况，跨平台依赖configure，如果有没有适配的编译器可以发送问题，你也可以手动创建config.mak文件进行应急操作。

### Data Structure

cANSI为多个字符串处理函数提供了单独的结构体
同时单独为大量色彩协议提供了对应的结构体

### 越界行为未指定/unspecified

#### 宏相关

- 宏定义的256色基于复合字面量宏 (需要C99 起)，并且因为256色原因，传入参数必须在(000-255)
- RGB真彩色基于复合字面量宏 (需要C99 起)，并且因为RGB规则原因，传入参数必须在(000-255)
- 光标控制基于复合字面量宏 (需要C99 起)，传入参数必须在(000-999)

#### 数据截断

- 使用超出复合字面量宏定义域的数据会被截断,会出现可预测但不符合预期的结果
- 光标控制函数版如果不在定义域内,除了cursor_pos,会返回{ 0 }
- fg_256,bg_256,fg_rgb,bg_rgb如果参数不在定义域内,大于定义域将会取0xFF,小于定义域取0x00

### 注意/NOTE

- cANSI定义了大量宏,命名规则参考cANSI.h
- 复合字面量宏完全在编译阶段完成,任何字符串的拼接也完全在编译阶段完成,如果需要处理后的字符串，请使用strcpy等直接拷贝数据的方式
- 使用换行符'\n'后，被设置的背景色会在部分终端无限延续，可以使用RESET_ALL清除属性后换行再重定义
- 宏定义版本与函数版本部分函数用法并不完全相同,请参考cANSI.h

### 断言/assert

- 所有可以传入指针的函数禁止传入NULL
