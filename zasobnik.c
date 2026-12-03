#include <stddef.h>
#define KAPACITA 16
/* Zásobník (LIFO - Last In, First Out) s pevnou kapacitou 16 prvkov */
typedef struct {
    int data[KAPACITA];
    size_t pocet;
} Zasobnik;

/* Kruhový rad (FIFO - First In, First Out) s pevnou kapacitou 16 prvkov */
typedef struct {
    int data[KAPACITA];
    size_t zaciatok; /* index prvého prvku na odobratie */
    size_t koniec;   /* index voľného miesta na vloženie */
    size_t pocet;    /* aktuálny počet prvkov v rade */
} Rad;
/* ---------------- ZÁSOBNÍK (LIFO) ---------------- */
void zasobnik_inicializuj(Zasobnik *z) {
    z->pocet = 0;
}

int zasobnik_vloz(Zasobnik *z, int hodnota) {
    if (z->pocet >= KAPACITA) {
        return 0; /* zásobník je plný, nič sa nemení */
    }
    z->data[z->pocet] = hodnota;
    z->pocet++;
    return 1;
}

int zasobnik_odober(Zasobnik *z, int *hodnota) {
    if (z->pocet == 0) {
        return 0; /* zásobník je prázdny, *hodnota sa nemení */
    }
    z->pocet--;
    *hodnota = z->data[z->pocet];
    return 1;
}

size_t zasobnik_pocet(const Zasobnik *z) {
    return z->pocet;
}
/* ---------------- KRUHOVÝ RAD (FIFO) ---------------- */
void rad_inicializuj(Rad *r) {
    r->zaciatok = 0;
    r->koniec = 0;
    r->pocet = 0;
}

int rad_vloz(Rad *r, int hodnota) {
    if (r->pocet >= KAPACITA) {
        return 0; /* rad je plný, nič sa nemení */
    }
    r->data[r->koniec] = hodnota;
    r->koniec = (r->koniec + 1) % KAPACITA; /* kruhový posun na začiatok po 15 */
    r->pocet++;
    return 1;
}

int rad_odober(Rad *r, int *hodnota) {
    if (r->pocet == 0) {
        return 0; /* rad je prázdny, *hodnota sa nemení */
    }
    *hodnota = r->data[r->zaciatok];
    r->zaciatok = (r->zaciatok + 1) % KAPACITA; /* kruhový posun na začiatok po 15 */
    r->pocet--;
    return 1;
}

size_t rad_pocet(const Rad *r) {
    return r->pocet;
}