#pragma once
#include "Gracz.h"
#include "Platforma.h"
#include "Generator_platform.h"
#include "Stan_sterowania.h"
#include <iosfwd>
class Swiat{
    private:
        Gracz gracz_;
        Lista_platform platformy_;
        Generator_platform generator_;

        float szerokosc_ekranu_;
        float wysokosc_ekranu_;
        float gorna_krawedz_widoku_;        
        float najwyzsze_y_gracza_;           
        float poczatkowe_y_gracza_;           
        bool koniec_gry_;

        // Kroki pojedynczej klatki
        void obsluz_kolizje();                
        void przesun_widok();                 
        void dogeneruj_platformy();           
        void usun_platformy_spod_ekranu();    
        void sprawdz_koniec_gry();    
    
    
        public:
            Swiat(float szerokosc_ekranu, float wysokosc_ekranu, unsigned int ziarno);

            void aktualizuj(float dt, const stan_sterowania& sterowanie);

            const Gracz& gracz() const;
            const Lista_platform& platformy() const;
            float gorna_krawedz_widoku() const;
            int wynik() const;
            bool koniec_gry() const;

            void zapisz(std::ostream& wyjscie) const;
            bool wczytaj(std::istream& wejscie);
};      