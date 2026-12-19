#include "Generator_platform.h"
#include "stale.h"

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
        platformy.push_back(std::make_unique<Platforma>(pozycja, szerokosc_platformy_, wysokosc_platformy_));

        ostatnie_x_ = nowe_x;
        ostatnie_y_ = nowe_y;
    }
    return platformy;
}