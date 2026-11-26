#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#include "debugmalloc.h"
#include "elemek.h"
#include "dicslista.h"
#include "segitseg.h"

int nyeremenyek[16] = {
    0, 5000, 10000, 25000, 50000, 100000, 200000, 300000,
    500000, 800000, 1500000, 3000000, 5000000, 10000000, 20000000, 40000000};

typedef struct
{
    Elem *szintek[15];
    int db[15];
    int kapacitas[15];
} KerdesTarolo;

typedef struct
{
    int nyeremeny;
    char ido[16];
} JatekEredmeny;

void clear(void)
{
    system("cls || clear");
}

void sor_beolvas(char puffer[], int meret)
{
    if (fgets(puffer, meret, stdin) == NULL)
    {
        puffer[0] = '\0';
        return;
    }

    if (strchr(puffer, '\n') == NULL)
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }

    int hossz = (int)strlen(puffer);
    while (hossz > 0 && (puffer[hossz - 1] == '\n' || puffer[hossz - 1] == '\r'))
    {
        puffer[hossz - 1] = '\0';
        hossz--;
    }
}

void enterre_var(void)
{
    char kuka[16];
    printf("\nNyomj Entert a folytatáshoz");
    sor_beolvas(kuka, sizeof(kuka));
}

int egesz_beolvas(const char *uzenet, int min, int max)
{
    char puffer[64];
    int szam;
    char extra;

    while (1)
    {
        printf("%s", uzenet);
        sor_beolvas(puffer, sizeof(puffer));

        if (sscanf(puffer, "%d %c", &szam, &extra) == 1 && szam >= min && szam <= max)
        {
            return szam;
        }
        printf("Hibás bemenet! Kérlek %d és %d közötti számot adj meg.\n", min, max);
    }
}

char valasz_beolvas(int felezo_engedelyezett)
{
    char puffer[64];

    while (1)
    {
        if (felezo_engedelyezett)
        {
            printf("Add meg a valaszodat (A, B, C, D), (F - felező) vagy (M - megállas): ");
        }
        else
        {
            printf("Válasz a két opció közöl (A, B, C, D) vagy (M - megállás): ");
        }

        sor_beolvas(puffer, sizeof(puffer));

        if (strlen(puffer) == 1)
        {
            char c = (char)toupper((unsigned char)puffer[0]);
            if (c == 'A' || c == 'B' || c == 'C' || c == 'D' || c == 'M')
            {
                return c;
            }
            if (felezo_engedelyezett && c == 'F')
            {
                return c;
            }
        }
        printf("Érvénytelen válasz! Csak a megadott betűk közül válassz.\n");
    }
}

void nev_beolvas(char nev[], int meret)
{
    while (1)
    {
        printf("Add meg a neved: ");
        sor_beolvas(nev, meret);

        if (strlen(nev) == 0)
        {
            printf("A név nem lehet üres!\n");
        }
        else if (strchr(nev, ',') != NULL)
        {
            printf("A név nem tartalmazhat vesszőt!\n");
        }
        else
        {
            return;
        }
    }
}

void kerdes_tarolo_felszabadit(KerdesTarolo *tarolo)
{
    if (tarolo == NULL)
        return;
    for (int i = 0; i < 15; i++)
    {
        free(tarolo->szintek[i]);
    }
    free(tarolo);
}

KerdesTarolo *beolvas(void)
{
    FILE *file = fopen("loim.csv", "r");
    if (file == NULL)
    {
        printf("Hiba: Nem található a loim.csv fajl!\n");
        return NULL;
    }

    KerdesTarolo *tarolo = (KerdesTarolo *)malloc(sizeof(KerdesTarolo));
    if (tarolo == NULL)
    {
        fclose(file);
        return NULL;
    }

    for (int i = 0; i < 15; i++)
    {
        tarolo->db[i] = 0;
        tarolo->kapacitas[i] = 10;
        tarolo->szintek[i] = (Elem *)malloc(tarolo->kapacitas[i] * sizeof(Elem));
        if (tarolo->szintek[i] == NULL)
        {
            for (int j = 0; j < i; j++)
            {
                free(tarolo->szintek[j]);
            }
            free(tarolo);
            fclose(file);
            return NULL;
        }
    }

    char sor[1024];
    if (fgets(sor, sizeof(sor), file) == NULL)
    {
        fclose(file);
        return tarolo;
    }

    while (fgets(sor, sizeof(sor), file) != NULL)
    {
        if (strlen(sor) > 2)
        {
            Elem e = elem_letrehoz(sor);
            int idx = e.nehezseg - 1;

            if (idx >= 0 && idx < 15)
            {
                if (tarolo->db[idx] >= tarolo->kapacitas[idx])
                {
                    tarolo->kapacitas[idx] *= 2;
                    Elem *uj = (Elem *)realloc(tarolo->szintek[idx], tarolo->kapacitas[idx] * sizeof(Elem));
                    if (uj == NULL)
                    {
                        kerdes_tarolo_felszabadit(tarolo);
                        fclose(file);
                        return NULL;
                    }
                    tarolo->szintek[idx] = uj;
                }
                tarolo->szintek[idx][tarolo->db[idx]] = e;
                tarolo->db[idx]++;
            }
        }
    }

    fclose(file);
    return tarolo;
}

Elem *kerdes_general(const KerdesTarolo *tarolo, int kezdo_szint, int *generalt_db)
{
    int max_db = 15 - (kezdo_szint - 1);
    Elem *jatek_kerdesek = (Elem *)malloc(max_db * sizeof(Elem));
    if (jatek_kerdesek == NULL)
    {
        *generalt_db = 0;
        return NULL;
    }

    *generalt_db = 0;
    for (int i = kezdo_szint - 1; i < 15; i++)
    {
        if (tarolo->db[i] > 0)
        {
            int vel = rand() % tarolo->db[i];
            jatek_kerdesek[*generalt_db] = tarolo->szintek[i][vel];
            (*generalt_db)++;
        }
    }
    return jatek_kerdesek;
}

JatekEredmeny jatekmenet(const Elem *lista, int db)
{
    time_t start_ido = time(NULL);
    int utolso_nehezseg = 0;
    JatekEredmeny eredmeny = {0, "0:00"};
    int felezo_hasznalva = 0;

    for (int i = 0; i < db; i++)
    {
        utolso_nehezseg = lista[i].nehezseg;

        printf("\n %d. KÉRDES | TTT: %d Ft \n", utolso_nehezseg, nyeremenyek[utolso_nehezseg]);
        printf("Kategória: %s\n", lista[i].kategoria);
        printf("Kérdés: %s\n\n", lista[i].kerdes);
        printf("\ta) %s\n", lista[i].a);
        printf("\tb) %s\n", lista[i].b);
        printf("\tc) %s\n", lista[i].c);
        printf("\td) %s\n\n", lista[i].d);

        char valasz_betu = valasz_beolvas(!felezo_hasznalva);
        char jo_betu = (char)toupper((unsigned char)lista[i].valasz[0]);

        int eltelt = (int)(time(NULL) - start_ido);
        snprintf(eredmeny.ido, sizeof(eredmeny.ido), "%d:%02d", eltelt / 60, eltelt % 60);

        if (valasz_betu == 'M')
        {
            eredmeny.nyeremeny = nyeremenyek[utolso_nehezseg - 1];
            return eredmeny;
        }

        if (valasz_betu == 'F')
        {
            felezo_hasznalva = 1;
            FelezoEredmeny f = felezo(jo_betu);
            printf("\tKét lehetséges opció: %c - %c\n", toupper(f.elso), toupper(f.masodik));
            valasz_betu = valasz_beolvas(0);

            if (valasz_betu == 'M')
            {
                eredmeny.nyeremeny = nyeremenyek[utolso_nehezseg - 1];
                return eredmeny;
            }
        }

        if (valasz_betu != jo_betu)
        {
            int merfoldko = ((utolso_nehezseg - 1) / 5) * 5;
            eredmeny.nyeremeny = nyeremenyek[merfoldko];
            return eredmeny;
        }

        if (utolso_nehezseg != 15)
        {
            printf("\nHelyes válasz! Jön a következő\n");
        }
    }

    clear();
    printf("Gratulálok, nyertél!\n");
    int eltelt = (int)(time(NULL) - start_ido);
    snprintf(eredmeny.ido, sizeof(eredmeny.ido), "%d:%02d", eltelt / 60, eltelt % 60);
    eredmeny.nyeremeny = nyeremenyek[utolso_nehezseg];

    return eredmeny;
}

int fomenu(void)
{
    printf("LEGYEN ÖN IS MILLIOMOS\n");
    printf("1. Játék indítása\n");
    printf("2. Dicsőséglista\n");
    printf("3. Kilépes\n\n");
    return egesz_beolvas("Választás: ", 1, 3);
}

int jatektipus(void)
{
    printf("JÁTÉKMÓD KIVÁLASZTÁSA\n");
    printf("1. Normál játékmód\n");
    printf("2. Egyedi nehézség\n");
    printf("3. Vissza a főmenübe\n\n");
    return egesz_beolvas("Választás: ", 1, 3);
}

void jatek(void)
{
    while (1)
    {
        clear();
        int valasz = fomenu();

        if (valasz == 3)
        {
            clear();
            printf("Köszönjük a játékot!\n");
            break;
        }

        if (valasz == 2)
        {
            clear();
            int db = 0;
            DicsosegLista *dlista = dicsoseglista_beolvas(&db);
            if (dlista != NULL)
            {
                dicsoseglista_rendez(dlista, db);
            }
            dicsoseglista_kiirat(dlista, db);
            free(dlista);

            enterre_var();
        }

        if (valasz == 1)
        {
            clear();
            int tipus = jatektipus();

            if (tipus == 3)
            {
                continue;
            }

            KerdesTarolo *osszes_kerdes = beolvas();
            if (osszes_kerdes == NULL)
            {
                enterre_var();
                continue;
            }

            if (tipus == 1)
            {
                char nev[64];
                nev_beolvas(nev, sizeof(nev));

                int db = 0;
                Elem *kerdesek = kerdes_general(osszes_kerdes, 1, &db);
                if (kerdesek != NULL)
                {
                    JatekEredmeny eredmeny = jatekmenet(kerdesek, db);
                    printf("\nJatek vege! Nyeremeny: %d Ft | Ido: %s\n", eredmeny.nyeremeny, eredmeny.ido);

                    DicsosegLista uj;
                    strcpy(uj.jatekos_nev, nev);
                    uj.nyeremeny = eredmeny.nyeremeny;
                    strcpy(uj.ido, eredmeny.ido);
                    dicsoseglista_mentes(uj);

                    free(kerdesek);
                }
                enterre_var();
            }
            else if (tipus == 2)
            {
                int szint = egesz_beolvas("\nAdd meg a kezdőszintet (1-15): ", 1, 15);

                int db = 0;
                Elem *kerdesek = kerdes_general(osszes_kerdes, szint, &db);
                if (kerdesek != NULL)
                {
                    JatekEredmeny eredmeny = jatekmenet(kerdesek, db);
                    printf("\nJáték vége! Nyeremény: %d Ft | Idő: %s\n", eredmeny.nyeremeny, eredmeny.ido);

                    free(kerdesek);
                }
                enterre_var();
            }

            kerdes_tarolo_felszabadit(osszes_kerdes);
        }
    }
}

int main(void)
{
    srand((unsigned int)time(NULL));
    jatek();
    return 0;
}