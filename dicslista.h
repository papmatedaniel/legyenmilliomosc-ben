#ifndef DICSLISTA_H
#define DICSLISTA_H

#include "elemek.h"

int ido_masodperc_konverter(const char ido[]);
DicsosegLista *dicsoseglista_beolvas(int *darab);
void dicsoseglista_rendez(DicsosegLista *lista, int darab);
void dicsoseglista_mentes(DicsosegLista elem);
void dicsoseglista_kiirat(const DicsosegLista *lista, int darab);

#endif