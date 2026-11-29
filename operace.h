#pragma once

#ifndef OPERACE_H
#define OPERACE_H

#include "zaznam.h"

void pridej_zaznam(Databaze* db);
void vypis_zaznamy(const Databaze* db);
int uprav_zaznam(Databaze* db);
int smaz_zaznam(Databaze* db);
void vyhledej_dle_popisu(const Databaze* db);
void zobraz_bilanci(const Databaze* db);
void zobraz_vydaje_dle_skupin(const Databaze* db);
void zobraz_porovnani_mesicu(const Databaze* db);

#endif