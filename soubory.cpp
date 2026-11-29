#include "Sprava_vydaju_prijmu.h"

void uloz_do_souboru(const char* nazev, const Databaze* db) {
    FILE* f = fopen(nazev, "w");
    if (f == NULL) {
        printf("Chyba pri otevirani souboru!\n");
        return;
    }

    for (int i = 0; i < db->pocet; i++) {
        fprintf(f, "%d %d %.2f %s %s %d %d %d\n",
            db->polozky[i].id,
            db->polozky[i].typ,
            db->polozky[i].castka,
            db->polozky[i].skupina,
            db->polozky[i].popis,
            db->polozky[i].den,
            db->polozky[i].mesic,
            db->polozky[i].rok);
    }

    fclose(f);
}

void nacti_ze_souboru(const char* nazev, Databaze* db) {
    db->pocet = 0;
    FILE* f = fopen(nazev, "r");
    if (f == NULL) {
        return; // Soubor jeste neexistuje
    }

    while (db->pocet < MAX_ZAZNAMU) {
        int i = db->pocet;
        int nacteno = fscanf(f, "%d %d %lf %s %s %d %d %d",
            &db->polozky[i].id,
            &db->polozky[i].typ,
            &db->polozky[i].castka,
            db->polozky[i].skupina,
            db->polozky[i].popis,
            &db->polozky[i].den,
            &db->polozky[i].mesic,
            &db->polozky[i].rok);

        if (nacteno == 8) {
            db->pocet++;
        }
        else {
            break;
        }
    }

    fclose(f);
}