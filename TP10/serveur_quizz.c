/* fichiers de la bibliothèque standard */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* bibliothèque standard unix */
#include <unistd.h> /* close, read, write */
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
/* spécifique à internet */
#include <arpa/inet.h> /* inet_pton */
/* threads */
#include <pthread.h>

#include "sys_utils.h"
#include "question.h"

#define PORT_QUIZZP 6666
#define FICH_QUESTIONS "questionnaire.txt"

/* Pour pouvoir partager les tâches entre différents threads (en fin d'énoncé) */
struct work {
	int socket;
	struct question *q;
};

/** Créer et configure une socket d'écoute TCP sur IPv4 sur le port associé au
 * Quizz Protocol. Retourne le descripteur de fichier de la socket ainsi créée
 * en cas de succès, met fin au programme sinon. */
int init_sock_ecoute();

/** Accepter les demandes de connection entrantes sur la socket d'écoute
 * sock.
 * Retourne le descripteur de fichier de la socket d'échange créée ou -1 en cas
 * d'erreur */
int connection_au_client(int sock);

/** Recevoir l'adresse d'une variable de type struct work convenablement
 * initialisée, puis échanger avec un client en utilisant le champ socket de
 * cette structure pour la question (champ q) de cette strucure.
 * Retourne : toujours NULL. */
void *worker(void *work);

/* Mener tous les échanges avec le client connecté à la socket fd, ainsi que 
 * spécifié dans le Quizz Protocol, avec la question d'adresse q */
void echanger_avec_client(int fd, const struct question *q);
void echanger_avec_client_test(int fd, const struct question *q);

int main(void)
{          


	/*struct banque_questions *bq = init_banque_questions(FICH_QUESTIONS);
	int sock = init_sock_ecoute();
#define MONO 1
	for (;;) {*/
		/* Version 1 sans threads */
		/*printf("En attente d'une connexion...\n");
		int se = connection_au_client(sock);
		printf("Client connecté : socket %d\n", se);
		if (se < 0)
			continue;
		echanger_avec_client(se, question_aleatoire(bq));
		close(se);*/
		/* Version 2 avec threads */
		/* TODO */
	/*}*/
	/* On n'y arrive jamais normalement. */
	/*close(sock);
	detruire_banque_questions(bq);
	return 0;*/
	
    struct banque_questions *bq = init_banque_questions("questionnaire.txt");
    int sock = init_sock_ecoute();
    pthread_t tid;  // Identifiant du thread

    for (;;) {
        printf("En attente d'une connexion...\n");

        // Attente d'un client
        int se = connection_au_client(sock);
        if (se < 0) {
            continue;
        }

        printf("Client connecté : socket %d\n", se);

        // Créer une structure de travail pour le client
        struct work *w = malloc(sizeof(struct work));
        if (w == NULL) {
            perror("Erreur d'allocation mémoire pour le travail");
            close(se);
            continue;
        }

        w->socket = se;
        w->q = question_aleatoire(bq);  // Obtenir une question aléatoire

        // Créer un thread pour traiter ce client
        if (pthread_create(&tid, NULL, worker, (void *)w) != 0) {
            perror("Erreur de création du thread");
            free(w);
            close(se);
            continue;
        }

        // Détacher le thread pour libérer sa mémoire une fois terminé
        pthread_detach(tid);
    }

    // Libérer la banque de questions à la fin
    detruire_banque_questions(bq);

    // Fermer la socket d'écoute
    close(sock);

    return 0;
}


/***********************************************************************************************/
int init_sock_ecoute()
{
     /* 1. Création d'une socket udp ipv4 */
     int sock_l= socket(AF_INET, SOCK_STREAM,0);
       if(sock_l <0){
       perror("socket");
       exit(2);
       }
     /* 2. Création de la sockaddr locale */
     struct sockaddr_in sa={
            .sin_family = AF_INET,
            .sin_port = htons(PORT_QUIZZP),
            .sin_addr.s_addr = htonl(INADDR_ANY)
        };
        
        /* Optionnel : faire en sorte de pouvoir réutiliser l'adresse et le port
	 * sans attendre après la fin du serveur. */
	int opt = 1;
	if(setsockopt(sock_l, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(int)) < 0){
	    perror("setsockopt");
            close(sock_l);
            exit(EXIT_FAILURE);
	}
	
	/* 3. Attacher la socket à la sockaddr locale */
	if (bind(sock_l, (struct sockaddr *) &sa, sizeof(sa)) < 0) {
		perror("bind");
		exit(3);
	}
	
	/* 3bis. Configurer sock_l comme socket d'écoute TCP */
	if (listen(sock_l, 128) < 0) {
		perror("listen");
		exit(1);
	}
	return sock_l;
	}

/***********************************************************************************************/
int connection_au_client(int sock)
{
     struct sockaddr_in client_addr;
    socklen_t len = sizeof(client_addr);

    int sock_echange = accept(sock, (struct sockaddr *)&client_addr, &len);
    if (sock_echange < 0) {
        perror("accept");
        return -1;
    }
    return sock_echange;
}

/***********************************************************************************************/
//worker() sert à rendre le serveur multi-client,
void *worker(void *work)
{ 

         struct work *w = (struct work *)work;
         // Mener l'échange avec le client
             echanger_avec_client(w->socket, w->q);
         // Fermer la socket du client après l'échange
            close(w->socket);
            
        // Libérer la mémoire allouée pour la structure work
            free(w);
	return NULL;
}

/***********************************************************************************************/
void echanger_avec_client(int fd, const struct question *q)
{
  /* 
    char buf[64];

    // Lire "plop !"
    if (read(fd, buf, 7) < 0) {
        perror("read plop");
        return;
    }
    printf("Message reçu du client : %s\n", buf);

    // Répondre "hop !"
    const char *msg = "hop !";
    if (write(fd, msg, strlen(msg) + 1) < 0) {
        perror("write hop");
        return;
    }

    // Lire "Lol !"
    if (read(fd, buf, 6) < 0) {
        perror("read Lol");
        return;
    }
    printf("Message final du client : %s\n", buf);*/
    
   // 1. Envoyer le nombre de propositions (2 octets en Network Byte Order)
    uint16_t nb_props_net = htons(q->nb_props);
     if (write(fd, &nb_props_net, sizeof(nb_props_net)) != sizeof(nb_props_net)) {
        perror("Erreur lors de l'envoi de nb_props");
        return;
    } 
    
    // 2. Envoyer l'énoncé (avec '\0' final)
    size_t len_enonce = strlen(q->enonce) + 1;
     if (write(fd, q->enonce, len_enonce) != len_enonce) {
        perror("Erreur lors de l'envoi de l'énoncé");
        return;
    }
    
     // 3. Envoyer chaque proposition (avec leur '\0' final)
    for (uint16_t i = 0; i < q->nb_props; ++i) {
        size_t len_prop = strlen(q->propositions[i]) + 1;
        if (write(fd, q->propositions[i], len_prop) != len_prop) {
            perror("Erreur lors de l'envoi d'une proposition");
            return;
        }
    }    
    
     // 4. Lire la réponse du client (2 octets en Network Byte Order)
    uint16_t rep_client_net;
    ssize_t n = read(fd, &rep_client_net, sizeof(rep_client_net));
    if (n != sizeof(rep_client_net)) {
        perror("Erreur lors de la lecture de la réponse");
        return;
    }
    uint16_t rep_client = ntohs(rep_client_net);
    
    // 5. Comparer avec la bonne réponse
    uint8_t resultat = (rep_client == q->ind_rep) ? 1 : 0;

    // 6. Envoyer 1 octet comme verdict
    if (write(fd, &resultat, sizeof(resultat)) != sizeof(resultat)) {
        perror("Erreur lors de l'envoi du résultat");
        return;
    }
     
}

