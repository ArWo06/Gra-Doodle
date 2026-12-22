#pragma once
constexpr float grawitacja = 1500.f;
constexpr float predkosc_pozioma = 300.f;
constexpr float margines_skoku = 0.75f;     
constexpr float min_odstep_platform = 60.f;

constexpr float szerokosc_ekranu = 400.0f;
constexpr float wysokosc_ekranu = 640.0f;

constexpr float maks_dt = 0.05f;

constexpr float szerokosc_gracza = 40.f;
constexpr float wysokosc_gracza = 40.f;
constexpr float predkosc_skoku = 800.f;
constexpr float szerokosc_platformy = 80.f;
constexpr float wysokosc_platformy = 15.f;

constexpr float odstep_startu_od_dolu = 60.f;
constexpr float x_platformy_startowej = (szerokosc_ekranu - szerokosc_platformy) / 2;
constexpr float y_platformy_startowej = wysokosc_ekranu - odstep_startu_od_dolu;
constexpr float x_gracza_startowego = x_platformy_startowej + (szerokosc_platformy - szerokosc_gracza) / 2;
constexpr float y_gracza_startowego = y_platformy_startowej - wysokosc_gracza;

constexpr float mnoznik_sprezyny = 1.5f;
constexpr float szansa_sprezyny = 0.1f;
constexpr float szansa_kruchej = 0.2f;

constexpr float rozmiar_kratki = 20.f;

constexpr int wersja_zapisu =1;
constexpr int maks_platform_w_zapisie = 10000;