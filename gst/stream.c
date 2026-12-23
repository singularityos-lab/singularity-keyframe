#include "stream.h"
#include <stdint.h>

typedef struct {
  int32_t width;
  int32_t height;
  int32_t fps_n;
  int32_t fps_d;
  int32_t frame_count;
  int64_t duration_ns;
} StreamFacts;

int32_t keyframe_stream_load (const uint8_t *data, uint64_t size, const char *composition, const char *overrides, const char *base_dir, StreamFacts *facts);
uint64_t keyframe_stream_render_frame (int32_t index, uint8_t *target, uint64_t size);
const char *keyframe_stream_problem (void);
void keyframe_stream_close (void);

enum { WORK_NONE, WORK_LOAD, WORK_FRAME, WORK_END };

static void
load (KeyframeStream *self)
{
  StreamFacts facts = { 0 };
  self->loaded = keyframe_stream_load (self->data, self->size, self->composition, self->overrides, self->base_dir, &facts) != 0;
  g_clear_pointer (&self->error, g_free);
  if (!self->loaded) {
    self->error = g_strdup (keyframe_stream_problem ());
    return;
  }
  self->width = facts.width;
  self->height = facts.height;
  self->fps_n = facts.fps_n;
  self->fps_d = facts.fps_d;
  self->frame_count = facts.frame_count;
  self->duration_ns = facts.duration_ns;
}

static gpointer
play (gpointer data)
{
  KeyframeStream *self = data;
  gboolean going = TRUE;
  g_mutex_lock (&self->lock);
  while (going) {
    while (self->work == WORK_NONE)
      g_cond_wait (&self->changed, &self->lock);
    if (self->work == WORK_LOAD)
      load (self);
    else if (self->work == WORK_FRAME)
      self->length = keyframe_stream_render_frame (self->index, self->pixels, self->length);
    else
      going = FALSE;
    self->work = WORK_NONE;
    g_cond_broadcast (&self->changed);
  }
  g_mutex_unlock (&self->lock);
  keyframe_stream_close ();
  return NULL;
}

static void
run (KeyframeStream *self, gint work)
{
  self->work = work;
  g_cond_broadcast (&self->changed);
  while (self->work != WORK_NONE)
    g_cond_wait (&self->changed, &self->lock);
}

KeyframeStream *
keyframe_player_new (void)
{
  KeyframeStream *self = g_new0 (KeyframeStream, 1);
  self->fps_n = 30;
  self->fps_d = 1;
  g_mutex_init (&self->lock);
  g_cond_init (&self->changed);
  self->thread = g_thread_new ("keyframe-stream", play, self);
  return self;
}

void
keyframe_player_free (KeyframeStream *self)
{
  g_mutex_lock (&self->lock);
  run (self, WORK_END);
  g_mutex_unlock (&self->lock);
  g_thread_join (self->thread);
  g_mutex_clear (&self->lock);
  g_cond_clear (&self->changed);
  g_free (self->error);
  g_free (self);
}

gboolean
keyframe_player_load (KeyframeStream *self, const guint8 *data, gsize size, const gchar *composition, const gchar *overrides, const gchar *base_dir)
{
  g_mutex_lock (&self->lock);
  self->data = data;
  self->size = size;
  self->composition = composition;
  self->overrides = overrides;
  self->base_dir = base_dir;
  run (self, WORK_LOAD);
  self->data = NULL;
  self->composition = self->overrides = self->base_dir = NULL;
  gboolean loaded = self->loaded;
  g_mutex_unlock (&self->lock);
  return loaded;
}

guint8 *
keyframe_player_render_frame (KeyframeStream *self, gint index, gsize *length)
{
  g_mutex_lock (&self->lock);
  gsize size = self->loaded ? (gsize) self->width * (gsize) self->height * 4 : 0;
  guint8 *pixels = g_malloc0 (MAX (size, 1));
  self->index = index;
  self->pixels = pixels;
  self->length = size;
  if (size > 0)
    run (self, WORK_FRAME);
  *length = self->length;
  self->pixels = NULL;
  g_mutex_unlock (&self->lock);
  return pixels;
}
