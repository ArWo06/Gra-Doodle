#include "Rysowanie.h"
#include <cmath>
#include "stale.h"
void Rysowanie::rysuj(sf::RenderWindow& okno, const Swiat& swiat) const{
    rysuj_tlo(okno, swiat);
    rysuj_platformy(okno, swiat);
    rysuj_gracza(okno, swiat);
}

void Rysowanie::rysuj_gracza(sf::RenderWindow& okno, const Swiat& swiat) const{
    const Gracz& gracz = swiat.gracz();
    float x = gracz.pozycja().x;
    float y = gracz.pozycja().y - swiat.gorna_krawedz_widoku();
    float szer = gracz.szerokosc();
    float wys = gracz.wysokosc();

    rysuj_prostokat(okno, x, y, szer, wys, sf::Color(108, 60, 255), sf::Color(50, 29, 115));

    // Logika oczu reagujących na kierunek ruchu gracza 
    float promien = szer / 8.f;                 
    float kierunek = 0.f;                       
    if (gracz.predkosc().x > 0){ kierunek = 2.f; }
    else if (gracz.predkosc().x < 0){ kierunek = -2.f; }

    const float polozenia[2] = {0.20f * szer, 0.55f * szer};
    for (float polozenie : polozenia){
        sf::CircleShape oko(promien);
        oko.setFillColor(sf::Color::White);
        oko.setOutlineThickness(1.f);
        oko.setOutlineColor(sf::Color(60, 60, 60));
        oko.setPosition({x + polozenie, y + 0.25f * wys});
        okno.draw(oko);

        sf::CircleShape zrenica(promien / 2.f);
        zrenica.setFillColor(sf::Color::Black);
        zrenica.setPosition({x + polozenie + promien / 2.f + kierunek, y + 0.25f * wys + promien / 2.f});
        okno.draw(zrenica);
    }
}


void Rysowanie::rysuj_platformy(sf::RenderWindow& okno, const Swiat& swiat) const{
    for (const auto& platforma : swiat.platformy()){
        float x = platforma->pozycja().x;
        float y = platforma->pozycja().y - swiat.gorna_krawedz_widoku();
        float szer = platforma->szerokosc();
        float wys = platforma->wysokosc();

        switch (platforma->rodzaj()){
            case Rodzaj_platformy::zwykla:
                rysuj_prostokat(okno, x, y, szer, wys, sf::Color(110, 190, 80), sf::Color(50, 110, 40));
                break;

            case Rodzaj_platformy::sprezyna:
                rysuj_prostokat(okno, x, y, szer, wys, sf::Color(80, 160, 230), sf::Color(30, 90, 160));
                // sprężyna: żółty prostokąt wystający nad środek platformy
                rysuj_prostokat(okno, x + szer / 2.f - 10.f, y - 10.f, 20.f, 10.f,
                                sf::Color(255, 210, 60), sf::Color(170, 120, 10));
                break;

            case Rodzaj_platformy::krucha:
                rysuj_prostokat(okno, x, y, szer, wys, sf::Color(170, 120, 80), sf::Color(100, 60, 30));
                // dwa pęknięcia: ciemne pionowe paski (obrys 0, bo są za wąskie na obrys)
                rysuj_prostokat(okno, x + 0.30f * szer, y, 3.f, wys, sf::Color(100, 60, 30), sf::Color(100, 60, 30), 0.f);
                rysuj_prostokat(okno, x + 0.65f * szer, y, 3.f, wys, sf::Color(100, 60, 30), sf::Color(100, 60, 30), 0.f);
                break;
        }
    }
}

void Rysowanie::rysuj_prostokat(sf::RenderWindow& okno, float x, float y, float szerokosc,
float wysokosc, sf::Color wypelnienie, sf::Color obrys, float grubosc_obrysu) const
{

sf::RectangleShape ksztalt(sf::Vector2f(szerokosc, wysokosc));
ksztalt.setPosition({x,y});
ksztalt.setFillColor(wypelnienie);
ksztalt.setOutlineThickness(-grubosc_obrysu); // minus daje obrys do wewnątrz
ksztalt.setOutlineColor(obrys);
okno.draw(ksztalt);
}

void Rysowanie::rysuj_tlo(sf::RenderWindow& okno, const Swiat& swiat) const{
    const sf::Color kolor_linii(190, 215, 235);
    sf::VertexArray linie(sf::PrimitiveType::Lines);

        float przesuniecie = std::fmod(-swiat.gorna_krawedz_widoku(), rozmiar_kratki);
    for (float y = przesuniecie; y < wysokosc_ekranu; y += rozmiar_kratki){
        linie.append(sf::Vertex{{0.f, y}, kolor_linii});
        linie.append(sf::Vertex{{szerokosc_ekranu, y}, kolor_linii});
    }
    for (float x = 0.f; x < szerokosc_ekranu; x += rozmiar_kratki){
        linie.append(sf::Vertex{{x, 0.f}, kolor_linii});
        linie.append(sf::Vertex{{x, wysokosc_ekranu}, kolor_linii});
    }
    okno.draw(linie);

}