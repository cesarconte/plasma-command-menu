# Menú de comandos para KDE Plasma 6

Plasmoid nativo de KDE Plasma 6 (`org.cesar.commandmenu`, nombre visible «Menú de comandos») con menú jerárquico de comandos, acciones rápidas y lanzador de aplicaciones para **CachyOS + KDE Plasma 6 (Wayland)**, diálogo flotante centrado en pantalla, búsqueda instantánea bilingüe (español + inglés) y definición extensible en JSONC.

La estructura y el orden siguen a Omarchy 4.6.1 (`default/omarchy/omarchy-menu.jsonc` del repositorio de la distribución), adaptando cada entrada a KDE/CachyOS. En la raíz, el título es «Ir…» (el «Go…» de Omarchy en español), igual que en el original. Las 157 entradas de Omarchy sin equivalente en CachyOS/KDE se omiten y están listadas, con el motivo, en [`docs/entradas-omarchy-no-adaptadas.md`](docs/entradas-omarchy-no-adaptadas.md) para decidir caso por caso.

El backend ejecuta acciones y guardas con tu shell de inicio (`$SHELL`; en este equipo, **zsh**, no bash). Los scripts del menú están escritos en sintaxis portable bash/zsh (`printf` + `read -r`, `find` en lugar de `compgen`, `while … read` en lugar de `for x in $(…)`).

## Características

- **Ventana centrada en pantalla** (`PlasmaCore.Dialog` flotante) o anclada al botón del panel desde la configuración.
- **9 secciones en raíz (Omarchy 4.6.1)**, con extras propios de KDE/CachyOS:
  - **Aplicaciones**: catálogo nativo (`KApplicationTrader`) + KRunner.
  - **Apariencia**: tema global y esquema de color (`plasma-apply-lookandfeel`/`-colorscheme`), fondo, iconos, cursores, fuentes y animaciones de KWin.
  - **Acciones rápidas**: interruptores por D-Bus (*Mantener pantalla despierta*, *No molestar*, *Luz nocturna*), recordatorios (backend de `org.cesar.omarchyindicators`, si está instalado), emojis (`plasma-emojier`), portapapeles (Klipper), capturas/grabación con OCR y QR (`spectacle`, `tesseract`, `zbarimg`), KDE Connect, LocalSend (si está instalado) y `btop`.
  - **Configuración**: predeterminados de navegador/terminal/editor, módulos `systemsettings` (pantallas, atajos, teclado, ratón, idioma, red/DNS, audio, Bluetooth, perfiles de energía `powerprofilesctl`, usuarios) y seguridad (SSHD, agente SSH, Docker sin sudo si procede, activación de sudo/autologin sin contraseña).
    - La activación sin contraseña se hace con el helper root-owned `/usr/libexec/cesar-security-toggle` (`packaging/cesar-security-toggle`): solo se ejecuta vía `pkexec` (contraseña interactiva de polkit), deriva el usuario de `PKEXEC_UID` y no usa `sudo` en ninguna parte, para que ningún proceso no interactivo pueda activarla sin tu permiso. Las entradas solo aparecen si el helper está instalado en esa ruta (en instalaciones `/usr` lo instala CMake; en `~/.local` hay que instalarlo en `/usr/libexec` como root, una sola vez).
  - **Instalar / Desinstalar / Actualizar**: `pacman`, `yay`, `flatpak`, agentes IA y servicios, fuentes Nerd, temas/fondos/iconos desde git, Web Apps y TUI con Brave/Konsole, gaming, firmware (`fwupdmgr`), kernels instalados y reinicio de servicios.
  - **Aprender**: atajos de Plasma y documentación (CachyOS, Arch Wiki, KDE, Bash, Kate, Neovim, Tmux).
  - **Sistema**: acerca de (fastfetch/KInfoCenter), bloqueo, suspensión, hibernación, instantáneas de Limine (`limine-snapper`), reinicio (también a la BIOS si hay UEFI), cierre de sesión y apagado nativos de KDE.

## Atajos dentro del menú

- `↑` / `↓` o `Ctrl+J` / `Ctrl+K`: mover selección.
- `Intro` o `→` (con búsqueda vacía): abrir submenú o ejecutar acción.
- `←` o `Retroceso` (con búsqueda vacía): volver al nivel anterior.
- `Esc`: limpiar búsqueda → volver atrás → cerrar menú.
- `Ctrl+R`: recargar `menu.jsonc`.
- **Clic central en el icono del panel**: abre `konsole` (configurable).
- **Clic derecho en el icono del panel**: abre el menú contextual de Plasma (**Configurar Menú de comandos…**, editar menú de usuario, recargar).

## Atajos globales para abrir el menú

1. **Atajo nativo del plasmoid (recomendado)**: clic derecho sobre el icono en el panel → **Configurar Menú de comandos…** → **Atajos de teclado** y asigna la combinación deseada (por ejemplo `Meta+Alt+Space`).
2. **Atajo por D-Bus (incluye apertura directa de submenús)**: desde *Preferencias del Sistema → Atajos → Añadir nuevo → Orden o guion* puedes usar:
   - Alternar menú: `qdbus6 org.cesar.commandmenu /Menu toggle`
   - Abrir un submenú concreto: `qdbus6 org.cesar.commandmenu /Menu open appearance` (o `trigger`, `setup`, `system`, etc.)

## Compilar, probar e instalar

Ejecutar tests:
```bash
./scripts/check.sh
```

Instalar en `/usr`:
```bash
./scripts/install.sh
```

Después, en el panel de KDE Plasma: **Clic derecho en el panel → Añadir o gestionar widgets → Menú de comandos**. Puedes asignarle un atajo global (por ejemplo `Meta+Alt+Space`) desde **Configurar Menú de comandos → Atajos de teclado**.

El Id interno (`org.cesar.commandmenu`), el módulo QML y el nombre en D-Bus no cambian al renombrar el widget, para no romper tu panel ni tus atajos.
