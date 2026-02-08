#include<stdio.h>
#include<stdlib.h>
#include<fcntl.h>
#include<unistd.h>

#define BUFSZ 256

int main( int argc , char *argv[]){

  
  char *buffer[BUFSZ];
   ssize_t n;
  
   if(argc <2){
    perror("nbr d arg invalide");
    return 1;
    }
    
      while( (n=read(argc+1,buffer,BUFSZ)) >0){
          write(argc+2,buffer,n);
          }
        
    return 0;
   }
