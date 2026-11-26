#include "segitseg.h"
#include "debugmalloc.h"
#include <stdlib.h>
#include <ctype.h>

FelezoEredmeny felezo(char jo_valasz)
{
    jo_valasz = (char)tolower((unsigned char)jo_valasz);
    char valaszok[4] = {'a', 'b', 'c', 'd'};
    char helytelen[3];
    int db = 0;

    for (int i = 0; i < 4; i++)
    {
        if (valaszok[i] != jo_valasz)
        {
            helytelen[db] = valaszok[i];
            db++;
        }
    }

    char veletlen_rossz = helytelen[rand() % 3];
    FelezoEredmeny eredmeny;

    if (rand() % 2 == 0)
    {
        eredmeny.elso = jo_valasz;
        eredmeny.masodik = veletlen_rossz;
    }
    else
    {
        eredmeny.elso = veletlen_rossz;
        eredmeny.masodik = jo_valasz;
    }

    return eredmeny;
}