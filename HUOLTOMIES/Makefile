# Huoltomies - Yovuoro
# Build: Open Watcom 2.x, 16-bit DOS target.

WATCOM  ?= /tmp/watcom
CC       = $(WATCOM)/binl64/wcc
LD       = $(WATCOM)/binl64/wcl
OUT      = build/HUOLTO.EXE
CFLAGS   = -bt=dos -ms -0 -os -w4 -i=src

OBJS = build/main.obj build/video.obj

all: $(OUT)

build:
	mkdir -p build

build/main.obj: src/main.c src/video.h | build
	WATCOM=$(WATCOM) INCLUDE=$(WATCOM)/h $(CC) $(CFLAGS) -fo=$@ src/main.c

build/video.obj: src/video.c src/video.h | build
	WATCOM=$(WATCOM) INCLUDE=$(WATCOM)/h $(CC) $(CFLAGS) -fo=$@ src/video.c

$(OUT): $(OBJS)
	WATCOM=$(WATCOM) INCLUDE=$(WATCOM)/h PATH=$(WATCOM)/binl64:$(WATCOM)/binw:$$PATH \
		$(LD) -bt=dos -ms -fe=$(OUT) $(OBJS)

clean:
	rm -f build/*.obj $(OUT)
