#include "Platforma_krucha.h"
#include "Gracz.h"

Platforma_krucha::Platforma_krucha(Wektor pozycja, float szerokosc, float wysokosc)
    : Platforma(pozycja, szerokosc, wysokosc), zlamana_(false) {}

void Platforma_krucha::reakcja_na_ladowanie(Gracz& gracz){
    gracz.odbij();
    zlamana_ = true;
}

Rodzaj_platformy Platforma_krucha::rodzaj() const {
    return Rodzaj_platformy::krucha;
}

bool Platforma_krucha::czy_aktywna() const {
    return !zlamana_;
}