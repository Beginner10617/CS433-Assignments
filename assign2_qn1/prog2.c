#include <assert.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
// lock based semaphore
typedef struct semaphore_s {
  int count, next_ticket, serving_ticket;
  pthread_mutex_t mutex;
} semaphore_t;

void semaphore_init(semaphore_t *sem, int initial_count) {
  assert(sem);
  sem->count = initial_count;
  sem->next_ticket = 0;
  sem->serving_ticket = 0;
  pthread_mutex_init(&sem->mutex, NULL);
}

void semaphore_wait(semaphore_t *sem) {
  pthread_mutex_lock(&sem->mutex);
  int ticket = sem->next_ticket++;
  pthread_mutex_unlock(&sem->mutex);

  while (1) {
    pthread_mutex_lock(&sem->mutex);
    if (sem->serving_ticket == ticket && sem->count > 0) {
      sem->count--;
      sem->serving_ticket++;
      pthread_mutex_unlock(&sem->mutex);
      return;
    }
    pthread_mutex_unlock(&sem->mutex);
  }
}

void semaphore_post(semaphore_t *sem) {
  pthread_mutex_lock(&sem->mutex);
  sem->count++;
  pthread_mutex_unlock(&sem->mutex);
}

void semaphore_destroy(semaphore_t *sem) { pthread_mutex_destroy(&sem->mutex); }
//

int *array;
int read_pointer = 0, write_pointer;
int N, P, n;
semaphore_t sem_prod, sem_mutex;
semaphore_t *sem_cons;

void *produce(void *param) {
  int v = 1;
  for (int i = 0; i < n; i++) {
    semaphore_wait(&sem_prod);
    semaphore_wait(&sem_mutex);
    int wp = write_pointer;
    write_pointer = (write_pointer + 1) % N;
    semaphore_post(&sem_mutex);
    array[wp] = v;
    semaphore_post(&sem_cons[wp]);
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
  semaphore_init(&sem_mutex, 1);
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
