# Huoltomies - Yovuoro
# Build: Open Watcom 2.x, 16-bit DOS target.

WATCOM  ?= /tmp/watcom
CC       = $(WATCOM)/binl64/wcc
LD       = $(WATCOM)/binl64/wcl
OUT      = build/HUOLTO.EXE
CFLAGS   = -bt=dos -mm -0 -os -w4 -i=src

OBJS = build/main.obj build/video.obj build/input.obj \
       build/map.obj build/player.obj build/font.obj \
       build/ui.obj build/world.obj build/heating.obj build/iv.obj \
       build/meter_view.obj build/shift.obj build/shift_view.obj \
       build/audio.obj build/save.obj build/help.obj build/stats.obj \
       build/script.obj build/floormap.obj build/test23.obj

all: $(OUT)

build:
	mkdir -p build

build/%.obj: src/%.c | build
	WATCOM=$(WATCOM) INCLUDE=$(WATCOM)/h $(CC) $(CFLAGS) -fo=$@ $<

$(OUT): $(OBJS)
	WATCOM=$(WATCOM) INCLUDE=$(WATCOM)/h PATH=$(WATCOM)/binl64:$(WATCOM)/binw:$$PATH \
		$(LD) -bt=dos -mm -k4096 -fe=$(OUT) $(OBJS)

clean:
	rm -f build/*.obj $(OUT) build/OUT.TXT build/TESTIMG.* build/SHOT*.RAW build/SHOT*.PNG
