#pragma once

class Gracz;
class Platforma;

class Kolizje {
    public:
        Kolizje() = delete;

        static bool czy_laduje(const Gracz& pointer_gracz, const Platforma& pointer_platforma);
        //pozycja to lewy górny róg, czyli y rośnie w dół.
};