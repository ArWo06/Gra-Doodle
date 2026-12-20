#pragma once
#include "Platforma.h"

class Platforma_krucha : public Platforma {
    private:
        bool zlamana_;

    public:
        Platforma_krucha(Wektor pozycja, float szerokosc, float wysokosc);

        void reakcja_na_ladowanie(Gracz& gracz) override;
        Rodzaj_platformy rodzaj() const override;
        bool czy_aktywna() const override;
};