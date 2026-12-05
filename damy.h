#ifndef DAMY_H
#define DAMY_H

#include <stddef.h>

#define VELKOST 8

typedef int (*DamySpracujRiesenie)(const int stlpce[VELKOST], size_t index_riesenia, void *kontext);

int damy_hladaj(DamySpracujRiesenie spracuj, void *kontext, size_t *pocet_rieseni);

#endif