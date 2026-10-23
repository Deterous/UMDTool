TARGET = UMDTool
OBJS = crt0.o main.o kernel.o prx/iop_prx.o res/logo_png.o res/game_icon0_png.o res/video_icon0_png.o res/audio_icon0_png.o res/update_icon0_png.o res/icon_game_png.o res/icon_video_png.o res/icon_audio_png.o
# res/logo_part_png.o

INCDIR = 
CFLAGS = -O2 -G0 -Wall -fshort-wchar -fno-pic -mno-check-zero-division 
#-unresolved-symbols=ignore-all
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti
ASFLAGS = $(CFLAGS) -c

LIBDIR = lib
LDFLAGS = -specs=lib/vlf-startup.specs
LIBS = -lvlf -lpng -lz -lm -lpspgu -lpspgum -lpspusb -lpspusbstor -lpspusbdevice -lpspexploit -lpsprtc -lpspumd -lgcc -lpsppower -lpsprtc -lpspreg -lpsputility

PSP_FW_VERSION = 100

EXTRA_TARGETS = EBOOT.PBP
#PSP_EBOOT_TITLE = UMD™ Tool ver 0.40
PSP_EBOOT_TITLE = UMDTool v1.00
PSP_EBOOT_ICON = res/icon0.png
BUILD_PRX = 1
PSP_LARGE_MEMORY = 1

PSPSDK=$(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak

all:
	bin/prxEncrypter $(TARGET).prx
	pack-pbp $(EXTRA_TARGETS) PARAM.SFO $(PSP_EBOOT_ICON) NULL NULL $(PSP_EBOOT_PIC1) $(PSP_EBOOT_SND0) DATA.PSP NULL
	rm DATA.PSP
	rm $(TARGET).elf
	rm $(TARGET).prx
	rm PARAM.SFO