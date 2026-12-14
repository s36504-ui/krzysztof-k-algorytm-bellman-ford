# Projekt: algorytm Bellmana-Forda

## Zawartość

- `bellman_ford.hpp` - implementacja funkcji Bellmana-Forda,
- `bellman_ford.cpp` - prosty program wczytujący graf z wejścia standardowego,
- `test/test_bellman_ford.cpp` - testy automatyczne,
- `test_cases.txt` - opis sześciu testów i ich oczekiwanych wyników,
- `compile_test.ps1` - kompilacja i uruchomienie testów,
- `referat_bellman_ford.md` - referat gotowy do wydruku,
- `schemat_bellman_ford.svg` - schemat blokowy do wydruku,
- `plan_prezentacji.md` - instrukcja krótkiej prezentacji przy tablicy.

## Dane wejściowe

```text
n m s
u v w
...
```

Przykład:

```text
4 4 0
0 1 5
1 2 7
2 3 -2
0 3 20
```

## Kompilacja i test

W VS Code naciśnij `Ctrl+Shift+B`. Zadanie skompiluje program i testy.
Możesz też uruchomić skrypt w terminalu:

```powershell
.\compile_test.ps1
```

Konfiguracja projektu wskazuje kompilator zainstalowany przez WinGet.
Jeśli IntelliSense nadal podkreśla nagłówki, otwórz folder projektu w VS Code
i uruchom polecenia `C/C++: Reset IntelliSense Database`, a następnie
`Developer: Reload Window`.

## Uruchomienie programu

Naciśnij `F5`, wybierz konfigurację `Uruchom Bellmana-Forda` i wpisz dane
do otwartego okna konsoli. Możesz też uruchomić skompilowany program ręcznie:

```powershell
.\bellman_ford.exe
```

Przykładowe dane wejściowe znajdują się w `test_cases.txt`.
