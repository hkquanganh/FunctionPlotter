#Function Plotter (C++ CLI)

Parse, evaluate, and visualize mathematical functions from the command line.  
By default, the tool prints **CSV** to stdout; with `--png` it renders a **PNG** plot (Cairo).

---

## Features
- Multiple expressions via repeated `--expr`
- CSV output with headers: `x,<expr1>,<expr2>,...`
- Optional PNG rendering (axes + ticks) via **Cairo**
- Configurable sample count, plot ranges, and image size

---

## File Structure
```
func_plotter/
├── arg_parser.cpp
├── arg_parser.h
├── build.sh
├── config.h
├── csv.cpp
├── csv.h
├── expression.cpp
├── expression.h
├── main.cpp
├── png.cpp
├── png.h
└── .vscode/settings.json
```

---

## Requirements
- **C++17** compiler (`g++` or `clang++`)
- **Cairo** development headers  
  - Ubuntu/Debian: `sudo apt install libcairo2-dev`
  - Arch: `sudo pacman -S cairo`
  - macOS (Homebrew): `brew install cairo`

---

## Build

### Option A: Provided script
```bash
chmod +x build.sh
./build.sh
# Produces ./func_plotter.exe (name is .exe but it’s a native binary)
```

### Option B: Manual compile
```bash
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -O2 \
    arg_parser.cpp expression.cpp csv.cpp png.cpp main.cpp \
    -o func_plotter.exe -lm -lcairo
```

### Option C: CMake (portable)
```bash
cmake -S . -B build
cmake --build build --config Release
# Executable at: build/func_plotter (POSIX) or build/func_plotter.exe (Windows)
```

> **Note:** The current repo names the output `func_plotter.exe` even on Linux/macOS for historical reasons. The CMake build will produce `func_plotter` on POSIX by default.

---

## Usage

### Basic
```bash
# CSV to stdout for a single expression
./func_plotter.exe --expr "sin(x)" --min -x -3.14 --max -x 3.14 --samples 100
```

### Multiple expressions
```bash
./func_plotter.exe \
  --expr "x^2" \
  --expr "sin(x)*x" \
  --min -x -5 --max -x 5 \
  --samples 200
```

### PNG rendering
```bash
# Render a 800x600 PNG
./func_plotter.exe \
  --expr "cos(x)" \
  --min -x -6.28 --max -x 6.28 \
  --img -width 800 --img -height 600 \
  --png plot.png
```

### CLI Options
```
usage: func_plotter [options]
Plots function expressions.

Options
  -h, --help                 Show help
  --expr <str>               Function expression (repeatable, ≥1 required)
  --samples <int>            Number of samples across the x-range
  --min -x <num>             Minimum x
  --max -x <num>             Maximum x
  --min -y <num>             Minimum y (PNG only)
  --max -y <num>             Maximum y (PNG only)
  --img -width <int>         Image width  (PNG only)
  --img -height <int>        Image height (PNG only)
  --png <file>               Output PNG file; if omitted, CSV is printed
```

**CSV format**  
First row is a header: `x,<expr1>,<expr2>,...`  
Then one row per sample with evaluated values.

---

## How It Works (overview)
1. `arg_parser.cpp` builds a `Config` from CLI flags.  
2. `expression.cpp` compiles each expression string into an `EvalFn` (recursive descent).  
3. `csv.cpp` samples the x-range and prints CSV; `png.cpp` renders the plot using Cairo.

---

## Examples
```bash
# Parabola and line on the same plot
./func_plotter.exe \
  --expr "x^2" \
  --expr "2*x+1" \
  --min -x -10 --max -x 10 \
  --min -y -5  --max -y 20 \
  --img -width 1000 --img -height 700 \
  --samples 500 \
  --png example_plot.png
```

---

## Notes & TODOs
- The binary name is `func_plotter.exe` even on Linux/macOS. Consider renaming to `func_plotter` on POSIX to avoid confusion.
- Flag design like `--min -x`/`--max -x` is unconventional; `--min-x` / `--max-x` is more standard and easier to parse.
- In `arg_parser.cpp`, the handler for `--max -y` appears to assign to `min_y` (likely a bug). Double-check that block.
- `--samples` uses a fixed count; many users expect a `--step` option too. Consider adding it and reconciling precedence.
- Add a `--range-x a b` and `--range-y c d` shorthand to simplify UX.
- Provide a `--output` for CSV (currently stdout only), plus a `--no-header` switch for scripting.
- Consider CI (GitHub Actions) and a `CMakeLists.txt` for portability.

---

## License
MIT (add a `LICENSE` file if you haven’t yet).
