#include <stdio.h>
#include <stdlib.h>
#define MAX_HODNOTA 4294967295ULL //*Unsigned Long Long

int nacitaj_zaklad(const char *s, unsigned int *zaklad) {
    if (s == NULL) {
        return 0;
    }
    if (s[0] == '2' && s[1] == '\0') {
        *zaklad = 2U;
        return 1;
    }
    if (s[0] == '1' && s[1] == '0' && s[2] == '\0') {
        *zaklad = 10U;
        return 1;
    }
    if (s[0] == '1' && s[1] == '6' && s[2] == '\0') {
        *zaklad = 16U;
        return 1;
    }
    return 0;
}

int hodnota_cislice(char c, unsigned int zaklad) {
    int hodnota = -1;

    if (c >= '0' && c <= '9') {
        hodnota = c - '0';
    } else if (c >= 'a' && c <= 'f') {
        hodnota = 10 + (c - 'a');
    } else if (c >= 'A' && c <= 'F') {
        hodnota = 10 + (c - 'A');
    } else {
        return -1;
    }

    if ((unsigned int)hodnota >= zaklad) {
        return -1;
    }

    return hodnota;
}

int nacitaj_cislo(const char *s, unsigned int zaklad, unsigned long long *hodnota) {
    if (s == NULL || s[0] == '\0') {
        return 0;
    }

    unsigned long long vysledok = 0ULL;

    for (int i = 0; s[i] != '\0'; i++) {
        int cislica = hodnota_cislice(s[i], zaklad);
        if (cislica < 0) {
            return 0;
        }

        unsigned long long c_ull = (unsigned long long)cislica;
        unsigned long long z_ull = (unsigned long long)zaklad;

        if (vysledok > MAX_HODNOTA / z_ull) {
            return 0;
        }
        unsigned long long po_nasobeni = vysledok * z_ull;

        if (c_ull > MAX_HODNOTA - po_nasobeni) {
            return 0;
        }
        vysledok = po_nasobeni + c_ull;
    }

    *hodnota = vysledok;
    return 1;
}

void vypis_v_sustave(unsigned long long hodnota, unsigned int zaklad) {
    const char *znaky = "0123456789ABCDEF";

    if (hodnota == 0ULL) {
        putchar('0');
        putchar('\n');
        return;
    }

    char buf[33];
    int pocet = 0;

    while (hodnota > 0ULL) {
        unsigned int zvysok = (unsigned int)(hodnota % (unsigned long long)zaklad);
        buf[pocet] = znaky[zvysok];
        pocet++;
        hodnota = hodnota / (unsigned long long)zaklad;
    }

    for (int i = pocet - 1; i >= 0; i--) {
        putchar(buf[i]);
    }
    putchar('\n');
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Chyba: zadajte program vo tvare: prevod ZO DO CISLO\n");
        return 1;
    }

    unsigned int zaklad_zo = 0;
    unsigned int zaklad_do = 0;

    if (!nacitaj_zaklad(argv[1], &zaklad_zo) || !nacitaj_zaklad(argv[2], &zaklad_do)) {
        fprintf(stderr, "Chyba: zaklady ZO a DO musia byt 2, 10 alebo 16.\n");
        return 1;
    }

    unsigned long long hodnota = 0ULL;
    if (!nacitaj_cislo(argv[3], zaklad_zo, &hodnota)) {
        fprintf(stderr, "Chyba: neplatne cislo alebo prekroceny rozsah 0..4294967295.\n");
        return 1;
    }

    vypis_v_sustave(hodnota, zaklad_do);
    return 0;
}