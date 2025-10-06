#include "csv.h"
#include "expression.h"          // compile_expression liefert EvalFn
#include <iostream>
#include <iomanip>               // std::setprecision
#include <vector>

void run_csv_output(const Config& cfg) {
    std::vector<EvalFn> funcs;
    funcs.reserve(cfg.exprs.size());

    for (const std::string& expr_str : cfg.exprs) {
        funcs.push_back(compile_expr(expr_str));
    }

    int    n_samples = cfg.samples;
    double x_min = cfg.min_x;
    double x_max = cfg.max_x;
    double dx    = (n_samples > 1) ? (x_max - x_min) / (n_samples - 1)
                                   : 0.0;          // degenerativer Fall (sollte ≥2 sein)

    std::cout << "x";
    for (const std::string& header : cfg.exprs) 
        std::cout << ',' << header;
    std::cout << '\n';

    std::cout << std::setprecision(10);

    for (int i = 0; i < n_samples; ++i) {
        double x_val = x_min + i * dx;
        std::cout << x_val;

        for (const EvalFn& fn : funcs) 
            std::cout << ',' << fn(x_val);
        std::cout << '\n';
    }
}