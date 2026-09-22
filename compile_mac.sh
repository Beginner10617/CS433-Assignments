#!/bin/zsh
/opt/homebrew/opt/llvm/bin/clang $1 \
  -O3 \
  -fopenmp \
  -I/opt/homebrew/opt/libomp/include \
  -L/opt/homebrew/opt/libomp/lib \
  -o $2
