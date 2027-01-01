/* SPDX-License-Identifier: GPL-3.0-only */
/* mfi_sign: does the unit's Apple chip sign, and does the signature belong to its certificate? That is what an iPhone will want to see. Without any phone.
 * Neither certificate nor signature are written into the report. */
#include "wince.h"
#include "report.h"
#include "lang.h"
#include "cp_mfi.h"
#include "mbedtls/x509_crt.h"
void *aa_calloc(size_t n, size_t size) { return LocalAlloc(0x40, n * size); }
void aa_free(void *p) { if (p) LocalFree(p); }
int aa_snprintf(char *d, size_t n, const char *f, ...) { if (n) d[0] = 0; return 0; }              /* only for texts that nobody reads here */
static void line(const char *s) { rpt_s(s); rpt_nl(); rpt_flush(); }
static void linen(const char *s, u32 v) { rpt_s(s); rpt_s(": "); rpt_u(v); rpt_nl(); rpt_flush(); }
static void linex(const char *s, u32 v) { rpt_s(s); rpt_s(": "); rpt_x(v); rpt_nl(); rpt_flush(); }
static int ask(const WCHAR *s, u32 kind) { return MessageBoxW(NULL, s, TR(L"Chip Apple", L"Apple chip"), kind | MB_TOPMOST | MB_SETFOREGROUND); }
/* the X.509 certificate inside the PKCS#7 envelope: the first place where one can be read */
static int inside(const u8 *d, u32 n, mbedtls_x509_crt *c) {
    u32 i, l;
    for (i = 4; i + 4 < n; i++) {
        if (d[i] != 0x30 || d[i + 1] != 0x82) continue;
        l = 4 + ((u32)d[i + 2] << 8 | d[i + 3]); if (i + l > n || l < 200) continue;
        mbedtls_x509_crt_init(c); if (!mbedtls_x509_crt_parse_der(c, d + i, l)) return 1;
        mbedtls_x509_crt_free(c);
    }
    return 0;
}
static const WCHAR *run(void) {
    static u8 cert[1920], sig[256], v[8]; u8 h[20]; u32 n, k, i, why, code, t, good = 0; mbedtls_x509_crt c; int r;
    if (!mfi_open()) { linen(TR("I2C1: non si apre, errore", "I2C1: does not open, error"), GetLastError()); return TR(L"Il bus I2C non si apre.", L"The I2C bus does not open."); }
    if (!mfi_read(0, v, 1) || !mfi_read(1, v + 1, 1) || !mfi_read(2, v + 2, 1) || !mfi_read(3, v + 3, 1)) { line(TR("il chip non risponde", "the chip does not answer")); return TR(L"Il chip non risponde.", L"The chip does not answer."); }
    rpt_s(TR("chip, programma, protocollo: ", "chip, program, protocol: ")); rpt_b(v, 4); rpt_nl();
    if (v[2] != 2) { line(TR("protocollo non previsto: non chiedo firme", "unexpected protocol: no signature asked for")); return TR(L"Tipo di chip non previsto.", L"Unexpected kind of chip."); }
    n = mfi_certificate(cert, sizeof cert); linen(TR("certificato, byte", "certificate, bytes"), n); if (!n) return TR(L"Il certificato non si legge.", L"The certificate cannot be read.");
    r = inside(cert, n, &c); linen(TR("certificato leggibile", "certificate readable"), (u32)r); if (!r) return TR(L"Il certificato si legge male. Riprova.", L"The certificate came damaged. Try again.");
    linen(TR("chiave, bit", "key, bits"), (u32)mbedtls_pk_get_bitlen(&c.pk)); linen(TR("chiave RSA", "RSA key"), (u32)(mbedtls_pk_get_type(&c.pk) == MBEDTLS_PK_RSA));
    linen(TR("valido dall'anno", "valid from year"), (u32)c.valid_from.year); linen(TR("valido fino all'anno", "valid until year"), (u32)c.valid_to.year);
    for (k = 0; k < 2; k++) {                                                  /* two different ones: nothing old can pass for an answer */
        t = GetTickCount(); for (i = 0; i < 20; i++) h[i] = (u8)(t >> (i & 3) * 8) ^ (u8)(i * 37 + k * 101 + 1);
        t = GetTickCount(); n = mfi_sign(h, sig, sizeof sig, &why, &code); linen(TR("firma, byte", "signature, bytes"), n); linen("ms", GetTickCount() - t);
        if (!n) { linen(TR("fermo al passo", "stopped at step"), why); linex(TR("il chip dice", "the chip says"), code); break; }
        r = mbedtls_pk_verify(&c.pk, MBEDTLS_MD_SHA1, h, 20, sig, n); linex(TR("verifica con il suo certificato (0 = giusta)", "check against its certificate (0 = right)"), (u32)r); if (!r) good++;
    }
    mbedtls_x509_crt_free(&c); linen(TR("tentativi ripetuti sul bus", "repeated attempts on the bus"), mfi_retries);
    return good == 2 ? TR(L"OTTIMO: il chip firma, e la firma e' giusta.", L"VERY GOOD: the chip signs, and the signature is right.") : n ? TR(L"Il chip firma, ma la verifica non torna.", L"The chip signs, but the check fails.") : TR(L"Il chip non ha firmato.", L"The chip did not sign.");
}
int entry(HINSTANCE inst, HINSTANCE prev, LPWSTR cmd, int show) {
    WCHAR me[MAX_PATH]; const WCHAR *end; me[0] = 0; GetModuleFileNameW(NULL, me, MAX_PATH);
    if (ask(TR(L"Scollega ogni telefono e iPod.\nChiedo al chip Apple due firme di prova. Continuo?", L"Unplug every phone and iPod.\nThe Apple chip will be asked for two test signatures. Go on?"), MB_YESNO) != IDYES) TerminateProcess(CE_CURPROC, 0);
    rpt_open("mfi", me, L"mfi_report.txt"); line("mfi_sign 1 (" __DATE__ ")"); end = run(); mfi_close(); line(TR("fine", "end")); rpt_close();
    ask(end, MB_OK); ask(TR(L"Rapporto: mfi_report.txt, accanto al programma.", L"Report: mfi_report.txt, next to the program."), MB_OK);
    TerminateProcess(CE_CURPROC, 0); return 0;
}
