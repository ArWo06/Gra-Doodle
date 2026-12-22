#include "Swiat.h"
#include "Kolizje.h"
#include "stale.h"
#include <cmath>
#include <utility>
#include "Fabryka_platform.h"
#include <istream>
#include <ostream>
#include <string>

Swiat::Swiat(float szerokosc_ekranu, float wysokosc_ekranu, unsigned int ziarno)
    : gracz_(Wektor{x_gracza_startowego, y_gracza_startowego}, Wektor{0.f, 0.f}, szerokosc_gracza, wysokosc_gracza, predkosc_skoku),
      platformy_(),
      generator_(szerokosc_ekranu, szerokosc_platformy, wysokosc_platformy, predkosc_skoku, Wektor{x_platformy_startowej, y_platformy_startowej}, ziarno),
      szerokosc_ekranu_(szerokosc_ekranu),
      wysokosc_ekranu_(wysokosc_ekranu),
      gorna_krawedz_widoku_(0.f),
      najwyzsze_y_gracza_(y_gracza_startowego),
      poczatkowe_y_gracza_(y_gracza_startowego),
      koniec_gry_(false)

{


    platformy_.push_back(std::make_unique<Platforma>(Wektor{x_platformy_startowej, y_platformy_startowej}, szerokosc_platformy, wysokosc_platformy));
    dogeneruj_platformy();
}

// Działanie dla jednej klatki

void Swiat::aktualizuj(float dt, const stan_sterowania &sterowanie)
{
    if (koniec_gry_)
    {
        return;
    }
    gracz_.aktualizuj(dt, sterowanie);
    gracz_.zawin_poziomo(szerokosc_ekranu_);
    obsluz_kolizje();

    if (gracz_.pozycja().y < najwyzsze_y_gracza_)
    {
        najwyzsze_y_gracza_ = gracz_.pozycja().y;
    }
    przesun_widok();
    dogeneruj_platformy();
    usun_platformy_spod_ekranu();
    sprawdz_koniec_gry();
}

void Swiat::obsluz_kolizje()
{
    for (const auto &platforma : platformy_)
    {
        if (Kolizje::czy_laduje(gracz_, *platforma))
        {
            platforma->reakcja_na_ladowanie(gracz_);
            break;
        }
    }
}

void Swiat::przesun_widok()
{
    if (gracz_.pozycja().y < gorna_krawedz_widoku_ + wysokosc_ekranu_ / 2)
    {
        gorna_krawedz_widoku_ = gracz_.pozycja().y - wysokosc_ekranu_ / 2;
    }
}

void Swiat::dogeneruj_platformy()
{
    float do_y = gorna_krawedz_widoku_ - wysokosc_ekranu_;
    Lista_platform nowe = generator_.generuj(do_y);
    for (auto &platforma : nowe)
    {
        platformy_.push_back(std::move(platforma));
    }
}

void Swiat::usun_platformy_spod_ekranu()
{
    float dolna_krawedz_widoku = gorna_krawedz_widoku_ + wysokosc_ekranu_;

    Lista_platform te_zostaja;
    for (auto &platforma : platformy_)
    {
        if (platforma->pozycja().y <= dolna_krawedz_widoku && platforma->czy_aktywna())
        {
            te_zostaja.push_back(std::move(platforma));
        }
    }
    platformy_ = std::move(te_zostaja);
}

void Swiat::sprawdz_koniec_gry()
{
    if (gracz_.pozycja().y > gorna_krawedz_widoku_ + wysokosc_ekranu_)
    {
        koniec_gry_ = true;
    }
}

const Gracz &Swiat::gracz() const { return gracz_; }
const Lista_platform &Swiat::platformy() const { return platformy_; }
float Swiat::gorna_krawedz_widoku() const { return gorna_krawedz_widoku_; }
int Swiat::wynik() const
{
    int punkty = static_cast<int>(std::round(poczatkowe_y_gracza_ - najwyzsze_y_gracza_));
    return punkty;
}
bool Swiat::koniec_gry() const { return koniec_gry_; }



void Swiat::zapisz(std::ostream& wyjscie) const{
    wyjscie << "EKRAN " << szerokosc_ekranu_ << ' ' << wysokosc_ekranu_ << '\n';
    wyjscie << "SWIAT " << gorna_krawedz_widoku_ << ' ' << najwyzsze_y_gracza_ << ' '
            << poczatkowe_y_gracza_ << ' ' << (koniec_gry_ ? 1 : 0) << '\n';

    gracz_.zapisz(wyjscie);
    generator_.zapisz(wyjscie);

    wyjscie << "PLATFORMY " << platformy_.size() << '\n';
    for (const auto& platforma : platformy_){
        platforma->zapisz(wyjscie);
    }
}

bool Swiat::wczytaj(std::istream& wejscie){
    std::string znacznik;

    float szerokosc = 0.f;
    float wysokosc = 0.f;
    wejscie >> znacznik >> szerokosc >> wysokosc;
    if (!wejscie || znacznik != "EKRAN" || szerokosc != szerokosc_ekranu_ || wysokosc != wysokosc_ekranu_){
        return false;       // zapis z okna o innych wymiarach
    }

    float gorna = 0.f;
    float najwyzsze = 0.f;
    float poczatkowe = 0.f;
    int koniec = 0;
    wejscie >> znacznik >> gorna >> najwyzsze >> poczatkowe >> koniec;
    if (!wejscie || znacznik != "SWIAT" || (koniec != 0 && koniec != 1)){
        return false;
    }

    if (!gracz_.wczytaj(wejscie) || !generator_.wczytaj(wejscie)){
        return false;
    }

    int liczba = 0;
    wejscie >> znacznik >> liczba;
    if (!wejscie || znacznik != "PLATFORMY" || liczba < 0 || liczba > maks_platform_w_zapisie){
        return false;
    }

    Lista_platform nowe;
    for (int i = 0; i < liczba; ++i){
        int rodzaj = 0;
        Wektor pozycja;
        float szer_platformy = 0.f;
        float wys_platformy = 0.f;

        wejscie >> rodzaj >> pozycja.x >> pozycja.y >> szer_platformy >> wys_platformy;
        if (!wejscie || szer_platformy <= 0.f || wys_platformy <= 0.f){
            return false;
        }

        std::unique_ptr<Platforma> platforma =
            Fabryka_platform::utworz(static_cast<Rodzaj_platformy>(rodzaj), pozycja, szer_platformy, wys_platformy);
        if (!platforma){
            return false;       // nieznany rodzaj
        }
        nowe.push_back(std::move(platforma));
    }

    platformy_ = std::move(nowe);
    gorna_krawedz_widoku_ = gorna;
    najwyzsze_y_gracza_ = najwyzsze;
    poczatkowe_y_gracza_ = poczatkowe;
    koniec_gry_ = (koniec == 1);
    return true;
}