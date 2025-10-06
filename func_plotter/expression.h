#pragma once
#include <functional>
#include <string>

using EvalFn = std::function<double(double)>;

EvalFn compile_expr(const std::string& expr);