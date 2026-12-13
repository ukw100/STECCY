# STECCY SDL2 version
#
# Windows: MSYS2 "MINGW64" shell, packages mingw-w64-x86_64-gcc, mingw-w64-x86_64-SDL2 and make
# Linux:   gcc, libsdl2-dev

CC      ?= gcc
OPTS    = -O2 -Wall -Wextra -Werror -Wstrict-prototypes
INCDIRS = -I. -I../steccy-lx -I../src/font -I../src/tape -I../src/zxram -I../src/zxscr -I../src/zxio -I../src/zxkbd -I../src/z80
CFLAGS  = $(OPTS) $(INCDIRS) -DX11 -DSTECCY_SOUND $(shell sdl2-config --cflags)

ifeq ($(OS),Windows_NT)
    PROG = steccy.exe
    # link winpthread statically, so that libwinpthread-1.dll is not needed
    LIBS = $(shell sdl2-config --libs) -Wl,-Bstatic -lpthread -Wl,-Bdynamic
else
    PROG = steccy
    LIBS = $(shell sdl2-config --libs) -lpthread
endif

OBJDIR  = obj
OBJ     = $(addprefix $(OBJDIR)/, sdlmain.o lxsdl.o lxsound.o lxay.o z80.o zxram.o zxscr.o zxio.o tape.o \
            lxmenu.o lxfont.o lxmapkey.o lxdisplay.o lxjoystick.o)

INC     = $(wildcard ../steccy-lx/*.h ../src/font/*.h ../src/tape/*.h ../src/zxram/*.h ../src/zxscr/*.h \
            ../src/zxio/*.h ../src/zxkbd/*.h ../src/z80/*.h)

VPATH   = .:../steccy-lx:../src/z80:../src/zxram:../src/zxscr:../src/zxio:../src/tape

all: $(PROG) runtime

$(PROG): $(OBJ)
	$(CC) $(OBJ) $(LIBS) -o $@

$(OBJDIR)/%.o: %.c $(INC)
	@mkdir -p $(OBJDIR)
	$(CC) $(CFLAGS) -c -o $@ $<

# files needed to run the program in this directory
runtime:
	cp -u ../rom/*.rom .
ifeq ($(OS),Windows_NT)
	cp -u "$$(dirname "$$(command -v $(CC))")/SDL2.dll" .
endif

clean:
	rm -rf $(OBJDIR) $(PROG)

.PHONY: all runtime clean
