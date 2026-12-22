#include "Generator_platform.h"
#include "stale.h"
#include "Platforma_sprezyna.h"
#include "Platforma_krucha.h"
#include "Fabryka_platform.h"
#include <istream>
#include <ostream>
#include <string>
Generator_platform::Generator_platform(float szerokosc_ekranu, float szerokosc_platformy, float wysokosc_platformy,
                                       float predkosc_skoku, Wektor pozycja_startowa, unsigned int ziarno)
    : szerokosc_ekranu_(szerokosc_ekranu), szerokosc_platformy_(szerokosc_platformy), wysokosc_platformy_(wysokosc_platformy), ostatnie_x_(pozycja_startowa.x), ostatnie_y_(pozycja_startowa.y), los_(ziarno)
{

    // Jak wysoko jest w stanie skoczyć gracz h = v^2 / (2 * g)
    float wysokosc_skoku = predkosc_skoku * predkosc_skoku / (2 * grawitacja);

    // Jak długo gracz będzie w powietrzu t = v / g
    float czas_wznoszenia = predkosc_skoku / grawitacja;

    // Jak daleko mogą być od siebie platformy aby gracz był w stanie do nich doskoczyć
    maks_odstep_pionowy_ = margines_skoku * wysokosc_skoku;

    // Jak daleko jest w stanie gracz doskoczyć w osi X
    zasieg_poziomy_ = margines_skoku * predkosc_pozioma * czas_wznoszenia;

    min_odstep_pionowy_ = min_odstep_platform;

    if (min_odstep_pionowy_ > maks_odstep_pionowy_)
    {
        min_odstep_pionowy_ = maks_odstep_pionowy_;
    }
}

float Generator_platform::losuj(float minimum, float maksimum)
{
    std::uniform_real_distribution<float> rozklad(minimum, maksimum);
    return rozklad(los_);
}

Lista_platform Generator_platform::generuj(float do_y)
{
    Lista_platform platformy;

    while (ostatnie_y_ > do_y)
    {
        float odstep = losuj(min_odstep_pionowy_, maks_odstep_pionowy_);
        float nowe_y = ostatnie_y_ - odstep;

        float dolne_x = ostatnie_x_ - zasieg_poziomy_;
        if (dolne_x < 0)
        {
            dolne_x = 0;
        }
        float gorne_x = ostatnie_x_ + zasieg_poziomy_;
        if (gorne_x > szerokosc_ekranu_ - szerokosc_platformy_)
        {
            gorne_x = szerokosc_ekranu_ - szerokosc_platformy_;
        }
        float nowe_x = losuj(dolne_x, gorne_x);

        Wektor pozycja;

        pozycja.x = nowe_x;
        pozycja.y = nowe_y;

        Rodzaj_platformy rodzaj = Rodzaj_platformy::zwykla;
        float los_rodzaju = losuj(0.f, 1.f);
        if (los_rodzaju < szansa_sprezyny)
        {
            rodzaj = Rodzaj_platformy::sprezyna;
        }
        else if (los_rodzaju < szansa_sprezyny + szansa_kruchej)
        {
            rodzaj = Rodzaj_platformy::krucha;
        }

        platformy.push_back(Fabryka_platform::utworz(rodzaj, pozycja, szerokosc_platformy_, wysokosc_platformy_));

        ostatnie_x_ = nowe_x;
        ostatnie_y_ = nowe_y;
    }
    return platformy;
}

void Generator_platform::zapisz(std::ostream& wyjscie) const{
    wyjscie << "GENERATOR " << ostatnie_x_ << ' ' << ostatnie_y_ << '\n';
    wyjscie << "LOS " << los_ << '\n';         
}

bool Generator_platform::wczytaj(std::istream& wejscie){
    std::string znacznik;
    float x = 0.f;
    float y = 0.f;
    std::mt19937 los;

    wejscie >> znacznik >> x >> y;
    if (!wejscie || znacznik != "GENERATOR"){
        return false;
    }
    wejscie >> znacznik >> los;
    if (!wejscie || znacznik != "LOS"){
        return false;
    }

    ostatnie_x_ = x;
    ostatnie_y_ = y;
    los_ = los;
    return true;
}