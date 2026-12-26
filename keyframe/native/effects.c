#define _GNU_SOURCE
#include <dlfcn.h>
#include <stddef.h>
#include <stdint.h>

/* The functions an effect module exports. The module stays open for the life of the program. */

typedef const char *(*describe_function) (void);
typedef double (*margin_function) (const double *values, int32_t count);
typedef void (*render_function) (float *pixels, int32_t width, int32_t height, double scale, const double *values, int32_t count);

uint64_t
keyframe_effect_open (const char *path)
{
  void *module = dlopen (path, RTLD_NOW | RTLD_LOCAL);
  if (module == NULL)
    return 0;
  if (dlsym (module, "keyframe_effect_describe") == NULL ||
      dlsym (module, "keyframe_effect_margin") == NULL ||
      dlsym (module, "keyframe_effect_render") == NULL)
    {
      dlclose (module);
      return 0;
    }
  return (uint64_t) (uintptr_t) module;
}

const char *
keyframe_effect_text (uint64_t module)
{
  describe_function describe;
  *(void **) &describe = dlsym ((void *) (uintptr_t) module, "keyframe_effect_describe");
  return describe ();
}

double
keyframe_effect_space (uint64_t module, const double *values, int32_t count)
{
  margin_function margin;
  *(void **) &margin = dlsym ((void *) (uintptr_t) module, "keyframe_effect_margin");
  return margin (values, count);
}

void
keyframe_effect_draw (uint64_t module, float *pixels, int32_t width, int32_t height, double scale, const double *values, int32_t count)
{
  render_function render;
  *(void **) &render = dlsym ((void *) (uintptr_t) module, "keyframe_effect_render");
  render (pixels, width, height, scale, values, count);
}
