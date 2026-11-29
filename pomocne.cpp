#include "Sprava_vydaju_prijmu.h"

// Kopiruje text ze zdroje do cile
void zkopiruj_text(char* cil, const char* zdroj) {
    int i = 0;
    while (zdroj[i] != '\0') {
        cil[i] = zdroj[i];
        i++;
    }
    cil[i] = '\0';
}

// Vraci pravdivostni hodnotu identity dvou textu
int jsou_stejne(const char* text1, const char* text2) {
    int i = 0;
    while (text1[i] != '\0' && text2[i] != '\0') {
        if (text1[i] != text2[i]) {
            return 0;
        }
        i++;
    }
    if (text1[i] == '\0' && text2[i] == '\0') {
        return 1;
    }
    return 0;
}

// Hledani obsazeni jednoho textu v druhem delsim
int obsahuje_text(const char* text, const char* hledany) {
    for (int i = 0; text[i] != '\0'; i++) {
        int j = 0;
        while (hledany[j] != '\0' && text[i + j] == hledany[j]) {
            j++;
        }
        if (hledany[j] == '\0') {
            return 1;
        }
    }
    return 0;
}