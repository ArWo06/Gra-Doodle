#pragma once
#include <memory>
#include "Platforma.h"
#include "Rodzaj_platformy.h"
#include "Wektor.h"

class Fabryka_platform
{
public:
    Fabryka_platform() = delete;

    // zwraca nullptr dla nieznanego rodzaju
    static std::unique_ptr<Platforma> utworz(Rodzaj_platformy rodzaj, Wektor pozycja,
                                             float szerokosc, float wysokosc);
};