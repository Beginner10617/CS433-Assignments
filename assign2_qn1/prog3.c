#include <assert.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
// linux semaphores

int *array;
int read_pointer = 0, write_pointer;
int N, P, n;
sem_t sem_prod, sem_mutex;
sem_t *sem_cons;

void *produce(void *param) {
  int v = 1;
  for (int i = 0; i < n; i++) {
    sem_wait(&sem_prod);
    sem_wait(&sem_mutex);
    int wp = write_pointer;
    write_pointer = (write_pointer + 1) % N;
    sem_post(&sem_mutex);
    array[wp] = v;
    sem_post(&sem_cons[wp]);
    v++;
  }
  return NULL;
}

void *consume(void *param) {
  for (int i = 0; i < n * P; i++) {
    sem_wait(&sem_cons[read_pointer]);
    printf("%d ", array[read_pointer]);
    fflush(stdout);
    sem_post(&sem_prod);
    read_pointer = (read_pointer + 1) % N;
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
  int *id = malloc(sizeof(int) * P);
  assert(id);
  assert(tid);
  for (int i = 0; i < P; i++)
    id[i] = i;
  pthread_attr_t attr;

  sem_init(&sem_prod, 0, N);
  sem_init(&sem_mutex, 0, 1);
  sem_cons = malloc(sizeof(sem_t) * N);
  for (int i = 0; i < N; i++)
    sem_init(&sem_cons[i], 0, 0);

  array = (int *)malloc(sizeof(int) * N);
  assert(array != NULL);
  for (int i = 0; i < N; i++)
    array[i] = random() % 100;

  pthread_attr_init(&attr);

  struct timespec start_time, end_time;
  clock_gettime(CLOCK_MONOTONIC, &start_time);
  // main program starts here
  for (int i = 0; i < P; i++)
    pthread_create(&tid[i], &attr, produce, &id[i]);

  consume(NULL);

  for (int i = 0; i < P; i++)
    pthread_join(tid[i], NULL);
  //
  clock_gettime(CLOCK_MONOTONIC, &end_time);

  sem_destroy(&sem_prod);
  for (int i = 0; i < N; i++)
    sem_destroy(&sem_cons[i]);

  long long time_taken_ns =
      (end_time.tv_sec - start_time.tv_sec) * 1000000000LL +
      (end_time.tv_nsec - start_time.tv_nsec);

  if (argc == 5 && strncmp(argv[4], "time", strlen(argv[4])) == 0)
    printf("Time = %lluns\n", time_taken_ns);

  return 0;
}
