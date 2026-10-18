#include <assert.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define min(x, y) x < y ? x : y
#define OP_INSERT 0
#define OP_DELETE 1
#define OP_SEARCH 2
// dummy not needed, if worked in debug mode
// the adj will be displayed, hence compiler
// can't optimise away any operations at compile time
typedef struct linked_list_node_s {
  int value;
  struct linked_list_node_s *next;
  pthread_mutex_t mutex;
} linked_list_node_t;

typedef struct op_node_s {
  int op;
  int u, v;
} op_node_t;

linked_list_node_t **adj;
op_node_t *ops_arr;
pthread_mutex_t *head_mutex; // protect adj[u]
int num_of_ops, nthreads, NUM_OF_VERTICES;

int insert(int u, int v) {
  int ret;
  pthread_mutex_lock(&head_mutex[u]);
  linked_list_node_t *head = adj[u];
  if (head == NULL) {
    linked_list_node_t *tmp = calloc(1, sizeof(linked_list_node_t));
    assert(tmp);
    pthread_mutex_init(&tmp->mutex, NULL);
    tmp->value = v;
    adj[u] = tmp;
    pthread_mutex_unlock(&head_mutex[u]);
    return 1;
  } else {
    pthread_mutex_lock(&head->mutex);
    linked_list_node_t *prev = NULL;
    while (head->next && head->value != v) {
      if (prev)
        pthread_mutex_unlock(&prev->mutex);
      else
        pthread_mutex_unlock(&head_mutex[u]);
      prev = head;
      head = head->next;
      pthread_mutex_lock(&head->mutex);
    }
    if (head->value != v) {
      linked_list_node_t *tmp = calloc(1, sizeof(linked_list_node_t));
      assert(tmp);
      pthread_mutex_init(&tmp->mutex, NULL);
      tmp->value = v;
      head->next = tmp;
      ret = 1;
    } else
      ret = 0;
    pthread_mutex_unlock(&head->mutex);
    if (prev)
      pthread_mutex_unlock(&prev->mutex);
    else
      pthread_mutex_unlock(&head_mutex[u]);
  }
  return ret;
}
int delete(int u, int v) {
  int ret;
  pthread_mutex_lock(&head_mutex[u]);
  linked_list_node_t *head = adj[u], *prev = NULL;
  if (head == NULL) {
    pthread_mutex_unlock(&head_mutex[u]);
    return 0;
  } else {
    pthread_mutex_lock(&head->mutex);
    while (head->next && head->value != v) {
      if (prev)
        pthread_mutex_unlock(&prev->mutex);
      else
        pthread_mutex_unlock(&head_mutex[u]);
      prev = head;
      head = head->next;
      pthread_mutex_lock(&head->mutex);
    }
    if (head->value != v) {
      ret = 0; // u -> v doesn't exists
      pthread_mutex_unlock(&head->mutex);
    } else if (head->next == NULL) { // last element in the list
      ret = 1;
      if (prev)
        prev->next = NULL;
      else
        adj[u] = NULL;
      pthread_mutex_unlock(&head->mutex);
      free(head);
    } else {
      ret = 1;
      if (prev)
        prev->next = head->next;
      else
        adj[u] = head->next;
      pthread_mutex_unlock(&head->mutex);
      free(head);
    }
    if (prev)
      pthread_mutex_unlock(&prev->mutex);
    else
      pthread_mutex_unlock(&head_mutex[u]);
  }
  return ret;
}
int search(int u, int v) {
  int ret;
  pthread_mutex_lock(&head_mutex[u]);
  linked_list_node_t *head = adj[u];
  if (head == NULL) {
    pthread_mutex_unlock(&head_mutex[u]);
    ret = 0;
  } else {
    linked_list_node_t *prev = NULL;
    pthread_mutex_lock(&head->mutex);
    while (head->next && head->value != v) {
      if (prev)
        pthread_mutex_unlock(&prev->mutex);
      else
        pthread_mutex_unlock(&head_mutex[u]);
      prev = head;
      head = head->next;
      pthread_mutex_lock(&head->mutex);
    }
    if (head->value == v)
      ret = 1;
    else
      ret = 0;
    pthread_mutex_unlock(&head->mutex);
    if (prev)
      pthread_mutex_unlock(&prev->mutex);
    else
      pthread_mutex_unlock(&head_mutex[u]);
  }
  return ret;
}

void *work(void *param) {
  // iterate over ops_arr
  int id = *((int *)param);
  int start = id * (num_of_ops / nthreads);
  int end = (id == nthreads - 1) ? num_of_ops : start + (num_of_ops / nthreads);
  for (int i = start; i < end; i++) {
    op_node_t op = ops_arr[i];
    switch (op.op) {
    case OP_INSERT:
      insert(op.u, op.v);
      break;
    case OP_DELETE:
      delete(op.u, op.v);
      break;
    case OP_SEARCH:
      search(op.u, op.v);
      break;
    }
  }
  return NULL;
}

int main(int argc, char **argv) {
  if (argc < 4 || argc > 6) {
    printf("Usage : %s <op-file-name> <num-of-ops> <thread-count> "
           "[graph-dat-file] [debug]\n",
           argv[0]);
    return 1;
  }
  // cli args
  num_of_ops = atoi(argv[2]);
  nthreads = atoi(argv[3]);
  const char *dat_file = (argc > 4 ? argv[4] : "graph.dat");

  // to make the graph persistent among all experiments
  FILE *file_graph = fopen(dat_file, "rb");
  assert(file_graph);
  int num_of_edges, edge[2];
  assert(fread(&NUM_OF_VERTICES, sizeof(NUM_OF_VERTICES), 1, file_graph) == 1);
  assert(fread(&num_of_edges, sizeof(num_of_edges), 1, file_graph) == 1);

  // allocate adj
  adj = calloc(NUM_OF_VERTICES, sizeof(linked_list_node_t *));
  head_mutex = malloc(sizeof(pthread_mutex_t) * NUM_OF_VERTICES);
  assert(head_mutex);
  assert(adj);

  for (int i = 0; i < NUM_OF_VERTICES; i++)
    pthread_mutex_init(&head_mutex[i], NULL);

  for (int i = 0; i < num_of_edges; i++) {
    assert(fread(edge, sizeof(edge[0]), 2, file_graph) == 2);
    // check if input file is correct
    assert(edge[0] >= 0 && edge[0] < NUM_OF_VERTICES);
    assert(edge[1] >= 0 && edge[1] < NUM_OF_VERTICES);

    // insert in adj
    linked_list_node_t *tmp = calloc(1, sizeof(linked_list_node_t));
    assert(tmp);
    tmp->value = edge[1];
    pthread_mutex_init(&tmp->mutex, NULL);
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

  if (argc > 5 && strncmp(argv[5], "debug", strlen(argv[5])) == 0) {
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
  printf("Time = %lluns\n", time_taken_ns);

  return 0;
}
