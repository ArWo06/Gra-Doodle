#include "Interfejs.h"
#include "stale.h"
#include <stdexcept>

Interfejs::Interfejs()
{
    const std::string sciezka = std::string(SCIEZKA_ASSETOW) + "czcionka.ttf";
    if (!czcionka_.openFromFile(sciezka))
    {
        throw std::runtime_error("Nie mozna wczytac czcionki: " + sciezka);
    }
}

void Interfejs::rysuj_tekst(sf::RenderWindow &okno, const std::string &napis, unsigned int rozmiar,
                            float srodek_x, float y, sf::Color kolor) const
{
    sf::Text tekst(czcionka_, napis, rozmiar);
    tekst.setFillColor(kolor);
    sf::FloatRect ramka = tekst.getLocalBounds();
    tekst.setOrigin({ramka.position.x + ramka.size.x / 2.f, 0.f}); // środek poziomo
    tekst.setPosition({srodek_x, y});
    okno.draw(tekst);
}

void Interfejs::rysuj_nakladke(sf::RenderWindow &okno) const
{
    sf::RectangleShape nakladka(sf::Vector2f(szerokosc_ekranu, wysokosc_ekranu));
    nakladka.setFillColor(sf::Color(0, 0, 0, 150)); // czarny, półprzezroczysty
    okno.draw(nakladka);
}

void Interfejs::rysuj_menu(sf::RenderWindow& okno, const std::string& komunikat) const{
    rysuj_nakladke(okno);
    float srodek = szerokosc_ekranu / 2.f;
    rysuj_tekst(okno, "DOODLE", 56, srodek, 150.f, sf::Color::White);
    rysuj_tekst(okno, "Enter - nowa gra", 28, srodek, 300.f, sf::Color::White);
    rysuj_tekst(okno, "L - wczytaj zapis", 28, srodek, 345.f, sf::Color::White);
    rysuj_tekst(okno, "Esc - wyjscie", 28, srodek, 390.f, sf::Color::White);
    if (!komunikat.empty()){
        rysuj_tekst(okno, komunikat, 22, srodek, 470.f, sf::Color(255, 220, 120));
    }
    rysuj_tekst(okno, "A / D lub strzalki - ruch, P - pauza", 18, srodek, 570.f, sf::Color(200, 200, 200));
}

void Interfejs::rysuj_wynik(sf::RenderWindow &okno, int wynik) const
{
    rysuj_tekst(okno, "Wynik: " + std::to_string(wynik), 24, szerokosc_ekranu / 2.f, 8.f, sf::Color(60, 60, 60));
}

void Interfejs::rysuj_koniec_gry(sf::RenderWindow &okno, int wynik) const
{
    rysuj_nakladke(okno);
    float srodek = szerokosc_ekranu / 2.f;
    rysuj_tekst(okno, "KONIEC GRY", 48, srodek, 200.f, sf::Color::White);
    rysuj_tekst(okno, "Wynik: " + std::to_string(wynik), 30, srodek, 280.f, sf::Color::White);
    rysuj_tekst(okno, "Enter - jeszcze raz", 26, srodek, 360.f, sf::Color::White);
    rysuj_tekst(okno, "Esc - menu", 26, srodek, 400.f, sf::Color::White);
}


void Interfejs::rysuj_pauze(sf::RenderWindow& okno, const std::string& komunikat) const{
    rysuj_nakladke(okno);
    float srodek = szerokosc_ekranu / 2.f;
    rysuj_tekst(okno, "PAUZA", 56, srodek, 150.f, sf::Color::White);
    rysuj_tekst(okno, "P - wznow", 28, srodek, 280.f, sf::Color::White);
    rysuj_tekst(okno, "S - zapisz gre", 28, srodek, 325.f, sf::Color::White);
    rysuj_tekst(okno, "L - wczytaj zapis", 28, srodek, 370.f, sf::Color::White);
    rysuj_tekst(okno, "Esc - menu", 28, srodek, 415.f, sf::Color::White);
    if (!komunikat.empty()){
        rysuj_tekst(okno, komunikat, 22, srodek, 500.f, sf::Color(255, 220, 120));
    }
}