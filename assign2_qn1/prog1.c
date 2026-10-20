#include <assert.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

// lock-free semaphore
typedef struct semaphore_s {
  volatile int count;
  volatile int next_ticket;
  volatile int serving_ticket;
} semaphore_t;

unsigned char CompareAndSet(int oldVal, int newVal, int *ptr) {
  int oldValOut;
  unsigned char result;
  asm("lock cmpxchgl %4, %1 \n setzb %0"
      : "=qm"(result), "+m"(*ptr), "=a"(oldValOut)
      : "a"(oldVal), "r"(newVal)
      :);
  return result;
}
int atomic_increment(volatile int *ptr) {
  int old;
  do {
    old = *ptr;
  } while (!CompareAndSet(old, old + 1, (int *)ptr));
  return old;
}
void semaphore_init(semaphore_t *sem, int initial_count) {
  assert(sem);
  sem->count = initial_count;
  sem->next_ticket = 0;
  sem->serving_ticket = 0;
}
void semaphore_wait(semaphore_t *sem) {
  int ticket = atomic_increment(&sem->next_ticket);
  while (sem->serving_ticket != ticket)
    ;
  while (1) {
    int old = sem->count;
    if (old > 0 && CompareAndSet(old, old - 1, (int *)&sem->count))
      break;
  }
  CompareAndSet(ticket, ticket + 1, (int *)&sem->serving_ticket);
}
void semaphore_post(semaphore_t *sem) { atomic_increment(&sem->count); }
void semaphore_destroy(semaphore_t *sem) { return; }

//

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

  semaphore_init(&sem_prod, N);
  sem_cons = malloc(sizeof(semaphore_t) * N);
  for (int i = 0; i < N; i++)
    semaphore_init(&sem_cons[i], 0);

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

  semaphore_destroy(&sem_prod);
  for (int i = 0; i < N; i++)
    semaphore_destroy(&sem_cons[i]);

  long long time_taken_ns =
      (end_time.tv_sec - start_time.tv_sec) * 1000000000LL +
      (end_time.tv_nsec - start_time.tv_nsec);

  if (argc == 5 && strncmp(argv[4], "time", strlen(argv[4])) == 0)
    printf("Time = %lluns\n", time_taken_ns);

  return 0;
}
