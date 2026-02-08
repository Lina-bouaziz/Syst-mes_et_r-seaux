#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<fcntl.h>
#define BUFSZ 256 

int main(int argc, char *argv[]){
     int fd ; 
     char buffer[BUFSZ];
     ssize_t n;
    
   if(argc ==1){
       perror("invalid arguments");
      while((n=read(0,buffer,BUFSZ)) >0){
       write(1,buffer,n);
       }
       }

     for(int i=1;i< argc;i++){
          fd=open(argv[i], O_RDONLY);
              
              if (fd < 0) {
		perror("open");
		return 1;
	} 
           
       while((n=read(fd,buffer,BUFSZ))>0){
          write(1, buffer, n);
          }
         // printf("nbr d'octet lu est : %ld\n", n);
         // printf("contenu du fichier est: %s\n", buffer);  
           
           
          }
           
    return 0;}

