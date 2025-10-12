#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <time.h>
#include <sys/wait.h> // pour wait()

#define NB_ITER 10000000      // Nombre total de tirages pour l'estimation
#define INTERVAL 10000      // Fréquence d'affichage de l'estimation de π

// Fonction pour demander un nombre aléatoire à "tirage"
double demande_nombre_random(int sockfd) {
    char msg = 'R';                   // Message de demande (peu importe le contenu, ici 'R')
    write(sockfd, &msg, 1);           // Envoyer la demande à "tirage"

    double val;
    read(sockfd, &val, sizeof(double)); // Lire la réponse : un double généré aléatoirement
    return val;                         // Retourner le nombre reçu
}

int main() {
    int sockfd[2]; // Tableau de deux descripteurs de sockets
    pid_t pid;     // Variable pour stocker le pid du fork()

    // Créer une paire de sockets connectées (socketpair)
    if (socketpair(AF_UNIX, SOCK_STREAM, 0, sockfd) == -1) {
        perror("socketpair");  // En cas d'erreur, afficher
        exit(1);
    }

    // Initialiser le générateur de nombres aléatoires une seule fois
    srandom(time(NULL));

    // Création d'un processus fils
    pid = fork();

    if (pid == -1) {
        // Si fork échoue
        perror("fork() error"); 
        exit(1);
    }

    if (pid == 0) {
        // Dans le processus fils : "tirage"
        close(sockfd[0]); // Fermer la socket qui sera utilisée par le père ("pi")
        int sock = sockfd[1]; // Socket pour communiquer avec "pi"
        // Boucle infinie pour attendre des requêtes
        while (1) {
            char req;
            // Lire la requête envoyée par "pi"
            if (read(sock, &req, 1) <= 0) {
                break;                // Si lecture échoue ou fin de communication

            }
            // Générer un nombre aléatoire entre 0 et 1
            double rand_num = (double)random() / RAND_MAX;
            // Envoyer le nombre généré à "pi"
            write(sock, &rand_num, sizeof(double));
        }
        close(sock); // Fermer la socket
        exit(0);     // Fin du processus "tirage"

    } else {
        // Dans le processus père : "pi"
        close(sockfd[1]); // Fermer la socket utilisée par "tirage"
        int sock = sockfd[0]; // Socket pour communiquer avec "tirage"

        int M = 0; // compteur de points à l'intérieur du cercle (x^2 + y^2 ≤ 1)
        int N = 0; // compteur total de points tirés

        // Boucle pour faire NB_ITER tirages
        for (int i = 1; i <= NB_ITER; i++) {
            // Demander un nombre aléatoire pour x
            double x = demande_nombre_random(sock);
            // Demander un nombre aléatoire pour y
            double y = demande_nombre_random(sock);

            N++; // Ajouter + 1 pt au total

            // Verifier si le point est dans le cercle unité
            if (x * x + y * y <= 1.0) {
                M++; // On encremente le compteur de points dans le cercle
            }
            
            // À chaque INTERVAL tirages, afficher l'estimation de π
            if (i % INTERVAL == 0) { // On verifie si i est dans l'invervale
                double pi_estimate = 4.0 * M / N; // formule d'estimation
                printf("Itérations: %d, π approximé = %.6f\n", i, pi_estimate);
            }
        }

        // Fin de la communication
        close(sock);
        // Attendre que le processus "tirage" se termine (même si ici il tourne en boucle infinie, on peut l'arrêter par signal)
        wait(NULL);
    }

    return 0;
}