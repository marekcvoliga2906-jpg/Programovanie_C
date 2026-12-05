#include "zasobnik_rad.h"

void zasobnik_inicializuj(Zasobnik *z) {
    z->pocet = 0;
}

int zasobnik_vloz(Zasobnik *z, int hodnota) {
    if (z->pocet >= KAPACITA) {
        return 0;
    }
    z->data[z->pocet] = hodnota;
    z->pocet++;
    return 1;
}

int zasobnik_odober(Zasobnik *z, int *hodnota) {
    if (z->pocet == 0) {
        return 0;
    }
    z->pocet--;
    *hodnota = z->data[z->pocet];
    return 1;
}

size_t zasobnik_pocet(const Zasobnik *z) {
    return z->pocet;
}

void rad_inicializuj(Rad *r) {
    r->zaciatok = 0;
    r->koniec = 0;
    r->pocet = 0;
}

int rad_vloz(Rad *r, int hodnota) {
    if (r->pocet >= KAPACITA) {
        return 0;
    }
    r->data[r->koniec] = hodnota;
    r->koniec = (r->koniec + 1) % KAPACITA;
    r->pocet++;
    return 1;
}

int rad_odober(Rad *r, int *hodnota) {
    if (r->pocet == 0) {
        return 0;
    }
    *hodnota = r->data[r->zaciatok];
    r->zaciatok = (r->zaciatok + 1) % KAPACITA;
    r->pocet--;
    return 1;
}

size_t rad_pocet(const Rad *r) {
    return r->pocet;
}