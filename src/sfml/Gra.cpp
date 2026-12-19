#include "Gra.h"
#include "Obsluga_wejscia.h"
#include "stale.h"
#include <random>
#include <string>
#include <optional>

Gra::Gra():
    okno_(sf::VideoMode({static_cast<unsigned int>(szerokosc_ekranu),static_cast<unsigned int>(wysokosc_ekranu)}),"Doodle"),
    swiat_(szerokosc_ekranu,wysokosc_ekranu,std::random_device{}()),
    rysowanie_(){
        okno_.setFramerateLimit(60);
    }

void Gra::uruchom(){
    while(okno_.isOpen()){
        obsluga_zdarzen();
        aktualizuj();
        rysuj();
    }
}

void Gra::obsluga_zdarzen(){
    while(const std::optional zdarzenie = okno_.pollEvent()){
        if (zdarzenie->is<sf::Event::Closed>()){
            okno_.close();
        }
    }
    }

void Gra::aktualizuj(){
    float dt = zegar_.restart().asSeconds();
    if(dt > maks_dt){
        dt = maks_dt;
    }
    swiat_.aktualizuj(dt, Obsluga_wejscia::odczytaj());
}


void Gra::rysuj(){
    okno_.clear(sf::Color::White);
    rysowanie_.rysuj(okno_,swiat_);
   okno_.display();
   
   okno_.setTitle("Doodle - wynik: " + std::to_string(swiat_.wynik()));
   if (swiat_.koniec_gry() == true){
    okno_.setTitle("Doodle - koniec gry");
   }
}