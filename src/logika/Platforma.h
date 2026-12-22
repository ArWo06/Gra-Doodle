#pragma once
#include "Wektor.h"
#include "Rodzaj_platformy.h"
#include <iosfwd>

class Gracz;

class Platforma {
    private:
        Wektor pozycja_;
        float szerokosc_;
        float wysokosc_;
        
    public:
        Platforma(Wektor pozycja, float szerokosc, float wysokosc);
        virtual ~Platforma() = default;

        virtual void reakcja_na_ladowanie(Gracz& gracz);
        virtual Rodzaj_platformy rodzaj() const;
        virtual bool czy_aktywna() const;
        
        Wektor pozycja() const;
        float szerokosc() const;
        float wysokosc() const;
        void zapisz(std::ostream& wyjscie) const; 
};