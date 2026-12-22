#include "Platforma.h"
#include "Gracz.h"
#include <ostream>

Platforma::Platforma(Wektor pozycja, float szerokosc, float wysokosc):
    pozycja_(pozycja), szerokosc_(szerokosc), wysokosc_(wysokosc) {}




Wektor Platforma::pozycja() const { return pozycja_; }
float Platforma::szerokosc() const { return szerokosc_; }
float Platforma::wysokosc() const { return wysokosc_; }

Rodzaj_platformy Platforma::rodzaj() const {return Rodzaj_platformy::zwykla;}
bool Platforma::czy_aktywna() const {return true;}

void Platforma::reakcja_na_ladowanie(Gracz& gracz){
    gracz.odbij();
}

void Platforma::zapisz(std::ostream& wyjscie) const{
    wyjscie << static_cast<int>(rodzaj()) << ' '
            << pozycja_.x << ' ' << pozycja_.y << ' '
            << szerokosc_ << ' ' << wysokosc_ << '\n';
}