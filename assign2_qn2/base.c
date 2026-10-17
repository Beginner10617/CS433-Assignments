#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define NUM_OF_VERTICES 10
#define OP_INSERT 0
#define OP_DELETE 1
#define OP_SEARCH 2

typedef struct linked_list_node_s {
  int value;
  struct linked_list_node_s *next;
} linked_list_node_t;

typedef struct op_node_s {
  int op;
  int u, v;
} op_node_t;

linked_list_node_t **adj;
op_node_t *ops_arr;

int insert(int u, int v) {
  int ret;
  linked_list_node_t *head = adj[u];
  if (head == NULL) {
    linked_list_node_t *tmp = calloc(1, sizeof(linked_list_node_t));
    assert(tmp);
    tmp->value = v;
    adj[u] = tmp;
    ret = 1;
  } else {
    while (head->next && head->value != v)
      head = head->next;
    if (head->value != v) {
      // u -> v doesn't exist already
      linked_list_node_t *tmp = calloc(1, sizeof(linked_list_node_t));
      assert(tmp);
      tmp->value = v;
      head->next = tmp;
      ret = 1;
    } else
      ret = 0; // edge already exists
  }
  return ret;
}
int delete(int u, int v) {
  int ret;
  linked_list_node_t *head = adj[u], *prev = NULL;
  if (head == NULL)
    return 0;
  while (head->next && head->value != v) {
    prev = head;
    head = head->next;
  }
  if (head->value != v)
    ret = 0;                     // u -> v doesn't exists
  else if (head->next == NULL) { // last element in the list
    ret = 1;
    free(head);
    if (prev)
      prev->next = NULL;
    else
      adj[u] = NULL;
  } else {
    ret = 2;
    if (prev)
      prev->next = head->next;
    else
      adj[u] = head->next;
    free(head);
  }
  return ret;
}
int search(int u, int v) {
  int ret;
  linked_list_node_t *head = adj[u];
  if (head == NULL)
    return 0;
  while (head->next && head->value != v)
    head = head->next;
  if (head->value == v)
    ret = 1;
  else
    ret = 0;
  return ret;
}

int main(int argc, char **argv) {
  if (argc < 3 || argc > 4) {
    printf("Usage : %s <file-name> <num-of-ops> [debug]\n", argv[0]);
    return 1;
  }
  // cli args
  int num_of_ops = atoi(argv[2]);

  // allocate adj
  adj = calloc(NUM_OF_VERTICES, sizeof(linked_list_node_t *));
  assert(adj);

  // to make the graph persistent among all experiments
  FILE *file_graph = fopen("small_graph.dat", "rb");
  assert(file_graph);
  int num_of_edges, edge[2];
  assert(fread(&num_of_edges, sizeof(num_of_edges), 1, file_graph) == 1);

  for (int i = 0; i < num_of_edges; i++) {
    assert(fread(edge, sizeof(edge[0]), 2, file_graph) == 2);
    // check if input file is correct
    assert(edge[0] >= 0 && edge[0] < NUM_OF_VERTICES);
    assert(edge[1] >= 0 && edge[1] < NUM_OF_VERTICES);

    // insert in adj
    linked_list_node_t *tmp = calloc(1, sizeof(linked_list_node_t));
    assert(tmp);
    tmp->value = edge[1];
    if (adj[edge[0]] == NULL) {
      // first insertion
      adj[edge[0]] = tmp;
    } else {
      linked_list_node_t *tail = adj[edge[0]];
      while (tail->next)
        tail = tail->next;
      tail->next = tmp;
    }
  }
  fclose(file_graph);

  if (strncmp(argv[3], "debug", strlen(argv[3])) == 0) {
    printf("Adjacent matrix i/p:\n");
    for (int i = 0; i < NUM_OF_VERTICES; i++) {
      printf("%d : ", i);
      linked_list_node_t *head = adj[i];
      while (head) {
        printf("%d ", head->value);
        head = head->next;
      }
      printf("\n");
    }
  }

  FILE *file_ops = fopen(argv[1], "r");
  assert(file_ops);

  ops_arr = malloc(sizeof(op_node_t) * num_of_ops);
  assert(ops_arr);

  for (int i = 0; i < num_of_ops; i++)
    assert(fscanf(file_ops, "%d %d %d", &ops_arr[i].op, &ops_arr[i].u,
                  &ops_arr[i].v) == 3);

  fclose(file_ops);

  if (strncmp(argv[3], "debug", strlen(argv[3])) == 0) {
    for (int i = 0; i < num_of_ops; i++) {
      op_node_t op = ops_arr[i];
      switch (op.op) {
      case OP_INSERT:
        printf("INSERT ");
        break;
      case OP_DELETE:
        printf("DELETE ");
        break;
      case OP_SEARCH:
        printf("SEARCH ");
        break;
      }
      printf("%d %d\n", op.u, op.v);
    }
  }

  struct timespec start_time, end_time;
  clock_gettime(CLOCK_MONOTONIC, &start_time);
  int dummy = 0, tmp;
  // main prog starts here
  for (int i = 0; i < num_of_ops; i++) {
    op_node_t op = ops_arr[i];
    switch (op.op) {
    case OP_INSERT:
      dummy += insert(op.u, op.v);
      break;
    case OP_DELETE:
      dummy += delete(op.u, op.v);
      break;
    case OP_SEARCH:
      tmp = search(op.u, op.v);
      dummy += tmp;
      printf("search(%d, %d) = %d\n", op.u, op.v, tmp);
      break;
    }
  }
  //
  clock_gettime(CLOCK_MONOTONIC, &end_time);

  if (strncmp(argv[3], "debug", strlen(argv[3])) == 0) {
    printf("Adjacent matrix o/p:\n");
    for (int i = 0; i < NUM_OF_VERTICES; i++) {
      printf("%d : ", i);
      linked_list_node_t *head = adj[i];
      while (head) {
        printf("%d ", head->value);
        head = head->next;
      }
      printf("\n");
    }
  }

  long long time_taken_ns = (end_time.tv_sec - start_time.tv_sec) * 1e9 +
                            (end_time.tv_nsec - start_time.tv_nsec);
  printf("Time = %lluns\ndummy = %d\n", time_taken_ns, dummy);
  return 0;
}
