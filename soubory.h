#pragma once

#ifndef SOUBORY_H
#define SOUBORY_H

#include "zaznam.h"

void uloz_do_souboru(const char* nazev, const Databaze* db);
void nacti_ze_souboru(const char* nazev, Databaze* db);

#endif