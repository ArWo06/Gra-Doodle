#pragma once
#include <SFML/Graphics.hpp>
#include "Swiat.h"

class Rysowanie{
    private:
        void rysuj_gracza(sf::RenderWindow& okno, const Swiat& swiat) const;
        void rysuj_platformy(sf::RenderWindow& okno, const Swiat& swiat) const;
        void rysuj_tlo(sf::RenderWindow& okno, const Swiat& swiat) const;
        void rysuj_prostokat(sf::RenderWindow& okno, float x, float y, float szerokosc, float wysokosc,
                             sf::Color wypelnienie, sf::Color obrys, float grubosc_obrysu = 2.f) const;
    public:
        void rysuj(sf::RenderWindow& okno, const Swiat& swiat) const;
};
