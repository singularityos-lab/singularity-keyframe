#define _GNU_SOURCE
#include <locale.h>
#include <signal.h>
#include <stdint.h>
#include <string.h>

static volatile sig_atomic_t stop_requested = 0;

static void
on_term (int number)
{
  (void) number;
  stop_requested = 1;
}

void
keyframe_render_arm_stop (void)
{
  struct sigaction action;
  memset (&action, 0, sizeof action);
  action.sa_handler = on_term;
  action.sa_flags = SA_RESTART;
  sigaction (SIGTERM, &action, NULL);
  sigaction (SIGINT, &action, NULL);
}

int32_t
keyframe_render_stop_requested (void)
{
  return stop_requested != 0;
}

void
keyframe_render_plain_numbers (void)
{
  setlocale (LC_NUMERIC, "C");
}
