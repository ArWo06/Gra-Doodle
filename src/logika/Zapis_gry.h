#pragma once
#include <string>

class Swiat;

class Zapis_gry {
    public:
        Zapis_gry() = delete;

        // true, gdy plik zapisano w całości
        static bool zapisz(const Swiat& swiat, const std::string& sciezka);

        // true, gdy plik wczytano poprawnie; przy false świat zostaje bez zmian
        static bool wczytaj(Swiat& swiat, const std::string& sciezka);
};