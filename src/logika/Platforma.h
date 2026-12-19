#pragma once
#include "Wektor.h"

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

        Wektor pozycja() const;
        float szerokosc() const;
        float wysokosc() const;
};