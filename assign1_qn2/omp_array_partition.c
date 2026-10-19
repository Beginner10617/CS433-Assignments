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
double *y, *x, *sum, *det;

void debug_print_matrix(double **A, int ct_r, int ct_c);
MODE mode = MODE_NONE;

void solve(int n, double *out) {
  int i, j;
  out[n] = y[n] / A[n][n];

#pragma omp parallel for
  for (i = 1; i <= n; i++)
    det[i - 1] =
        A[n - i][n - i] * A[n + i][n + i] - A[n + i][n - i] * A[n - i][n + i];

#pragma omp parallel private(i, j)
  {
    for (i = 1; i <= n; i++) {
#pragma omp for
      for (j = i; j <= n; j++) {
        sum[2 * j - 1] += out[n - i + 1] * A[n - j][n - i + 1];
        sum[2 * j] += out[n - i + 1] * A[n + j][n - i + 1];

        if (i == 1)
          continue;

        sum[2 * j - 1] += out[n + i - 1] * A[n - j][n + i - 1];
        sum[2 * j] += out[n + i - 1] * A[n + j][n + i - 1];
      }
#pragma omp single
      {
        double y1 = y[n - i] - sum[2 * i - 1];
        double y2 = y[n + i] - sum[2 * i];

        double a = A[n - i][n - i];
        double b = A[n - i][n + i];
        double c = A[n + i][n - i];
        double d = A[n + i][n + i];

        out[n - i] = (d * y1 - b * y2) / det[i - 1];
        out[n + i] = (a * y2 - c * y1) / det[i - 1];
      }
    }
  }
}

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
  omp_set_num_threads(nthreads);

  FILE *input = fopen(input_file, "r");
  FILE *output = fopen(output_file, "w");
  assert(input);
  assert(output);

  int n;
  fscanf(input, "%d", &n);

  A = malloc(sizeof(double *) * (2 * n + 1));
  sum = malloc(sizeof(double) * (2 * n + 1));
  assert(A);
  assert(sum);

#pragma omp parallel for
  for (i = 0; i < 2 * n + 1; i++) {
    A[i] = malloc(sizeof(double) * (2 * n + 1));
    assert(A[i]);
    sum[i] = 0;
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

  det = malloc(sizeof(double) * n);
  assert(det);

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
  if (mode == MODE_TIME_ANALYSIS) {
    clock_gettime(CLOCK_MONOTONIC, &start_time);
  }
  // Main algorithm here
  solve(n, x);
  if (mode == MODE_TIME_ANALYSIS) {
    clock_gettime(CLOCK_MONOTONIC, &end_time);

    long long time_taken_ns =
        (end_time.tv_sec - start_time.tv_sec) * 1000000000LL +
        (end_time.tv_nsec - start_time.tv_nsec);
    printf("%llu\n", time_taken_ns);
  }

  // inherently sequential
  for (i = 0; i < 2 * n + 1; i++)
    fprintf(output, "%lf%s", x[i], (i == 2 * n ? "" : " "));

#pragma omp parallel for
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
