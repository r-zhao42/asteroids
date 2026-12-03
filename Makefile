asteroids: main.c list.c timer.c
	gcc main.c ./libs/timer.c ./libs/list.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -o asteroids;

list.c:
	echo "Compiling list.c"

timer.c:
	echo "Compiling timer.c"

clean: 
	rm asteroids

