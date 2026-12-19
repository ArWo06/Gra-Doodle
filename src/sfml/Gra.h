#pragma once
#include <SFML/Graphics.hpp>
#include "Rysowanie.h"
#include "Swiat.h"

class Gra {
    private:
        sf::RenderWindow okno_;
        Swiat swiat_;
        Rysowanie rysowanie_;
        sf::Clock zegar_;

        void obsluga_zdarzen();
        void aktualizuj();
        void rysuj();

    public:
        Gra();
        void uruchom();
};