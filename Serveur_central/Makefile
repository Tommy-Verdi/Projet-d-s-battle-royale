objects = calcul_score.o create_socket.o partie.o requetes_stats.o serveur.o
main : $(objects)
	gcc -o serveur_central $(objects) -lpthread -g
.PHONY: clean
clean:
	rm -f *.o serveur_central