# Colorspace test

I saw this PR https://github.com/mitsuba-renderer/drjit/pull/453 and wanted to learn more about oklab.
Read the original author's work https://bottosson.github.io/posts/oklab/ and wanted to see it for myself.
Played with an online widget https://raphlinus.github.io/color/2021/01/18/oklab-critique.html and wanted to see perf.

The benchmark is rudimentary and trys to make each color mapping translate the same number of colors.

```
cmake -B build -S . -D DCMAKE_RELEASE_TYPE=Release
cmake --build build
./buid/src/demo
```

```
# All tests run with  CPU in performance mode

2025-09-29T22:15:45-07:00
Running ./build/src/bench
Run on (12 X 1586.73 MHz CPU s)
CPU Caches:
  L1 Data 48 KiB (x6)
  L1 Instruction 32 KiB (x6)
  L2 Unified 1280 KiB (x6)
  L3 Unified 12288 KiB (x1)
Load Average: 2.15, 1.54, 1.39
-----------------------------------------------------
Benchmark           Time             CPU   Iterations
-----------------------------------------------------
BM_rgb            316 ns          315 ns      2505937
BM_hsl            887 ns          887 ns       777212
BM_cielab        5177 ns         5176 ns       137734
BM_oklab         3992 ns         3990 ns       173854
```

For fun, you can see the colors in your terminal.
```
./build/src/demo
```
