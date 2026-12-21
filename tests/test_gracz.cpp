#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "Gracz.h"

using Catch::Approx;

TEST_CASE("Gracz: grawitacja zwieksza predkosc w dol") {
    Gracz gracz(Wektor{100.f, 100.f}, Wektor{0.f, 0.f}, 40.f, 40.f, 800.f);

    gracz.aktualizuj(0.1f, stan_sterowania{});

    REQUIRE(gracz.predkosc().y == Approx(150.f));
}

TEST_CASE("Gracz: pozycja zmienia sie o predkosc razy dt") {
    Gracz gracz(Wektor{100.f, 100.f}, Wektor{0.f, 0.f}, 40.f, 40.f, 800.f);

    gracz.aktualizuj(0.1f, stan_sterowania{});

    REQUIRE(gracz.pozycja().y == Approx(115.f));
}

TEST_CASE("Gracz: odbicie ustawia predkosc w gore") {
    Gracz gracz(Wektor{100.f, 100.f}, Wektor{0.f, 300.f}, 40.f, 40.f, 800.f);

    gracz.odbij();

    REQUIRE(gracz.predkosc().y == Approx(-800.f));
}


TEST_CASE("Gracz: predkosc narasta w kolejnych klatkach") {
    Gracz gracz(Wektor{100.f, 100.f}, Wektor{0.f, 0.f}, 40.f, 40.f, 800.f);

    gracz.aktualizuj(0.1f, stan_sterowania{});
    gracz.aktualizuj(0.1f, stan_sterowania{});

    REQUIRE(gracz.predkosc().y == Approx(300.f));
    REQUIRE(gracz.pozycja().y == Approx(145.f));
}


TEST_CASE("Gracz: ruch w prawo") {
    Gracz gracz(Wektor{100.f, 100.f}, Wektor{0.f, 0.f}, 40.f, 40.f, 800.f);
    stan_sterowania sterowanie;
    sterowanie.prawo = true;

    gracz.aktualizuj(0.1f, sterowanie);


    REQUIRE(gracz.predkosc().x == Approx(300.f));
    REQUIRE(gracz.pozycja().x == Approx(130.f));
}

TEST_CASE("Gracz: ruch w lewo") {
    Gracz gracz(Wektor{100.f, 100.f}, Wektor{0.f, 0.f}, 40.f, 40.f, 800.f);
    stan_sterowania sterowanie;
    sterowanie.lewo = true;

    gracz.aktualizuj(0.1f, sterowanie);


    REQUIRE(gracz.predkosc().x == Approx(-300.f));
    REQUIRE(gracz.pozycja().x == Approx(70.f));
}

TEST_CASE("Gracz: oba klawisze naraz nie poruszaja w bok") {
    Gracz gracz(Wektor{100.f, 100.f}, Wektor{0.f, 0.f}, 40.f, 40.f, 800.f);
    stan_sterowania sterowanie;
    sterowanie.lewo = true;
    sterowanie.prawo = true;

    gracz.aktualizuj(0.1f, sterowanie);


    REQUIRE(gracz.predkosc().x == Approx(0.f));
    REQUIRE(gracz.pozycja().x == Approx(100.f));
}

TEST_CASE("Gracz: puszczenie klawisza zatrzymuje ruch w bok") {
    Gracz gracz(Wektor{100.f, 100.f}, Wektor{0.f, 0.f}, 40.f, 40.f, 800.f);
    stan_sterowania wcisniety;
    wcisniety.prawo = true;

    gracz.aktualizuj(0.1f, wcisniety);              
    gracz.aktualizuj(0.1f, stan_sterowania{});       


    REQUIRE(gracz.predkosc().x == Approx(0.f));
    REQUIRE(gracz.pozycja().x == Approx(130.f));
}