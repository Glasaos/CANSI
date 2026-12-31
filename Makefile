# 构建环境
#   依赖: GNU make + bash + gcc，三者必须在 PATH 中
#   - 任意终端均可启动 make（Git Bash / PowerShell 7 / cmd 都行）
#   - SHELL := bash 把 recipe 固定交给 bash 解释，不随终端变化
#   - Windows: bash 来自 Git for Windows；make 与 gcc 可用 winget / MSYS2 安装
#   - 缺少 bash 时 make 会直接报错退出，不会静默失败
#   验证环境: GNU Make 4.4.1 (Built for Windows32)
#             bash 5.x (MINGW64)
#             gcc 15.1.0 (MinGW-w64 UCRT64)

.PHONY: all clean watch debug run

-include config.mak

TARGET_OS		?=
HOST_OS			?=
CC				?= 
# clang --target=x86_64-w64-windows-gnu
lib				= include/cANSI.h

src1				= src/cANSI.c 
src2				= src/color_format.c

CFLAGS			= -Wall -Wextra -O2 -std=iso9899:1999 -D_DEFAULT_SOURCE 
BUILD			= build
EXAMPLES		= examples
LIBA			= libcansi.a
LIB				= -L./build  -lcansi 
LIBD			= -L./build  -lcansid
DEBUG_CFLAGS	= -ggdb -O0 -Wall -Wextra -Wpedantic -Werror -Wconversion -Wsign-conversion -Wcast-qual -Wcast-align -Wshadow -Wpointer-arith -Wstrict-prototypes -Wmissing-prototypes -Wundef -Wfloat-equal -Wuninitialized -Wswitch-default -Wswitch-enum -Wnull-dereference -Wshift-overflow -std=iso9899:1999 -D_DEFAULT_SOURCE 
#-fanalyzer -Wlogical-op -Wduplicated-cond -Wduplicated-branches -Wjump-misses-init 
LIBAD			= libcansid.a

ifeq ($(HOST_OS),WINNT)
# Windows/Git Bash 没有 entr 时使用轮询，不依赖额外工具
watch:show
	@touch build/.watch-stamp
	@while :; do \
		sleep 1; \
		changed=$$(find ./src ./include -type f \( -name '*.c' -o -name '*.h' \) -newer build/.watch-stamp -print); \
		if [ -n "$$changed" ]; then \
			touch build/.watch-stamp; \
			clear 2>/dev/null || true; \
			$(MAKE) --no-print-directory run || true; \
		fi; \
	done
else
# Linux/macOS 使用 entr
watch:show
	@command -v entr >/dev/null 2>&1 || { echo "not install entr" >&2; exit 1; }
	@find ./src ./include -type f \( -name '*.c' -o -name '*.h' \) | entr -c $(MAKE) --no-print-directory run
endif


#直接编译
all:show $(BUILD)
#编译后运行
run:all
	./show
#大量静态分析
debug:show_d $(BUILD)
	
clean:$(BUILD)
	$(RM) show show.exe show.out show_d show_d.exe show_d.out
	$(RM) $(BUILD)/*.o
	$(RM) $(BUILD)/*.a



show:$(BUILD)/cANSI.o $(BUILD)/main.o $(BUILD)/color_format.o $(BUILD)/$(LIBA)
	$(CC) $(CFLAGS) $(BUILD)/main.o $(LIB) -o show

$(BUILD)/$(LIBA):$(BUILD)/color_format.o $(BUILD)/cANSI.o | build
	ar rcs $(BUILD)/$(LIBA) $(BUILD)/color_format.o $(BUILD)/cANSI.o

$(BUILD)/cANSI.o:$(src1) include/cANSI.h | build
	$(CC) -c $(CFLAGS) $(src1) -o $(BUILD)/cANSI.o
$(BUILD)/main.o:$(EXAMPLES)/main.c include/cANSI.h | build
	$(CC) -c $(CFLAGS) $(EXAMPLES)/main.c -o $(BUILD)/main.o
$(BUILD)/color_format.o:$(src2) | build
	$(CC) -c $(CFLAGS) $(src2) -o $(BUILD)/color_format.o


#Debug
show_d:$(BUILD)/cANSI_d.o $(BUILD)/main_d.o $(BUILD)/color_format_d.o $(BUILD)/$(LIBAD)
	$(CC) $(DEBUG_CFLAGS) $(BUILD)/main_d.o $(LIBD) -o show_d

$(BUILD)/$(LIBAD):$(BUILD)/color_format_d.o $(BUILD)/cANSI_d.o | build
	ar rcs $(BUILD)/$(LIBAD) $(BUILD)/color_format_d.o $(BUILD)/cANSI_d.o

$(BUILD)/cANSI_d.o:$(src1) include/cANSI.h | build
	$(CC) -c $(DEBUG_CFLAGS) $(src1) -o $(BUILD)/cANSI_d.o
$(BUILD)/main_d.o:$(EXAMPLES)/main.c include/cANSI.h | build
	$(CC) -c $(DEBUG_CFLAGS) $(EXAMPLES)/main.c -o $(BUILD)/main_d.o
$(BUILD)/color_format_d.o:$(src2) | build
	$(CC) -c $(DEBUG_CFLAGS) $(src2) -o $(BUILD)/color_format_d.o

$(BUILD):
	mkdir -p build



ifneq ($(findstring clang,$(CC)),)
    ifeq ($(TARGET_OS),MINGW_NT)
        ifeq ($(findstring --target=,$(CC)),)
            override CC += --target=x86_64-w64-windows-gnu 
            CFLAGS += -pedantic-errors
            
        endif
    endif
    ifeq ($(HOST_OS),LINUX)
    	LIB    += -lm
		LIBD    += -lm
    endif
    ifeq ($(HOST_OS),MAC)
        LIB    += -lm
		LIBD    += -lm
    endif
else ifneq ($(findstring gcc,$(CC)),)
    DEBUG_CFLAGS += -fanalyzer -Wlogical-op -Wduplicated-cond -Wduplicated-branches -Wjump-misses-init 
    CFLAGS += -pedantic-errors
    ifeq ($(HOST_OS),LINUX)
        LIB    += -lm
		LIBD    += -lm
    endif
    ifeq ($(HOST_OS),MAC)
        LIB    += -lm
		LIBD    += -lm
    endif
else ifneq ($(findstring tcc,$(CC)),)
    CFLAGS = -Wall -Wextra -O2 -std=iso9899:1999 -D_DEFAULT_SOURCE	
    ifeq ($(HOST_OS),LINUX)
        LIB    += -lm
		LIBD    += -lm
    endif
    ifeq ($(HOST_OS),MAC)
        LIB    += -lm
		LIBD    += -lm
    endif
endif

