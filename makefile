main: main.o hawk_tui.o
	cc -o main main.o hawk_tui.o

main.o: main.c hawk_tui.h
	cc -c main.c

hawk_tui.o: hawk_tui.c hawk_tui.h
	cc -c hawk_tui.c
