#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, const char **argv) {
  if (argc != 3) {
    printf("usage : %s <input-file> <output-file>\n", argv[0]);
    return 1;
  }
  FILE *input = fopen(argv[1], "r");
  assert(input);
  FILE *output = fopen(argv[2], "r");
  assert(output);
  int n;
  fscanf(input, "%d", &n);

  int N = 2 * n + 1;
  double **A = malloc(sizeof(double *) * N);
  double *x = malloc(sizeof(double) * N);
  double *y = malloc(sizeof(double) * N);
  double *Ax = malloc(sizeof(double) * N);
  assert(A);
  assert(x);
  assert(x);
  assert(Ax);

  for (int i = 0; i < N; i++) {
    A[i] = malloc(sizeof(double) * N);
    assert(A[i]);
    int start = (i > n ? 2 * n - i : i);
    int end = (i < n ? 2 * n - i : i);
    for (int j = 0; j < N; j++) {
      if (j < start || j > end)
        A[i][j] = 0;
      else
        fscanf(input, "%lf", &A[i][j]);
    }
  }
  for (int i = 0; i < N; i++)
    fscanf(input, "%lf", &y[i]);
  fclose(input);

  for (int i = 0; i < N; i++)
    fscanf(output, "%lf", &x[i]);
  fclose(output);
  /*
  printf("A =\n");
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++)
      printf("%lf ", A[i][j]);
    printf("\n");
  }
  printf("x =\n");
  for (int i = 0; i < N; i++)
    printf("%lf ", x[i]);
  printf("\n");

  printf("Ax=\n");
  for (int i = 0; i < N; i++)
    printf("%lf ", Ax[i]);
  printf("\n");

  printf("y =\n");
  for (int i = 0; i < N; i++)
    printf("%lf ", y[i]);
  printf("\n");
*/
  double err, max_err = 0;
  for (int i = 0; i < N; i++) {
    Ax[i] = 0;
    for (int j = 0; j < N; j++)
      Ax[i] += A[i][j] * x[j];
    err = fabs(Ax[i] - y[i]);
    max_err = (err > max_err ? err : max_err);
  }
  printf("max_err = %lf\n", max_err);
  return 0;
}
