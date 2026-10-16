#include <assert.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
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

int insert(int u, int v) { return 0; }
int delete(int u, int v) { return 0; }
int search(int u, int v) { return 0; }

void *work(void *param) {
  int dummy = 0; // should accumulate output of operation function calls
  printf("dummy = %d\n", dummy);
  return NULL;
}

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
  assert(fread(&num_of_edges, sizeof(num_of_edges), 1, file_graph) == 1);

  for (int i = 0; i < num_of_edges; i++) {
    assert(fread(edge, sizeof(edge[0]), 2, file_graph) == 2);
    // check if input file is correct
    assert(edge[0] >= 0 && edge[0] < NUM_OF_VERTICES);
    assert(edge[1] >= 0 && edge[1] < NUM_OF_VERTICES);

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
    assert(fscanf(file_ops, "%d %d %d", &ops_arr[i].op, &ops_arr[i].u,
                  &ops_arr[i].v) == 3);

  fclose(file_ops);

  // thread args (ids)
  pthread_t *tid = malloc(nthreads * sizeof(pthread_t));
  int *id = malloc(sizeof(int) * nthreads);
  assert(tid);
  assert(id);
  for (int i = 0; i < nthreads; i++)
    id[i] = i;
  pthread_attr_t attr;
  pthread_attr_init(&attr);

  struct timespec start_time, end_time;
  clock_gettime(CLOCK_MONOTONIC, &start_time);
  // main prog starts here
  for (int i = 1; i < nthreads; i++) {
    pthread_create(&tid[i], &attr, work, &id[i]);
  }
  work(&id[0]);
  for (int i = 1; i < nthreads; i++) {
    pthread_join(tid[i], NULL);
  }
  //
  clock_gettime(CLOCK_MONOTONIC, &end_time);

  long long time_taken_ns = (end_time.tv_sec - start_time.tv_sec) * 1e9 +
                            (end_time.tv_nsec - start_time.tv_nsec);
  // so that compiler don't optimize away
  printf("Time = %lluns\n", time_taken_ns);
  return 0;
}
