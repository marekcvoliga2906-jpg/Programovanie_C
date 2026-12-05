#include "damy.h"

static int je_bezpecne(const int stlpce[VELKOST], int riadok, int stlpec) {
    for (int r = 0; r < riadok; r++) {
        int s = stlpce[r];
        if (s == stlpec) {
            return 0; /* konflikt v stĺpci */
        }

        int dr = riadok - r;
        int ds = stlpec - s;
        if (ds < 0) {
            ds = -ds;
        }
        if (dr == ds) {
            return 0; /* konflikt na diagonále */
        }
    }
    return 1;
}

static int hladaj_rekurzivne(
    int stlpce[VELKOST],
    int riadok,
    DamySpracujRiesenie spracuj,
    void *kontext,
    size_t *pocet_rieseni,
    int *zastavit
) {
    if (*zastavit) {
        return 1;
    }

    if (riadok == VELKOST) {
        size_t index = *pocet_rieseni;
        (*pocet_rieseni)++;

        if (spracuj != NULL) {
            if (!spracuj(stlpce, index, kontext)) {
                *zastavit = 1;
            }
        }
        return 1;
    }

    for (int s = 0; s < VELKOST; s++) {
        if (je_bezpecne(stlpce, riadok, s)) {
            stlpce[riadok] = s;
            hladaj_rekurzivne(stlpce, riadok + 1, spracuj, kontext, pocet_rieseni, zastavit);
            stlpce[riadok] = -1; /* obnova stavu pri návrate z rekurzie */

            if (*zastavit) {
                break;
            }
        }
    }

    return 1;
}

int damy_hladaj(DamySpracujRiesenie spracuj, void *kontext, size_t *pocet_rieseni) {
    if (pocet_rieseni == NULL) {
        return 0;
    }

    int stlpce[VELKOST];
    for (int i = 0; i < VELKOST; i++) {
        stlpce[i] = -1;
    }

    size_t pocet = 0;
    int zastavit = 0;

    hladaj_rekurzivne(stlpce, 0, spracuj, kontext, &pocet, &zastavit);
    *pocet_rieseni = pocet;
    return 1;
}