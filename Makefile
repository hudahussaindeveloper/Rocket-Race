spacemission: main.o setup.o display.o asteroid_ops.o rocket_ops.o
	gcc -o spacemission main.o setup.o display.o asteroid_ops.o rocket_ops.o -lpthread -lncurses

main.o: main.c types.h
	gcc -c main.c

setup.o: setup.c types.h
	gcc -c setup.c

display.o: display.c types.h
	gcc -c display.c

asteroid_ops.o: asteroid_ops.c types.h
	gcc -c asteroid_ops.c

rocket_ops.o: rocket_ops.c types.h
	gcc -c rocket_ops.c

clean:
	rm -f *.o spacemission
