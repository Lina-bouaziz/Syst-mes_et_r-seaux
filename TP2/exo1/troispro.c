#include <unistd.h>
#include <stdio.h>
#include<stdlib.h>
#include <sys/wait.h>


int main( int argc, char *argv[]){


  switch (fork()) {
	case -1:
		perror("fork");
		return 1;
	case 0:
	        printf(" commande ls vas s executer :");
	        fflush(stdout);//sert a vider le buffer c_a_d l affichage immediat de tout 
/* si on le met pas le printf ne vas pas s afficher ,
 car par defaut, la sortie est   bufferisée, cela 
 signifie que les printf sont d abord stocké
 dans un tompon avant d etre afficher ;Lorsqu un
 processus enfant est crée , le buffer est copié 
 dans le processus enfant , si execlp est appelé 
immédiatement aprés sans un fush explicite , le 
tompon n est pas vidé et le texte peut ne pas apparaitre*/

	        execlp("ls", "ls", argv[1], NULL);
	        perror("exec: ");
		return 1;-
	}
	wait(NULL);
	printf("Commande ls terminée.\n");
	
       switch (fork()) {
	case -1:
		perror("fork");
		return 1;
	case 0:
	        printf(" commande du vas s executer :");
	        execlp("du", "du", "-sh" ,argv[1], NULL);
	        perror("exec: ");
		return 1;
	}
	wait(NULL);
	printf("Commande du terminée.\n");
	
	
        printf(" commande df vas s executer :");
        execlp("df", "df",argv[1], NULL);
        wait(NULL);
        printf("Commande df terminée.\n");


  return EXIT_SUCCESS;
  
  
  
  }
