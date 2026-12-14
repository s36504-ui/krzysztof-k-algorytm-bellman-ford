# Referat: algorytm Bellmana-Forda

**Przedmiot:** Algorytmika Praktyczna (ALP)  
**Temat:** wyznaczanie najkrótszych ścieżek w grafie z wagami  

---

## 1. Wstęp

Graf skierowany jest reprezentowany przez zbiór wierzchołków oraz krawędzi
skierowanych. Każda krawędź `(u, v, w)` ma wagę `w`, która może być dodatnia,
ujemna lub zerowa. Celem algorytmu Bellmana-Forda jest wyznaczenie najkrótszej
drogi od ustalonego wierzchołka źródłowego `s` do pozostałych wierzchołków.

Algorytm wykorzystuje relaksację krawędzi. Jeśli dla krawędzi `u -> v`
znana droga do `u` pozwala dojść do `v` taniej niż dotychczasowa wartość,
to wartość dla `v` oraz poprzednik są aktualizowane:

```text
d[v] = min(d[v], d[u] + w(u, v))
```

Dodatkową zaletą względem algorytmu Dijkstry jest obsługa ujemnych wag
krawędzi. Nie można jednak wykonywać go na grafach zawierających osiągalny
ujemny cykl: długość drogi mogłaby być zmniejszana bez ograniczenia. W takim
przypadku algorytm powinien tylko zasygnalizować wystąpienie tego cyklu.

Typowe zastosowania algorytmu:

- wyznaczanie tras w sieciach teleinformatycznych,
- analiza zależności i kosztów, w tym ujemnych przepływów,
- algorytmy routingu, np. starsze wersje protokołów wektorów odległości,
- wykrywanie arbitrażu walutowego,
- wykrywanie ujemnych cykli w grafach zależności,
- obliczanie najkrótszych ścieżek w grafach, które zawierają ujemne wagi.

---

## 2. Zasada działania

Niech `n` oznacza liczbę wierzchołków, a `m` liczbę krawędzi.

1. Wartość dystansu dla źródła ustawia się na `0`.
2. Wartości pozostałych wierzchołków ustawia się na nieskończoność.
3. Tablica poprzedników jest początkowo pusta (`-1`).
4. Dla `n - 1` iteracji przeglądane są wszystkie krawędzie.
5. Jeśli wykona się relaksację, zapisuje się nowy dystans i poprzednika.
6. Jeśli po pełnym przejściu nie nastąpiła żadna relaksacja, kończy się
   wcześniejsze obliczenia.
7. Po `n - 1` iteracjach wykonywane jest dodatkowe przejście. Jeśli którakolwiek
   krawędź może zostać jeszcze zrelaksowana, istnieje osiągalny ujemny cykl.

Pętla jest ograniczona do `n - 1` przejść, ponieważ najkrótsza prosta ścieżka
nie może mieć więcej niż `n - 1` krawędzi.

### Schemat blokowy

![Schemat blokowy algorytmu Bellmana-Forda](schemat_bellman_ford.svg)

### Kod implementacji

```cpp
struct Edge {
    int u;
    int v;
    long long w;
};

BellmanFordResult bellmanFord(
    int vertexCount,
    const std::vector<Edge>& edges,
    int source
) {
    const long long infinity =
        std::numeric_limits<long long>::max() / 4;

    BellmanFordResult result;
    result.distance.assign(vertexCount, infinity);
    result.parent.assign(vertexCount, -1);
    result.negativeCycle = false;
    result.distance[source] = 0;

    for (int iteration = 1;
         iteration < vertexCount;
         ++iteration) {
        bool changed = false;

        for (const Edge& edge : edges) {
            if (result.distance[edge.u] == infinity)
                continue;

            long long candidate =
                result.distance[edge.u] + edge.w;
            if (candidate < result.distance[edge.v]) {
                result.distance[edge.v] = candidate;
                result.parent[edge.v] = edge.u;
                changed = true;
            }
        }

        if (!changed)
            break;
    }

    for (const Edge& edge : edges) {
        if (result.distance[edge.u] == infinity)
            continue;

        if (result.distance[edge.u] + edge.w <
            result.distance[edge.v]) {
            result.negativeCycle = true;
            break;
        }
    }

    return result;
}
```

Kod zapisano również w plikach
[bellman_ford.hpp](bellman_ford.hpp),
[bellman_ford.cpp](bellman_ford.cpp) i
[test/test_bellman_ford.cpp](test/test_bellman_ford.cpp).

---

## 3. Złożoność obliczeniowa

Złożoność obliczeniowa:

| Element | Złożoność |
|---|---:|
| Czas w przypadku pesymistycznym | `O(n · m)` |
| Czas w przypadku optymistycznym | `O(m)` |
| Pamięć | `O(n)` |
| Dodatkowe miejsce na krawędzie | `O(m)` |

Przy `n - 1` iteracjach i `m` krawędziach każda iteracja przegląda wszystkie
krawędzie, więc wynik pesymistyczny wynosi `O(nm)`. Wariant rozbudowyany
zwykle działa szybciej dzięki wcześniejszemu zakończeniu, gdy jedna pełna
iteracja nie zmieniła żadnej odległości.

Jeśli graf jest uporządkowany, pełne przejścia mogą wymagać dokładnie `n - 1`
iteracji. W grafie rzadkim można użyć kolejki (algorytm SPFA), aby czasami
unikać przeglądania wszystkich krawędzi. Jest to odmiana Bellmana-Forda,
a nie podstawowy wariant opisany w referacie.

W porównaniu z algorytmem Dijkstry:

- Dijkstra: szybszy dla grafów bez ujemnych wag, zwykle `O((n+m) log n)`.
- Bellman-Ford: wolniejszy, ale pozwala na ujemne wagi i wykrywa ujemne cykle.

---

## 4. Opis zbioru testowego i eksperymenty

### 4.1 Zbiór testowy

Pełne dane wejściowe znajdują się w
[test_cases.txt](test_cases.txt). Testy automatyczne znajdują się w
[test/test_bellman_ford.cpp](test/test_bellman_ford.cpp).

Format wejścia programu:

```text
n m s
u1 v1 w1
u2 v2 w2
...
```

gdzie:

- `n` - liczba wierzchołków,
- `m` - liczba krawędzi,
- `s` - numer wierzchołka źródłowego,
- `u v w` - krawędź skierowana z `u` do `v` o wadze `w`.

Zestaw testowy obejmuje sześć grup:

| Test | Cel | Oczekiwany rezultat |
|---|---|---|
| T1 | Dodatnie i ujemne krawędzie bez ujemnego cyklu | Poprawne dystanse dla wszystkich osiagalnych wierzchołków |
| T2 | Wierzchołki nieosiagalne | Dystans `INF` |
| T3 | Ujemne krawędzie | Poprawne ścieżki pomimo ujemnych wag |
| T4 | Osiagalny ujemny cykl | `NEGATIVE_CYCLE` |
| T5 | Ujemny cykl poza zasięgiem źródła | Brak informacji o cyklu dla ścieżek źródłowych |
| T6 | Późna relaksacja i kilka tras | Najkrótsza wartość po uwzględnieniu wszystkich ścieżek |

Przykład uruchomienia programu:

```text
5 7 0
0 1 6
0 2 7
1 3 5
1 2 -2
2 3 4
2 4 1
3 4 -3
```

Oczekiwane wartości:

```text
d[0]=0
d[1]=6
d[2]=4
d[3]=8
d[4]=5
```

### 4.2 Eksperyment 1: wpływ liczby wierzchołków

Cel: sprawdzić, jak rośnie czas wykonywania przy stałej strategii testowej
i zwiększaniu liczby wierzchołków.

Metoda:

1. Tworzyć graf skierowany z `n` wierzchołkami.
2. Dodawać krawędzie w kolejności prowadzącej do relaksacji w jednej pasuje.
3. Uruchamiać algorytm kilka razy i mierzyć średni czas.
4. Porównywać liczebność `n = 100`, `200`, `400`, `800`.

Oczekiwanie teoretyczne: dla grafu o tej samej średniej liczbie krawędzi na
wierzchołek czas powinien rosnąć w sposób zbliżony do liniowego względem `n`
kilkanaście razy przy tych rozmiarach. Dla pełnego grafu, czas rośnie silniej,
ponieważ liczba krawędzi rośnie kwadratowo.

### 4.3 Eksperyment 2: wpływ liczby krawędzi

Cel: potwierdzić zależność kosztu jednej iteracji od liczby krawędzi.

Metoda:

1. Utrzymać stałą liczbę wierzchołków `n = 200`.
2. Zbudować graf z `m = 200, 400, 800, 1600, 3200`.
3. Stosować tę samą maszynę pomiarową i tę samą liczbę powtórzeń.
4. Zmierzyć czas oraz liczbę iteracji.

Przewidywany wynik: przy stałym `n` podwojenie `m` w przybliżeniu podwaja czas
jednej pełnej iteracji. Jeśli graf kończy się wcześniej, wynik może różnić się
od pełnego optimum.

### 4.4 Eksperyment 3: relaksacja najszybsza i najwolniejsza

Cel: porównać sytuację, w której algorytm kończy się po jednej iteracji,
z sytuacją wymagającą wielu iteracji.

- Przypadek szybki: krawędzie występują w kolejności zgodnej ze źródłem
  i ich wartości nie ulegają poprawieniu po pierwszym przejściu.
- Przypadek wolny: krawędzie są ułożone przeciwnie do topologicznego kierunku
  lub każda iteracja poprawia tylko jeden kolejny wierzchołek.
- Przypadek negatywny: po `n - 1` iteracjach dodatkowe przejście wykrywa cykl.

W drugim przypadku oczekuje się zbliżenia do pesymistycznej złożoności
`O(nm)`. W pierwszym przypadku warunek `changed == false` pozwala zakończyć
algorytm przed pełną liczbą `n - 1` przejść.

### 4.5 Kompilacja i testy

W folderze projektu uruchom skrypt PowerShell:

```powershell
.\compile_test.ps1
```

Skrypt wybiera dostępny kompilator `clang++`, `g++` lub MSVC.
Po kompilacji uruchamia wszystkie testy automatyczne.

Uruchomienie programu:

```powershell
.\bellman_ford.exe
5 7 0
0 1 6
0 2 7
1 3 5
1 2 -2
2 3 4
2 4 1
3 4 -3
```

W środowisku PowerShell można przekazać dane przez plik:

```powershell
Get-Content test_cases.txt
```

Plik `test_cases.txt` zawiera opis wszystkich przypadków, ale nie należy
podawać jego nagłówków jako danych wejściowych programu.

---

## 4.6 Wpływ negatywnych cyklów

Ujemny cykl to cykl, w którym suma wag wszystkich krawędzi jest mniejsza od 0.
Dla osiagalnego ujemnego cyklu można wielokrotnie przechodzić po cyklu i za
każdym przejściem uzyskiwać niższą wartość.

Przykład:

```text
0 -> 1: 1
1 -> 2: -3
2 -> 1: 1
```

Suma dwóch niezbędnych relacji cyklu wynosi `-2`, więc drogę do wierzchołka
`1` można poprawiać bez ograniczenia.

W rezultacie:

- algorytm nie może znaleźć minimalnego skończonego dystansu,
- nie należy traktować kolejnych aktualizacji jako prawidłowego wyniku,
- implementacja zwraca informację `NEGATIVE_CYCLE`,
- jeśli ujemny cykl jest nieosiagalny ze źródła, nie wpływa na wyniki dla
  pozostałych wierzchołków.

Standardowa implementacja wykrywa ujemny cykl w dodatkowej pętli po
`n - 1` iteracjach. Nie musi ona określać wszystkich wierzchołków cyklu,
tylko stwierdzić, że taki cykl istnieje.

---

## 5. Podsumowanie

Algorytm Bellmana-Forda oblicza najkrótsze ścieżki od jednego źródła do
pozostałych wierzchołków. Jego cechą wyróżniającą jest obsługa ujemnych wag
krawędzi oraz możliwość wykrycia ujemnego cyklu osiagalnego ze źródła.

Najważniejsze cechy:

- inicjalizacja źródła wartością `0`,
- pozostałe wierzchołki z wartością nieskończoność,
- relaksacja wszystkich krawędzi dokładnie do `n - 1` razy,
- wcześniejsze zakończenie po przejściu bez zmian,
- dodatkowe przejście wykrywające ujemny cykl,
- pesymistyczna złożoność czasowa `O(nm)`,
- złożoność pamięciowa `O(n)`,
- zastosowanie szczególnie tam, gdzie występują ujemne wagi.

Przy ograniczeniu braku ujemnych cykli algorytm daje poprawne najkrótsze
dystanse. W przypadku ujemnego cyklu należy zwrócić informację o błędzie
logiki grafu lub wykrytym arbitrażu zamiast przedstawiać nieskończonego
zmniejszania jako wynik.
