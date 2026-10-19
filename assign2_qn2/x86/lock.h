#ifndef CMPXCHG_LOCK
#define CMPXCHG_LOCK
unsigned char CompareAndSet(int oldVal, int newVal, int *ptr);
void acquire(int *lock);
void release(int *lock);
#ifdef LOCK_IMPLEMENTATION
unsigned char CompareAndSet(int oldVal, int newVal, int *ptr) {
  int oldValOut;
  unsigned char result;
  asm("lock cmpxchgl %4, %1 \n setzb %0"
      : "=qm"(result), "+m"(*ptr), "=a"(oldValOut)
      : "a"(oldVal), "r"(newVal)
      :);
  return result;
}

void acquire(int *lock) {
  while (!CompareAndSet(0, 1, lock))
    ;
}

void release(int *lock) { (*lock) = 0; }
#endif
#endif
