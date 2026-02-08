#include <stdio.h>
#include <stdlib.h>
#include<pthread.h>


#define N_DFT 8

/* Retourne la somme 1 + ... + n */
void * somme(void *);

/* Retourne le produit 1 * ... * n */
//int produit(int n);

int main(int argc, char *argv[])
{

  pthread_t p1 ;//,p2;
  void *res;
        int n = argc < 2 ? N_DFT : atoi(argv[1]);
	if(pthread_create(&p1,NULL,somme,&n) !=0){
	   perror("erreur threads");
	   return 1;
	   }
	   pthread_join(p1,res);
	   printf("n : %d, somme : %d\n",n,*(int *)res);
	//printf("n : %d,produit : %d\n", n, s, p);
	return 0;
}

void*  somme(void *n)
{
	int i;
	int x=(*( int *)n);
	int *res=malloc(sizeof(int));
	for (i = 1; i <= x; ++i)
		*res += i;
	return res;
}

/*void produit(void  *n)
{
	int i, res = 1;
	for (i = 1; i <= n; ++i)
		res *= i;
	return res;
}*/
