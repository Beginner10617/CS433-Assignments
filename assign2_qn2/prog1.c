#include <assert.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#define NUM_OF_VERTICES 100000

// CONVENTION : Vertex numbering start from 1
typedef struct linked_list_s {
  int value;
  struct linked_list_s *next;
} linked_list_t;

int main(int argc, char **argv) {
  if (argc != 4) {
    printf("Usage : %s <file-name> <num-of-ops> <thread-count>\n", argv[0]);
    return 1;
  }
  // allocate adj

  // to make the graph persistent among all experiments
  FILE *file_graph = fopen("graph.dat", "rb");
  assert(file_graph);
  int num_of_edges, edge[2];
  fread(&num_of_edges, sizeof(num_of_edges), 1, file_graph);
  for (int i = 0; i < num_of_edges; i++) {
    fread(edge, sizeof(edge[0]), 2, file_graph);
    // insert in adj
  }
  fclose(file_graph);

  // main prog starts here
  return 0;
}
