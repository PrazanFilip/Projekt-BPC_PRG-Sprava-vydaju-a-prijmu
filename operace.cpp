//Zakladni funkce volene pri vstupu do terminalu

#include "Sprava_vydaju_prijmu.h"

//===================================================================================================
//Nova polozka do databaze

void pridej_zaznam(Databaze* db) {
    if (db->pocet >= MAX_ZAZNAMU) {
        printf("Databaze je plna!\n");
        return;
    }

    Zaznam* novy = &db->polozky[db->pocet];

    // Najdeme nejvyssi ID
    int max_id = 0;
    for (int i = 0; i < db->pocet; i++) {
        if (db->polozky[i].id > max_id) {
            max_id = db->polozky[i].id;
        }
    }
    novy->id = max_id + 1;

    printf("Typ (1 = Prijem, 2 = Vydaj): ");
    scanf_s("%d", &novy->typ);

    printf("Castka (Kc): ");
    scanf_s("%lf", &novy->castka);

    printf("Skupina (bez mezer, napr. Potraviny): ");
    scanf("%s", novy->skupina);

    printf("Popis (bez mezer, pouzijte podtrzitko, napr. Nakup_Lidl): ");
    scanf("%s", novy->popis);

    printf("Datum (den mesic rok, napr. 28 11 2026): ");
    scanf_s("%d %d %d", &novy->den, &novy->mesic, &novy->rok);

    db->pocet++;
    printf("Zaznam byl pridan.\n");
}

//===================================================================================================
//Tisk ulozenych zaznamu v databazi

void vypis_zaznamy(const Databaze* db) {
    if (db->pocet == 0) {
        printf("\nZatim nejsou zadne zaznamy.\n");
        return;
    }

    printf("\nID  | Typ    | Castka     | Skupina         | Popis                | Datum\n");
    printf("--------------------------------------------------------------------------------\n");
    for (int i = 0; i < db->pocet; i++) {
        const Zaznam* z = &db->polozky[i];
        printf("%-3d | %-6s | %10.2f | %-15s | %-20s | %02d.%02d.%d\n",
            z->id,
            (z->typ == 1) ? "PRIJEM" : "VYDAJ",
            z->castka,
            z->skupina,
            z->popis,
            z->den, z->mesic, z->rok);
    }
}

//===================================================================================================
//Zmena konkretniho zaznamu podle zadaneho ID

int uprav_zaznam(Databaze* db) {
    vypis_zaznamy(db);
    if (db->pocet == 0) return 0;

    int hledane_id;
    printf("\nZadejte ID zaznamu k uprave: ");
    scanf_s("%d", &hledane_id);

    for (int i = 0; i < db->pocet; i++) {
        if (db->polozky[i].id == hledane_id) {
            Zaznam* z = &db->polozky[i];

            printf("Novy typ (1 = Prijem, 2 = Vydaj): ");
            scanf_s("%d", &z->typ);

            printf("Nova castka: ");
            scanf_s("%lf", &z->castka);

            printf("Nova skupina (bez mezer): ");
            scanf("%s", z->skupina);

            printf("Novy popis (bez mezer): ");
            scanf("%s", z->popis);

            printf("Nove datum (den mesic rok): ");
            scanf_s("%d %d %d", &z->den, &z->mesic, &z->rok);

            printf("Zaznam byl upraven.\n");
            return 1;
        }
    }

    printf("Zaznam nebyl nalezen.\n");
    return 0;
}

//===================================================================================================
//Vymazani konkretniho zaznamu podle ID

int smaz_zaznam(Databaze* db) {
    vypis_zaznamy(db);
    if (db->pocet == 0) return 0;

    int hledane_id;
    printf("\nZadejte ID zaznamu ke smazani: ");
    scanf_s("%d", &hledane_id);

    for (int i = 0; i < db->pocet; i++) {
        if (db->polozky[i].id == hledane_id) {
            for (int j = i; j < db->pocet - 1; j++) {
                db->polozky[j] = db->polozky[j + 1];
            }
            db->pocet--;
            printf("Zaznam byl smazan.\n");
            return 1;
        }
    }

    printf("Zaznam nebyl nalezen.\n");
    return 0;
}

//===================================================================================================
//Prohledavani popisku zaznamu pro shodu se zadanym textem

void vyhledej_dle_popisu(const Databaze* db) {
    char hledany[100];
    printf("Zadejte hledany text (bez mezer): ");
    scanf("%s", hledany);

    printf("\n=== VYSLEDKY VYHLEDAVANI ===\n");
    int nalezeno = 0;
    for (int i = 0; i < db->pocet; i++) {
        const Zaznam* z = &db->polozky[i];
        if (obsahuje_text(z->popis, hledany) == 1) {
            printf("[%d] %s | %.2f Kc | %s | %s (%02d.%02d.%d)\n",
                z->id, (z->typ == 1) ? "PRIJEM" : "VYDAJ",
                z->castka, z->skupina, z->popis, z->den, z->mesic, z->rok);
            nalezeno++;
        }
    }

    if (nalezeno == 0) {
        printf("Nic nebylo nalezeno.\n");
    }
}

//===================================================================================================
//Vypis prijmu - vydaju podle zaznamu v aktualnim: dni, tydnu, mesici

void zobraz_bilanci(const Databaze* db) {
    time_t ted = time(NULL);
    struct tm* dnes = localtime(&ted);

    int akt_den = dnes->tm_mday;
    int akt_mesic = dnes->tm_mon + 1;
    int akt_rok = dnes->tm_year + 1900;
    int akt_tyden = dnes->tm_yday / 7; // Pořadový týden v roce

    double bilance_den = 0;
    double bilance_tyden = 0;
    double bilance_mesic = 0;

    for (int i = 0; i < db->pocet; i++) {
        const Zaznam* z = &db->polozky[i];
        double hodnota = (z->typ == 1) ? z->castka : -z->castka;

        // 1. Aktualni den
        if (z->den == akt_den && z->mesic == akt_mesic && z->rok == akt_rok) {
            bilance_den += hodnota;
        }

        // 2. Aktualni tyden
        struct tm datum_z = { 0 };
        datum_z.tm_mday = z->den;
        datum_z.tm_mon = z->mesic - 1;
        datum_z.tm_year = z->rok - 1900;
        mktime(&datum_z); // Spocita den v roce (tm_yday)
        int tyden_z = datum_z.tm_yday / 7;

        if (z->rok == akt_rok && tyden_z == akt_tyden) {
            bilance_tyden += hodnota;
        }

        // 3. Aktuální měsíc
        if (z->mesic == akt_mesic && z->rok == akt_rok) {
            bilance_mesic += hodnota;
        }
    }

    printf("\n=== BILANCE (%02d.%02d.%d) ===\n", akt_den, akt_mesic, akt_rok);
    printf("Aktualni den:   %+10.2f Kc\n", bilance_den);
    printf("Aktualni tyden: %+10.2f Kc\n", bilance_tyden);
    printf("Aktualni mesic: %+10.2f Kc\n", bilance_mesic);
}

//===================================================================================================
//Vypis filtrovanych zaznamu podle uvedene skupiny

void zobraz_vydaje_dle_skupin(const Databaze* db) {
    char skupiny[100][50];
    double soucty[100] = { 0 };
    int pocet_skupin = 0;

    for (int i = 0; i < db->pocet; i++) {
        const Zaznam* z = &db->polozky[i];
        if (z->typ != 2) continue; // Počítá jen výdaje

        int index = -1;
        for (int j = 0; j < pocet_skupin; j++) {
            if (jsou_stejne(skupiny[j], z->skupina) == 1) {
                index = j;
                break;
            }
        }

        if (index != -1) {
            soucty[index] += z->castka;
        }
        else if (pocet_skupin < 100) {
            zkopiruj_text(skupiny[pocet_skupin], z->skupina);
            soucty[pocet_skupin] = z->castka;
            pocet_skupin++;
        }
    }

    printf("\n=== VYDAJE DLE SKUPIN ===\n");
    if (pocet_skupin == 0) {
        printf("Zadne vydaje k zobrazeni.\n");
        return;
    }

    for (int i = 0; i < pocet_skupin; i++) {
        printf("%-20s : %10.2f Kc\n", skupiny[i], soucty[i]);
    }
}

//===================================================================================================
//Vypis pomeru prijmy - vydaje z mesicu v roce

void zobraz_porovnani_mesicu(const Databaze* db) {
    time_t ted = time(NULL);
    int akt_rok = localtime(&ted)->tm_year + 1900;

    double prijmy[13] = { 0 };
    double vydaje[13] = { 0 };

    for (int i = 0; i < db->pocet; i++) {
        const Zaznam* z = &db->polozky[i];
        if (z->rok == akt_rok && z->mesic >= 1 && z->mesic <= 12) {
            if (z->typ == 1) prijmy[z->mesic] += z->castka;
            else vydaje[z->mesic] += z->castka;
        }
    }

    printf("\n=== POROVNANI MESICU (%d) ===\n", akt_rok);
    printf("Mesic | Prijmy     | Vydaje     | Bilance    | Stav rozpoctu\n");
    printf("---------------------------------------------------------------\n");

    int pocet_rustu = 0;
    double predchozi_vydaje = -1;

    for (int m = 1; m <= 12; m++) {
        if (prijmy[m] == 0 && vydaje[m] == 0) continue;

        double bilance = prijmy[m] - vydaje[m];
        printf("  %02d  | %10.2f | %10.2f | %+10.2f | %s\n",
            m, prijmy[m], vydaje[m], bilance,
            (bilance >= 0) ? "Vyrovnany" : "SCHODEK!");

        if (predchozi_vydaje != -1) {
            if (vydaje[m] > predchozi_vydaje) pocet_rustu++;
            else pocet_rustu = 0;
        }
        predchozi_vydaje = vydaje[m];
    }

    if (pocet_rustu >= 2) {
        printf("\nUPOZORNENI: Vydaje se zvysuji nekolik mesicu po sobe!\n");
    }
    else {
        printf("\nTrend vydaju je stabilni.\n");
    }
}