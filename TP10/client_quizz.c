/* fichiers de la bibliothèque standard */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>
/* bibliothèque standard unix */
#include <unistd.h> /* close, read, write */
#include <sys/types.h>
#include <sys/socket.h>
/* spécifique à internet */
#include <arpa/inet.h> /* inet_pton */

#include "sys_utils.h"
#define PORT_QUIZZP 6666

void usage(char *nom_prog)
{
	fprintf(stderr, "Usage: %s addr_ipv4\n"
			"client pour QUIZZP (Quizz Protocol)\n"
			"Exemple: %s 127.0.0.1 \n", nom_prog, nom_prog);
}

/** Essayer de se connecter en TCP à l'adresse IPv4 donnée en argument, au port
 * associé au Quizz Protocol.
 *
 * En cas de succès, retourne le descripteur de fichier associé à la socket
 * d'échange avec le serveur.
 * En cas d'échec, met fin au programme après avoir affiché un message d'erreur
 * sur la sortie standard des erreurs. */
int connection_au_serveur(const char *addr_ipv4);

/** Échanger avec le serveur connecté via la socket sock ainsi que spécifié par
 * le protocole Quizz Protocol, tout en menant les échanges avec l'utilisateur.
 *
 * - Imprimer sur la sortie standard la question et les propositions envoyées
 *   par le serveur
 * - Demander à l'utilisateur un entier entre 1 et le nombre de propositions
 * - Envoyer le numéro de la réponse choisie au serveur
 * - Recevoir le message final du serveur (réponse correcte ou incorrecte)
 * - Dire à l'utilisateur si sa réponse est correcte ou non
 */
void echanger_avec_serveur(int sock);
void echanger_avec_serveur_test(int sock);

int main(int argc, char *argv[])
{
	if (argc != 2) {
		usage(argv[0]);
		return 1;
	}
	printf("Connexion réussie au serveur !\n");

	printf ("En attente d'une connexion...\n");
	int sock = connection_au_serveur(argv[1]);
	printf("serveur connecté : socket %d\n", sock);
	echanger_avec_serveur(sock);
	close(sock);
	return 0;
}

/***********************************************************************************************/
int connection_au_serveur(const char *addr_ipv4)
{    
     /* 1. Création d'une socket ipv4 tcp */
     int sock=socket(AF_INET, SOCK_STREAM,0);
        if(sock <0 ){
          perror("socket");
          exit (EXIT_FAILURE);
          }
          printf("Socket créée :%d\n",sock);
          
       /* 2. Création de la sockaddr distante */
          struct sockaddr_in sa={
            .sin_family=AF_INET,
            .sin_port =htons(PORT_QUIZZP)
            };    
            
            
            /* "Internet Presentation to Numeric" convertit une représentation
	 * d'adresse IP (v4 ou v6) en numérique (gros-boutiste) */
	  if (inet_pton(AF_INET, addr_ipv4, &sa.sin_addr) != 1) {
		fprintf(stderr, "adresse ipv4 non valable\n");
		exit(1);
	} 
	 /* À cause d'IPv4 versus IPv6 il faut souvent envoyer ou recevoir
	 * la taille de la sockaddr */
	   socklen_t sl = sizeof(sa);
	  
	   /* 4. Demande de connexion TCP */
	/* Remarque : c'est la première fois que le socket est utilisé,
	 * c'est à ce moment que le noyau choisit un port éphémère
	 * et le lie à ce socket. */
	 
	if(connect(sock,(struct sockaddr *)&sa,sl) < 0){
	    perror("connect");
	    exit(3);
	    }
	    
	    
	return sock ;
                 
	}


/***********************************************************************************************/

void echanger_avec_serveur(int sock)
{
  /* const char *msg1 = "plop !";
    const char *msg2 = "Lol !";
    char buf[64];
    
      
    // Envoi de "plop !"
    if (write(sock, msg1, strlen(msg1) + 1) < 0) {
        perror("write plop");
        return;
    }
    
    // Réception de "hop !"
    if (read(sock, buf, 6) < 0) {
        perror("read hop");
        return;
    }
    printf("Message reçu du serveur : %s\n", buf);
    
    // Envoi de "Lol !"
    if (write(sock, msg2, strlen(msg2) + 1) < 0) {
        perror("write Lol");
        return;
    }*/
    
    
     // 1. Lire le nombre de propositions (2 octets, NBO)
    uint16_t nb_props_net;
    if (read(sock, &nb_props_net, sizeof(nb_props_net)) != sizeof(nb_props_net)) {
        perror("Erreur lors de la lecture du nombre de propositions");
        return;
    }
    
    uint16_t nb_props = ntohs(nb_props_net);
    // 2. Lire et afficher l’énoncé
    printf("Question : ");
    char c;
    do {
        if (read(sock, &c, 1) != 1) {
            perror("Erreur lecture énoncé");
            return;
        }
        putchar(c);
    } while (c != '\0');
    printf("\n");
    // 3. Lire et afficher les propositions
    char buf[256];
    for (uint16_t i = 0; i < nb_props; ++i) {
        int j = 0;
        do {
            if (read(sock, &buf[j], 1) != 1) {
                perror("Erreur lecture proposition");
                return;
            }
        } while (buf[j++] != '\0');
        printf("%d. %s\n", i + 1, buf);
    }

// 4. Saisir réponse utilisateur (entre 1 et nb_props)
    uint16_t reponse_utilisateur = saisir_entre_bornes(1, nb_props);
    uint16_t rep_envoyee = htons(reponse_utilisateur - 1);
    if (write(sock, &rep_envoyee, sizeof(rep_envoyee)) != sizeof(rep_envoyee)) {
        perror("Erreur envoi réponse");
        return;
    }
    
    // 5. Lire verdict (1 octet)
    uint8_t verdict;
    if (read(sock, &verdict, 1) != 1) {
        perror("Erreur lecture verdict");
        return;
    }
    // 6. Afficher résultat
    if (verdict == 1)
        printf("Bonne réponse ! \n");
    else
        printf("Mauvaise réponse \n");
}
