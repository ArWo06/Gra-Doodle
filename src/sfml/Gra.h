#pragma once
#include <SFML/Graphics.hpp>
#include "Rysowanie.h"
#include "Swiat.h"
#include "Interfejs.h"

enum class Stan_gry { menu, rozgrywka };

class Gra {
    private:
        sf::RenderWindow okno_;
        Swiat swiat_;
        Rysowanie rysowanie_;
        Interfejs interfejs_;
        sf::Clock zegar_;
        Stan_gry stan_;

        void obsluga_zdarzen();
        void aktualizuj();
        void rysuj();
        void nowa_gra();

    public:
        Gra();
        void uruchom();
};