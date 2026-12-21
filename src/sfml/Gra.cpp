#include "Gra.h"
#include "Obsluga_wejscia.h"
#include "stale.h"
#include <random>
#include <string>
#include <optional>

Gra::Gra():
    okno_(sf::VideoMode({static_cast<unsigned int>(szerokosc_ekranu),static_cast<unsigned int>(wysokosc_ekranu)}),"Doodle"),
    swiat_(szerokosc_ekranu,wysokosc_ekranu,std::random_device{}()),
    rysowanie_(),
    interfejs_(),
    stan_(Stan_gry::menu)
    {
        okno_.setFramerateLimit(60);
    }
    

void Gra::nowa_gra(){
    swiat_ = Swiat(szerokosc_ekranu, wysokosc_ekranu, std::random_device{}());
    zegar_.restart();
    stan_ = Stan_gry::rozgrywka;
}

void Gra::obsluga_zdarzen(){
    while (const std::optional zdarzenie = okno_.pollEvent()){
        if (zdarzenie->is<sf::Event::Closed>()){
            okno_.close();
        }
        else if (const auto* klawisz = zdarzenie->getIf<sf::Event::KeyPressed>()){
            if (stan_ == Stan_gry::menu){
                if (klawisz->code == sf::Keyboard::Key::Enter){ nowa_gra(); }
                else if (klawisz->code == sf::Keyboard::Key::Escape){ okno_.close(); }
            }
            else{
                if (klawisz->code == sf::Keyboard::Key::Escape){ stan_ = Stan_gry::menu; }
                else if (swiat_.koniec_gry() && klawisz->code == sf::Keyboard::Key::Enter){ nowa_gra(); }
            }
        }
    }
}

void Gra::aktualizuj(){
    float dt = zegar_.restart().asSeconds();     // zegar liczymy zawsze, żeby po menu nie było skoku czasu
    if (stan_ != Stan_gry::rozgrywka){
        return;
    }
    if (dt > maks_dt){
        dt = maks_dt;
    }
    swiat_.aktualizuj(dt, Obsluga_wejscia::odczytaj());
}

void Gra::rysuj(){
    okno_.clear(sf::Color(253, 247, 225));
    rysowanie_.rysuj(okno_, swiat_);                 // świat widać zawsze, także za menu

    if (stan_ == Stan_gry::menu){
        interfejs_.rysuj_menu(okno_);
    }
    else{
        interfejs_.rysuj_wynik(okno_, swiat_.wynik());
        if (swiat_.koniec_gry()){
            interfejs_.rysuj_koniec_gry(okno_, swiat_.wynik());
        }
    }
    okno_.display();
}

void Gra::uruchom(){
    zegar_.restart();
    while (okno_.isOpen()){
        obsluga_zdarzen();
        aktualizuj();
        rysuj();
    }
}