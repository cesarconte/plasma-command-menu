# Notas técnicas del menú para CachyOS + KDE Plasma 6

Detalles de implementación de las entradas y proveedores de `contents/data/menu.jsonc` adaptados a CachyOS y KDE Plasma 6:

- `appearance.theme`: proveedor `lookandfeel` de KDE (`plasma-apply-lookandfeel --list`) para aplicar temas globales.
- `appearance.background` / `appearance.icons`: abren los módulos KCM correspondientes de `systemsettings` (`kcm_wallpaper`, `kcm_icons`).
- `appearance.font`: el proveedor `fonts` lista las familias con `fc-list` y copia el nombre de la fuente al portapapeles.
- `appearance.animations`: interruptor único con marca de estado (`internal:animations`) que abre `systemsettings kcm_animations`.
- `trigger.capture.screenrecord.*`: grabación de región, pantalla o ventana mediante `spectacle -R`.
- `trigger.reminder.*`: usa el backend del plasmoid `org.cesar.systemindicators` (`indicators.sh` y `~/.local/share/org.cesar.systemindicators/reminders.tsv`), por lo que solo aparece si ese plasmoid está instalado.
- `setup.default.browser/terminal/editor`: escriben las claves de `kdeglobals` (`BrowserApplication`, `TerminalApplication`, `TextEditorApplication`) e instalan el paquete si falta; los `.desktop` de Zen y Ladybird corresponden a los habituales de sus paquetes AUR.
- `setup.network.dns.*`: aplica el DNS con `nmcli` a todas las conexiones (pide confirmación en Konsole); el estado activo se detecta con `resolvectl`.
- `system.snapshots*`: usa `limine-snapper-list` y `limine-snapper-restore` de CachyOS cuando existen instantáneas en `/.snapshots`.
- `system.firmware`: entrada dedicada con `systemctl reboot --firmware` (visible si existe `/sys/firmware/efi`).
- `install.style.theme/background/icons`: clones `git` o descargas desde una URL pedida en Konsole hacia las carpetas de usuario de Plasma (`~/.local/share/plasma/look-and-feel`, `~/Pictures/Wallpapers`, `~/.local/share/icons`); después se aplican desde Apariencia.
- `install.service.microsoft`: crea seis web apps de Microsoft Office en `~/.local/share/applications` usando Brave (`outlook.office.com`, `word.office.com`, `excel.office.com`, `powerpoint.office.com`, `teams.microsoft.com`, `onedrive.live.com`).
- `install.ai.desktop.herdr`: ejecuta el instalador oficial descargado de `releases.herdr.dev`.
- `install.gaming.geforce-now`: descarga y ejecuta el instalador `.bin` oficial de NVIDIA GeForce NOW.
- `install.gaming.vibes` / `update.games` / `remove.gaming.vibes`: clona, actualiza y elimina juegos web en `~/Games/vibes` mediante `git`.
- `install.windows` / `remove.windows`: script `packaging/cesar-windows-vm` (instalado en `/usr/libexec`, propiedad de `root`): `docker-compose.yml` root-owned en `/var/lib/cesar/windows`, acciones `__priv` vía `pkexec`, anclas bind-mount fijadas por inodo para `~/.windows` (disco) y `~/Windows` (carpeta compartida), arranque/parada/estado con RDP (FreeRDP3), escala por `kscreen-doctor` en KDE y lanzador directo. Requiere Docker (demonio root; sin grupo `docker` por defecto).
- `install.gaming.battlenet` / `remove.gaming.battlenet`: script `packaging/cesar-battlenet` (en `/usr/libexec`), usa `umu-launcher` + `GE-Proton`, prefijo `~/Games/battlenet` y lanzador propio con `umu-run`; pide confirmación por texto si existe un prefijo parcial.
- `install.ai.desktop.t3-code` / `remove.ai.desktop.t3-code`: instala/desinstala `t3code-bin` vía `yay`/`pacman` (también detecta `~/.local/share/t3code/T3-Code.AppImage`).
- `install.development.docker-dbs`: contenedores `docker run` en loopback (MySQL, PostgreSQL, Redis, MongoDB, MariaDB, MSSQL); la entrada solo se muestra si `docker` está instalado (`when: command -v docker`).
- `install.preinstalls` / `remove.preinstalls`: conjunto de aplicaciones recomendadas para CachyOS (`libreoffice-fresh`, `obsidian`, `omacut`, `monologue`, `hype`, `signed`, `fantasi`, `flowtunes`), con marcador de estado en `~/.local/state/plasma-command-menu/preinstalls-removed`. Desinstalar pide confirmación y solo elimina paquetes presentes.
- `install.gaming.sunshine` / `remove.gaming.sunshine`: `pacman -S sunshine` (repositorios de CachyOS), servicio systemd de usuario, reglas UFW para LAN privada/Tailscale y web app Sunshine Admin con Brave Origin (`--ignore-certificate-errors`).
- `install.tui` / `remove.tui`: crea y elimina lanzadores `.desktop` en `~/.local/share/applications` (prefijo `tui-`).
- `update.kernel`: el proveedor `kernels` lista los kernels instalados con `pacman -Q` y muestra su información detallada en Konsole.
- Paquetes con `yay` en Instalar/Desinstalar: usan el nombre correspondiente en AUR cuando no están en los repositorios oficiales de CachyOS.
- Shell: el backend ejecuta acciones y guardas con el shell del usuario (`$SHELL`; p. ej., `zsh`), y las ventanas de Konsole se abren con `$SHELL`. Los scripts usan sintaxis portable `bash`/`zsh` (`printf` + `read -r`, `find` en lugar de `compgen`, `while read` en lugar de `for x in $(…)`).
- Aplicaciones: al hacer clic abre el AppDrawer del panel (`PlasmaShell.activateLauncherMenu()` vía D-Bus), manteniendo `"provider": "apps"` para que la búsqueda global indexe las aplicaciones instaladas mediante `KSycoca` + `KServiceGroup` (el mismo catálogo que AppDrawer; KRunner sigue disponible en Aplicaciones → Abrir KRunner).
- Interruptores extra: Jellyfin (habilita/deshabilita y arranca/para el servicio con `pkexec`; solo visible si la unidad existe), Wi-Fi, Bluetooth y Modo avión (`nmcli`/`bluetoothctl`, condicionados a la presencia de las herramientas).
- Servicios: el gestor gráfico es SystemdGenie (Qt/KDE, en repositorios de CachyOS) y los servicios en segundo plano propios de KDE se abren con `kcmshell6 kcm_kded`.
- Seguridad sin contraseña: «Sudo sin contraseña» y «Inicio de sesión sin contraseña» activan esas funciones ejecutando vía `pkexec` el helper root-owned `/usr/libexec/cesar-security-toggle` (`packaging/cesar-security-toggle`). El helper exige `pkexec` (contraseña interactiva de polkit) y deriva el usuario de `PKEXEC_UID`, sin argumentos ni `sudo`. Las entradas solo aparecen si el helper está instalado, muestran marca `✓` (deshabilitadas) cuando ya están activas y tienen su entrada espejo en *Desinstalar › Seguridad* (`disable-sudo` / `disable-autologin`), además de poder desactivarse desde el indicador correspondiente de System Indicators.
