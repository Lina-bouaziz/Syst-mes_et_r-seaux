#include<stdio.h>
#include<stdlib.h>

int main( int argc , char *argv[]){

extern char **environ;
   
  /* for(int i=0;i< sizeof(*environ);i++){
       printf("%s\n",environ[i]);
       }*/
       
    /*j ai utiliser la boucle for mais on ne sait pas ou s arreter ,
     genre on connait pas la taille donc vaut mieux utiliser while 
     au lieu de for */
     
       while(*environ !=NULL){
       printf("%s\n",*environ);
       ++environ;
       }
     
return 0;
}
