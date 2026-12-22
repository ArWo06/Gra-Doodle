#pragma once
#include "Wektor.h"
#include "Stan_sterowania.h"
#include <iosfwd>

class Gracz {
    private:
        Wektor pozycja_;
        Wektor predkosc_;
        float szerokosc_gracza_;
        float wysokosc_gracza_;
        float predkosc_skoku_;
        Wektor poprzednia_pozycja_;
    public:
       Gracz(Wektor pozycja, Wektor predkosc, float szer_gr, float wys_gr, float pr_skok);

       void aktualizuj(float dt, const stan_sterowania& sterowanie);
       void odbij(float mnoznik = 1.f);

       Wektor pozycja() const;
       Wektor predkosc() const;
       float szerokosc() const;
       float wysokosc() const;
       Wektor poprzednia_pozycja() const;

       void zawin_poziomo(float szerokosc_ekranu);
        
       void zapisz(std::ostream& wyjscie) const;
        bool wczytaj(std::istream& wejscie);

    };

