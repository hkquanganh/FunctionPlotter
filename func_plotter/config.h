#pragma once
#include <vector>
#include <string>

// Defaults
struct Config {
    std::vector<std::string> exprs;
    std::string pngFile;
    int     samples = 100;
    double  min_x  = -10.5, max_x = 10.5;
    double  min_y  = -10.5, max_y = 10.5;
    int     img_width  = 500,   img_height = 500;
};