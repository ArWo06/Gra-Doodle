#include "Gracz.h"
#include "stale.h"

Gracz::Gracz(Wektor pozycja, Wektor predkosc, float szer_gr, float wys_gr, float pr_skok): 
pozycja_(pozycja), predkosc_(predkosc), szerokosc_gracza_(szer_gr), wysokosc_gracza_(wys_gr), predkosc_skoku_(pr_skok) {}

Wektor Gracz::pozycja() const {return pozycja_;}
Wektor Gracz::predkosc() const {return predkosc_;}
float Gracz::szerokosc() const {return szerokosc_gracza_;}
float Gracz::wysokosc() const {return wysokosc_gracza_;}

void Gracz::aktualizuj(float dt, const stan_sterowania& sterowanie){
    if (sterowanie.lewo == true && sterowanie.prawo == false){
        predkosc_.x =  -predkosc_pozioma;
    }
    else if (sterowanie.lewo == false && sterowanie.prawo == true){
        predkosc_.x = predkosc_pozioma;
    }
    else{
        predkosc_.x = 0.f;
    }

    predkosc_.y += dt*grawitacja;

    pozycja_.x += predkosc_.x * dt;
    pozycja_.y += predkosc_.y * dt;


}

void Gracz::odbij(){
    predkosc_.y = -predkosc_skoku_;
}


