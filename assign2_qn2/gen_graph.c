#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#define NUM_OF_VERTICES 100000

int main(int argc, char **argv) {
  if (argc != 3) {
    printf("Usage : %s <num of edges> <file-name>\n", argv[0]);
    return 1;
  }
  int m = atoi(argv[1]); // an upper-bound, not guaranteed
  int edge[2];
  FILE *file = fopen(argv[2], "wb");
  assert(file);
  fwrite(&m, sizeof(m), 1, file);
  for (int i = 0; i < m; i++) {
    edge[0] = rand() % NUM_OF_VERTICES + 1;
    edge[1] = rand() % NUM_OF_VERTICES + 1;
    fwrite(edge, sizeof(edge[0]), 2, file);
  }
  fclose(file);
  return 0;
}
