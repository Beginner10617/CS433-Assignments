#include <assert.h>
#include <pthread.h>
#include <string.h>
#define SEMAPHORE_IMPLEMENTATION
#include "sem.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

int *array;
int read_pointer = 0;
int N, P, n, next_ticket = 0;
semaphore_t sem_prod;
semaphore_t *sem_cons;

void *produce(void *param) {
  int ticket, v = 1;
  for (int i = 0; i < n; i++) {
    semaphore_wait(&sem_prod);
    ticket = atomic_increment(&next_ticket);
    int write_pointer = ticket % N;
    array[write_pointer] = v;
    semaphore_post(&sem_cons[write_pointer]);
    v++;
  }
  return NULL;
}

void *consume(void *param) {
  for (int i = 0; i < n * P; i++) {
    semaphore_wait(&sem_cons[read_pointer]);
    printf("%d ", array[read_pointer]);
    fflush(stdout);
    semaphore_post(&sem_prod);
    read_pointer = (read_pointer + 1) % N;
  }
  printf("\n");
  return NULL;
}

int main(int argc, char *argv[]) {
  if (argc != 4) {
    printf(
        "Usage : %s <size-of-array> <producer-count> <values-per-producer>\n",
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

  semaphore_init(&sem_prod, N);
  sem_cons = malloc(sizeof(semaphore_t) * N);
  for (int i = 0; i < N; i++)
    semaphore_init(&sem_cons[i], 0);

  array = (int *)malloc(sizeof(int) * N);
  assert(array != NULL);
  for (int i = 0; i < N; i++)
    array[i] = random() % 100;

  pthread_attr_init(&attr);
  for (int i = 0; i < P; i++)
    pthread_create(&tid[i], &attr, produce, &id[i]);

  consume(NULL);

  for (int i = 0; i < P; i++)
    pthread_join(tid[i], NULL);

  semaphore_destroy(&sem_prod);
  for (int i = 0; i < N; i++)
    semaphore_destroy(&sem_cons[i]);

  return 0;
}
