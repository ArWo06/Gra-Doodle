# Doodle

Gra zręcznościowa w stylu *Doodle Jump* napisana w C++17 z użyciem biblioteki SFML 3.1. Projekt zaliczeniowy z programowania obiektowego. Gra jest środowiskiem do nauki projektowania obiektowego: podziału odpowiedzialności, hermetyzacji, polimorfizmu i dynamicznego zarządzania obiektami.

## Zasady gry

- Postać skacze sama: każde lądowanie na platformie od góry odbija ją w górę.
- Gracz steruje tylko ruchem w poziomie. Wyjście za jedną krawędź ekranu przenosi postać na drugą stronę.
- Kamera podąża za graczem w górę (nigdy w dół), a nad widokiem generują się kolejne platformy.
- Koniec gry: postać spadła w całości poniżej dolnej krawędzi widoku.
- Wynik to największa osiągnięta wysokość (w pikselach) względem punktu startu.

### Rodzaje platform

| Rodzaj | Wygląd | Zachowanie | Szansa |
|---|---|---|---|
| zwykła | zielona | odbija gracza (skok 213 px) | 70% |
| sprężyna | niebieska z żółtą sprężyną | odbija 1,5 razy mocniej (skok 480 px) | 10% |
| krucha | brązowa z pęknięciami | odbija gracza raz i znika | 20% |

Platforma startowa pod graczem jest zawsze zwykła.

## Funkcje

- menu główne, pauza i ekran końca gry,
- zapis i wczytanie stanu gry (jeden slot, plik tekstowy),
- trzy rodzaje platform (polimorfizm),
- generator platform z gwarancją osiągalności każdego skoku,
- tło w kratkę przesuwające się razem z kamerą, postać z oczami patrzącymi w stronę ruchu,
- automatyczna pauza po utracie fokusu przez okno.

## Sterowanie

| Stan | Klawisze |
|---|---|
| menu | `Enter` nowa gra, `L` wczytaj zapis, `Esc` wyjście |
| rozgrywka | `A` / `D` lub strzałki ruch, `P` pauza, `Esc` menu |
| pauza | `P` lub `Enter` wznów, `S` zapisz, `L` wczytaj, `Esc` menu |
| koniec gry | `Enter` jeszcze raz, `Esc` menu |

## Wymagania i budowanie

Projekt był budowany i uruchamiany w konfiguracji:

- Windows, MSYS2 UCRT64 z kompilatorem g++ (15.2.0) i `mingw32-make`,
- CMake co najmniej 3.28,
- Git,
- połączenie z internetem przy pierwszej konfiguracji (CMake pobiera SFML 3.1.0 z GitHuba przez `FetchContent`),
- plik czcionki `assets/czcionka.ttf` (dowolna czcionka z otwartą licencją, jeden plik `.ttf`).

Budowanie i uruchomienie (PowerShell, w katalogu głównym repozytorium):

```powershell
cmake -B build -G "MinGW Makefiles"
cmake --build build --target doodle -j 8
.\build\doodle.exe
```

Pierwsze budowanie trwa kilka minut, bo kompiluje się też SFML. Jeśli SFML zbudował się jako biblioteki dynamiczne, CMake kopiuje potrzebne pliki `.dll` obok `doodle.exe`.

Ścieżki do czcionki i pliku zapisu przekazuje do programu CMake (definicje `SCIEZKA_ASSETOW` i `SCIEZKA_ZAPISU`), więc gra działa niezależnie od katalogu, z którego ją uruchomisz. Plik zapisu to `build/zapis_gry.txt`.

## Struktura projektu

```text
doodle/
├── CMakeLists.txt
├── assets/
│   └── czcionka.ttf
└── src/
    ├── main.cpp
    ├── logika/                    logika gry, bez SFML (biblioteka "logika")
    │   ├── Wektor.h
    │   ├── Stan_sterowania.h
    │   ├── stale.h
    │   ├── Rodzaj_platformy.h
    │   ├── Gracz.h / .cpp
    │   ├── Platforma.h / .cpp
    │   ├── Platforma_sprezyna.h / .cpp
    │   ├── Platforma_krucha.h / .cpp
    │   ├── Fabryka_platform.h / .cpp
    │   ├── Generator_platform.h / .cpp
    │   ├── Kolizje.h / .cpp
    │   ├── Swiat.h / .cpp
    │   └── Zapis_gry.h / .cpp
    └── sfml/                      warstwa SFML (okno, rysowanie, wejście)
        ├── Gra.h / .cpp
        ├── Rysowanie.h / .cpp
        ├── Interfejs.h / .cpp
        └── Obsluga_wejscia.h / .cpp
```

W CMake logika jest osobną biblioteką statyczną `logika` (bez SFML), a plik wykonywalny `doodle` linkuje ją razem z SFML.

## Architektura

Diagramy są w formacie Mermaid i renderują się na GitHubie.

### Warstwy i zależności

Wszystkie strzałki między warstwami prowadzą z warstwy SFML do logiki. Żadna klasa z `src/logika` nie zna SFML, więc logikę można kompilować i uruchamiać bez okna i biblioteki graficznej. Linia ciągła oznacza silną więź (posiadanie, tworzenie), przerywana oznacza użycie.

```mermaid
flowchart TB
    main["main.cpp"]

    subgraph SFML["Warstwa SFML - src/sfml"]
        Gra["Gra"]
        Rysowanie["Rysowanie"]
        Interfejs["Interfejs"]
        Obsluga["Obsluga_wejscia"]
    end

    subgraph LOGIKA["Warstwa logiki - src/logika, bez SFML"]
        Swiat["Swiat"]
        Zapis["Zapis_gry"]
        Generator["Generator_platform"]
        Fabryka["Fabryka_platform"]
        Kolizje["Kolizje"]
        Gracz["Gracz"]
        Platforma["Platforma, Platforma_sprezyna, Platforma_krucha"]
        Proste["Wektor, stan_sterowania, stale"]
    end

    Biblioteka(["Biblioteka SFML"])
    Plik[("zapis_gry.txt")]

    main --> Gra
    Gra -->|"posiada"| Swiat
    Gra -->|"posiada"| Rysowanie
    Gra -->|"posiada"| Interfejs
    Gra -.->|"wywoluje"| Obsluga
    Gra -.->|"wywoluje"| Zapis
    Rysowanie -.->|"tylko odczyt"| Swiat

    Gra -.-> Biblioteka
    Rysowanie -.-> Biblioteka
    Interfejs -.-> Biblioteka
    Obsluga -.-> Biblioteka

    Zapis -.->|"zapisz, wczytaj"| Swiat
    Zapis --> Plik
    Swiat -->|"posiada"| Gracz
    Swiat -->|"posiada, unique_ptr"| Platforma
    Swiat -->|"posiada"| Generator
    Swiat -.->|"wywoluje"| Kolizje
    Swiat -.->|"odtwarza platformy"| Fabryka
    Generator -.->|"tworzy przez"| Fabryka
    Fabryka -->|"tworzy"| Platforma
    Kolizje -.->|"czyta"| Gracz
    Kolizje -.->|"czyta"| Platforma
    Platforma -.->|"parametr reakcji"| Gracz
    Gracz --> Proste
    Platforma --> Proste

    classDef sfml fill:#dbeafe,stroke:#2563eb,color:#000
    classDef logika fill:#dcfce7,stroke:#16a34a,color:#000
    class Gra,Rysowanie,Interfejs,Obsluga sfml
    class Swiat,Zapis,Generator,Fabryka,Kolizje,Gracz,Platforma,Proste logika
```

### Klasy i relacje

Romb wypełniony oznacza kompozycję (obiekt jest częścią właściciela), trójkąt dziedziczenie, linia przerywana zależność (użycie).

```mermaid
classDiagram
    class Gra {
        -okno_
        -swiat_
        -rysowanie_
        -interfejs_
        -zegar_
        -stan_
        -sciezka_zapisu_
        +uruchom()
    }
    class Stan_gry {
        <<enumeration>>
        menu
        rozgrywka
        pauza
    }
    class Rysowanie {
        +rysuj(okno, swiat)
    }
    class Interfejs {
        -czcionka_
        +rysuj_menu(okno, komunikat)
        +rysuj_pauze(okno, komunikat)
        +rysuj_wynik(okno, wynik)
        +rysuj_koniec_gry(okno, wynik)
    }
    class Obsluga_wejscia {
        <<statyczna>>
        +odczytaj() stan_sterowania
    }
    class Swiat {
        -gracz_
        -platformy_
        -generator_
        -gorna_krawedz_widoku_
        -najwyzsze_y_gracza_
        -koniec_gry_
        +aktualizuj(dt, sterowanie)
        +zapisz(strumien)
        +wczytaj(strumien) bool
        +wynik() int
    }
    class Zapis_gry {
        <<statyczna>>
        +zapisz(swiat, sciezka) bool
        +wczytaj(swiat, sciezka) bool
    }
    class Generator_platform {
        -los_
        -ostatnie_x_
        -ostatnie_y_
        +generuj(do_y)
        +zapisz(strumien)
        +wczytaj(strumien) bool
    }
    class Fabryka_platform {
        <<statyczna>>
        +utworz(rodzaj, pozycja, szerokosc, wysokosc)
    }
    class Kolizje {
        <<statyczna>>
        +czy_laduje(gracz, platforma) bool
    }
    class Gracz {
        -pozycja_
        -predkosc_
        -poprzednia_pozycja_
        +aktualizuj(dt, sterowanie)
        +odbij(mnoznik)
        +zawin_poziomo(szerokosc)
        +zapisz(strumien)
        +wczytaj(strumien) bool
    }
    class Platforma {
        -pozycja_
        -szerokosc_
        -wysokosc_
        +reakcja_na_ladowanie(gracz)
        +rodzaj() Rodzaj_platformy
        +czy_aktywna() bool
        +zapisz(strumien)
    }
    class Platforma_sprezyna {
        +reakcja_na_ladowanie(gracz)
        +rodzaj() Rodzaj_platformy
    }
    class Platforma_krucha {
        -zlamana_
        +reakcja_na_ladowanie(gracz)
        +rodzaj() Rodzaj_platformy
        +czy_aktywna() bool
    }
    class Rodzaj_platformy {
        <<enumeration>>
        zwykla
        sprezyna
        krucha
    }
    class Wektor {
        <<struct>>
        +x
        +y
    }
    class stan_sterowania {
        <<struct>>
        +lewo
        +prawo
    }

    Gra *-- Swiat
    Gra *-- Rysowanie
    Gra *-- Interfejs
    Gra --> Stan_gry
    Gra ..> Obsluga_wejscia : wywoluje
    Gra ..> Zapis_gry : wywoluje
    Rysowanie ..> Swiat : czyta
    Zapis_gry ..> Swiat : zapisuje i wczytuje

    Swiat *-- Gracz
    Swiat *-- Generator_platform
    Swiat "1" *-- "0..*" Platforma : przechowuje unique_ptr
    Swiat ..> Kolizje : wywoluje
    Swiat ..> Fabryka_platform : odtwarza z zapisu

    Generator_platform ..> Fabryka_platform : tworzy platformy
    Fabryka_platform ..> Platforma
    Fabryka_platform ..> Platforma_sprezyna
    Fabryka_platform ..> Platforma_krucha

    Platforma <|-- Platforma_sprezyna
    Platforma <|-- Platforma_krucha
    Platforma ..> Rodzaj_platformy
    Platforma ..> Gracz : reakcja_na_ladowanie

    Kolizje ..> Gracz : czyta
    Kolizje ..> Platforma : czyta

    Gracz *-- Wektor
    Platforma *-- Wektor
    Gracz ..> stan_sterowania : parametr
    Obsluga_wejscia ..> stan_sterowania : zwraca
```

### Stany aplikacji

Stan menu, rozgrywki i pauzy przechowuje `Gra` (pole `stan_`). "Koniec gry" nie jest osobnym stanem aplikacji, tylko flagą `koniec_gry` w `Swiat` (ekran końca gry rysowany jest podczas stanu rozgrywki).

```mermaid
stateDiagram-v2
    state "Koniec gry" as KoniecGry

    [*] --> Menu
    Menu --> Rozgrywka : Enter, nowa gra
    Menu --> Pauza : L, wczytanie zapisu
    Menu --> [*] : Esc, wyjscie

    Rozgrywka --> Pauza : P lub utrata fokusu
    Rozgrywka --> Menu : Esc
    Rozgrywka --> KoniecGry : spadek poza ekran

    Pauza --> Rozgrywka : P lub Enter
    Pauza --> Pauza : S zapis, L wczytanie
    Pauza --> Menu : Esc

    KoniecGry --> Rozgrywka : Enter, nowa gra
    KoniecGry --> Menu : Esc
```

### Jedna klatka rozgrywki

Kolejność kroków w `Swiat::aktualizuj` ma znaczenie: kolizje liczone są po ruchu gracza (potrzebna jest pozycja sprzed i po ruchu), a generowanie po przesunięciu widoku (od niego zależy `do_y`).

```mermaid
sequenceDiagram
    participant G as Gra
    participant W as Obsluga_wejscia
    participant S as Swiat
    participant P as Gracz
    participant K as Kolizje
    participant Pl as Platforma
    participant Gen as Generator_platform
    participant R as Rysowanie

    G->>W: odczytaj()
    W-->>G: stan_sterowania
    G->>S: aktualizuj(dt, sterowanie)
    S->>P: aktualizuj(dt, sterowanie)
    S->>P: zawin_poziomo(szerokosc_ekranu)
    loop dla kazdej platformy, do pierwszego trafienia
        S->>K: czy_laduje(gracz, platforma)
        K-->>S: true lub false
    end
    opt gracz wyladowal
        S->>Pl: reakcja_na_ladowanie(gracz)
        Pl->>P: odbij(mnoznik)
    end
    S->>S: przesun_widok()
    S->>Gen: generuj(do_y)
    Gen-->>S: lista nowych platform
    S->>S: usun_platformy_spod_ekranu()
    S->>S: sprawdz_koniec_gry()
    G->>R: rysuj(okno, swiat)
```

### Zapis i wczytanie gry

Wczytywanie odbywa się do świata tymczasowego i dopiero po pełnym sukcesie podmienia aktualny świat, więc uszkodzony plik nie psuje trwającej gry.

```mermaid
sequenceDiagram
    participant G as Gra
    participant Z as Zapis_gry
    participant S as Swiat
    participant T as Swiat tymczasowy
    participant F as Fabryka_platform
    participant Plik as zapis_gry.txt

    Note over G,Plik: Zapis - klawisz S w pauzie
    G->>Z: zapisz(swiat, sciezka)
    Z->>Plik: naglowek DOODLE_ZAPIS 1
    Z->>S: zapisz(strumien)
    S->>Plik: EKRAN, SWIAT, GRACZ, GENERATOR, LOS, PLATFORMY
    Z-->>G: true lub false

    Note over G,Plik: Wczytanie - klawisz L
    G->>Z: wczytaj(swiat, sciezka)
    Z->>Plik: odczyt naglowka
    Z->>T: utworz tymczasowy swiat
    Z->>T: wczytaj(strumien)
    T->>F: utworz(rodzaj, pozycja, wymiary) dla kazdej platformy
    alt plik poprawny
        Z->>S: przenies stan z tymczasowego
        Z-->>G: true
    else plik uszkodzony
        Z-->>G: false, swiat bez zmian
    end
```

## Opis klas

### Logika (`src/logika`)

| Klasa | Odpowiedzialność |
|---|---|
| `Wektor`, `stan_sterowania` | proste struktury danych (para liczb, stan klawiszy lewo/prawo) |
| `Gracz` | ruch (grawitacja, sterowanie), odbicie, zawijanie krawędzi ekranu, zapamiętanie pozycji z poprzedniej klatki, zapis i odczyt własnego stanu |
| `Platforma` | jedna platforma: pozycja, wymiary, domyślna reakcja na lądowanie (odbicie), `rodzaj()` i `czy_aktywna()` jako metody wirtualne |
| `Platforma_sprezyna` | odbicie z mnożnikiem 1,5 |
| `Platforma_krucha` | odbicie raz, potem `czy_aktywna()` zwraca `false` i `Swiat` ją usuwa |
| `Rodzaj_platformy` | wyliczenie rodzajów (używane przez rysowanie, fabrykę i zapis) |
| `Fabryka_platform` | jedyne miejsce, które zna wszystkie klasy platform: tworzy platformę właściwej klasy z `Rodzaj_platformy` |
| `Generator_platform` | losowe schody platform nad widokiem z gwarancją osiągalności, własny silnik losowy z ziarnem |
| `Kolizje` | klasa bez stanu: czy gracz w tej klatce wylądował na górnej krawędzi platformy |
| `Swiat` | właściciel stanu gry (gracz, platformy, generator, widok, wynik) i kolejności kroków w klatce |
| `Zapis_gry` | zapis i odczyt świata do pliku, wczytywanie przez obiekt tymczasowy |

### SFML (`src/sfml`)

| Klasa | Odpowiedzialność |
|---|---|
| `Gra` | okno, pętla główna, zegar (`dt`), stany aplikacji (menu, rozgrywka, pauza), obsługa klawiszy, łączenie świata z rysowaniem |
| `Rysowanie` | rysuje tło w kratkę, platformy i gracza (tylko odczyt `Swiat`, przeliczenie współrzędnych świata na ekran) |
| `Interfejs` | napisy: menu, pauza, wynik, koniec gry, komunikaty; właściciel czcionki |
| `Obsluga_wejscia` | zamienia stan klawiatury na `stan_sterowania` |

## Fizyka i generator platform

Okno ma 400 × 640 px, oś `y` rośnie w dół (skok to prędkość ujemna), a ruch liczony jest w jednostkach na sekundę razy `dt`.

Jedna klatka `Gracz::aktualizuj` (grawitacja `g = 1500`, prędkość pozioma 300):

1. `poprzednia_pozycja_ = pozycja_`,
2. prędkość pozioma ustawiana ze sterowania (lewo −300, prawo +300, nic lub oba 0),
3. `predkosc_.y += g · dt`,
4. `pozycja_ += predkosc_ · dt`.

Przy 60 klatkach na sekundę `dt ≈ 0,0167 s`, więc prędkość pionowa rośnie o `1500 / 60 = 25` na klatkę. Ograniczenie `maks_dt = 0,05 s` chroni przed ogromnym krokiem po zatrzymaniu programu (np. przy `dt = 2` gracz przeleciałby około 6000 px w jednej klatce).

Skok ma **stałą** prędkość początkową `v = 800`, więc generator może policzyć, co da się osiągnąć:

| Wielkość | Wzór | Wynik |
|---|---|---|
| wysokość skoku | `h = v² / (2g) = 640000 / 3000` | 213,3 px |
| czas wznoszenia | `t = v / g = 800 / 1500` | 0,533 s |
| maks. odstęp pionowy | `0,75 · h` | 160 px |
| min. odstęp pionowy | stała | 60 px |
| zasięg poziomy | `0,75 · 300 · t` | 120 px |
| skok ze sprężyny | `(1,5 · 800)² / (2 · 1500) = 1 440 000 / 3000` | 480 px |

Współczynnik 0,75 (`margines_skoku`) to margines bezpieczeństwa.

`Generator_platform::generuj(do_y)` buduje platformy od ostatniej w górę, aż do `y <= do_y`. W każdym kroku losuje odstęp pionowy z przedziału [60; 160], nowe `x` w zasięgu ±120 px od poprzedniej platformy (przycięte do ekranu) i rodzaj platformy. `do_y` podaje `Swiat`: jeden ekran nad widokiem.

Gwarancje wynikają z konstrukcji, a nie z prawdopodobieństwa:

- brak nakładania: odstęp pionowy co najmniej 60 px, a platforma ma 15 px wysokości,
- brak ciągłego gruntu: na każdym poziomie jest jedna platforma o szerokości 80 z 400 px,
- osiągalność: odstęp pionowy najwyżej 160 px (poniżej wysokości skoku 213 px), przesunięcie poziome najwyżej 120 px.

Kolizje (`Kolizje::czy_laduje`) zwracają `true`, gdy spełnione są wszystkie cztery warunki:

1. gracz spada (`predkosc().y > 0`),
2. dolna krawędź gracza w poprzedniej klatce była nad górną krawędzią platformy lub na niej,
3. obecna dolna krawędź gracza jest na górnej krawędzi platformy lub pod nią,
4. gracz i platforma zachodzą na siebie w poziomie (nierówności ostre).

Warunki 2 i 3 razem wykrywają *przejście* przez linię platformy między klatkami, więc nawet duży krok czasu nie pozwala przelecieć przez cienką platformę.

### Stałe (`stale.h`)

| Stała | Wartość | Znaczenie |
|---|---|---|
| `grawitacja` | 1500 | przyspieszenie, px/s² |
| `predkosc_pozioma` | 300 | prędkość ruchu w bok, px/s |
| `predkosc_skoku` | 800 | prędkość początkowa skoku, px/s |
| `szerokosc_ekranu`, `wysokosc_ekranu` | 400, 640 | rozmiar okna |
| `szerokosc_gracza`, `wysokosc_gracza` | 40, 40 | rozmiar gracza |
| `szerokosc_platformy`, `wysokosc_platformy` | 80, 15 | rozmiar platformy |
| `margines_skoku` | 0,75 | jaką część skoku wykorzystuje generator |
| `min_odstep_platform` | 60 | minimalny odstęp pionowy |
| `mnoznik_sprezyny` | 1,5 | mnożnik odbicia sprężyny |
| `szansa_sprezyny`, `szansa_kruchej` | 0,1, 0,2 | prawdopodobieństwa rodzajów |
| `maks_dt` | 0,05 | maksymalny krok czasu |
| `rozmiar_kratki` | 20 | rozmiar kratki tła |

Wszystkie liczby, od których zależy osiągalność platform, są w jednym miejscu. Prędkość skoku używana przez gracza i przez generator pochodzi z tej samej stałej.

## Zapis gry

Plik tekstowy `zapis_gry.txt` z nagłówkiem i wersją formatu, dzięki czemu wczytywanie od razu odrzuca plik uszkodzony lub niepasujący. Liczby `float` zapisywane są z 9 cyframi znaczącymi (`max_digits10`), więc po wczytaniu są identyczne. Zapisywany jest też pełny stan generatora losowego, żeby kolejne platformy powstawały tak samo, jak bez przerwy.

```text
DOODLE_ZAPIS 1
EKRAN 400 640
SWIAT -130.5 -128.5 540 0
GRACZ 182.5 301.25 300 -412.5 181 297
GENERATOR 220.5 -801.75
LOS 3481223145 ... (około 625 liczb)
PLATFORMY 11
0 160 580 80 15
2 220.5 480 80 15
```

Wiersze oznaczają: rozmiar ekranu, widok i wynik (górna krawędź widoku, najwyższe `y` gracza, początkowe `y`, flaga końca gry), gracz (pozycja, prędkość, poprzednia pozycja), generator (ostatnia platforma, stan generatora losowego), platformy (rodzaj 0 zwykła, 1 sprężyna, 2 krucha, pozycja, wymiary).

## Decyzje projektowe

- **Dwie warstwy.** Logika nie zna SFML, więc da się ją kompilować w izolacji, a wymiana biblioteki graficznej dotyczy tylko `src/sfml`.
- **Własność obiektów.** `Swiat` jest właścicielem gracza, generatora i platform (`std::vector<std::unique_ptr<Platforma>>`). Platformy tworzy generator (przez fabrykę), a `Swiat` je przejmuje i usuwa, gdy znikną poniżej widoku. W projekcie nie ma `new` ani `delete`.
- **Polimorfizm platform.** Metody wirtualne i wirtualny destruktor. Platformy trzymane są przez wskaźniki, bo wektor obiektów obciąłby klasy pochodne (*slicing*). `Swiat` wywołuje `reakcja_na_ladowanie` i `czy_aktywna` nie znając rodzaju platformy.
- **`rodzaj()` zamiast koloru.** Logika nie może znać `sf::Color`, więc mówi tylko, czym jest platforma, a `Rysowanie` dobiera wygląd.
- **Fabryka platform.** Jedno miejsce zna wszystkie klasy platform. Korzystają z niego generator i wczytywanie zapisu.
- **Hermetyzacja.** Pola prywatne, gettery `const`, brak setterów. Stan zmieniają metody z sensem domenowym (`aktualizuj`, `odbij`, `zawin_poziomo`). Obiekty same zapisują i wczytują swój stan.
- **`const` i referencje.** `const Swiat&` w rysowaniu gwarantuje tylko odczyt, a `Gracz&` w `reakcja_na_ladowanie` pozwala zmienić oryginał, a nie kopię.
- **Stały skok.** Stała wysokość skoku pozwala generatorowi gwarantować osiągalność każdej platformy.
- **Krucha platforma odbija raz.** Generator tworzy jedną platformę na poziom. Gdyby jedyna platforma na poziomie nie odbijała, gra mogłaby być nie do przejścia.
- **Bezpieczne wczytywanie.** Wczytywanie do obiektu tymczasowego, podmiana dopiero po sukcesie.
- **Czas.** Ruch zależy od `dt`, a nie od liczby klatek, z ograniczeniem `maks_dt`.

## Jak dodać nowy rodzaj platformy

1. Nowa klasa pochodna od `Platforma` z `reakcja_na_ladowanie` (opcjonalnie `czy_aktywna`) i `rodzaj`.
2. Nowa wartość w `Rodzaj_platformy`.
3. Nowy `case` w `Fabryka_platform::utworz`.
4. Stała szansy w `stale.h` i gałąź wyboru rodzaju w `Generator_platform::generuj`.
5. Nowy `case` w `Rysowanie::rysuj_platformy` (wygląd).
6. Nowy plik `.cpp` w `add_library(logika ...)` w `CMakeLists.txt`.

`Swiat`, `Kolizje` i obsługa zapisu nie wymagają zmian: zapis i wczytanie obsługują nowy rodzaj automatycznie przez numer rodzaju i fabrykę.

## Ograniczenia i pomysły na rozwój

- na każdym poziomie jest jedna platforma (świadome uproszczenie: z niego wynika brak nakładania i ciągłego gruntu),
- kolizje działają tylko od góry (jak w oryginalnym Doodle Jump),
- jeden slot zapisu, zapis tylko z pauzy,
- zapis z okna o innych wymiarach jest odrzucany,
- pomysły: kolejne rodzaje platform (ruchoma), bonusy i przeciwnicy, tabela najlepszych wyników, kilka slotów zapisu.
