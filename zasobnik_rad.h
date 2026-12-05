#ifndef ZASOBNIK_RAD_H
#define ZASOBNIK_RAD_H

#include <stddef.h>

#define KAPACITA 16

typedef struct {
    int data[KAPACITA];
    size_t pocet;
} Zasobnik;

typedef struct {
    int data[KAPACITA];
    size_t zaciatok;
    size_t koniec;
    size_t pocet;
} Rad;

void zasobnik_inicializuj(Zasobnik *z);
int zasobnik_vloz(Zasobnik *z, int hodnota);
int zasobnik_odober(Zasobnik *z, int *hodnota);
size_t zasobnik_pocet(const Zasobnik *z);

void rad_inicializuj(Rad *r);
int rad_vloz(Rad *r, int hodnota);
int rad_odober(Rad *r, int *hodnota);
size_t rad_pocet(const Rad *r);

#endif