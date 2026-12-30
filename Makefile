RAYLIB = raylib
LIBS = $(RAYLIB)/lib/libraylib.a -framework Cocoa -framework IOKit -framework CoreVideo -framework OpenGL -framework QuartzCore

dino: main.c
	clang main.c -o dino -Wall -I$(RAYLIB)/include $(LIBS)

run: dino
	./dino

.PHONY: run
