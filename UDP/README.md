# II Assegnazione di Laboratorio: socket UDP e DNS

**Corso:** Reti di Calcolatori a.a. 2026-27

**Gruppo:** G29 - Areeba Noor, Suellem Oliveira Santos de Jesus, Simone Rizzi 

**Sistema operativo utilizzato:** Windows 10/11 (compilatore MinGW GCC 9.2.0, IDE Eclipse CDT)

## Descrizione

Il progetto implementa un'applicazione **UDP client/server** in linguaggio C,
conforme al protocollo indicato nella traccia. Il codice è **portabile**:
compila senza modifiche su Windows (Winsock) e su Linux/macOS.

Il client legge da tastiera il nome dell'host e il numero di porta del server,
si collega, invia stringhe di caratteri alfanumerici e riceve dal server le
vocali maiuscole contenute in ciascuna stringa.

## Struttura del progetto

    UDP/       
        clientUDP_G29.c    -> progetto Eclipse del client
        serverUDP_G29.c    -> progetto Eclipse del server
        README.md

## Protocollo implementato

1. Il client contatta il server inviando un messaggio iniziale a piacere.
2. Il server visualizza su stdout il messaggio ricevuto insieme al nome
   dell'host del client (`MSG ricevuto dal client con nomehost: ...`).
3. Il server invia al client la stringa `OK`.
4. Il client riceve la stringa `OK` e la visualizza su stdout.
5. Il client legge una stringa alfanumerica da stdin e la invia al server.
6. Il server riceve la stringa, converte in MAIUSCOLO ogni carattere,
   estrae le vocali maiuscole e rimanda il risultato allo stesso client.
7. Il client visualizza su stdout le vocali maiuscole ricevute.
8. Il client ripete dal punto 5 finché l'utente non inserisce una stringa
   vuota, nel qual caso termina.
9. Il server resta in attesa di ricevere altri pacchetti.

## Compilazione ed esecuzione

### Windows (MinGW)

Compilazione:

    gcc -o serverUDP_G29.exe server_udp.c -lws2_32
    gcc -o clientUDP_G29.exe client_udp.c -lws2_32

Esecuzione (in due terminali separati). Avviare prima il server:

    serverUDP_G29.exe 5000

Poi il client:

    clientUDP_G29.exe
    Inserire: localhost  ->  5000

La porta è opzionale: se non specificata, viene usata la porta 5000
(`PORTA_PREDEFINITA`).

## Esempio di esecuzione

Server:

    Server UDP in ascolto sulla porta 5000...
    MSG ricevuto dal client con nomehost: 127.0.0.1
    Client 127.0.0.1 disconnesso. In attesa di nuovi pacchetti...
<img width="605" height="207" alt="image" src="https://github.com/user-attachments/assets/6ad50b86-1de8-4c57-bc10-b627828ebad5" />

Client:

    Inserisci il nome dell'host: localhost
    Inserisci il numero di porta: 5000
    Risposta dal server: OK
    Inserisci una stringa (vuota per uscire): ciao mondo
    Vocali maiuscole ricevute: IAOO
    Inserisci una stringa (vuota per uscire):
    Stringa vuota inviata. Chiusura del client.
<img width="571" height="297" alt="image" src="https://github.com/user-attachments/assets/acd77a26-9edb-4195-a0a3-58afaf844927" />

