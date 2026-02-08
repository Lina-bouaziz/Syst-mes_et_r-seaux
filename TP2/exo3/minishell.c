
#include <wait.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_MAX 256

int main() {
	char s[BUFFER_MAX]; //buffer pour stocker la ligne de commande saisie 
	char *vs[BUFFER_MAX];//tableau de pointeurs pour stocker les arguments de la commande 

	while (1) {
		printf("$ ");
		//lit la commande depuis l'entrée standard 
		if (!fgets(s, BUFFER_MAX, stdin)) return 0;
		
		
                /*fgets lit la ligne depuis l'entrée standard et \n a la fin,
                lorsqu'on passes cettes chaines a execvp ou lp ,cela inclut le
                \n dans la commande,donc le programme essaie d'executer "ls\n"
                au lieu de "ls" ce qui echoue.*/
                
		for (int i = 0; i < BUFFER_MAX; i++) {
			if (s[i] == '\n') {
				s[i] = '\0';
				break;
			}
		}
                 /* on ne peut pas passer s directement a execvp car s contient
                  par exemple la chaine "ls -l /usr " sans espace et donc execvp
                  retourne un erreur car elle cherche un fichier qui s appelle 
                  exactement comme ça mais ne le trouve pas, donc il faut cree 
                  un tableau vs et separer la commande et ses arguments avec strtok */

		int i = 0;
		vs[0] = strtok(s, " "); // le premier mot 
		while (vs[i] != NULL) { //car strtok return un null
			vs[++i] = strtok(NULL, " ");
		}

		switch (fork()) {
			case -1:
				perror("fork error");
				exit(1);
			case 0:
				execvp(vs[0], vs);
				perror("exec error");
				exit(2);
		}
		

		wait(NULL);
	
	}
}


