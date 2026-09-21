#!/bin/zsh
/opt/homebrew/opt/llvm/bin/clang qn2.c \
  -fopenmp \
  -I/opt/homebrew/opt/libomp/include \
  -L/opt/homebrew/opt/libomp/lib \
  -o a.out
