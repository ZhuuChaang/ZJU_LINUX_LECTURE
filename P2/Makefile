power: main.o input.o compute.o
	gcc  main.o input.o compute.o -o power.exe -lm
main.o: main.c main.h compute.h input.h
	gcc -c main.c -o main.o
input.o: input.c input.h
	gcc -c input.c -o input.o
compute.o: compute.h compute.c
	gcc -c compute.c -o compute.o
