#include <assert.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int *array;
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t not_full = PTHREAD_COND_INITIALIZER;
pthread_cond_t not_empty = PTHREAD_COND_INITIALIZER;
int count = 0, write_pointer = 0, read_pointer = 0;
int N, P, n;

void *produce(void *param) {
  for (int v = 1; v <= n; v++) {
    pthread_mutex_lock(&m);
    while (count == N)
      pthread_cond_wait(&not_full, &m);
    array[write_pointer] = v;
    write_pointer = (write_pointer + 1) % N;
    count++;
    pthread_cond_signal(&not_empty);
    pthread_mutex_unlock(&m);
  }
  return NULL;
}

void *consume(void *param) {
  for (int i = 0; i < n * P; i++) {
    pthread_mutex_lock(&m);
    while (count == 0)
      pthread_cond_wait(&not_empty, &m);
    int val = array[read_pointer];
    read_pointer = (read_pointer + 1) % N;
    count--;
    pthread_cond_signal(&not_full);
    pthread_mutex_unlock(&m);
    printf("%d ", val);
    fflush(stdout);
  }
  printf("\n");
  return NULL;
}

int main(int argc, char *argv[]) {
  if (argc < 4 || argc > 5) {
    printf("Usage : %s <size-of-array> <producer-count> <values-per-producer> "
           "[time]\n",
           argv[0]);
    return 1;
  }
  N = atoi(argv[1]);
  P = atoi(argv[2]);
  n = atoi(argv[3]);

  pthread_t *tid = malloc(sizeof(pthread_t) * P);
  assert(tid);
  pthread_attr_t attr;

  array = (int *)malloc(sizeof(int) * N);
  assert(array != NULL);
  for (int i = 0; i < N; i++)
    array[i] = random() % 100;

  pthread_attr_init(&attr);

  struct timespec start_time, end_time;
  clock_gettime(CLOCK_MONOTONIC, &start_time);
  // main program starts here
  for (int i = 0; i < P; i++)
    pthread_create(&tid[i], &attr, produce, NULL);

  consume(NULL);

  for (int i = 0; i < P; i++)
    pthread_join(tid[i], NULL);
  //
  clock_gettime(CLOCK_MONOTONIC, &end_time);

  long long time_taken_ns =
      (end_time.tv_sec - start_time.tv_sec) * 1000000000LL +
      (end_time.tv_nsec - start_time.tv_nsec);

  if (argc == 5 && strncmp(argv[4], "time", strlen(argv[4])) == 0)
    printf("Time = %lluns\n", time_taken_ns);

  return 0;
}
