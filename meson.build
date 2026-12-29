project(
    'org.orbylis.keyring',
    'vala', 'c',
    version: '27.0',
    meson_version: '>=0.61.0'
)

gnome = import('gnome')

add_project_arguments('-DGETTEXT_PACKAGE="@0@"'.format(meson.project_name()), language: 'c')

prefix = get_option('prefix')
libexecdir = prefix / get_option('libexecdir')
datadir = prefix / get_option('datadir')

glib_dep = dependency('glib-2.0', version: '>=2.74')
gtk_dep = dependency('gtk4', version: '>=4.10')
granite_dep = dependency('granite-9', version: '>=9.0.0')
marble_dep = dependency('marble-9')
secret_dep = dependency('libsecret-1')
# The manager's preferences dialog
preferences_deps = [
    dependency('libadwaita-1'),
    dependency('marble-core-1'),
    dependency('json-glib-1.0'), # in Marble's vapi
    dependency('gio-unix-2.0'),
    dependency('gtk4-wayland'),
]

# The passkey service: what xdg-desktop-portal calls for its Credential portal
webauthn = custom_target(
    'orbyliswebauthn',
    input: files('webauthn/Cargo.toml'),
    output: 'liborbyliswebauthn.so',
    command: [
        find_program('webauthn/build.sh'), meson.project_source_root() / 'webauthn', meson.project_build_root() / 'cargo',
        get_option('cargo_profile'), '@OUTPUT@',
    ],
    # Cargo knows when there is nothing to do
    build_always_stale: true,
    console: true,
    install: true,
    # only orbylis-passkeys loads it, and it has no version: not a library of the system
    install_dir: get_option('libdir') / 'orbylis-keyring'
)
webauthn_dep = declare_dependency(link_with: webauthn, include_directories: include_directories('webauthn'))

passkey_deps = [
    glib_dep, dependency('gio-unix-2.0'), secret_dep, dependency('json-glib-1.0'), dependency('libpsl'),
    gtk_dep, dependency('gtk4-wayland'), granite_dep, marble_dep, webauthn_dep, dependency('libqrencode'),
    meson.get_compiler('vala').find_library('libqrencode', dirs: meson.project_source_root() / 'vapi', required: false),
    meson.get_compiler('vala').find_library('orbylis-webauthn', dirs: meson.project_source_root() / 'vapi', required: false),
    meson.get_compiler('vala').find_library('psl', dirs: meson.project_source_root() / 'vapi', required: false),
]
passkey_vala_args = [
    '--vapidir', meson.project_source_root() / 'vapi',
    '--pkg', 'libpsl', '--pkg', 'libqrencode', '--pkg', 'orbylis-webauthn', '--pkg', 'gtk4-wayland',
]
passkey_sources = files(
    'src/passkeys/Authenticator.vala',
    'src/passkeys/Cbor.vala',
    'src/passkeys/CloudSync.vala',
    'src/passkeys/Dialog.vala',
    'src/passkeys/Encoding.vala',
    'src/passkeys/Errors.vala',
    'src/passkeys/External.vala',
    'src/passkeys/Flow.vala',
    'src/passkeys/Helper.vala',
    'src/passkeys/Mauborgne.vala',
    'src/passkeys/OfferDialog.vala',
    'src/passkeys/Options.vala',
    'src/passkeys/Origin.vala',
    'src/passkeys/Passkey.vala',
    'src/passkeys/QrCode.vala',
    'src/passkeys/Service.vala',
    'src/passkeys/Store.vala',
)

# The PAM helper in helper/ is Rust and is built with cargo (see the spec in orbylis/packages)

executable(
    meson.project_name(),
    'src/manager/Application.vala',
    'src/manager/MainWindow.vala',
    'src/manager/Preferences.vala',
    'src/manager/Rows.vala',
    'src/passkeys/Passkey.vala',
    dependencies: [glib_dep, gtk_dep, granite_dep, marble_dep, secret_dep, preferences_deps],
    vala_args: ['--pkg', 'gtk4-wayland'],
    install: true
)

executable(
    'orbylis-keyring-unlock',
    'src/unlock/Unlock.vala',
    'src/unlock/Main.vala',
    dependencies: [glib_dep, gtk_dep, granite_dep, dependency('gio-unix-2.0'), meson.get_compiler('vala').find_library('posix')],
    install: true,
    install_dir: libexecdir
)

passkeys_exe = executable(
    'orbylis-passkeys',
    passkey_sources,
    'src/passkeys/Main.vala',
    dependencies: passkey_deps,
    vala_args: passkey_vala_args,
    install: true,
    install_dir: libexecdir,
    install_rpath: get_option('prefix') / get_option('libdir') / 'orbylis-keyring'
)

# pam_orbylis_pin, the screens' side of PIN sign-in; the service it talks to is helper/src/bin/orbylis-pin.rs
# local-only also trusts the polkit agent, from orbylis-pantheon-agent-polkit
agent_path = prefix / get_option('libexecdir') / 'policykit-1-pantheon' / 'org.orbylis.desktop.agent-polkit'
shared_module(
    'pam_orbylis_pin',
    'pam/pam_orbylis_pin.c',
    name_prefix: '',
    c_args: ['-DAGENT_PATH="@0@"'.format(agent_path)],
    dependencies: [meson.get_compiler('c').find_library('pam'), dependency('libsystemd')],
    install: true,
    install_dir: get_option('libdir') / 'security'
)

systemd_unit_dir = prefix / 'lib' / 'systemd' / 'system'
install_data('data/orbylis-pin.socket', 'data/orbylis-pin@.service', install_dir: systemd_unit_dir)
# The root TPM helper behind passkeys, helper/src/passkey.rs
install_data('data/orbylis-passkey.socket', 'data/orbylis-passkey@.service', install_dir: systemd_unit_dir)
install_data('data/org.orbylis.passkey.policy', install_dir: datadir / 'polkit-1' / 'actions')

subdir('data')
subdir('tests')

install_data('libexec/orbylis-keyring-pam-auth', install_dir: libexecdir, install_mode: 'rwxr-xr-x')

gnome.post_install(glib_compile_schemas: true, gtk_update_icon_cache: true, update_desktop_database: true)
