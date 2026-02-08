#include <unistd.h>
#include <stdio.h>
#include<stdlib.h>
#include<string.h>
#include <sys/wait.h>


int main( int argc, char *argv[]){

   if( argc < 3){
      fprintf(stderr,"nombre d'arguments invalides......!");
      return 0;
      }
      
       int n= atoi(argv[1]);
        
      char **new_tab=malloc( (argc -1) *sizeof(char *));
            new_tab[0]=argv[2];
            memcpy(new_tab +1, argv+3, (argc-3) *sizeof(char *));
            //new_tab[argc -2]=NULL;
            
        
       for( int i=0;  i<n;i++){  
      
           switch (fork()) {
	case -1:
		perror("fork");
		return 1;
	case 0:
	        execvp(argv[2], new_tab);
	        perror("exec: ");
		return 1;
	
	}
	}
	pid_t status;
	for (int i = 0; i < n; i++) wait(&status);

	if (WIFEXITED(status)) {
		return WEXITSTATUS(status);
	} else if (WIFSIGNALED(status)) {
		return WTERMSIG(status) + 128;
	} else {
		return -1;
	}

	
	
	 return EXIT_SUCCESS;
	 }	
	 
