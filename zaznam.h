#pragma once

#ifndef ZAZNAM_H
#define ZAZNAM_H

#define MAX_ZAZNAMU 1000

struct Zaznam {
    int id;             // Poradi v ulozenem souboru
    int typ;            // 1 = Prijem, 2 = Vydaj
    double castka;
    char skupina[50];   // napr. Potraviny, Najem, Vyplata
    char popis[100];    // napr. Nakup v obchode
    int den;
    int mesic;
    int rok;
};

// Forma ukladani záznamu, pristup pres ukazatel
struct Databaze {
    Zaznam polozky[MAX_ZAZNAMU];
    int pocet;
};

#endif