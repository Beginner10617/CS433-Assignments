# Parallel Linear System Solver

C/OpenMP implementation for solving the structured linear system \(Ax=y\).

## Compilation

```bash
gcc main.c -o main -fopenmp -O3
```

## Usage

```bash
./main <input-file> <output-file> <nthreads> [mode]
```

Example:

```bash
./main input.txt output.txt 4
```

### Modes

**Debug output:**

```bash
./main input.txt output.txt 4 debug
```

**Time analysis:**

```bash
./main input.txt output.txt 4 time
```

The `time` mode prints the execution time of the main solving algorithm in nanoseconds.

The number of OpenMP threads is specified by `<nthreads>`.
