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
  custom_target('singularity-keyframe',
    output: 'singularity-keyframe',
    command: [foundationc, 'build', meson.current_source_dir() / 'singularity-keyframe',
              '--backend', 'llvm', '--native-link', 'sinty-system-core', '-o', '@OUTPUT@'],
    build_always_stale: true,
    build_by_default: true,
    install: true,
    install_dir: get_option('bindir')
  )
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

keyframe_service_conf = configuration_data()
keyframe_service_conf.set('bindir', get_option('prefix') / get_option('bindir'))
configure_file(
  input: 'data/dev.sinty.keyframe.service.in',
  output: 'dev.sinty.keyframe.service',
  configuration: keyframe_service_conf,
  install: true,
  install_dir: get_option('datadir') / 'dbus-1' / 'services'
)
