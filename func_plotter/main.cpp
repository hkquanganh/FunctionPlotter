#include <chrono>
#include <iostream>
#include "arg_parser.h"
#include "csv.h"
#include "png.h"

int main(int argc, char* argv[])
{
    auto start = std::chrono::high_resolution_clock::now();   // ⟵ Start-Zeitpunkt

    try {
        Config cfg = parse_args(argc, argv);

        if (cfg.pngFile.empty())
            run_csv_output(cfg);
        else
            run_png_output(cfg);
    }
    catch (const std::exception& ex) {
        std::cerr << ex.what() << '\n';
        return 1;
    }

    auto end = std::chrono::high_resolution_clock::now();     // ⟵ End-Zeitpunkt
    std::chrono::duration<double, std::milli> dur = end - start;
    std::cout << "Laufzeit: " << dur.count() << " ms\n";

    return 0;
}
