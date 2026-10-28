TARGET = UMDTool
OBJS = crt0.o main.o kernel.o res/logo_png.o res/game_icon0_png.o res/video_icon0_png.o res/audio_icon0_png.o res/update_icon0_png.o res/icon_game_png.o res/icon_video_png.o res/icon_audio_png.o

INCDIR = lib
CFLAGS = -O2 -G0 -Wall -fshort-wchar -fno-pic -mno-check-zero-division -Wno-int-conversion -Wno-incompatible-pointer-types
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti
ASFLAGS = $(CFLAGS) -c

LIBDIR = lib
LDFLAGS = -specs=lib/vlf-startup.specs
LIBS = -lvlf -lpng -lz -lm -lpspgum -lpspgu -lpspexploit -lpsprtc -lpspumd -lgcc -lpsppower -lpsprtc -lpspreg -lpsputility

PSP_FW_VERSION = 100

EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = UMDTool v1.00
PSP_EBOOT_ICON = res/icon0.png
BUILD_PRX = 1
PSP_LARGE_MEMORY = 1
ENCRYPT=1

PSPSDK=$(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak

#all:
#	bin/prxEncrypter $(TARGET).prx
#	pack-pbp $(EXTRA_TARGETS) PARAM.SFO $(PSP_EBOOT_ICON) NULL NULL $(PSP_EBOOT_PIC1) $(PSP_EBOOT_SND0) DATA.PSP NULL
#	rm DATA.PSP
#	rm $(TARGET).elf
#	rm $(TARGET).prx
#	rm PARAM.SFO