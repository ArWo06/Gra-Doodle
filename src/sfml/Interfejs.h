#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class Interfejs{
    private:
        sf::Font czcionka_;

        void rysuj_tekst(sf::RenderWindow& okno, const std::string& napis, unsigned int rozmiar,
                         float srodek_x, float y, sf::Color kolor) const;
        void rysuj_nakladke(sf::RenderWindow& okno) const;

    public:
        Interfejs();

        void rysuj_menu(sf::RenderWindow& okno, const std::string& komunikat) const;
        void rysuj_pauze(sf::RenderWindow& okno, const std::string& komunikat) const;
        void rysuj_wynik(sf::RenderWindow& okno, int wynik) const;
        void rysuj_koniec_gry(sf::RenderWindow& okno, int wynik) const;
};