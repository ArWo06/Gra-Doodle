#pragma once
#include "Platforma.h"

class Platforma_sprezyna : public Platforma {
    public:
        Platforma_sprezyna(Wektor pozycja, float szerokosc, float wysokosc);

        void reakcja_na_ladowanie(Gracz& gracz) override;
        Rodzaj_platformy rodzaj() const override;
};