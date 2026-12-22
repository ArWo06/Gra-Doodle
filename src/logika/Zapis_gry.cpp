#include "Zapis_gry.h"
#include "Swiat.h"
#include "stale.h"
#include <fstream>
#include <iomanip>
#include <limits>

bool Zapis_gry::zapisz(const Swiat& swiat, const std::string& sciezka){
    std::ofstream plik(sciezka);
    if (!plik){
        return false;
    }

    
    plik << std::setprecision(std::numeric_limits<float>::max_digits10);
    plik << "DOODLE_ZAPIS " << wersja_zapisu << '\n';
    swiat.zapisz(plik);

    plik.flush();
    return plik.good();
}

bool Zapis_gry::wczytaj(Swiat& swiat, const std::string& sciezka){
    std::ifstream plik(sciezka);
    if (!plik){
        return false;
    }

    std::string znacznik;
    int wersja = 0;
    plik >> znacznik >> wersja;
    if (!plik || znacznik != "DOODLE_ZAPIS" || wersja != wersja_zapisu){
        return false;
    }

    Swiat tymczasowy(szerokosc_ekranu, wysokosc_ekranu, 0u);
    if (!tymczasowy.wczytaj(plik)){
        return false;
    }

    swiat = std::move(tymczasowy);
    return true;
}