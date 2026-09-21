#!/bin/zsh
/opt/homebrew/opt/llvm/bin/clang $1 \
  -fopenmp \
  -I/opt/homebrew/opt/libomp/include \
  -L/opt/homebrew/opt/libomp/lib \
  -o a.out
