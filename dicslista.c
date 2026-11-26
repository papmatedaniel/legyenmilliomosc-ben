#include "dicslista.h"
#include "debugmalloc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int ido_masodperc_konverter(const char ido[])
{
    int perc = 0;
    int masodperc = 0;
    if (sscanf(ido, "%d:%d", &perc, &masodperc) == 2)
    {
        return perc * 60 + masodperc;
    }
    return 0;
}

DicsosegLista *dicsoseglista_beolvas(int *darab)
{
    *darab = 0;
    FILE *file = fopen("dicsoseglista.csv", "r");
    if (file == NULL)
    {
        return NULL;
    }

    int kapacitas = 10;
    DicsosegLista *lista = (DicsosegLista *)malloc(kapacitas * sizeof(DicsosegLista));
    if (lista == NULL)
    {
        fclose(file);
        return NULL;
    }

    char sor[256];
    while (fgets(sor, sizeof(sor), file) != NULL)
    {
        if (strlen(sor) > 2)
        {
            if (*darab >= kapacitas)
            {
                kapacitas *= 2;
                DicsosegLista *uj = (DicsosegLista *)realloc(lista, kapacitas * sizeof(DicsosegLista));
                if (uj == NULL)
                {
                    free(lista);
                    fclose(file);
                    *darab = 0;
                    return NULL;
                }
                lista = uj;
            }
            lista[*darab] = dicsoseglista_letrehoz(sor);
            (*darab)++;
        }
    }

    fclose(file);
    return lista;
}

void dicsoseglista_rendez(DicsosegLista *lista, int darab)
{
    for (int i = 0; i < darab - 1; i++)
    {
        for (int j = i + 1; j < darab; j++)
        {
            int csere = 0;

            if (lista[i].nyeremeny < lista[j].nyeremeny)
            {
                csere = 1;
            }
            else if (lista[i].nyeremeny == lista[j].nyeremeny)
            {
                if (ido_masodperc_konverter(lista[i].ido) > ido_masodperc_konverter(lista[j].ido))
                {
                    csere = 1;
                }
            }

            if (csere == 1)
            {
                DicsosegLista temp = lista[i];
                lista[i] = lista[j];
                lista[j] = temp;
            }
        }
    }
}

void dicsoseglista_mentes(DicsosegLista elem)
{
    FILE *file = fopen("dicsoseglista.csv", "a");
    if (file == NULL)
    {
        printf("Nem található a dicsoseglista.csv !\n");
        return;
    }

    fprintf(file, "%s,%d,%s\n", elem.jatekos_nev, elem.nyeremeny, elem.ido);
    fclose(file);
}

void dicsoseglista_kiirat(const DicsosegLista *lista, int darab)
{
    printf("              DICSŐSÉGLISTA\n");

    if (lista == NULL || darab == 0)
    {
        printf("Még nincs mentett eredmény.\n");
    }
    else
    {
        for (int i = 0; i < darab; i++)
        {
            printf("%d. %s - %d Ft (%s)\n", i + 1, lista[i].jatekos_nev, lista[i].nyeremeny, lista[i].ido);
        }
    }

    printf("\n");
}