#include "Gra.h"
#include "Obsluga_wejscia.h"
#include "Zapis_gry.h"
#include "stale.h"
#include <optional>
#include <random>
#include <string>

Gra::Gra():
    okno_(sf::VideoMode({static_cast<unsigned int>(szerokosc_ekranu), static_cast<unsigned int>(wysokosc_ekranu)}), "Doodle"),
    swiat_(szerokosc_ekranu, wysokosc_ekranu, std::random_device{}()),
    rysowanie_(),
    interfejs_(),
    stan_(Stan_gry::menu),
    sciezka_zapisu_(SCIEZKA_ZAPISU),
    komunikat_()
{
    okno_.setFramerateLimit(60);
}

void Gra::uruchom(){
    while (okno_.isOpen()){
        obsluga_zdarzen();
        aktualizuj();
        rysuj();
    }
}

void Gra::obsluga_zdarzen(){
    while (const std::optional zdarzenie = okno_.pollEvent()){
        if (zdarzenie->is<sf::Event::Closed>()){
            okno_.close();
        }
        else if (zdarzenie->is<sf::Event::FocusLost>()){
            // utrata fokusu w trakcie gry włącza pauzę
            if (stan_ == Stan_gry::rozgrywka && !swiat_.koniec_gry()){
                komunikat_.clear();
                stan_ = Stan_gry::pauza;
            }
        }
        else if (const auto* klawisz = zdarzenie->getIf<sf::Event::KeyPressed>()){
            if (stan_ == Stan_gry::menu){
                obsluga_klawisza_menu(klawisz->code);
            }
            else if (stan_ == Stan_gry::rozgrywka){
                obsluga_klawisza_rozgrywki(klawisz->code);
            }
            else{
                obsluga_klawisza_pauzy(klawisz->code);
            }
        }
    }
}

void Gra::obsluga_klawisza_menu(sf::Keyboard::Key klawisz){
    if (klawisz == sf::Keyboard::Key::Enter){
        nowa_gra();
    }
    else if (klawisz == sf::Keyboard::Key::L){
        wczytaj_gre();
    }
    else if (klawisz == sf::Keyboard::Key::Escape){
        okno_.close();
    }
}

void Gra::obsluga_klawisza_rozgrywki(sf::Keyboard::Key klawisz){
    if (klawisz == sf::Keyboard::Key::P && !swiat_.koniec_gry()){
        komunikat_.clear();
        stan_ = Stan_gry::pauza;
    }
    else if (klawisz == sf::Keyboard::Key::Enter && swiat_.koniec_gry()){
        nowa_gra();
    }
    else if (klawisz == sf::Keyboard::Key::Escape){
        komunikat_.clear();
        stan_ = Stan_gry::menu;
    }
}

void Gra::obsluga_klawisza_pauzy(sf::Keyboard::Key klawisz){
    if (klawisz == sf::Keyboard::Key::P || klawisz == sf::Keyboard::Key::Enter){
        komunikat_.clear();
        zegar_.restart();
        stan_ = Stan_gry::rozgrywka;
    }
    else if (klawisz == sf::Keyboard::Key::S){
        zapisz_gre();
    }
    else if (klawisz == sf::Keyboard::Key::L){
        wczytaj_gre();
    }
    else if (klawisz == sf::Keyboard::Key::Escape){
        komunikat_.clear();
        stan_ = Stan_gry::menu;
    }
}

void Gra::nowa_gra(){
    swiat_ = Swiat(szerokosc_ekranu, wysokosc_ekranu, std::random_device{}());
    komunikat_.clear();
    zegar_.restart();
    stan_ = Stan_gry::rozgrywka;
}

void Gra::zapisz_gre(){
    if (Zapis_gry::zapisz(swiat_, sciezka_zapisu_)){
        komunikat_ = "Zapisano gre";
    }
    else{
        komunikat_ = "Blad zapisu";
    }
}

void Gra::wczytaj_gre(){
    if (Zapis_gry::wczytaj(swiat_, sciezka_zapisu_)){
        komunikat_ = "Wczytano gre";
        // po wczytaniu gra czeka na wznowienie (P); zapis po przegranej od razu pokazuje koniec gry
        stan_ = swiat_.koniec_gry() ? Stan_gry::rozgrywka : Stan_gry::pauza;
    }
    else{
        komunikat_ = "Brak zapisu lub plik uszkodzony";
    }
    zegar_.restart();
}

void Gra::aktualizuj(){
    float dt = zegar_.restart().asSeconds();     // zegar liczymy zawsze, żeby po pauzie nie było skoku czasu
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
    rysowanie_.rysuj(okno_, swiat_);                   // świat widać zawsze, także za menu i pauzą

    if (stan_ == Stan_gry::menu){
        interfejs_.rysuj_menu(okno_, komunikat_);
    }
    else{
        interfejs_.rysuj_wynik(okno_, swiat_.wynik());
        if (stan_ == Stan_gry::pauza){
            interfejs_.rysuj_pauze(okno_, komunikat_);
        }
        else if (swiat_.koniec_gry()){
            interfejs_.rysuj_koniec_gry(okno_, swiat_.wynik());
        }
    }
    okno_.display();
}