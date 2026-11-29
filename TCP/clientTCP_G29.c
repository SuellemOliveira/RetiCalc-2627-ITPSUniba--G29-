/* ============================================================
 *  clientTCP_G29.c
 *  Client TCP portabile (Linux / Windows)
 *  Chiede IP e porta, si connette, invia terne di interi
 *  finché il server non risponde "QUIT"
 * ============================================================ */

/* --- Sezione 1: include portabili --------------------------- */
#if defined WIN32
    #include <winsock.h>
#else
    #define closesocket close
    #include <sys/socket.h>
    #include <arpa/inet.h>
    #include <unistd.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --- Sezione 2: costanti ------------------------------- */
#define DIM_BUFFER 256

/* --- Sezione 3: funzioni di supporto ------------------------ */
void GestoreErrore(char *MessaggioErrore) {
    printf("%s", MessaggioErrore);
}

void PulisciWinSock() {
#if defined WIN32
    WSACleanup();
#endif
}

/* --- Sezione 4: main del client ----------------------------- */
int main(int argc, char *argv[]) {
	setvbuf(stdout, NULL, _IONBF, 0);
    char IndirizzoServer[DIM_BUFFER];  /* IP letto da tastiera */
    char BufferRicezione[DIM_BUFFER];
    char BufferInvio[DIM_BUFFER];
    int  Porta;
    int  MiaSocket;
    int  ValoreN1, ValoreN2, ValoreN3;
    int  ByteRicevuti;
    struct sockaddr_in IndirizzoRemoto;

    /* Passo 2: lettura dell'IP e della porta da tastiera */
    printf("Inserisci l'IP del server: ");
    if (scanf("%s", IndirizzoServer) != 1) {
        GestoreErrore("Lettura dell'IP fallita.\n");
        return 0;
    }
    printf("Inserisci la porta del server: ");
    if (scanf("%d", &Porta) != 1) {
        GestoreErrore("Lettura della porta fallita.\n");
        return 0;
    }

    /* Inizializzazione di Winsock solo su Windows */
#if defined WIN32
    WSADATA DatiWinsock;
    if (WSAStartup(MAKEWORD(2, 2), &DatiWinsock) != 0) {
        GestoreErrore("Errore in WSAStartup().\n");
        return 0;
    }
#endif

    /* Creazione della socket */
    MiaSocket = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (MiaSocket < 0) {
        GestoreErrore("socket creation failed.\n");
        PulisciWinSock();
        return -1;
    }

    /* Preparazione dell'indirizzo remoto */
    memset(&IndirizzoRemoto, 0, sizeof(IndirizzoRemoto));
    IndirizzoRemoto.sin_family      = AF_INET;
    IndirizzoRemoto.sin_addr.s_addr = inet_addr(IndirizzoServer);
    IndirizzoRemoto.sin_port        = htons(Porta);

    /* Passo 3: richiesta di connessione */
    if (connect(MiaSocket, (struct sockaddr *) &IndirizzoRemoto,
                sizeof(IndirizzoRemoto)) < 0) {
        GestoreErrore("connect() failed.\n");
        closesocket(MiaSocket);
        PulisciWinSock();
        return -1;
    }

    /* Passo 4: messaggio di connessione stabilita */
    printf("connesso con il client il cui nome IP: %s\n", IndirizzoServer);

    /* Passo 6: ricezione e stampa di "connessione avvenuta" */
    memset(BufferRicezione, 0, sizeof(BufferRicezione));
    ByteRicevuti = recv(MiaSocket, BufferRicezione,
                        sizeof(BufferRicezione) - 1, 0);
    if (ByteRicevuti <= 0) {
        GestoreErrore("recv() failed.\n");
        closesocket(MiaSocket);
        PulisciWinSock();
        return -1;
    }
    printf("Messaggio dal server: %s\n", BufferRicezione);

    /* Passi 7-10: ciclo di invio terne e lettura risposte */
    while (1) {
        /* Passo 7: lettura dei tre interi da tastiera */
        printf("Inserisci tre interi (n1 n2 n3): ");
        if (scanf("%d %d %d", &ValoreN1, &ValoreN2, &ValoreN3) != 3) {
            GestoreErrore("Input non valido.\n");
            break;
        }

        /* Costruzione e invio della stringa "n1 n2 n3" */
        sprintf(BufferInvio, "%d %d %d", ValoreN1, ValoreN2, ValoreN3);
        if (send(MiaSocket, BufferInvio, strlen(BufferInvio), 0) <= 0) {
            GestoreErrore("send() failed.\n");
            break;
        }

        /* Passo 10: ricezione della risposta del server */
        memset(BufferRicezione, 0, sizeof(BufferRicezione));
        ByteRicevuti = recv(MiaSocket, BufferRicezione,
                            sizeof(BufferRicezione) - 1, 0);
        if (ByteRicevuti <= 0) {
            GestoreErrore("recv() failed.\n");
            break;
        }

        /* Se il server ha inviato QUIT, chiude e termina */
        if (strcmp(BufferRicezione, "QUIT") == 0) {
            printf("Il server ha inviato QUIT. Chiusura della connessione.\n");
            break;
        }

        /* Altrimenti stampa il risultato e torna al passo 7 */
        printf("Risultato ricevuto dal server: %s\n", BufferRicezione);
    }

    /* Chiusura della connessione e fine del processo */
    closesocket(MiaSocket);
    PulisciWinSock();
    printf("Client terminato.\n");
    return 0;
}
