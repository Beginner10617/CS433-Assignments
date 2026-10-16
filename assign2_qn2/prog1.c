#include <assert.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#define NUM_OF_VERTICES 100000

typedef struct linked_list_s {
  int value;
  struct linked_list_s *next;
} linked_list_t;

typedef struct op_node_s {
  int op;
  int u, v;
} op_node_t;

linked_list_t **adj;
op_node_t *ops_arr;

int main(int argc, char **argv) {
  if (argc != 4) {
    printf("Usage : %s <file-name> <num-of-ops> <thread-count>\n", argv[0]);
    return 1;
  }
  // cli args
  int num_of_ops = atoi(argv[2]);
  int nthreads = atoi(argv[3]);

  // allocate adj
  adj = calloc(NUM_OF_VERTICES, sizeof(linked_list_t *));
  assert(adj);

  // to make the graph persistent among all experiments
  FILE *file_graph = fopen("graph.dat", "rb");
  assert(file_graph);
  int num_of_edges, edge[2];
  fread(&num_of_edges, sizeof(num_of_edges), 1, file_graph);

  for (int i = 0; i < num_of_edges; i++) {
    fread(edge, sizeof(edge[0]), 2, file_graph);

    // insert in adj
    linked_list_t *tmp = calloc(1, sizeof(linked_list_t));
    assert(tmp);
    tmp->value = edge[1];
    if (adj[edge[0]] == NULL) {
      // first insertion
      adj[edge[0]] = tmp;
    } else {
      linked_list_t *tail = adj[edge[0]];
      while (tail->next)
        tail = tail->next;
      tail->next = tmp;
    }
  }
  fclose(file_graph);

  FILE *file_ops = fopen(argv[1], "r");
  assert(file_ops);

  ops_arr = malloc(sizeof(op_node_t) * num_of_ops);
  assert(ops_arr);

  for (int i = 0; i < num_of_ops; i++)
    fscanf(file_ops, "%d %d %d", &ops_arr[i].op, &ops_arr[i].u, &ops_arr[i].v);

  fclose(file_ops);

  // main prog starts here
  //
  return 0;
}
