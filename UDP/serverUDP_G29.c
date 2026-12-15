/* serverUDP_G29.c - Server UDP: riceve messaggi, converte in MAIUSCOLO,
   estrae le vocali e le rimanda al client.
   Codice portabile: Windows (Winsock) e Linux/macOS. */

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #ifdef _MSC_VER
        #pragma comment(lib, "ws2_32.lib")
    #endif
    typedef int socklen_t;
    #define chiudi_socket closesocket
#else
    #include <unistd.h>
    #include <sys/types.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #define chiudi_socket close
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define DIMENSIONE_BUFFER 1024
#define PORTA_PREDEFINITA 5000

/* Restituisce 1 se il carattere è una vocale maiuscola, altrimenti 0 */
int e_vocale_maiuscola(char carattere) {
    return (carattere == 'A' || carattere == 'E' || carattere == 'I' ||
            carattere == 'O' || carattere == 'U');
}

/* Inizializza le socket. Su Windows serve WSAStartup, altrove non fa nulla */
int inizializza_socket(void) {
#ifdef _WIN32
    WSADATA dati_wsa;
    return WSAStartup(MAKEWORD(2, 2), &dati_wsa);
#else
    return 0;
#endif
}

/* Rilascia le risorse delle socket su Windows */
void termina_socket(void) {
#ifdef _WIN32
    WSACleanup();
#endif
}

int main(int argc, char *argv[]) {
    int socket_server;
    struct sockaddr_in indirizzo_server, indirizzo_client;
    socklen_t lunghezza_client = sizeof(indirizzo_client);
    char buffer_ricezione[DIMENSIONE_BUFFER];
    char buffer_vocali[DIMENSIONE_BUFFER];
    char nome_host_client[64];
    int porta = (argc > 1) ? atoi(argv[1]) : PORTA_PREDEFINITA;

    setvbuf(stdout, NULL, _IONBF, 0);

    /* Inizializzazione delle socket (necessaria su Windows) */
    if (inizializza_socket() != 0) {
        fprintf(stderr, "Errore nell'inizializzazione delle socket\n");
        exit(EXIT_FAILURE);
    }

    /* 1. Creazione della socket UDP */
    socket_server = socket(AF_INET, SOCK_DGRAM, 0);
    if (socket_server < 0) {
        perror("Errore nella creazione della socket");
        termina_socket();
        exit(EXIT_FAILURE);
    }

    /* 2. Binding dell'indirizzo e della porta */
    memset(&indirizzo_server, 0, sizeof(indirizzo_server));
    indirizzo_server.sin_family = AF_INET;
    indirizzo_server.sin_addr.s_addr = htonl(INADDR_ANY);
    indirizzo_server.sin_port = htons(porta);

    if (bind(socket_server, (struct sockaddr *)&indirizzo_server,
             sizeof(indirizzo_server)) < 0) {
        perror("Errore nel binding");
        chiudi_socket(socket_server);
        termina_socket();
        exit(EXIT_FAILURE);
    }

    printf("Server UDP in ascolto sulla porta %d...\n", porta);

    /* 9. Il server resta in attesa di altri pacchetti */
    while (1) {
        memset(buffer_ricezione, 0, DIMENSIONE_BUFFER);

        /* Ricezione del messaggio iniziale dal client */
        int byte_ricevuti = recvfrom(socket_server, buffer_ricezione,
                                     DIMENSIONE_BUFFER - 1, 0,
                                     (struct sockaddr *)&indirizzo_client,
                                     &lunghezza_client);
        if (byte_ricevuti < 0) {
            perror("Errore in recvfrom");
            continue;
        }

        /* Ricava il nome dell'host del client.
           inet_ntoa è disponibile in tutte le versioni di Winsock */
        strncpy(nome_host_client,
                inet_ntoa(indirizzo_client.sin_addr),
                sizeof(nome_host_client) - 1);
        nome_host_client[sizeof(nome_host_client) - 1] = '\0';

        /* 2. Stampa il messaggio ricevuto con il nome dell'host */
        printf("MSG ricevuto dal client con nomehost: %s\n", nome_host_client);

        /* 3. Invia la stringa "OK" al client */
        sendto(socket_server, "OK", (int)strlen("OK"), 0,
               (struct sockaddr *)&indirizzo_client, lunghezza_client);

        /* Ciclo di lavoro: riceve stringhe finché il client non invia vuoto */
        while (1) {
            memset(buffer_ricezione, 0, DIMENSIONE_BUFFER);
            byte_ricevuti = recvfrom(socket_server, buffer_ricezione,
                                     DIMENSIONE_BUFFER - 1, 0,
                                     (struct sockaddr *)&indirizzo_client,
                                     &lunghezza_client);
            if (byte_ricevuti <= 0) break;

            /* Se la stringa ricevuta è vuota, il client ha terminato */
            if (strlen(buffer_ricezione) == 0) break;

            /* 6. Converte in MAIUSCOLO ogni carattere */
            for (int i = 0; i < byte_ricevuti; i++) {
                buffer_ricezione[i] =
                    (char)toupper((unsigned char)buffer_ricezione[i]);
            }

            /* Costruisce la stringa delle sole vocali maiuscole */
            int indice_vocali = 0;
            for (int i = 0; i < byte_ricevuti; i++) {
                if (e_vocale_maiuscola(buffer_ricezione[i])) {
                    buffer_vocali[indice_vocali++] = buffer_ricezione[i];
                }
            }
            buffer_vocali[indice_vocali] = '\0';

            /* 6. Rimanda la stringa manipolata allo stesso client */
            sendto(socket_server, buffer_vocali, (int)strlen(buffer_vocali), 0,
                   (struct sockaddr *)&indirizzo_client, lunghezza_client);
        }

        printf("Client %s disconnesso. In attesa di nuovi pacchetti...\n",
               nome_host_client);
    }

    chiudi_socket(socket_server);
    termina_socket();
    return 0;
}
