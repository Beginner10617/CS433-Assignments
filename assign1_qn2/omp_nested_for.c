#include <assert.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef enum {
  MODE_NONE,
  MODE_DEBUG,
  MODE_TIME_ANALYSIS,
} MODE;

double **A;
double *y, *x;
void debug_print_matrix(double **A, int ct_r, int ct_c);
MODE mode = MODE_NONE;

int main(int argc, const char **argv) {
  int i, j;
  if (argc == 5) {
    if (strncmp(argv[4], "debug", strlen(argv[4])) == 0)
      mode = MODE_DEBUG;
    if (strncmp(argv[4], "time", strlen(argv[4])) == 0)
      mode = MODE_TIME_ANALYSIS;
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
      A[i][2 * n - j] = 0;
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
  if (mode == MODE_DEBUG) {
    printf("A = \n");
    debug_print_matrix(A, 2 * n + 1, 2 * n + 1);
  }

  y = malloc(sizeof(double) * (2 * n + 1));
  assert(y);

  x = malloc(sizeof(double) * (2 * n + 1));
  assert(x);

  // inherently sequential
  for (i = 0; i < 2 * n + 1; i++)
    fscanf(input, "%lf", &y[i]);

  // debug display
  if (mode == MODE_DEBUG) {
    printf("y = \n");
    debug_print_matrix(&y, 1, 2 * n + 1);
  }

  struct timespec start_time, end_time;
  if (mode == MODE_TIME_ANALYSIS)
    clock_gettime(CLOCK_MONOTONIC, &start_time);
  // Main algorithm here

  x[n] = y[n] / A[n][n];
  double sum1 = 0.0, sum2 = 0.0;
#pragma omp parallel num_threads(nthreads)
  {
    for (int i = 1; i <= n; i++) {
      sum1 = 0.0;
      sum2 = 0.0;
#pragma omp for reduction(+ : sum1, sum2)
      for (int j = n - i + 1; j <= n + i - 1; j++) {
        sum1 += A[n - i][j] * x[j];
        sum2 += A[n + i][j] * x[j];
      }
#pragma omp single
      {
        y[n - i] -= sum1;
        y[n + i] -= sum2;

        double a = A[n - i][n - i];
        double b = A[n - i][n + i];
        double c = A[n + i][n - i];
        double d = A[n + i][n + i];

        double det = a * d - b * c;

        x[n - i] = (d * y[n - i] - b * y[n + i]) / det;
        x[n + i] = (a * y[n + i] - c * y[n - i]) / det;

        if (mode == MODE_DEBUG) {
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
          printf("sum1 = %lf\n", sum1);
          printf("sum2 = %lf\n", sum2);
          printf("x1 = %lf\n", x[n - i]);
          printf("x2 = %lf\n", x[n + i]);
          printf("ax1 + bx2 = %lf (err = %lf)\n", y1_dash, y[n - i] - y1_dash);
          printf("cx1 + dx2 = %lf (err = %lf)\n\n", y2_dash,
                 y[n + i] - y2_dash);
        }
      }
    }
  }

  if (mode == MODE_TIME_ANALYSIS) {
    clock_gettime(CLOCK_MONOTONIC, &end_time);

    double time_taken_ms = (end_time.tv_sec - start_time.tv_sec) * 1e3 +
                           (end_time.tv_nsec - start_time.tv_nsec) / 1e6;
    printf("time taken = %lfms\n", time_taken_ms);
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

void debug_print_matrix(double **A, int row_count, int col_count) {
  for (int i = 0; i < row_count; i++) {
    for (int j = 0; j < col_count; j++)
      printf("%lf ", A[i][j]);
    printf("\n");
  }
}
