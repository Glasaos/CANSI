# 构建环境
#   依赖: GNU make + bash + gcc，三者必须在 PATH 中
#   - 任意终端均可启动 make（Git Bash / PowerShell 7 / cmd 都行）
#   - SHELL := bash 把 recipe 固定交给 bash 解释，不随终端变化
#   - Windows: bash 来自 Git for Windows；make 与 gcc 可用 winget / MSYS2 安装
#   - 缺少 bash 时 make 会直接报错退出，不会静默失败
#   验证环境: GNU Make 4.4.1 (Built for Windows32)
#             bash 5.x (MINGW64)
#             gcc 15.1.0 (MinGW-w64 UCRT64)

.PHONY: all clean watch debug

CC				= gcc
lib				= include/cANSI.h

src1				= src/cANSI.c 
src2				= src/color_format.c

CFLAGS			= -Wall -Wextra -O2 -std=iso9899:1999 -pedantic-errors -D_DEFAULT_SOURCE
BUILD			= build
EXAMPLES		= examples
OUT				= show
LIBA			= libcansi.a

DEBUG_CFLAGS	= -ggdb -O0 -Wall -Wextra -Wpedantic -Werror -Wconversion -Wsign-conversion -Wcast-qual -Wcast-align -Wshadow -Wpointer-arith -Wstrict-prototypes -Wmissing-prototypes -Wundef -Wlogical-op -Wduplicated-cond -Wduplicated-branches -Wfloat-equal -Wuninitialized -Wswitch-default -Wswitch-enum -Wjump-misses-init -Wnull-dereference -Wshift-overflow -fanalyzer -std=iso9899:1999 -D_DEFAULT_SOURCE
LIBAD			= libcansid.a


show:$(BUILD)/cANSI.o $(BUILD)/main.o $(BUILD)/color_format.o $(BUILD)/$(LIBA)
	$(CC) $(CFLAGS) $(BUILD)/main.o  -L./build  -lcansi -lm  -o show

$(BUILD)/$(LIBA):$(BUILD)/color_format.o $(BUILD)/cANSI.o | build
	ar rcs $(BUILD)/$(LIBA) $(BUILD)/color_format.o $(BUILD)/cANSI.o

$(BUILD)/cANSI.o:$(src1) $(lib) | build
	$(CC) -c $(CFLAGS) $(src1) -o $(BUILD)/cANSI.o
$(BUILD)/main.o:$(EXAMPLES)/main.c $(lib) | build
	$(CC) -c $(CFLAGS) $(EXAMPLES)/main.c -o $(BUILD)/main.o
$(BUILD)/color_format.o:$(src2) | build
	$(CC) -c $(CFLAGS) $(src2) -o $(BUILD)/color_format.o


#Debug
show_d:$(BUILD)/cANSI_d.o $(BUILD)/main_d.o $(BUILD)/color_format_d.o $(BUILD)/$(LIBAD)
	$(CC) $(DEBUG_CFLAGS) $(BUILD)/main_d.o  -L./build  -lcansid -lm  -o show

$(BUILD)/$(LIBAD):$(BUILD)/color_format_d.o $(BUILD)/cANSI_d.o | build
	ar rcs $(BUILD)/$(LIBAD) $(BUILD)/color_format_d.o $(BUILD)/cANSI.o

$(BUILD)/cANSI_d.o:$(src1) $(lib) | build
	$(CC) -c $(DEBUG_CFLAGS) $(src1) -o $(BUILD)/cANSI_d.o
$(BUILD)/main_d.o:$(EXAMPLES)/main.c $(lib) | build
	$(CC) -c $(DEBUG_CFLAGS) $(EXAMPLES)/main.c -o $(BUILD)/main_d.o
$(BUILD)/color_format_d.o:$(src2) | build
	$(CC) -c $(DEBUG_CFLAGS) $(src2) -o $(BUILD)/color_format_d.o




watch:$(OUT) 
	ls ./src/*.c | entr -c make run 
	ls ./include*.h | entr -c make run 

all:$(OUT) $(BUILD)
debug:show_d $(BUILD)
	
clean:$(BUILD)
	$(RM) $(OUT) show.exe show.out
	$(RM) $(BUILD)/*.o
	$(RM) $(BUILD)/*.a

$(BUILD):
	mkdir -p build






