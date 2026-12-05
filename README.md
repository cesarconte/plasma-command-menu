# Command Menu para KDE Plasma 6

Plasmoid nativo de KDE Plasma 6 (`org.cesar.commandmenu`) con menú jerárquico de comandos, acciones rápidas y lanzador de aplicaciones para **CachyOS + KDE Plasma 6 (Wayland)**, diálogo flotante centrado en pantalla, búsqueda instantánea bilingüe (español + inglés) y definición extensible en JSONC.

## Características

- **Ventana centrada en pantalla** (`PlasmaCore.Dialog` flotante) o anclada al botón del panel desde la configuración.
- **10 secciones integradas para KDE / CachyOS**:
  - **Aplicaciones**: catálogo nativo (`KApplicationTrader`) + KRunner.
  - **Aprender**: atajos de Plasma y documentación (CachyOS, Arch Wiki, KDE, Bash, Kate, Neovim, Tmux).
  - **Apariencia**: esquemas de color (`plasma-apply-colorscheme`), temas globales (`plasma-apply-lookandfeel`), fondo, iconos, cursores, fuentes y animaciones de KWin.
  - **Acciones rápidas**: interruptores por D-Bus (*Mantener pantalla despierta*, *No molestar*, *Luz nocturna*), emojis (`plasma-emojier`), portapapeles (Klipper), capturas/grabación (`spectacle`), KDE Connect y `btop`.
  - **Configuración**: módulos `systemsettings` (pantallas, atajos, teclado, ratón, idioma, red/cortafuegos, audio, Bluetooth, perfiles de energía `powerprofilesctl`, usuarios).
  - **Instalar / Desinstalar / Actualizar**: `pacman`, `yay`, `flatpak`, fuentes Nerd, Web Apps con Brave, firmware (`fwupdmgr`), kernels instalados y reinicio de servicios.
  - **Acerca de / Sistema**: `fastfetch`, `kinfocenter`, bloqueo, suspensión, hibernación, cierre de sesión, reinicio y apagado nativos de KDE.
- **Extensible sin recompilar**: crea o edita `~/.config/plasma-command-menu/menu.jsonc` y los cambios se recargan automáticamente.

## Atajos dentro del menú

- `↑` / `↓` o `Ctrl+J` / `Ctrl+K`: mover selección.
- `Intro` o `→` (con búsqueda vacía): abrir submenú o ejecutar acción.
- `←` o `Retroceso` (con búsqueda vacía): volver al nivel anterior.
- `Esc`: limpiar búsqueda → volver atrás → cerrar menú.
- `Ctrl+R`: recargar `menu.jsonc`.
- **Clic central en el icono del panel**: abre `konsole` (configurable).
- **Clic derecho en el icono del panel**: abre el menú contextual de Plasma (**Configurar Command Menu…**, editar menú de usuario, recargar).

## Atajos globales para abrir el menú

1. **Atajo nativo del plasmoid (recomendado)**: clic derecho sobre el icono en el panel → **Configurar Command Menu…** → **Atajos de teclado** y asigna la combinación deseada (por ejemplo `Meta+Alt+Space`).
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

Después, en el panel de KDE Plasma: **Clic derecho en el panel → Añadir o gestionar widgets → Command Menu**. Puedes asignarle un atajo global (por ejemplo `Meta+Alt+Space`) desde **Configurar Command Menu → Atajos de teclado**.
