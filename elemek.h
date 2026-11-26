#ifndef ELEMEK_H
#define ELEMEK_H

typedef struct
{
    int nehezseg;
    char kerdes[256];
    char a[128];
    char b[128];
    char c[128];
    char d[128];
    char valasz[16];
    char kategoria[64];
} Elem;

typedef struct
{
    char jatekos_nev[64];
    int nyeremeny;
    char ido[16];
} DicsosegLista;

Elem elem_letrehoz(char sor[]);
DicsosegLista dicsoseglista_letrehoz(char sor[]);

#endif