configuration = configuration_data()
configuration.set('libexecdir', libexecdir)

configure_file(
    input: 'xyz.iinuwa.credentialsd.Credentials.service.in',
    output: 'xyz.iinuwa.credentialsd.Credentials.service',
    configuration: configuration,
    install_dir: datadir / 'dbus-1' / 'services'
)

configure_file(
    input: 'orbylis-passkeys.service.in',
    output: 'orbylis-passkeys.service',
    configuration: configuration,
    install_dir: prefix / 'lib' / 'systemd' / 'user'
)

configure_file(
    input: 'org.orbylis.KeyringCloudSync.service.in',
    output: 'org.orbylis.KeyringCloudSync.service',
    configuration: configuration,
    install_dir: datadir / 'dbus-1' / 'services'
)

install_data('org.orbylis.keyring.desktop', install_dir: datadir / 'applications')
install_data('org.orbylis.keyring.metainfo.xml', install_dir: datadir / 'metainfo')
install_data('org.orbylis.keyring.gschema.xml', install_dir: datadir / 'glib-2.0' / 'schemas')

configure_file(
    input: 'org.orbylis.keyring.unlock.desktop.in',
    output: 'org.orbylis.keyring.unlock.desktop',
    configuration: configuration,
    install_dir: get_option('sysconfdir') / 'xdg' / 'autostart'
)

install_data(
    'icons' / 'mauborgne.svg',
    rename: meson.project_name() + '.mauborgne.svg',
    install_dir: datadir / 'icons' / 'hicolor' / 'scalable' / 'apps'
)

foreach size : ['16', '24', '32', '48', '64', '128']
    install_data(
        'icons' / size + '.svg',
        rename: meson.project_name() + '.svg',
        install_dir: datadir / 'icons' / 'hicolor' / size + 'x' + size / 'apps'
    )
endforeach
