#pragma once
#include "Platforma.h"
#include <random>
#include <vector>
#include <memory>
#include "Wektor.h"
#include <iosfwd>
using Lista_platform = std::vector<std::unique_ptr<Platforma>>;

class Generator_platform
{
private:
    float szerokosc_ekranu_;
    float szerokosc_platformy_;
    float wysokosc_platformy_;
    float min_odstep_pionowy_;
    float maks_odstep_pionowy_;
    float zasieg_poziomy_;
    float ostatnie_x_;
    float ostatnie_y_;
    std::mt19937 los_;

    float losuj(float minimum, float maksimum);

public:
    Generator_platform(float szerokosc_ekranu,
                       float szerokosc_platformy,
                       float wysokosc_platformy,
                       float predkosc_skoku,
                       Wektor pozycja_startowa,
                       unsigned int ziarno);

    std::vector<std::unique_ptr<Platforma>> generuj(float do_y);
    void zapisz(std::ostream& wyjscie) const;
    bool wczytaj(std::istream& wejscie);


};