# CarPlay via cavo su Renault MediaNav Evolution

*[English](README.md)*

> [!IMPORTANT]
> **Lo sviluppo continua in [MN2-auto](https://github.com/Alex2610/mn2-auto).** Lì CarPlay e Android Auto stanno in un solo programma, con un installatore, in italiano e in inglese. Parte da solo quando colleghi il telefono. Questo repository resta fermo alla versione 11 del solo CarPlay: per usarlo in auto prendi MN2-auto.

Un ricevitore CarPlay per un'autoradio di fabbrica che non ha CarPlay: Renault MediaNav Evolution, software 9.1.3, Windows CE 6 su MIPS, schermo 800×480. Niente dongle: l'iPhone si collega con il cavo alla porta USB, e a rispondergli è il chip Apple già presente nell'autoradio.

**È sperimentale e provato su una sola auto** (Clio IV) con un solo iPhone (16 Pro, iOS 26.6.2). Funziona solo sulla versione 9.1.3: se trova un software USB diverso si ferma prima di toccare qualcosa.

## Stato (1 gennaio 2027, versione 11)

| Parte | Stato |
|---|---|
| Autorizzazione, chip Apple, rete via USB | Funziona in auto |
| CarPlay sullo schermo, tocco | Funziona in auto (versione 10): 1796 immagini senza errori, in media 0,12 secondi dal tocco all'immagine |
| Audio dalle casse | **Non funziona in auto** con la versione 10. La 11 ha una correzione, provata solo nell'emulatore |
| Microfono per Siri e chiamate CarPlay | Nuovo nella 11, provato solo nell'emulatore |
| Più iPhone, uno alla volta | Provato solo nell'emulatore |
| Retrocamera sopra CarPlay | Provato solo nell'emulatore |
| Riconnessione automatica, avvio all'accensione, programma unico con Android Auto | Da fare |

## Provarlo

```
./build.sh cpdrv cp_auth
```

Serve un clang con MIPS (macOS: `brew install llvm`). Copia `build/cp_auth.exe` come `cp_auth11.exe` e `build/cpdrv.dll` come `cpdrv11.dll` nella stessa cartella di una chiavetta. Poi segui la [guida](docs/CARPLAY_CAVO.it.md): **solo ad auto ferma**. Il driver resta in memoria fino allo spegnimento e nessun file Renault viene sostituito.

Prove sul computer, con un iPhone simulato (servono anche `gcc`, `openssl`, `ffmpeg` e i pacchetti Python `cryptography` e `Pillow`):

```
pip install -r requirements.txt cryptography pillow
python3 cp/test/test_air.py
python3 cp/test/test_auth.py
```

## File da non pubblicare

Il programma crea `cp_pair.bin`, `cp_id.bin` e `cp_phone.bin`. Il primo contiene una chiave privata che apre l'accesso al tuo iPhone via cavo. Anche i rapporti `cp_auth*.txt` possono contenere dati personali. `.gitignore` li esclude tutti.

Qui non ci sono chiavi, certificati o file di Apple o Renault.

## Che cosa c'è dentro

| Cartella | Che cos'è |
|---|---|
| `cp/` | CarPlay: USB, abbinamento, iAP2, chip Apple, rete, AirPlay, schermo, audio, microfono |
| `cp/test/` | Le prove con l'iPhone simulato |
| `samples/cp_auth`, `samples/cpdrv` | Il programma e il suo driver USB |
| `samples/cp_probe`, `samples/mfi_sign` | Le prime prove: collegamento e chip Apple |
| `aa/`, `samples/aa_*` | Android Auto, versione 24 dev, da cui vengono schermo, audio e microfono |
| `decoder/` | Il decoder H.264 |
| `build.sh`, `tools/`, `include/`, `ordinals/` | Compilatore, emulatore e dichiarazioni per Windows CE ([documentazione](docs/STARTER.it.md)) |

## ☕ Sostieni il progetto

Se questo progetto ti è utile, puoi [offrirmi un caffè su Ko-fi](https://ko-fi.com/alex2610).

La parte CarPlay deve molto ai progetti elencati in [NOTICE.md](NOTICE.md). Puoi sostenere direttamente alcuni dei loro autori:

- **Lasse Heitgres**, autore di [LIVI](https://github.com/f-io/LIVI): [GitHub Sponsors](https://github.com/sponsors/f-io) o [PayPal](https://paypal.me/fiodev)
- **zukica**, autore di [Entrynav2-wired-carplay-no-wifi-port](https://github.com/zukica/Entrynav2-wired-carplay-no-wifi-port): [Ko-fi](https://ko-fi.com/zukica)

Compilatore, emulatore e decoder vengono da [window-ce-mips-carplay-starter](https://github.com/cluth17/window-ce-mips-carplay-starter) di [cluth17](https://github.com/cluth17). Non abbiamo trovato un link pubblico per donazioni a cluth17 o agli altri autori elencati in NOTICE.md. Puoi comunque sostenerli con una stella o un contributo ai loro progetti. Se conosci un link, apri una segnalazione e lo aggiungeremo qui.

Nessuno di questi autori partecipa a questo progetto.

## Origine e licenza

Nasce da [window-ce-mips-carplay-starter](https://github.com/Alex2610/window-ce-mips-carplay-starter), fork dell'[originale di cluth17](https://github.com/cluth17/window-ce-mips-carplay-starter). Licenza [GPL 3.0](LICENSE) (`GPL-3.0-only`). Le parti che vengono dal progetto d'origine erano e restano disponibili anche sotto [MIT](LICENSES/MIT.txt). `aa/tls` contiene parti di [Mbed TLS](https://github.com/Mbed-TLS/mbedtls), con la loro [licenza](aa/tls/LICENSE).

La parte CarPlay è stata scritta dopo aver letto i sorgenti di ricevitori liberi sotto GPL 3: sono elencati, con i loro autori, in [NOTICE.md](NOTICE.md). Ed25519 e X25519 seguono TweetNaCl, di pubblico dominio.

CarPlay, iPhone e Siri sono marchi di Apple Inc. Questo progetto non ha nulla a che fare con Apple o Renault.
