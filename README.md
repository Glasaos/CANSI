# cANSI

Copyright © 2026 Glasaos

This project is licensed under the GNU Affero General Public License v3.0.
See [LICENSE](./LICENSE) for details.

C99 编写的超轻量级彩色字符库,基于ANSI/VT100。

## 目录/Table of contents

```text
│  .editorconfig
│  .gitignore
│  LICENSE
│  Makefile//测试文件构建脚本
│  README.md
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

- **低依赖**：只要 C99 编译器和 Windows 控制台
- **三模式**: 支持 标准,256色 和RGB 真彩色的前景色和背景色支持(取决于你的终端支持)
- **双实现**: 字符串的拼接提供了宏定义和函数两种
- **控制实现**: 支持更加灵活的终端字符控制
- **调色盘转换**: 提供了hsv->rgb的函数

## 许可/License

详情参考LICENSE

## 用法/Usage

### Welcome to cANSI

cANSI 允许你使用更加方便的方式控制Windows控制台的ANSI转义

这就像是Win32提供的类似SetConsoleTextAttribute函数,依托于ANSI标准,使得cANSI更加现代且未来有低成本移植到其他平台的基础

cANSI像是一个转义字符的字典,可以轻松的处理ANSI转义字符并提供给调用者

为了给予色彩方面的更多支持,cANSI提供了HSV->RGB的函数

为了给予用户更好的兼容性,演示代码完全符合ISO/IEC 9899: 1999,并没有使用任何的gcc的拓展功能

### 快速入门/ABC

- 打开你的文本编辑器
- 编写一个经典的Hello world！文件
- 记得#include cANSI.h和windows.h
- 在printf函数前调用init_ansi_support函数初始化,成功了函数会返回1，反之是0，所以记得判断布尔值
- 如果返回0,试试使用第三方终端模拟器
- 然后将经典的printf("Hello world!");改为printf("%sHello world%s",ST_RED,RESET_ALL);
- 担心中文编码问题也可以顺便使用setUTF函数,加上printf("%s比赤色更鲜红的梦%s",ST_RED,RESET_ALL);验证
- 编译的时候记得将cANSI.c编译为目标文件
- 通过编译后你就会惊喜的发现,Hello world以前景色为红色的状态被打印了出来
- 至此,你就完成了最简单的彩色终端程序的编写
- 我(Glasaos)仍然建议你将README.md全部至少看一遍

### 演示快速部署/Building

- 以Windows64位操作系统为例
- 准备windows10/11的计算机
- 准备好make,gcc
- 在cmd或者powershell或者gitbash中，在Makefile文件的目录下运行以下命令
- make
- ./show.exe 即可运行演示程序(注意,在cmd中要使用.\show.exe,在gitbash中只能使用./show.exe,具体实现看情况)
- make clean 可以清理编译产物
- 未来可能会提供演示文件的二进制版本

### 代码拷贝出处/copying the source

cANSI中的函数几乎没有第三方库的依赖(除了Windows.h)，你可以直接拷贝cANSI.h和cANSI.c的函数在经过简单的修改后使用

#### Makefile

**NOTE:** 该方案目前仅完全支持Windows10/11平台，其他Linux操作系统可尝试，目前在Debian13xfce成功部署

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
