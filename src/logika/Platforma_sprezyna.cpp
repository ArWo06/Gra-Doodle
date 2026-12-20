#include "Platforma_sprezyna.h"
#include "Gracz.h"
#include "stale.h"

Platforma_sprezyna::Platforma_sprezyna(Wektor pozycja, float szerokosc, float wysokosc)
    : Platforma(pozycja, szerokosc, wysokosc) {}

void Platforma_sprezyna::reakcja_na_ladowanie(Gracz& gracz){
    gracz.odbij(mnoznik_sprezyny);
}

Rodzaj_platformy Platforma_sprezyna::rodzaj() const {
    return Rodzaj_platformy::sprezyna;
}