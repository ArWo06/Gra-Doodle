#include "Platforma.h"
#include "Gracz.h"

Platforma::Platforma(Wektor pozycja, float szerokosc, float wysokosc):
    pozycja_(pozycja), szerokosc_(szerokosc), wysokosc_(wysokosc) {}

Wektor Platforma::pozycja() const { return pozycja_; }
float Platforma::szerokosc() const { return szerokosc_; }
float Platforma::wysokosc() const { return wysokosc_; }

void Platforma::reakcja_na_ladowanie(Gracz& gracz){
    gracz.odbij();
}