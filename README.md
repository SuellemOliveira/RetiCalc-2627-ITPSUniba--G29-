# RetiCalc-2627-ITPSUniba--G29-

===========================================================
  CONSEGNA TCP - ESERCIZIO CLIENT/SERVER
============================================================

Autore:  Areeba Noor, Suellem Oliveira Santos de Jesus, Simone Rizzi 
Gruppo: G29

------------------------------------------------------------
1. SISTEMA OPERATIVO UTILIZZATO
------------------------------------------------------------
Windows 11 (64 bit)
Compilatore: GCC (MinGW) tramite Eclipse IDE for C/C++ Developers

------------------------------------------------------------
2. STRUTTURA DELLA CONSEGNA
------------------------------------------------------------
consegnaTCP/
└── TCP/
    ├── clientTCP_G29.c
    ├── serverTCP_G29.c
    └── README.md

Nota: la consegna contiene solo il codice sorgente.
Non sono inclusi eseguibili ne' cartelle di build.

------------------------------------------------------------
3. DESCRIZIONE DEL PROTOCOLLO
------------------------------------------------------------
1)  Il server si mette in ascolto su una porta scelta (default 27015).
2)  Il client legge da tastiera l'IP dell'host e il numero di porta.
3)  Il client richiede la connessione al server.
4)  Stabilita la connessione, il client stampa il proprio IP.
5)  Il server invia al client la stringa "connessione avvenuta".
6)  Il client riceve la stringa e la stampa.
7)  Il client legge tre interi (n1, n2, n3) e li invia al server.
8)  Il server calcola res = n1 + n2 - n3 e lo visualizza.
9)  Se res == 100 il server invia "QUIT", altrimenti invia res.
10) Il client stampa la risposta. Se e' "QUIT" chiude la
    connessione e termina, altrimenti torna al passo 7.
11) Il server rimane in ascolto per nuove connessioni.

------------------------------------------------------------
4. SCELTE IMPLEMENTATIVE
------------------------------------------------------------
- Codice portabile: le direttive #if defined WIN32 separano
  gli include di Windows (winsock.h) da quelli di Linux
  (sys/socket.h, arpa/inet.h, unistd.h).
- Su Linux la funzione closesocket viene mappata su close
  tramite #define.
- Il typedef TipoLunghezza vale int su Windows e socklen_t
  su Linux, per evitare cast non portabili nella accept().
- I tre interi sono trasmessi come testo ("n1 n2 n3") per
  evitare problemi di endianness tra macchine diverse.
- Il server accetta un client alla volta e torna in ascolto
  dopo la chiusura della connessione.

------------------------------------------------------------
5. COMPILAZIONE ED ESECUZIONE
------------------------------------------------------------
Windows (MinGW):
    gcc serverTCP_G29.c -o server.exe -lws2_32
    gcc clientTCP_G29.c -o client.exe -lws2_32

Linux:
    gcc serverTCP_G29.c -o server
    gcc clientTCP_G29.c -o client

Esecuzione: avviare prima il server, poi il client.

------------------------------------------------------------
6. RISULTATI DEI TEST
------------------------------------------------------------

Sessione di test eseguita su localhost (127.0.0.1), porta 27015:

  Client:
    connesso con il client il cui nome IP: 127.0.0.1
    Messaggio dal server: connessione avvenuta
    Risultato ricevuto dal server: 25
    Il server ha inviato QUIT. Chiusura della connessione.
    Client terminato.

  Server:
    Server in ascolto sulla porta 27015...
    Connessione accettata da 127.0.0.1
    la somma di 20+10-5=25
    la somma di 80+50-30=100
    Connessione chiusa. In attesa di un nuovo client...

============================================================

