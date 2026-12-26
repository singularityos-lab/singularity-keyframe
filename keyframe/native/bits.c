#define _GNU_SOURCE
#include <errno.h>
#include <pthread.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

uint64_t
keyframe_double_bits (double value)
{
  uint64_t bits;
  memcpy (&bits, &value, sizeof bits);
  return bits;
}

void
keyframe_sleep (int32_t milliseconds)
{
  struct timespec left = { milliseconds / 1000, (long) (milliseconds % 1000) * 1000000 };
  while (nanosleep (&left, &left) != 0 && errno == EINTR)
    ;
}

/* Tells whether the stack of the calling thread has a quarter of its size, or 1 MiB, left. */
int32_t
keyframe_stack_room (void)
{
  static _Thread_local uintptr_t limit = 0;
  char here;
  if (limit == 0)
    {
      pthread_attr_t attributes;
      void *base = NULL;
      size_t size = 0;
      if (pthread_getattr_np (pthread_self (), &attributes) != 0)
        return 1;
      pthread_attr_getstack (&attributes, &base, &size);
      pthread_attr_destroy (&attributes);
      size_t spare = size / 4 < 1048576 ? size / 4 : 1048576;
      limit = (uintptr_t) base + spare;
    }
  return (uintptr_t) &here > limit;
}
