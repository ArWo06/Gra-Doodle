#include "Rysowanie.h"

void Rysowanie::rysuj(sf::RenderWindow& okno, const Swiat& swiat) const{
    rysuj_platformy(okno, swiat);
    rysuj_gracza(okno, swiat);
}

void Rysowanie::rysuj_gracza(sf::RenderWindow& okno, const Swiat& swiat) const{
    sf::RectangleShape ksztalt_gracza(sf::Vector2f(swiat.gracz().szerokosc(), swiat.gracz().wysokosc()));
    ksztalt_gracza.setPosition({swiat.gracz().pozycja().x,
                                swiat.gracz().pozycja().y - swiat.gorna_krawedz_widoku()});
    ksztalt_gracza.setFillColor(sf::Color(255, 60, 250));
    okno.draw(ksztalt_gracza);
}

void Rysowanie::rysuj_platformy(sf::RenderWindow& okno, const Swiat& swiat) const{
    for (const auto& platforma : swiat.platformy()){
        sf::RectangleShape ksztalt_platformy(sf::Vector2f(platforma->szerokosc(), platforma->wysokosc()));
        ksztalt_platformy.setPosition({platforma->pozycja().x,
                                       platforma->pozycja().y - swiat.gorna_krawedz_widoku()});
        ksztalt_platformy.setFillColor(sf::Color(40, 160, 60));
        okno.draw(ksztalt_platformy);
    }
}