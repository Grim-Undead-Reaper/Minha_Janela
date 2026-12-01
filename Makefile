Run: main.c
	gcc -o main main.c $(pkg-config --cflags --libs sdl3)
