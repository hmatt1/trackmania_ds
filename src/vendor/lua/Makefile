# Lua 5.0.2 as built into TrackMania DS (USA): `make` gives liblua.a whose functions match the ROM.
#
# Compiler: Metrowerks CodeWarrior for NITRO 1.2 sp3 (mwccarm.exe), run through wibo on Linux.
#           sp4 gives the same code except for luaV_execute's literal-pool placement.
# Numbers:  lua_Number is an int holding fx32 (12 fraction bits); set in tm_prefix.h. The game's own
#           source changes are marked "TM" in src/ and listed in TM_CHANGES.diff.
# Headers:  msl/ holds the CodeWarrior C headers (MSL, from the mw-libraries decompilation;
#           string.h and cstdlib generated from their .in templates with m4).
#
# Not built: lib/liolib.c (file I/O; doesn't compile against these headers and isn't in the game).

TOOLS ?= $(HOME)/ds-decomp-bootstrap/tools
WIBO  ?= $(TOOLS)/wibo
MWCC  ?= $(TOOLS)/mwccarm/1.2/sp3/mwccarm.exe
CC     = $(WIBO) $(MWCC)
AR    ?= arm-none-eabi-ar

CFLAGS = -c -O4,p -thumb -proc arm946e -interworking -fp soft \
         -enum int -char signed -gccext,on -inline noauto \
         -w off -gccinc -msgstyle gcc -str pool -Cpp_exceptions off \
         -i msl/common -i msl/arm -i . -prefix tm_prefix.h -i include -i src

SRCS = $(filter-out src/lib/liolib.c, $(wildcard src/*.c src/lib/*.c))
OBJS = $(patsubst %.c,build/%.o,$(notdir $(SRCS)))

vpath %.c src src/lib

all: liblua.a

liblua.a: $(OBJS)
	rm -f $@
	$(AR) rcs $@ $^

build/%.o: %.c tm_prefix.h | build
	$(CC) $(CFLAGS) $< -o $@

build:
	mkdir -p build

clean:
	rm -rf build liblua.a

.PHONY: all clean
