# singularity-keyframe

> [!IMPORTANT]
> Report bugs and request features in the
> [Singularity Desktop tracker](https://github.com/singularityos-lab/singularity-desktop/issues/new/choose).

Keyframe for the [Singularity Desktop Environment](https://github.com/singularityos-lab): animate titles, graphics and effects, and composite video.

## Requirements

- [Meson](https://mesonbuild.com/) ≥ 1.0
- The Foundation compiler
- gstreamer-1.0 and gstreamer-base-1.0, for the element that plays compositions as live video
- GStreamer 1.x with the base and good plugins, and optionally ffmpeg, at run time

## Build & Install

```sh
meson setup build
meson compile -C build
meson install -C build
```

## Third-party code

- The vector engine is built from [singularity-draw](https://github.com/singularityos-lab/singularity-draw), whose Visio VSD reader (`src/io/vsd.vala`) is derived from [libvisio](https://git.libreoffice.org/libvisio) and stays under the Mozilla Public License 2.0.

## License

GPL-3.0-only - see [LICENSE](LICENSE).

## Use of Generative AI

Maintainers may use generative AI tools as assistants while working on singularity-keyframe. Non-trivial assisted commits disclose the tool, model, and scope of the work.

AI tools may assist with code comments, documentation, repetitive code, and issue triage. Maintainers make project decisions and review every assisted change before it is merged.

Use these trailers for non-trivial assisted commits:

```plain
Assisted-by: <tool>:<model-version>
AI-Scope: <what the tool generated and the prompt or a short prompt summary>
```

Single-line completions, renames, and formatting changes do not need trailers.

Coding agents must also follow [AGENTS.md](AGENTS.md) before changing files,
creating commits, or opening pull requests.
