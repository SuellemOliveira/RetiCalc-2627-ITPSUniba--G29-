/* ============================================================
 *  serverTCP_G29.c
 *  Server TCP portabile (Linux / Windows)
 *  Protocollo: riceve n1, n2, n3 -> calcola n1+n2-n3
 *              se res == 100 invia "QUIT", altrimenti invia res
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

/* --- Sezione 2: tipi portabili ------------------------------ */
/* Su Windows la lunghezza dell'indirizzo è un int;
 * su Linux è il tipo socklen_t. Il typedef evita i cast. */
#if defined WIN32
    typedef int TipoLunghezza;
#else
    typedef socklen_t TipoLunghezza;
#endif

/* --- Sezione 3: costanti del protocollo --------------------- */
#define PORTA_PROTOCOLLO 27015   /* porta di default del server */
#define CODA_RICHIESTE   6       /* dimensione della coda di listen */
#define DIM_BUFFER       256     /* dimensione dei buffer di testo */
#define VALORE_USCITA    100     /* valore che fa scattare "QUIT" */

/* --- Sezione 4: funzioni di supporto ------------------------ */
void GestoreErrore(char *MessaggioErrore) {
    printf("%s", MessaggioErrore);
}

void PulisciWinSock() {
#if defined WIN32
    WSACleanup();
#endif
}

/* --- Sezione 5: gestione di un singolo client --------------- */
/* Esegue il ciclo dei passi 7-10 finché non viene inviato QUIT */
void GestisciClientTCP(int SocketClient) {
    char BufferRicezione[DIM_BUFFER];
    char BufferInvio[DIM_BUFFER];
    int  ValoreN1, ValoreN2, ValoreN3;
    int  Risultato;
    int  ByteRicevuti;

    while (1) {
        /* Passo 7: riceve i tre interi dal client */
        memset(BufferRicezione, 0, sizeof(BufferRicezione));
        ByteRicevuti = recv(SocketClient, BufferRicezione,
                            sizeof(BufferRicezione) - 1, 0);
        if (ByteRicevuti <= 0) {
            /* client disconnesso o errore: esce dal ciclo */
            printf("Client disconnesso.\n");
            break;
        }

        /* Converte il testo ricevuto in tre interi */
        if (sscanf(BufferRicezione, "%d %d %d",
                   &ValoreN1, &ValoreN2, &ValoreN3) != 3) {
            printf("Formato non valido ricevuto dal client.\n");
            break;
        }

        /* Passo 8: calcolo e stampa del risultato */
        Risultato = ValoreN1 + ValoreN2 - ValoreN3;
        printf("la somma di %d+%d-%d=%d\n",
               ValoreN1, ValoreN2, ValoreN3, Risultato);

        /* Passo 9: decide cosa inviare al client */
        if (Risultato == VALORE_USCITA) {
            strcpy(BufferInvio, "QUIT");
        } else {
            sprintf(BufferInvio, "%d", Risultato);
        }

        if (send(SocketClient, BufferInvio,
                 strlen(BufferInvio), 0) <= 0) {
            GestoreErrore("send() failed.\n");
            break;
        }

        /* Se era QUIT, il protocollo è concluso per questo client */
        if (Risultato == VALORE_USCITA) {
            break;
        }
    }
}

/* --- Sezione 6: main del server ----------------------------- */
int main(void) {
	setvbuf(stdout, NULL, _IONBF, 0);
    /* La porta è già inizializzata: nessun warning del compilatore */
    int Porta = PORTA_PROTOCOLLO;
    int MiaSocket;
    int SocketClient;
    TipoLunghezza LunghezzaClient;
    struct sockaddr_in IndirizzoServer;   /* indirizzo locale (sad) */
    struct sockaddr_in IndirizzoClient;   /* indirizzo del client (cad) */

    /* Inizializzazione di Winsock solo su Windows */
#if defined WIN32
    WSADATA DatiWinsock;
    if (WSAStartup(MAKEWORD(2, 2), &DatiWinsock) != 0) {
        GestoreErrore("Errore in WSAStartup().\n");
        return 0;
    }
#endif

    /* Passo 1a: creazione della socket */
    MiaSocket = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (MiaSocket < 0) {
        GestoreErrore("socket creation failed.\n");
        PulisciWinSock();
        return -1;
    }

    /* Passo 1b: assegnazione di un indirizzo alla socket */
    memset(&IndirizzoServer, 0, sizeof(IndirizzoServer));
    IndirizzoServer.sin_family      = AF_INET;
    IndirizzoServer.sin_addr.s_addr = htonl(INADDR_ANY); /* tutte le interfacce */
    IndirizzoServer.sin_port        = htons(Porta);

    if (bind(MiaSocket, (struct sockaddr *) &IndirizzoServer,
             sizeof(IndirizzoServer)) < 0) {
        GestoreErrore("bind() failed.\n");
        closesocket(MiaSocket);
        PulisciWinSock();
        return -1;
    }

    /* Passo 1c: socket in ascolto */
    if (listen(MiaSocket, CODA_RICHIESTE) < 0) {
        GestoreErrore("listen() failed.\n");
        closesocket(MiaSocket);
        PulisciWinSock();
        return -1;
    }

    printf("Server in ascolto sulla porta %d...\n", Porta);

    /* Passo 11: ciclo infinito di accettazione (resta sempre in ascolto) */
    while (1) {
        LunghezzaClient = sizeof(IndirizzoClient);
        SocketClient = accept(MiaSocket,
                              (struct sockaddr *) &IndirizzoClient,
                              &LunghezzaClient);
        if (SocketClient < 0) {
            GestoreErrore("accept() failed.\n");
            closesocket(MiaSocket);
            PulisciWinSock();
            return -1;
        }

        printf("Connessione accettata da %s\n",
               inet_ntoa(IndirizzoClient.sin_addr));

        /* Passo 5: invio della stringa di benvenuto */
        if (send(SocketClient, "connessione avvenuta",
                 strlen("connessione avvenuta"), 0) <= 0) {
            GestoreErrore("send() failed.\n");
        }

        /* Passi 7-10: dialogo con questo client */
        GestisciClientTCP(SocketClient);

        /* Chiusura della connessione corrente, poi torna in ascolto */
        closesocket(SocketClient);
        printf("Connessione chiusa. In attesa di un nuovo client...\n");
    }

    closesocket(MiaSocket);
    PulisciWinSock();
    return 0;
}
