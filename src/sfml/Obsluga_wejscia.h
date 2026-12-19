#pragma once
#include "Stan_sterowania.h"

class Obsluga_wejscia{
    public:
        Obsluga_wejscia() = delete;

        static stan_sterowania odczytaj();
};