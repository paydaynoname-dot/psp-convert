
TARGET = GeometryDashDemo
OBJS = src/main.o

INCDIR =
CFLAGS = -O2 -G0 -Wall -Wextra
CXXFLAGS = $(CFLAGS)
ASFLAGS = $(CFLAGS)

LIBS = -lpspgu -lpspgum -lpspdisplay -lpspge -lpspctrl -lm

BUILD_PRX = 1
EXTRA_TARGETS = EBOOT.PBP

PSP_EBOOT_TITLE = Geometry Dash PSP Demo

PSPSDK = $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
