CFLAGS =-g

my_malloc: my_malloc.o
	gcc -g -o my_malloc my_malloc.o