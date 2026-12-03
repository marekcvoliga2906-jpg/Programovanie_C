#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define VELKOST 8

typedef enum {
    REZIM_FIRST,
    REZIM_ALL,
    REZIM_COUNT
} Rezim;

typedef struct {
    int stlpce[VELKOST]; 
    size_t pocet_rieseni;
    int zastavit;        
} StavHry;

static int je_bezpecne(const StavHry *stav, int riadok, int stlpec) {
    for (int r = 0; r < riadok; r++) {
        int s = stav->stlpce[r];
        if (s == stlpec) {
            return 0; 
        }
        int dr = riadok - r;
        int ds = stlpec - s;
        if (ds < 0) {
            ds = -ds;
        }
        if (dr == ds) {
            return 0; 
        }
    }
    return 1;
}

static int vypis_sachovnicu(const StavHry *stav, int oddel_predtym) {
    if (oddel_predtym) {
        if (putchar('\n') == EOF) {
            return 0;
        }
    }

    for (int r = 0; r < VELKOST; r++) {
        for (int s = 0; s < VELKOST; s++) {
            char znak = (stav->stlpce[r] == s) ? 'Q' : '.';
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

static int hladaj_rekurzivne(StavHry *stav, int riadok, Rezim rezim, int *chyba_zapisu) {
    if (stav->zastavit) {
        return 1;
    }

    if (riadok == VELKOST) {
        size_t index_riesenia = stav->pocet_rieseni;
        stav->pocet_rieseni++;

        if (rezim == REZIM_FIRST) {
            if (!vypis_sachovnicu(stav, 0)) {
                *chyba_zapisu = 1;
                return 0;
            }
            stav->zastavit = 1;
        } else if (rezim == REZIM_ALL) {
            if (!vypis_sachovnicu(stav, index_riesenia > 0 ? 1 : 0)) {
                *chyba_zapisu = 1;
                return 0;
            }
        }
        return 1;
    }

    for (int s = 0; s < VELKOST; s++) {
        if (je_bezpecne(stav, riadok, s)) {
            stav->stlpce[riadok] = s;
            if (!hladaj_rekurzivne(stav, riadok + 1, rezim, chyba_zapisu)) {
                return 0;
            }
            stav->stlpce[riadok] = -1;
            if (stav->zastavit) {
                break;
            }
        }
    }

    return 1;
}

static int damy_vyries(Rezim rezim, size_t *pocet_rieseni) {
    if (pocet_rieseni == NULL) {
        return 0;
    }

    StavHry stav;
    for (int i = 0; i < VELKOST; i++) {
        stav.stlpce[i] = -1;
    }
    stav.pocet_rieseni = 0;
    stav.zastavit = 0;

    int chyba_zapisu = 0;
    hladaj_rekurzivne(&stav, 0, rezim, &chyba_zapisu);

    if (chyba_zapisu) {
        return 0;
    }

    if (rezim == REZIM_COUNT || rezim == REZIM_ALL) {
        if (printf("pocet: %zu\n", stav.pocet_rieseni) < 0) {
            return 0;
        }
    }

    *pocet_rieseni = stav.pocet_rieseni;
    return 1;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Chyba: pouzitie: damy [--first | --all | --count]\n");
        return 1;
    }

    Rezim rezim;
    if (strcmp(argv[1], "--first") == 0) {
        rezim = REZIM_FIRST;
    } else if (strcmp(argv[1], "--all") == 0) {
        rezim = REZIM_ALL;
    } else if (strcmp(argv[1], "--count") == 0) {
        rezim = REZIM_COUNT;
    } else {
        fprintf(stderr, "Chyba: neznamy prepinac '%s'. Povolene: --first, --all, --count\n", argv[1]);
        return 1;
    }

    size_t pocet = 0;
    if (!damy_vyries(rezim, &pocet)) {
        fprintf(stderr, "Chyba: zlyhalo spracovanie alebo zapis na vystup.\n");
        return 1;
    }

    return 0;
}