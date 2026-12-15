/* clientUDP_G29.c - Client UDP: si collega al server, invia stringhe,
   riceve le vocali maiuscole e termina con stringa vuota.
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
    #include <netdb.h>
    #define chiudi_socket close
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DIMENSIONE_BUFFER 1024
#define PORTA_PREDEFINITA 5000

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
    int socket_client;
    struct sockaddr_in indirizzo_server;
    struct hostent *info_host;
    char nome_host[256];
    char buffer_invio[DIMENSIONE_BUFFER];
    char buffer_ricezione[DIMENSIONE_BUFFER];
    int porta;

    setvbuf(stdout, NULL, _IONBF, 0);

    /* Il client legge da tastiera il nome dell'host e la porta */
    if (argc >= 3) {
        strncpy(nome_host, argv[1], sizeof(nome_host) - 1);
        nome_host[sizeof(nome_host) - 1] = '\0';
        porta = atoi(argv[2]);
    } else {
        printf("Inserisci il nome dell'host: ");
        if (fgets(nome_host, sizeof(nome_host), stdin) == NULL) exit(EXIT_FAILURE);
        nome_host[strcspn(nome_host, "\n")] = '\0';

        printf("Inserisci il numero di porta: ");
        char riga_porta[16];
        if (fgets(riga_porta, sizeof(riga_porta), stdin) == NULL) exit(EXIT_FAILURE);
        porta = atoi(riga_porta);
    }

    /* Inizializzazione delle socket (necessaria su Windows) */
    if (inizializza_socket() != 0) {
        fprintf(stderr, "Errore nell'inizializzazione delle socket\n");
        exit(EXIT_FAILURE);
    }

    /* Risoluzione del nome host in indirizzo IP */
    info_host = gethostbyname(nome_host);
    if (info_host == NULL) {
        fprintf(stderr, "Errore: impossibile risolvere l'host %s\n", nome_host);
        termina_socket();
        exit(EXIT_FAILURE);
    }

    /* Creazione della socket UDP */
    socket_client = socket(AF_INET, SOCK_DGRAM, 0);
    if (socket_client < 0) {
        perror("Errore nella creazione della socket");
        termina_socket();
        exit(EXIT_FAILURE);
    }

    memset(&indirizzo_server, 0, sizeof(indirizzo_server));
    indirizzo_server.sin_family = AF_INET;
    indirizzo_server.sin_port = htons(porta);
    memcpy(&indirizzo_server.sin_addr, info_host->h_addr_list[0],
           info_host->h_length);

    /* 1. Il client contatta il server con un messaggio iniziale */
    const char *messaggio_iniziale = "Ciao Server";
    sendto(socket_client, messaggio_iniziale, (int)strlen(messaggio_iniziale), 0,
           (struct sockaddr *)&indirizzo_server, sizeof(indirizzo_server));

    /* 4. Riceve la stringa "OK" e la visualizza */
    memset(buffer_ricezione, 0, DIMENSIONE_BUFFER);
    int byte_ricevuti = recvfrom(socket_client, buffer_ricezione,
                                 DIMENSIONE_BUFFER - 1, 0, NULL, NULL);
    if (byte_ricevuti < 0) {
        perror("Errore in recvfrom");
        chiudi_socket(socket_client);
        termina_socket();
        exit(EXIT_FAILURE);
    }
    printf("Risposta dal server: %s\n", buffer_ricezione);

    /* 5-8. Ciclo: legge una stringa, la invia, stampa le vocali ricevute */
    while (1) {
        printf("Inserisci una stringa (vuota per uscire): ");
        if (fgets(buffer_invio, sizeof(buffer_invio), stdin) == NULL) break;

        /* Rimuove il carattere di newline finale */
        buffer_invio[strcspn(buffer_invio, "\n")] = '\0';

        /* 5. Invia la stringa al server */
        sendto(socket_client, buffer_invio, (int)strlen(buffer_invio), 0,
               (struct sockaddr *)&indirizzo_server, sizeof(indirizzo_server));

        /* Se la stringa è vuota, il client termina */
        if (strlen(buffer_invio) == 0) {
            printf("Stringa vuota inviata. Chiusura del client.\n");
            break;
        }

        /* 7. Riceve e visualizza le vocali maiuscole */
        memset(buffer_ricezione, 0, DIMENSIONE_BUFFER);
        byte_ricevuti = recvfrom(socket_client, buffer_ricezione,
                                 DIMENSIONE_BUFFER - 1, 0, NULL, NULL);
        if (byte_ricevuti < 0) {
            perror("Errore in recvfrom");
            break;
        }
        printf("Vocali maiuscole ricevute: %s\n", buffer_ricezione);
    }

    chiudi_socket(socket_client);
    termina_socket();
    return 0;
}
