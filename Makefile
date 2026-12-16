# 构建环境
#   依赖: GNU make + bash + gcc，三者必须在 PATH 中
#   - 任意终端均可启动 make（Git Bash / PowerShell 7 / cmd 都行）
#   - SHELL := bash 把 recipe 固定交给 bash 解释，不随终端变化
#   - Windows: bash 来自 Git for Windows；make 与 gcc 可用 winget / MSYS2 安装
#   - 缺少 bash 时 make 会直接报错退出，不会静默失败
#   验证环境: GNU Make 4.4.1 (Built for Windows32)
#             bash 5.x (MINGW64)
#             gcc 15.1.0 (MinGW-w64 UCRT64)



CC				= gcc
lib				= ../include/cANSI.h

src				= ../src/cANSI.c 
main			= main.c
CFLAGS			= -Wall -Wextra -O2 -std=iso9899:1999 -pedantic-errors -D_DEFAULT_SOURCE
DEBUG_CFLAGS	= -O0 -ggdb -Wall -pedantic-errors -std=iso9899:1999 -D_DEFAULT_SOURCE
BUILD			= build
EXAMPLES		= examples

show:$(BUILD)/cANSI.o $(BUILD)/main.o 
	$(CC) $(CFLAGS) $(BUILD)/main.o $(BUILD)/cANSI.o -lm -o show
$(BUILD)/cANSI.o:$(src) $(lib) | build
	$(CC) -c $(CFLAGS) $(src) -o $(BUILD)/cANSI.o
$(BUILD)/main.o:$(EXAMPLES)/$(main) $(lib) | build
	$(CC) -c $(CFLAGS) $(EXAMPLES)/$(main) -o $(BUILD)/main.o


build:
	@if [ ! -d "$(BUILD)" ]; then mkdir -p "$(BUILD)"; fi

clean:
	-@if [ -f show.exe ]; then rm -f show.exe; fi
	-@if [ -d "$(BUILD)" ]; then rm -rf "$(BUILD)"; fi