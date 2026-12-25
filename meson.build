project('singularity-keyframe', 'c',
  version: '0.1.0',
  meson_version: '>= 0.59.0'
)

i18n = import('i18n')
add_project_arguments('-DGETTEXT_PACKAGE="singularity-keyframe"', language: 'c')
subdir('po')

foundation_binary = get_option('foundation_binary')
foundation_render_binary = get_option('foundation_render_binary')

if get_option('legacy_vala')
  subdir('legacy')
elif foundation_binary == ''
  foundationc = find_program('foundationc')
  run_command('foundation', 'package', 'prepare', meson.current_source_dir() / 'singularity-keyframe', check: true)
  custom_target('singularity-keyframe',
    output: 'singularity-keyframe',
    command: [foundationc, 'build', meson.current_source_dir() / 'singularity-keyframe',
              '--backend', 'llvm', '--native-link', 'sinty-system-core', '-o', '@OUTPUT@'],
    build_always_stale: true,
    build_by_default: true,
    install: true,
    install_dir: get_option('bindir')
  )
  run_command('foundation', 'package', 'prepare', meson.current_source_dir() / 'singularity-keyframe-render', check: true)
  custom_target('singularity-keyframe-render',
    output: 'singularity-keyframe-render',
    command: [foundationc, 'build', meson.current_source_dir() / 'singularity-keyframe-render',
              '--backend', 'llvm', '--native-link', 'sinty-system-core', '-o', '@OUTPUT@'],
    build_always_stale: true,
    build_by_default: true,
    install: true,
    install_dir: get_option('bindir')
  )
else
  install_data(foundation_binary,
    rename: 'singularity-keyframe',
    install_mode: 'rwxr-xr-x',
    install_dir: get_option('bindir')
  )
  if foundation_render_binary != ''
    install_data(foundation_render_binary,
      rename: 'singularity-keyframe-render',
      install_mode: 'rwxr-xr-x',
      install_dir: get_option('bindir')
    )
  endif
endif

foundation_chromatic = get_option('foundation_chromatic')
foundation_stream = get_option('foundation_stream')
chromatic_dir = get_option('libdir') / 'singularity-keyframe' / 'plugins' / 'chromatic-aberration'

if not get_option('legacy_vala')
  if foundation_chromatic == ''
    run_command('foundation', 'package', 'prepare', meson.current_source_dir() / 'chromatic', check: true)
    chromatic_bundle = custom_target('chromatic-bundle',
      output: 'chromatic-bundle',
      command: [find_program('foundationc'), 'build-library', meson.current_source_dir() / 'chromatic',
                '--backend', 'llvm', '--kind', 'shared', '-o', '@OUTPUT@'],
      build_always_stale: true
    )
    chromatic_copy = ['cp', '@INPUT@' / 'lib' / 'libkeyframe_chromatic_aberration.so', '@OUTPUT@']
  else
    chromatic_bundle = files(foundation_chromatic)
    chromatic_copy = ['cp', '@INPUT@', '@OUTPUT@']
  endif
  custom_target('chromatic-module',
    input: chromatic_bundle,
    output: 'libkeyframe-chromatic-aberration.so',
    command: chromatic_copy,
    build_by_default: true,
    install: true,
    install_dir: chromatic_dir
  )
  install_data('chromatic/chromatic-aberration.plugin', install_dir: chromatic_dir)

  if foundation_stream == ''
    run_command('foundation', 'package', 'prepare', meson.current_source_dir() / 'stream', check: true)
    stream_bundle = custom_target('stream-bundle',
      output: 'stream-bundle',
      command: [find_program('foundationc'), 'build-library', meson.current_source_dir() / 'stream',
                '--backend', 'llvm', '--kind', 'shared', '-o', '@OUTPUT@'],
      build_always_stale: true
    )
    stream_copy = ['cp', '@INPUT@' / 'lib' / 'libkeyframe_stream.so', '@OUTPUT@']
  else
    stream_bundle = files(foundation_stream)
    stream_copy = [find_program('patchelf', native: true), '--set-soname', 'libkeyframe_stream.so',
                   '--output', '@OUTPUT@', '@INPUT@']
  endif
  stream_library = custom_target('stream-library',
    input: stream_bundle,
    output: 'libkeyframe_stream.so',
    command: stream_copy,
    build_by_default: true,
    install: true,
    install_dir: get_option('libdir') / 'singularity-keyframe'
  )
  shared_module('gstkeyframe',
    files('gst/plugin.c', 'gst/stream.c'),
    dependencies: [dependency('gstreamer-1.0'), dependency('gstreamer-base-1.0')],
    link_with: stream_library,
    name_prefix: 'lib',
    install: true,
    install_rpath: '$ORIGIN/../singularity-keyframe',
    install_dir: get_option('libdir') / 'gstreamer-1.0'
  )
endif

install_data('data/dev.sinty.keyframe.desktop',
  install_dir: get_option('datadir') / 'applications'
)
install_data('data/dev.sinty.keyframe.gschema.xml',
  install_dir: get_option('datadir') / 'glib-2.0' / 'schemas'
)
install_data('data/dev.sinty.keyframe.json',
  install_dir: get_option('datadir') / 'singularity' / 'app-settings'
)
install_data('data/dev.sinty.keyframe.open.ini',
  install_dir: get_option('datadir') / 'singularity' / 'files-actions'
)
install_data('data/dev.sinty.keyframe.xml',
  install_dir: get_option('datadir') / 'mime' / 'packages'
)
install_data('data/dev.sinty.keyframe.metainfo.xml',
  install_dir: get_option('datadir') / 'metainfo'
)
install_data('data/icons/dev.sinty.keyframe.svg',
  install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'apps'
)

iride = find_program('iride', required: get_option('iride'))
if iride.found()
  custom_target('iride-icon',
    input: 'data/icons/iride/iride.json',
    output: 'dev.sinty.keyframe.iride',
    depend_files: files(
      'data/icons/iride/layers/000.svg',
      'data/icons/iride/layers/001.svg',
      'data/icons/iride/layers/002.svg',
      'data/icons/iride/layers/003.svg',
      'data/icons/iride/layers/004.svg',
      'data/icons/iride/layers/005.svg',
      'data/icons/iride/layers/006.svg',
      'data/icons/iride/layers/007.svg',
      'data/icons/iride/layers/008.svg',
      'data/icons/iride/layers/009.svg',
      'data/icons/iride/layers/010.svg',
      'data/icons/iride/layers/011.svg',
      'data/icons/iride/layers/012.svg',
      'data/icons/iride/layers/013.svg',
    ),
    command: [iride, 'build', meson.current_source_dir() / 'data' / 'icons' / 'iride', '@OUTPUT@'],
    install: true,
    install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'apps'
  )
endif

install_data('data/capabilities/dev.sinty.Collab.Animation1.ini',
  install_dir: get_option('datadir') / 'singularity' / 'capabilities')
keyframe_service_conf = configuration_data()
keyframe_service_conf.set('bindir', get_option('prefix') / get_option('bindir'))
configure_file(
  input: 'data/dev.sinty.keyframe.service.in',
  output: 'dev.sinty.keyframe.service',
  configuration: keyframe_service_conf,
  install: true,
  install_dir: get_option('datadir') / 'dbus-1' / 'services'
)

install_subdir('guide/C',
  install_dir: get_option('datadir') / 'singularity' / 'help'
)
