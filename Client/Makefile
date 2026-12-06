objects = gestion_TCP.o Interface_client.o lancer_des.o client.o
main : $(objects)
	gcc -o client $(objects) -lpthread -lncurses -g
.PHONY: clean
clean:
	rm -f *.o client