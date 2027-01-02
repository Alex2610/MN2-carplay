# CarPlay over the cable on a Renault MediaNav Evolution

*[Italiano](README.it.md)*

> [!IMPORTANT]
> **Development continues in [MN2-auto](https://github.com/Alex2610/mn2-auto).** There CarPlay and Android Auto are one program with an installer, in English and Italian. It starts by itself when you connect the phone. This repository stays at version 11 of CarPlay alone: to use it in a car, take MN2-auto.

A CarPlay receiver for a factory head unit without CarPlay: Renault MediaNav Evolution, software 9.1.3, Windows CE 6 on MIPS, 800×480 screen. No dongle: the iPhone connects to the USB port with its cable, and the Apple chip that is already in the unit answers for it.

**Experimental, and tried in one car only** (Clio IV) with one iPhone (16 Pro, iOS 26.6.2). It works with version 9.1.3 only: if it finds other USB software it stops before it touches anything.

## Status (1 January 2027, version 11)

| Part | Status |
|---|---|
| Trust, Apple chip, network over USB | Works in the car |
| CarPlay on the screen, touch | Works in the car (version 10): 1796 pictures without an error, 0.12 seconds from touch to picture on average |
| Sound from the speakers | **Does not work in the car** with version 10. Version 11 has a fix, tried in the emulator only |
| Microphone for Siri and CarPlay calls | New in version 11, tried in the emulator only |
| Several iPhones, one at a time | Tried in the emulator only |
| Rear camera above CarPlay | Tried in the emulator only |
| Reconnecting by itself, start at power on, one program together with Android Auto | To do |

## Trying it

```
./build.sh cpdrv cp_auth
```

This needs a clang with MIPS (macOS: `brew install llvm`). Copy `build/cp_auth.exe` as `cp_auth11.exe` and `build/cpdrv.dll` as `cpdrv11.dll` into the same folder of a USB stick. Then follow the [guide](docs/CARPLAY_CAVO.it.md) (in Italian), **with the car parked**. The driver stays in memory until the unit is switched off, and no file of Renault's is replaced.

Tests on a computer, with an imitated iPhone (they also need `gcc`, `openssl`, `ffmpeg` and the Python packages `cryptography` and `Pillow`):

```
pip install -r requirements.txt cryptography pillow
python3 cp/test/test_air.py
python3 cp/test/test_auth.py
```

## Files that must not be published

The program makes `cp_pair.bin`, `cp_id.bin` and `cp_phone.bin`. The first one holds a private key that gives access to your iPhone over the cable. The reports `cp_auth*.txt` may contain personal data too. `.gitignore` keeps all of them out.

There are no keys, certificates or files of Apple's or Renault's in here.

## What is in here

| Folder | What it is |
|---|---|
| `cp/` | CarPlay: USB, pairing, iAP2, Apple chip, network, AirPlay, screen, sound, microphone |
| `cp/test/` | The tests with the imitated iPhone |
| `samples/cp_auth`, `samples/cpdrv` | The program and its USB driver |
| `samples/cp_probe`, `samples/mfi_sign` | The first tests: connection and Apple chip |
| `aa/`, `samples/aa_*` | Android Auto, version 24 dev, where screen, sound and microphone come from |
| `decoder/` | The H.264 decoder |
| `build.sh`, `tools/`, `include/`, `ordinals/` | Compiler, emulator and declarations for Windows CE ([documentation](docs/STARTER.md)) |

## ☕ Support the project

If this project is useful to you, you can [buy me a coffee on Ko-fi](https://ko-fi.com/alex2610).

The CarPlay part owes a lot to the projects listed in [NOTICE.md](NOTICE.md). You can support some of their authors directly:

- **Lasse Heitgres**, author of [LIVI](https://github.com/f-io/LIVI): [GitHub Sponsors](https://github.com/sponsors/f-io) or [PayPal](https://paypal.me/fiodev)
- **zukica**, author of [Entrynav2-wired-carplay-no-wifi-port](https://github.com/zukica/Entrynav2-wired-carplay-no-wifi-port): [Ko-fi](https://ko-fi.com/zukica)

The compiler tools, emulator and decoder come from [window-ce-mips-carplay-starter](https://github.com/cluth17/window-ce-mips-carplay-starter) by [cluth17](https://github.com/cluth17). We have not found a public donation link for cluth17 or the other authors in NOTICE.md. You can still support them with a star or a contribution to their projects. If you know of a link, please open an issue and it will be added here.

None of these authors is involved in this project.

## Origin and licence

Based on [window-ce-mips-carplay-starter](https://github.com/Alex2610/window-ce-mips-carplay-starter), a fork of the [original by cluth17](https://github.com/cluth17/window-ce-mips-carplay-starter). Licence: [GPL 3.0](LICENSE) (`GPL-3.0-only`). The parts that come from the original project were and still are available under [MIT](LICENSES/MIT.txt) too. `aa/tls` contains parts of [Mbed TLS](https://github.com/Mbed-TLS/mbedtls) under their [licence](aa/tls/LICENSE).

The CarPlay part was written after reading the source code of free receivers under GPL 3: [NOTICE.md](NOTICE.md) lists them with their authors. Ed25519 and X25519 follow TweetNaCl, which is in the public domain.

CarPlay, iPhone and Siri are trademarks of Apple Inc. This project has nothing to do with Apple or Renault.
