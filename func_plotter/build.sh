#!/bin/sh
set -e
rm -f *.o *.exe

CFLAGS="-g -std=c++17 -Wall -Wextra -Werror -pedantic -O2 -g "
LDFLAGS="-lm -lcairo"

g++ $CXXFLAGS -c arg_parser.cpp -o arg_parser.o
g++ $CXXFLAGS -c expression.cpp -o expression.o
g++ $CXXFLAGS -c csv.cpp        -o csv.o
g++ $CXXFLAGS -c png.cpp        -o png.o
g++ $CXXFLAGS -c main.cpp       -o main.o

g++ arg_parser.o expression.o csv.o png.o main.o $LDFLAGS -o func_plotter.exe