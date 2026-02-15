# ContoCorrente_CLion (C++11)

Progetto d'esame C++11 con classi separate e unit test.

## Struttura
- `include/` header
- `src/` implementazione + app CLI
- `tests/` unit test
- `data/` CSV esempio

## Build (CLion)
Apri la cartella in CLion e avvia la build.

## Build da terminale
```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Eseguire l'app
```bash
./build/finance_app
```

## Eseguire i test
```bash
./build/finance_tests
```
