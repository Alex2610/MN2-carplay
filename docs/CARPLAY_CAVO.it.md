# CarPlay via cavo sul MediaNav (`cp_auth`, versione 11)

Si presenta all'iPhone come un'auto con CarPlay, usando il chip Apple dell'autoradio, e mostra CarPlay sullo schermo con il tocco. Audio dalle casse e microfono dell'auto sono in prova.

- **Provato in auto** (1 gennaio 2027, iPhone 16 Pro, iOS 26.6.2, versione 10): CarPlay con il tocco, in media 0,12 secondi dal tocco all'immagine, 1796 immagini senza errori, 19 pacchetti USB rovinati e tutti riparati. Il suono non usciva: l'iPhone non apriva nessun canale audio.
- **Nuovo nella 11, provato solo al computer con un iPhone simulato:**
  - offre all'iPhone anche il microfono. Gli altri ricevitori con il suono lo fanno tutti, ed è la causa più probabile del silenzio;
  - Siri e chiamate CarPlay ascoltano dal microfono dell'auto, acceso come nella versione 24 dev di Android Auto. Durante una chiamata Bluetooth non viene toccato;
  - se dopo la prima immagine non arriva nessun suono, il programma legge dal diario dell'iPhone solo le righe sull'audio, al massimo per due minuti.

## Prova (solo ad auto ferma)
1. Spegni e riaccendi del tutto l'autoradio. Scollega ogni telefono.
2. Metti `cp_auth11.exe` e `cpdrv11.dll` nella stessa cartella, sulla chiavetta o in `\Storage Card4`, e avvia `cp_auth11.exe`.
3. Segui le finestre. La prima volta può servire qualche minuto per creare le chiavi.
4. Collega l'iPhone sbloccato quando lo chiede e premi OK. Se l'iPhone chiede, tocca **Autorizza** (con il codice) e **Consenti**.
5. Compare la schermata "Mi collego...". Se arriva CarPlay, fai partire una canzone, aspetta 20 secondi, poi prova Siri.
6. Per finire: **tieni il dito tre secondi nell'angolo in alto a sinistra**. Prima dell'immagine c'è il tasto FINE. Si chiude comunque da solo dopo due minuti senza progressi, o dopo dieci minuti di CarPlay.
7. Segui le ultime finestre: il rapporto è `cp_auth11.txt`. Se hai avviato da `\Storage Card4`, dove chiede la chiavetta premi solo OK.
8. Spegni e riaccendi del tutto.

Con la retromarcia la finestra si toglie da sola per lasciare vedere la telecamera (provato solo al computer).

## Tornare indietro
- **Se si blocca:** scollega l'iPhone e spegni del tutto l'autoradio. Il driver sta solo in memoria. Nessun file Renault viene toccato.
- **Per disinstallare:** cancella `cp_pair.bin`, `cp_id.bin` e `cp_phone.bin` accanto al programma e in `\Storage Card4`.
- **Sull'iPhone:** Impostazioni > Generali > CarPlay, scegli l'auto e dimenticala, se compare. Per togliere anche "Autorizza": Impostazioni > Generali > Trasferisci o inizializza iPhone > Ripristina > Ripristina posizione e privacy. Azzera anche gli altri permessi di posizione e privacy.

## File privati
**Non mandare a nessuno, nemmeno in chat, e non pubblicare:**
- `cp_pair.bin`: contiene una chiave privata che apre l'accesso al tuo iPhone via cavo;
- `cp_id.bin`: la chiave con cui l'iPhone riconosce l'autoradio;
- `cp_phone.bin`: identificativi e chiavi pubbliche degli iPhone abbinati in CarPlay (fino a otto, uno alla volta collegato).

Il diario dell'iPhone viene letto solo se manca il suono. Per averlo dall'inizio metti un file vuoto `cp_diario.txt` accanto al programma. Il filtro che toglie nomi, indirizzi e app può sbagliare: guarda il rapporto prima di mandarlo e non pubblicarlo.

## Leggere il risultato
| Livello | Significato |
|---|---|
| 21 | **CarPlay mostrato sullo schermo** |
| 20 | Immagine arrivata ma non mostrata |
| 17-19 | Sessione aperta, video non ancora arrivato |
| 12-16 | L'iPhone parla CarPlay ma si ferma prima: 13 abbinato, 14 verificato, 15 chip, 16 schermo descritto |
| 10-11 | Rete viva, nessuna richiesta |
| 8-9 | Chip accettato, rete muta |
| 3-7 | Fermo prima: il rapporto dice dove |

Provare al computer: `python3 cp/test/test_air.py` e `python3 cp/test/test_auth.py`.

Il protocollo è stato capito leggendo ricevitori liberi sotto GPL 3 (fra cui entry-carplay, LIVI, DiPlay). Il codice qui dentro è scritto da zero e resta MIT; Ed25519 e X25519 seguono TweetNaCl, di pubblico dominio.

# CarPlay via cavo: prove con `cp_probe` (versione 3)

Nessuna immagine, nessun abbinamento, nessun certificato. Funziona in auto (31 dicembre 2026, iPhone 16 Pro, iOS 26.6.2). La rete si accende, ma prima dell'abbinamento non arriva nessun pacchetto.

`cp_report.txt` non è nello zip: lo scrive il programma, in auto, a prova finita.

## Che cosa fa
1. Prende l'iPhone prima del programma iPod dell'autoradio.
2. Legge le configurazioni USB e chiede quella per CarPlay (`c0/52`, indice 4).
3. La sceglie con la stessa funzione che usano i driver di USBware.
4. Apre usbmux, il canale di Apple da cui passa tutto il resto, e scambia il messaggio di versione.
5. Si collega a lockdown (porta 62078) e chiede modello e versione di iOS. Non chiede nome, numero di serie o altro.
6. Accende la rete via USB e ascolta per sei secondi. Non invia nulla. Nel rapporto finiscono solo tipi e lunghezze, nessun indirizzo.

"Autorizza" non serve ancora: comparirà quando si chiederà l'abbinamento.

## Che cosa tocca
- Carica `cpdrv.dll` in memoria, da `\Temp`. Non scrive file nell'autoradio, solo in `\Temp` e sulla chiavetta.
- Se le funzioni di USBware non sono quelle della 9.1.3, si ferma prima di chiedere qualcosa.
- Non tocca il chip Apple: legge dal registro solo i nomi dei driver I2C.
- Non usa la richiesta `51`, che farebbe diventare l'iPhone il padrone dell'USB.

**Tornare indietro:** scollega l'iPhone, spegni del tutto l'autoradio e riaccendila. Fino ad allora la funzione iPod via cavo non vede l'iPhone.

## Prova (auto ferma)
1. Spegni e riaccendi del tutto l'autoradio.
2. Metti `cp_probe.exe` e `cpdrv.dll` nella stessa cartella della chiavetta e avvia `cp_probe.exe`.
3. Segui le finestre. L'iPhone va collegato solo quando lo chiede, e deve restare sbloccato.
4. Alla fine reinserisci la chiavetta quando lo chiede, **prima di spegnere**: lì viene copiato `cp_report.txt`.
5. Spegni e riaccendi del tutto.

Se l'autoradio si blocca, scollega l'iPhone e spegnila: il driver sparisce.

## Leggere il risultato
| Risultato | Significato |
|---|---|
| OTTIMO | Lockdown risponde e dalla rete arrivano pacchetti: si può passare all'abbinamento |
| BENE | Lockdown risponde, la rete tace |
| A META' | usbmux è aperto, ma lockdown non risponde: scollega, spegni, riaccendi e riprova una volta |
| Non si lascia scegliere | L'esito nel rapporto dice perché (8 = troppa corrente richiesta o pipe aperte) |
| Nessuna configurazione | iPhone bloccato, oppure richiesta rifiutata |
| Lo tiene un altro driver | Un driver di fabbrica è arrivato prima del nostro |

Compilare: `./build.sh cpdrv cp_probe`. Provare al computer: `python3 cp/test/test.py`.

# Prova del chip Apple (`mfi_sign`)

Chiede al chip due firme e controlla che appartengano al suo certificato, cioè quello che vorrà vedere l'iPhone. 

- Usa il driver dell'autoradio (`I2C1:`, `I2CBus.dll`) e nient'altro: nessun driver nostro, nessun registro hardware.
- Al chip scrive solo una sfida di 20 byte e il comando di firma, come fa l'autoradio con un iPod. Non cambia nulla in modo permanente.
- Certificato e firme non finiscono nel rapporto.

**In auto funziona:** chip 2.0B, chiave RSA da 1024 bit, certificato valido dal 2015 al 2022, firme giuste in circa 360 ms.

1. Scollega ogni telefono e iPod.
2. Avvia `mfi_sign.exe` dalla chiavetta e **lasciala inserita**.
3. Il rapporto è `mfi_report.txt`, accanto al programma.

Se qualcosa non torna, spegni e riaccendi del tutto l'autoradio. Provare al computer: `python3 cp/test/test_mfi.py`.
