#include <assert.h>
#include <omp.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

double **A;
double *y, *x;
bool debug = false;
void debug_print_matrix(double **A, int sz_r, int sz_c);

int main(int argc, const char **argv) {
  int i, j;
  if (argc == 5 && strncmp(argv[4], "debug", strlen(argv[4])) == 0) {
    debug = true;
  } else if (argc != 4) {
    printf("Usage : %s (input-file) (output-file) (nthreads)\n", argv[0]);
    return 1;
  }
  const char *input_file = argv[1];
  const char *output_file = argv[2];
  int nthreads = atoi(argv[3]);

  FILE *input = fopen(input_file, "r");
  FILE *output = fopen(output_file, "w");
  assert(input);
  assert(output);

  int n;
  fscanf(input, "%d", &n);

  A = malloc(sizeof(double *) * (2 * n + 1));
  assert(A);

#pragma omp parallel for num_threads(nthreads)
  for (i = 0; i < 2 * n + 1; i++) {
    A[i] = malloc(sizeof(double) * (2 * n + 1));
    assert(A[i]);

    for (j = 0; j < i; j++) {
      A[i][j] = 0;
      A[i][2 * n - j - 1] = 0;
    }
  }

  // inherently sequential
  for (i = 0; i < 2 * n + 1; i++) {
    int start = (i > n ? 2 * n - i : i);
    int end = (i < n ? 2 * n - i : i);
    for (j = start; j <= end; j++) {
      if (fscanf(input, "%lf", &A[i][j]) != 1) {
        fprintf(stderr, "Failed to read value at [%d][%d]\n", i, j);
        exit(1);
      }
    }
  }

  // debug display
  // debug_print_matrix(A, 2 * n + 1);

  y = malloc(sizeof(double) * (2 * n + 1));
  assert(y);

  x = malloc(sizeof(double) * (2 * n + 1));
  assert(x);

  // inherently sequential
  for (i = 0; i < 2 * n + 1; i++)
    fscanf(input, "%lf", &y[i]);

  // debug display
  // debug_print_matrix(&y, 1, 2 * n + 1);

  // Main algorithm here

  x[n] = y[n] / A[n][n];

  for (i = 1; i <= n; i++) {
    double sum1 = 0.0, sum2 = 0.0;
#pragma omp parallel for num_threads(nthreads) reduction(+ : sum1, sum2)
    for (j = n - i + 1; j <= n + i - 1; j++) {
      sum1 += A[n - i][j] * x[j];
      sum2 += A[n + i][j] * x[j];
    }
    y[n - i] -= sum1;
    y[n + i] -= sum2;

    double a = A[n - i][n - i];
    double b = A[n - i][n + i];
    double c = A[n + i][n - i];
    double d = A[n + i][n + i];

    double det = a * d - b * c;

    x[n - i] = (d * y[n - i] - b * y[n + i]) / det;
    x[n + i] = (a * y[n + i] - c * y[n - i]) / det;

    if (debug) {
      double y1_dash = a * x[n - i] + b * x[n + i];
      double y2_dash = c * x[n - i] + d * x[n + i];
      printf("Solving 2x2 :\n");
      printf("a = %lf\n", a);
      printf("b = %lf\n", b);
      printf("c = %lf\n", c);
      printf("d = %lf\n", d);
      printf("1/det = %lf\n", det);
      printf("y1 = %lf\n", y[n - i]);
      printf("y2 = %lf\n", y[n + i]);
      printf("x1 = %lf\n", x[n - i]);
      printf("x2 = %lf\n", x[n + i]);
      printf("ax1 + bx2 = %lf (err = %lf)\n", y1_dash, y[n - i] - y1_dash);
      printf("cx1 + dx2 = %lf (err = %lf)\n\n", y2_dash, y[n + i] - y2_dash);
    }
  }

  // inherently sequential
  for (i = 0; i < 2 * n + 1; i++)
    fprintf(output, "%lf%s", x[i], (i == 2 * n ? "" : " "));

#pragma omp parallel for num_threads(nthreads)
  for (i = 0; i < 2 * n + 1; i++) {
    free(A[i]);
  }
  free(A);
  fclose(input);
  fclose(output);
  return 0;
}

void debug_print_matrix(double **A, int row_size, int col_size) {
  for (int i = 0; i < row_size; i++) {
    for (int j = 0; j < col_size; j++)
      printf("%lf ", A[i][j]);
    printf("\n");
  }
}
