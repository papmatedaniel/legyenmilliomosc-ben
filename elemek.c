#include "elemek.h"
#include "debugmalloc.h"
#include <stdlib.h>
#include <string.h>

static void ujsor_levag(char szoveg[])
{
    int hossz = (int)strlen(szoveg);
    while (hossz > 0 && (szoveg[hossz - 1] == '\n' || szoveg[hossz - 1] == '\r'))
    {
        szoveg[hossz - 1] = '\0';
        hossz--;
    }
}

Elem elem_letrehoz(char sor[])
{
    Elem e = {0};
    ujsor_levag(sor);

    char *darab = strtok(sor, ",");
    if (darab != NULL)
        e.nehezseg = atoi(darab);

    darab = strtok(NULL, ",");
    if (darab != NULL)
        strncpy(e.kerdes, darab, sizeof(e.kerdes) - 1);

    darab = strtok(NULL, ",");
    if (darab != NULL)
        strncpy(e.a, darab, sizeof(e.a) - 1);

    darab = strtok(NULL, ",");
    if (darab != NULL)
        strncpy(e.b, darab, sizeof(e.b) - 1);

    darab = strtok(NULL, ",");
    if (darab != NULL)
        strncpy(e.c, darab, sizeof(e.c) - 1);

    darab = strtok(NULL, ",");
    if (darab != NULL)
        strncpy(e.d, darab, sizeof(e.d) - 1);

    darab = strtok(NULL, ",");
    if (darab != NULL)
        strncpy(e.valasz, darab, sizeof(e.valasz) - 1);

    darab = strtok(NULL, ",");
    if (darab != NULL)
        strncpy(e.kategoria, darab, sizeof(e.kategoria) - 1);

    return e;
}

DicsosegLista dicsoseglista_letrehoz(char sor[])
{
    DicsosegLista d = {0};
    ujsor_levag(sor);

    char *darab = strtok(sor, ",");
    if (darab != NULL)
        strncpy(d.jatekos_nev, darab, sizeof(d.jatekos_nev) - 1);

    darab = strtok(NULL, ",");
    if (darab != NULL)
        d.nyeremeny = atoi(darab);

    darab = strtok(NULL, ",");
    if (darab != NULL)
        strncpy(d.ido, darab, sizeof(d.ido) - 1);

    return d;
}