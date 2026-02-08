#include<stdio.h>
#include<stdlib.h>


int main( int argc , char *argv[]){
     
     if (argc <1){ 
     fprintf(stderr, "pas d arguments");
        return 0;
        }
       
       
        for(int i=0;i<argc;i++){
            printf("%s", argv[i]);
              if(i< argc -1)
                 putchar('  ');// putchar permet d afficher un seul caractére sur la sortie 
            } 
            printf("\n");
        
     /* for(int i=0;i<argc;i++){
         printf(" l'argument numero %d est %s\n",i,argv[i]);
         }*/
         
         
         
         
         return 0;
  
  
}
