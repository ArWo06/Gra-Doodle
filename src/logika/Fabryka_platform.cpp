#include "Fabryka_platform.h"
#include "Platforma_sprezyna.h"
#include "Platforma_krucha.h"

std::unique_ptr<Platforma> Fabryka_platform::utworz(Rodzaj_platformy rodzaj, Wektor pozycja,
                                                    float szerokosc, float wysokosc){
    switch (rodzaj){
        case Rodzaj_platformy::zwykla:
            return std::make_unique<Platforma>(pozycja, szerokosc, wysokosc);
        case Rodzaj_platformy::sprezyna:
            return std::make_unique<Platforma_sprezyna>(pozycja, szerokosc, wysokosc);
        case Rodzaj_platformy::krucha:
            return std::make_unique<Platforma_krucha>(pozycja, szerokosc, wysokosc);
    }
    return nullptr;
}