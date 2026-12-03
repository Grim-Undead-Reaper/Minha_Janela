Run: main.c
	gcc main.c -o Main $(shell pkg-config --cflags --libs sdl3 sdl3-ttf)   
