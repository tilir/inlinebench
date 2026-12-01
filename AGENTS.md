# inline-bench

Проект измеряет влияние инлайна на пустой вызов и шаффл Фишера — Йетса.
Бенчмарк написан на C++20 и использует Folly Benchmark. Для сборки подходят
GCC и Clang. Ruby запускает серию измерений, а gnuplot строит график.

- `benchmark.cpp` регистрирует обе версии и разбирает `--elements` и `--seed`.
- `work.h` содержит общее тело работы. `work.cpp` содержит внешние вызовы.
  Сохраняйте отдельную единицу трансляции и отключённый LTO для сравнения.
- Инициализируйте обе версии одинаковыми массивами и seed. Используйте
  стандартные целые типы без фиксированной ширины и
  `folly::doNotOptimizeAway` для сохранения результата шаффла.
- `run.rb` считает медианы, а `plot.gp` строит график по `timings.tsv`.

Для проверки выполните:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
SEED=123 RUNS=1 cmake --build build --target plot-inline-bench plot-inline-bench-nounroll
```

Путь к установленной Folly задаётся через `-DFOLLY_PATH=/path/to/folly`, по умолчанию используется
`../folly/install`. Результаты находятся в `build/results/` и
`build/results-no-unroll/` соответственно.
