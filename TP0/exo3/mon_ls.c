#include<stdio.h>
#include<stdlib.h>
 #include <sys/types.h>
 #include <dirent.h>
    
   /* J AI PAS ENCORE FINI */
 
 int main(int argc , char *argv[]){
   
   
     if(argc<1){
        perror(" argc :");
        return 1;
        }
 
        DIR *d =opendir(argv[1]);
             if(d ==NULL){
                perror("opendir");
                 return  1;
                 }
   
        struct dirent *ent;
   
         while((ent=readdir(d)) !=NULL){
              if(ent->d_name[0] != '.')
                   printf("%s\n",ent->d_name);
        }
        closedir(d);
       return 0;
    }
