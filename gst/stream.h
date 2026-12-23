#pragma once

#include <glib.h>

typedef struct _KeyframeStream KeyframeStream;

struct _KeyframeStream {
  gint width;
  gint height;
  gint fps_n;
  gint fps_d;
  gint frame_count;
  gint64 duration_ns;
  gchar *error;
  GThread *thread;
  GMutex lock;
  GCond changed;
  gint work;
  const guint8 *data;
  gsize size;
  const gchar *composition;
  const gchar *overrides;
  const gchar *base_dir;
  gint index;
  guint8 *pixels;
  gsize length;
  gboolean loaded;
};

KeyframeStream *keyframe_player_new (void);
void keyframe_player_free (KeyframeStream *stream);
gboolean keyframe_player_load (KeyframeStream *stream, const guint8 *data, gsize size, const gchar *composition, const gchar *overrides, const gchar *base_dir);
guint8 *keyframe_player_render_frame (KeyframeStream *stream, gint index, gsize *length);
