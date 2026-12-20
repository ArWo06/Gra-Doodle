#include "Swiat.h"
#include "Kolizje.h"
#include "stale.h"
#include <cmath>
#include <utility>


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