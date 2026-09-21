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
  double *y = malloc(sizeof(double) * (2 * n + 1));
  assert(A);
  assert(y);

  for (int i = 0; i < 2 * n + 1; i++) {
    A[i] = malloc(sizeof(double) * (2 * n + 1));
    assert(A[i]);
    int start = (i > n ? 2 * n - i : i);
    int end = (i < n ? 2 * n - i : i);
    for (int j = 0; j < 2 * n + 1; j++) {
      A[i][j] = (j <= end && j >= start ? rand() * 1.0 / RAND_MAX : 0.0);

      // for numerically stable determinants
      if (i < n && j > n)
        A[i][j] *= -1.0;
      else if (j >= start && j <= end)
        A[i][j] += 1.0;
      fprintf(output, "%lf%s", A[i][j], (j == 2 * n ? "\n" : " "));
    }
    y[i] = rand() * 1.0 / RAND_MAX;
  }

  for (int i = 0; i < 2 * n + 1; i++) {
    fprintf(output, "%lf%s", y[i], (i == 2 * n ? "" : " "));
  }
  fclose(output);
  char cmd[256];
  snprintf(cmd, sizeof(cmd), "./main input.txt output.txt %d", nthreads);
  int ret = system(cmd);
  printf("execution return value = %d\n", ret);

  FILE *input = fopen("output.txt", "r");
  assert(input);
  double *x = malloc(sizeof(double) * (2 * n + 1));
  for (int i = 0; i < 2 * n + 1; i++) {
    fscanf(input, "%lf", &x[i]);
  }
  fclose(input);

  // debugging
  /*
    printf("A = \n");
    for (int i = 0; i < 2 * n + 1; i++) {
      for (int j = 0; j < 2 * n + 1; j++)
        printf("%lf ", A[i][j]);
      printf("\n");
    }

    printf("\n");
    printf("x = [");
    for (int i = 0; i < 2 * n + 1; i++) {
      printf("%lf", x[i]);
      if (i == 2 * n)
        printf("]\n");
      else
        printf(", ");
    }*/
  // verification
  double *Ax = malloc(sizeof(double) * (2 * n + 1));
  assert(Ax);
  for (int i = 0; i < 2 * n + 1; i++) {
    Ax[i] = 0;
    for (int j = 0; j < 2 * n + 1; j++) {
      Ax[i] += A[i][j] * x[j];
    }
  }
  /*
  printf("y = [");
  for (int i = 0; i < 2 * n + 1; i++) {
    printf("%lf", y[i]);
    if (i == 2 * n)
      printf("]\n");
    else
      printf(", ");
  }
  printf("\n");
  printf("error = [");
  for (int i = 0; i < 2 * n + 1; i++) {
    printf("%lf", Ax[i] - y[i]);
    if (i == 2 * n)
      printf("]\n");
    else
      printf(", ");
  }
*/
  double max_err = 0, err;
  printf("Ax\ty\terr\n");
  for (int i = 0; i < 2 * n + 1; i++) {
    err = fabs(Ax[i] - y[i]);
    printf("%lf\t%lf\t%lf\n", Ax[i], y[i], err);
    max_err = (err > max_err ? err : max_err);
  }
  printf("max error = %lf\n", max_err);
  return 0;
}
