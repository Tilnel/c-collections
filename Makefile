test: test.c linear.c
	gcc -std=gnu23 linear.c test.c -g -O0 -o test
