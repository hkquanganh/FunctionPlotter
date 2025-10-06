#include <iostream>
#include <string>
#include <vector>
#include <stdexcept> 
#include "config.h"

using namespace std;

void print_help() {
    cout <<
    R"(usage: func_plotter [options]
Plots function expressions.

Options
  -h, --help              Show this help message
  --expr <str>            Function expression (repeatable, required ≥1)
  --png  <file.png>       Render plot into PNG; omit for CSV on stdout
  --samples <n>           #samples for CSV      [default: 100]
  --min -x <num>          Minimum x             [default: -10.5]
  --max -x <num>          Maximum x             [default:  10.5]
  --min -y <num>          Minimum y (PNG only)  [default: -10.5]
  --max -y <num>          Maximum y (PNG only)  [default:  10.5]
  --img -width  <px>      PNG width             [default: 500]
  --img -height <px>      PNG height            [default: 500]
)";
}

Config parse_args(int argc, char* argv[]){
    if (argc == 1) {print_help(), exit(0); }


    Config cfg;
    for (int i = 1; i<argc; ++i) {
        string a = argv[i];

        if (a == "-h" || a == "--help") {
            print_help();
            exit(0);
        } else if (a == "--expr") {
            if (i + 1 >= argc) 
              throw runtime_error("--expr braucht Argument");
            cfg.exprs.emplace_back(argv[++i]);
          
        } else if (a == "--samples") {
            if (i + 1 >= argc) 
              throw runtime_error("--samples braucht Zahl");
            cfg.samples = stoi(argv[++i]);

        } else if (a == "--min" && i + 2 < argc && string(argv[i+1]) == "-x") {
            cfg.min_x = stoi(argv[i+2]);
            i+=2;

        } else if (a == "--max" && i + 2 < argc && string(argv[i+1]) == "-x") {
            cfg.max_x = stoi(argv[i+2]);
            i+=2;

        } else if (a == "--min" && i + 2 < argc && string(argv[i+1]) == "-y") {
            cfg.min_y = stoi(argv[i+2]);
            i+=2;

        } else if (a == "--max" && i + 2 < argc && string(argv[i+1]) == "-y") {
            cfg.min_y = stoi(argv[i+2]);
            i+=2;
        } else if (a == "--img" && i + 2 < argc && string(argv[i+1]) == "-width") {
            cfg.img_width = stoi(argv[i+2]);
            i+=2;
        } else if (a == "--img" && i + 2 < argc && string(argv[i+1]) == "-height") {
            cfg.img_height = stoi(argv[i+2]);
            i+=2;
        } else if (a == "--png") {
          if (i + 1 >= argc) 
            throw runtime_error("--png braucht Dateinamen");
          cfg.pngFile = argv[++i];
        } else {
          throw runtime_error("Error: Unrecognized options: " + a);
        }
    }
    if (cfg.exprs.empty()) {
      throw runtime_error("mind. 1 --expr nötig");
    }
    if (cfg.min_x > cfg.max_x) {
      throw runtime_error("min x muss kleiner sein als max x");
    }
    return cfg;

}