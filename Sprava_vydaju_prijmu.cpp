// Sprava_vydaju_prijmu.cpp: Definuje vstupní bod pro aplikaci.

#include "Sprava_vydaju_prijmu.h"

using namespace std;

#define NAZEV_SOUBORU "zaznamy.txt"

int main() {
    Databaze db;
    nacti_ze_souboru(NAZEV_SOUBORU, &db);

    int volba = -1;
    while (volba != 0) {
        printf("\n====================================\n");
        printf("      SPRAVA VYDAJU A PRIJMU\n");
        printf("====================================\n");
        printf("1. Pridat zaznam\n");
        printf("2. Vypsat vsechny zaznamy\n");
        printf("3. Upravit zaznam\n");
        printf("4. Smazat zaznam\n");
        printf("5. Bilance (den / tyden / mesic)\n");
        printf("6. Vydaje podle skupin\n");
        printf("7. Porovnani mesicu a trend\n");
        printf("8. Vyhledat podle popisu\n");
        printf("0. Konec\n");
        printf("------------------------------------\n");
        printf("Vase volba: ");

        // Vyreseni chyby pri zadani charakteru mimo cisla
        if (scanf("%d", &volba) != 1) {
             printf("Chyba: Musite zadat cislo!\n");

             while (getchar() != '\n');

             volba = -1; 
             continue;   
        }
        
        switch (volba) {
        case 1:
            pridej_zaznam(&db);
            uloz_do_souboru(NAZEV_SOUBORU, &db);
            break;
        case 2:
            vypis_zaznamy(&db);
            break;
        case 3:
            if (uprav_zaznam(&db) == 1) {
                uloz_do_souboru(NAZEV_SOUBORU, &db);
            }
            break;
        case 4:
            if (smaz_zaznam(&db) == 1) {
                uloz_do_souboru(NAZEV_SOUBORU, &db);
            }
            break;
        case 5:
            zobraz_bilanci(&db);
            break;
        case 6:
            zobraz_vydaje_dle_skupin(&db);
            break;
        case 7:
            zobraz_porovnani_mesicu(&db);
            break;
        case 8:
            vyhledej_dle_popisu(&db);
            break;
        case 0:
            printf("Ukoncuji program...\n");
            break;
        default:
            printf("Neplatna volba!\n");
        }
    }

    return 0;
}
