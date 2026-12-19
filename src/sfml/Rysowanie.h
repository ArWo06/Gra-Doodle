#pragma once
#include <SFML/Graphics.hpp>
#include "Swiat.h"

class Rysowanie{
    private:
        void rysuj_gracza(sf::RenderWindow& okno, const Swiat& swiat) const;
        void rysuj_platformy(sf::RenderWindow& okno, const Swiat& swiat) const;
    public:
        void rysuj(sf::RenderWindow& okno, const Swiat& swiat) const;
};
