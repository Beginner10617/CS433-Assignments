#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, const char **argv) {
  srand(time(NULL));
  int n = 1, nthreads = 1;
  if (argc >= 2)
    n = atoi(argv[1]);
  if (argc >= 3)
    nthreads = atoi(argv[2]);

  FILE *output = fopen("input.txt", "w");
  assert(output);
  fprintf(output, "%d\n", n);

  double **A = malloc(sizeof(double *) * (2 * n + 1));
  double *x = malloc(sizeof(double) * (2 * n + 1));
  assert(A);
  assert(x);

  for (int i = 0; i < 2 * n + 1; i++) {
    A[i] = malloc(sizeof(double) * (2 * n + 1));
    assert(A[i]);
    int start = (i > n ? 2 * n - i : i);
    int end = (i < n ? 2 * n - i : i);
    for (int j = start; j <= end; j++) {
      A[i][j] = ceil(rand() * 10.0 / RAND_MAX);
      if (j > n && i < n)
        A[i][j] = -A[i][j];
      fprintf(output, "%lf%s", A[i][j], (j == end ? "\n" : " "));
    }
    x[i] = floor(rand() * 20.0 / RAND_MAX) - 10.0;
  }

  double *Ax = malloc(sizeof(double) * (2 * n + 1));
  assert(Ax);
  for (int i = 0; i < 2 * n + 1; i++) {
    Ax[i] = 0;
    for (int j = 0; j < 2 * n + 1; j++) {
      Ax[i] += A[i][j] * x[j];
    }
  }

  for (int i = 0; i < 2 * n + 1; i++) {
    fprintf(output, "%lf%s", Ax[i], (i == 2 * n ? "" : " "));
  }
  fclose(output);
  char cmd[256];
  snprintf(cmd, sizeof(cmd), "./main input.txt output.txt %d", nthreads);
  int ret = system(cmd);
  printf("execution return value = %d\n", ret);

  FILE *input = fopen("output.txt", "r");
  assert(input);
  double *x_dash = malloc(sizeof(double) * (2 * n + 1));
  for (int i = 0; i < 2 * n + 1; i++) {
    fscanf(input, "%lf", &x_dash[i]);
  }
  fclose(input);

  // verification

  double max_err = 0, err;
  printf("x\tx'\terr\n");
  for (int i = 0; i < 2 * n + 1; i++) {
    err = fabs(x[i] - x_dash[i]);
    printf("%lf\t%lf\t%lf\n", x[i], x_dash[i], err);
    max_err = (err > max_err ? err : max_err);
  }
  printf("max error = %lf\n", max_err);
  return 0;
}
