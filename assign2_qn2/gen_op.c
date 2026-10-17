#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#define OP_INSERT 0
#define OP_DELETE 1
#define OP_SEARCH 2

int main(int argc, char **argv) {
  if (argc != 6) {
    printf("Usage : %s <insertions> <deletions> <searches> <num of vertices> "
           "<file-name>\n",
           argv[0]);
    return 1;
  }
  int inserts = atoi(argv[1]);
  int deletions = atoi(argv[2]);
  int searches = atoi(argv[3]);
  int NUM_OF_VERTICES = atoi(argv[4]);

  FILE *file = fopen(argv[5], "w");
  assert(file);
  while (inserts || deletions || searches) {
    int op = rand() % 3;
    int u = rand() % NUM_OF_VERTICES;
    int v = rand() % NUM_OF_VERTICES;

    if (op == OP_INSERT && inserts) {
      inserts--;
      fprintf(file, "%d %d %d\n", op, u, v);
    } else if (op == OP_DELETE && deletions) {
      deletions--;
      fprintf(file, "%d %d %d\n", op, u, v);
    } else if (op == OP_SEARCH && searches) {
      searches--;
      fprintf(file, "%d %d %d\n", op, u, v);
    }
  }
  fclose(file);
  return 0;
}
