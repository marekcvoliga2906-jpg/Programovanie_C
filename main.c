#include "damy.h"

#include <stdio.h>
#include <string.h>

typedef enum {
    REZIM_FIRST,
    REZIM_ALL,
    REZIM_COUNT
} Rezim;

typedef struct {
    Rezim rezim;
    int chyba_zapisu;
} VystupKontext;

static int vypis_sachovnicu(const int stlpce[VELKOST], int oddel_predtym) {
    if (oddel_predtym) {
        if (putchar('\n') == EOF) {
            return 0;
        }
    }

    for (int r = 0; r < VELKOST; r++) {
        for (int s = 0; s < VELKOST; s++) {
            char znak = (stlpce[r] == s) ? 'Q' : '.';
            if (putchar(znak) == EOF) {
                return 0;
            }
        }
        if (putchar('\n') == EOF) {
            return 0;
        }
    }
    return 1;
}

static int spracuj_riesenie(const int stlpce[VELKOST], size_t index_riesenia, void *kontext) {
    VystupKontext *vystup = (VystupKontext *)kontext;

    if (vystup->rezim == REZIM_FIRST) {
        if (!vypis_sachovnicu(stlpce, 0)) {
            vystup->chyba_zapisu = 1;
        }
        return 0; /* po prvom riešení okamžite ukončíme hľadanie */
    }

    if (vystup->rezim == REZIM_ALL) {
        if (!vypis_sachovnicu(stlpce, index_riesenia > 0 ? 1 : 0)) {
            vystup->chyba_zapisu = 1;
            return 0;
        }
    }

    return 1;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Chyba: pouzitie: damy [--first | --all | --count]\n");
        return 1;
    }

    VystupKontext vystup;
    vystup.chyba_zapisu = 0;

    if (strcmp(argv[1], "--first") == 0) {
        vystup.rezim = REZIM_FIRST;
    } else if (strcmp(argv[1], "--all") == 0) {
        vystup.rezim = REZIM_ALL;
    } else if (strcmp(argv[1], "--count") == 0) {
        vystup.rezim = REZIM_COUNT;
    } else {
        fprintf(stderr, "Chyba: neznamy prepinac '%s'. Povolene: --first, --all, --count\n", argv[1]);
        return 1;
    }

    size_t pocet_rieseni = 0;
    if (!damy_hladaj(spracuj_riesenie, &vystup, &pocet_rieseni) || vystup.chyba_zapisu) {
        fprintf(stderr, "Chyba: zlyhalo spracovanie alebo zapis na vystup.\n");
        return 1;
    }

    if (vystup.rezim == REZIM_ALL) {
        if (printf("pocet: %zu\n", pocet_rieseni) < 0) {
            fprintf(stderr, "Chyba: zlyhal zapis na vystup.\n");
            return 1;
        }
    } else if (vystup.rezim == REZIM_COUNT) {
        if (printf("%zu\n", pocet_rieseni) < 0) {
            fprintf(stderr, "Chyba: zlyhal zapis na vystup.\n");
            return 1;
        }
    }

    return 0;
}