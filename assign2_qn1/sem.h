#ifndef SEMAPHORE_H
#define SEMAPHORE_H
#include <assert.h>
int atomic_increment(volatile int *ptr);
typedef struct semaphore_s {
	volatile int count;
	volatile int next_ticket;
	volatile int serving_ticket;
} semaphore_t;
void semaphore_init(semaphore_t *sem, int initial_count);
void semaphore_wait(semaphore_t *sem);
void semaphore_post(semaphore_t *sem);
void semaphore_destroy(semaphore_t *sem);
#ifdef SEMAPHORE_IMPLEMENTATION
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
	do {old = *ptr;} 
	while (!CompareAndSet(old, old + 1, (int *)ptr));
	return old;
}
void semaphore_init(semaphore_t *sem, int initial_count){
	assert(sem);
	sem->count = initial_count;
	sem->next_ticket = 0;
	sem->serving_ticket = 0;
}
void semaphore_wait(semaphore_t *sem){
	int ticket = atomic_increment(&sem->next_ticket);
	while (sem->serving_ticket != ticket);
	while (1){
		int old = sem->count;
		if(old > 0 && CompareAndSet(old, old - 1, (int *)&sem->count)) break;
	}
	CompareAndSet(ticket, ticket + 1, (int *)&sem->serving_ticket);
}
void semaphore_post(semaphore_t *sem){
	atomic_increment(&sem->count);
}
void semaphore_destroy(semaphore_t *sem){
	return;
}
#endif
#endif
