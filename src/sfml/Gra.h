#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "Interfejs.h"
#include "Rysowanie.h"
#include "Swiat.h"

enum class Stan_gry { menu, rozgrywka, pauza };

class Gra {
    private:
        sf::RenderWindow okno_;
        Swiat swiat_;
        Rysowanie rysowanie_;
        Interfejs interfejs_;
        sf::Clock zegar_;
        Stan_gry stan_;
        std::string sciezka_zapisu_;
        std::string komunikat_;

        void obsluga_zdarzen();
        void obsluga_klawisza_menu(sf::Keyboard::Key klawisz);
        void obsluga_klawisza_rozgrywki(sf::Keyboard::Key klawisz);
        void obsluga_klawisza_pauzy(sf::Keyboard::Key klawisz);
        void aktualizuj();
        void rysuj();
        void nowa_gra();
        void zapisz_gre();
        void wczytaj_gre();

    public:
        Gra();
        void uruchom();
};