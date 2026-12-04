Run: main.c
	gcc main.c -o main $(shell pkg-config --cflags --libs sdl3 sdl3-ttf)   
