#include "Kolizje.h"
#include "Gracz.h"
#include "Platforma.h"

bool Kolizje::czy_laduje(const Gracz& gracz, const Platforma& platforma){

    float dolna_krawedz_gr_teraz = gracz.pozycja().y + gracz.wysokosc();
    float dolna_krawedz_gr_poprzednio = gracz.poprzednia_pozycja().y + gracz.wysokosc();
    float gorna_krawedz_platformy = platforma.pozycja().y;

    bool warunek_1 = gracz.predkosc().y > 0;
    bool warunek_2 = dolna_krawedz_gr_poprzednio <= gorna_krawedz_platformy;
    bool warunek_3 = dolna_krawedz_gr_teraz >= gorna_krawedz_platformy;
    bool warunek_4 = (gracz.pozycja().x + gracz.szerokosc()) > platforma.pozycja().x
                  && gracz.pozycja().x < (platforma.pozycja().x + platforma.szerokosc());

    return warunek_1 && warunek_2 && warunek_3 && warunek_4;
}