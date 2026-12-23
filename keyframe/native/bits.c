#define _GNU_SOURCE
#include <errno.h>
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
