#pragma once
#include "Gracz.h"
#include "Platforma.h"

class Kolizje {
    public:
        Kolizje() = delete;

        static bool czy_laduje(const Gracz& pointer_gracz, const Platforma& pointer_platforma);
};