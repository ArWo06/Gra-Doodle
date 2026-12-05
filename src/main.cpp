#include <SFML/Graphics.hpp>
#include <optional>
#include<cmath>
#include <iostream>

class Ludzik: public wektor_predkosci {
    private:
        float x;
        float y;
        const float szerokosc_ludzika;
        const float wysokosc_ludzika;

        float wartosc_skoku;
    public:
       Ludzik(float sx, float sy, float szer, float wys, float skok)
    : x(sx), y(sy), szerokosc_ludzika(szer), wysokosc_ludzika(wys),
    wartosc_skoku(skok) {}
};


class wektor_predkosci{
    private:
        float predkosc_x;
        float predkosc_y;
        const float grawitacja;

    public:
        wektor_predkosci(float vx =0, float vy=0, const float grav = 10):
        predkosc_x(vx), predkosc_y(vy),grawitacja(grav){

        }
};


int main() {
    sf::RenderWindow window(sf::VideoMode({480, 720}), "Doodle");
    window.setFramerateLimit(60);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        window.clear(sf::Color::White);
        window.display();
    }
}