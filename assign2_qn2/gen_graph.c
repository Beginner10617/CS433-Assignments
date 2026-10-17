#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
  if (argc != 4) {
    printf("Usage : %s <num of vertices> <num of edges> <file-name>\n",
           argv[0]);
    return 1;
  }
  int n = atoi(argv[1]);
  int m = atoi(argv[2]); // an upper-bound, not guaranteed
  int edge[2];
  FILE *file = fopen(argv[3], "wb");
  assert(file);
  fwrite(&n, sizeof(n), 1, file);
  fwrite(&m, sizeof(m), 1, file);
  for (int i = 0; i < m; i++) {
    edge[0] = rand() % n;
    edge[1] = rand() % n;
    fwrite(edge, sizeof(edge[0]), 2, file);
  }
  fclose(file);
  return 0;
}
