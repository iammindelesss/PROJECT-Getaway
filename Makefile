TARGET = project_getaway
OBJS = src/main.o src/graphics.o src/menu.o src/input.o

CFLAGS = -O2 -G0 -Wall -Iinclude
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti
ASFLAGS = $(CFLAGS)

LIBDIR =
LDFLAGS =
LIBS = -lpspgu -lpspgum -lpspdisplay -lpspge -lpspctrl -lpspsdk -lc -lpspuser -lpspkernel -lpsppower

EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = PROJECT: Getaway
PSP_EBOOT_ICON = assets/icon0.png
PSP_EBOOT_UNKPNG = assets/pic0.png
PSP_EBOOT_PSAR = assets/data.psar

PSPSDK = $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak

all: $(TARGET).elf
