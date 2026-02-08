#include<stdio.h>
#include<stdlib.h>

  /************************version avec putchar et uniquement argv************************/
int main(int argc , char *argv[]){
    
     if (argc <1){ 
     fprintf(stderr, "pas d arguments");
        return 0;
        }


    ++argv;
     while( *argv !=NULL){
           while( **argv !='\0'){
         putchar(**argv);
         ++(*argv);
     }
    if(*(argv +1) !=NULL)
      putchar(' ');
      ++argv;
      }
      putchar('\n');
      

return 0;

}
