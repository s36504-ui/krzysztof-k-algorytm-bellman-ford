# Jak przedstawić algorytm przy tablicy

## Cel prezentacji

Celem nie jest czytanie referatu, lecz pokazanie metody w logicznym porządku:
co zna algorytm, jaką operację wykonuje i dlaczego kończy się po `n - 1`
iteracjach.

## Struktura 5-7 minut

### 1. Problem (30-45 sekund)

Powiedz:

> Bellman-Ford znajduje najkrótszą drogę od jednego wierzchołka źródłowego
> do pozostałych wierzchołków. Różni się od Dijkstry tym, że pozwala na
> ujemne wagi krawędzi.

Narysuj mały graf: `0 -> 1: 4`, `0 -> 2: 5`, `1 -> 2: -2`.

### 2. Tablice (1 minuta)

Narysuj trzy kolumny:

| Wierzchołek | Dystans | Poprzednik |
|---|---:|---:|
| 0 | 0 | -1 |
| 1 | INF | -1 |
| 2 | INF | -1 |

Wyjaśnij, że start dostaje `0`, pozostałe `INF`, a tablica poprzedników
pozwala odtworzyć drogę.

### 3. Relaksacja (1-2 minuty)

Zapisz wzór:

```text
if d[u] + w(u,v) < d[v]:
    d[v] = d[u] + w(u,v)
    parent[v] = u
```

Pokaż na przykładzie, dlaczego krawędź `1 -> 2` o wadze `-2` daje:

```text
d[2] = min(INF, d[1] + (-2)) = 2
```

### 4. Dlaczego n-1 iteracji (1 minuta)

Powiedz:

> Najkrótsza prosta droga może mieć co najwyżej n-1 krawędzi. Jedna iteracja
> może przesunąć informacje o dystansie jeszcze o jedną krawędź wzdłuż ścieżki.

Nie trzeba wypisywać pełnego dowodu, ale należy zaznaczyć, że graf prosty
bez cyklu nie może mieć ścieżki dłuższej niż `n - 1` krawędzi.

### 5. Negatywny cykl (1 minuta)

Narysuj przykład:

```text
1 -> 2: -3
2 -> 1: 1
```

Wyjaśnij:

> Po wykonaniu n-1 iteracji sprawdzamy, czy jakakolwiek krawędź nadal spełnia
> warunek relaksacji. Jeśli tak, oznacza to istnienie osiągalnego ujemnego cyklu.

### 6. Złożoność i zakończenie (30 sekund)

Powiedz:

```text
Czas: O(nm)
Pamięć: O(n)
```

Zakończ:

> Dijkstra jest szybszy, ale nie obsługuje ujemnych wag. Bellman-Ford jest wolniejszy,
> ale obsługuje ujemne krawędzie i wykrywa ujemne cykle.
