# Entradas de Omarchy 4.6.1 no adaptadas a CachyOS/KDE

Generado a partir de `default/omarchy/omarchy-menu.jsonc` (etiqueta v4.6.1 de omacom/omarchy)
contrastado con `contents/data/menu.jsonc`. Omarchy define 492 entradas; se adaptan 436 filas en total
(incluidos extras propios de KDE/CachyOS) y se omiten 147 IDs de Omarchy:

## system

- `system.screensaver` — Protector de pantalla: No hay vista previa de salvapantallas en KDE: `loginctl lock-session` duplicaría «Bloquear». En este equipo (Plasma 6.8.4) kscreenlocker está instalado, pero `~/.config/kscreenlockerrc` tiene Autolock=false y Timeout=0: no se usa, y no hay salvapantallas animado por defecto que mostrar.
## learn

- `learn.omarchy` — Omarchy: Manual de Omarchy: sin sentido en CachyOS; su equivalente ya está en Aprender como «Wiki de CachyOS» (learn.cachyos).
- `learn.hyprland` — Hyprland: Wiki de Hyprland: el escritorio aquí es KDE Plasma, cuya documentación ya está en Aprender como «Documentación KDE Plasma» (learn.kde).
- `learn.herdr-keybindings` — Herdr: Atajos de Herdr (herramienta del shell de Omarchy, no instalada en CachyOS): su equivalente como referencia de multiplexor de terminal ya está en Aprender como «Atajos de Tmux» (learn.tmux), y los atajos de Plasma en learn.keybindings.
## appearance

- `appearance.top-bar` — Barra de menú: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.hide` — Ocultar barra: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.show` — Mostrar barra: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.position` — Posición de barra: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.background` — Fondo de barra: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.background.opaque` — Barra opaca: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.background.glassy` — Barra cristalina: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.background.clear` — Barra transparente: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.indicators` — Indicadores de barra: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.indicators.battery-percentage-on` — Mostrar % de batería: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.indicators.battery-percentage-off` — Ocultar % de batería: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.indicators.clock` — Reloj: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.indicators.clock.sunday-24h` — Domingo 14:30: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.indicators.clock.sunday-12h` — Domingo 2:30 PM: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.indicators.clock.sunday-seconds-24h` — Domingo 14:30:05: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.indicators.clock.sunday-seconds-12h` — Domingo 2:30:05 PM: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.indicators.clock.time-24h` — 14:30: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.indicators.clock.time-12h` — 2:30 PM: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.indicators.clock.date-24h` — Dom 3 may 14:30: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.indicators.clock.date-12h` — Dom 3 may 2:30 PM: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.indicators.clock.week` — 3 may S18 2026: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.indicators.clock.iso` — 2026-05-03 14:30: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.indicators.clock.stacked-24h` — 14 — 30: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.indicators.clock.stacked-12h` — 2 — 30 PM: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.indicators.clock.stacked-date` — 03 may S18 '26: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.indicators.clock.stacked-time` — 14 30: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.position.top` — Barra superior: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.position.bottom` — Barra inferior: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.position.left` — Barra izquierda: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.top-bar.position.right` — Barra derecha: omarchy-bar no existe en CachyOS/KDE; la barra (panel) y el formato del reloj se configuran en los ajustes del panel y del reloj digital, sin un comando equivalente fiable.
- `appearance.dock` — Dock: KDE Plasma no incluye un dock como el de Omarchy (widgets en el panel); no existe `omarchy-dock`.
- `appearance.dock.visibility` — Visibilidad del Dock: KDE Plasma no incluye un dock como el de Omarchy (widgets en el panel); no existe `omarchy-dock`.
- `appearance.dock.visibility.always` — Mostrar Dock: KDE Plasma no incluye un dock como el de Omarchy (widgets en el panel); no existe `omarchy-dock`.
- `appearance.dock.visibility.first-app` — Ocultar Dock en app: KDE Plasma no incluye un dock como el de Omarchy (widgets en el panel); no existe `omarchy-dock`.
- `appearance.dock.visibility.hidden` — Ocultar Dock: KDE Plasma no incluye un dock como el de Omarchy (widgets en el panel); no existe `omarchy-dock`.
- `appearance.dock.visibility.off` — Desactivar Dock: KDE Plasma no incluye un dock como el de Omarchy (widgets en el panel); no existe `omarchy-dock`.
- `appearance.dock.background` — Fondo del Dock: KDE Plasma no incluye un dock como el de Omarchy (widgets en el panel); no existe `omarchy-dock`.
- `appearance.dock.background.auto` — Dock automático: KDE Plasma no incluye un dock como el de Omarchy (widgets en el panel); no existe `omarchy-dock`.
- `appearance.dock.background.glassy` — Dock esmerilado: KDE Plasma no incluye un dock como el de Omarchy (widgets en el panel); no existe `omarchy-dock`.
- `appearance.dock.background.clear` — Dock transparente: KDE Plasma no incluye un dock como el de Omarchy (widgets en el panel); no existe `omarchy-dock`.
- `appearance.dock.position` — Posición del dock: KDE Plasma no incluye un dock como el de Omarchy (widgets en el panel); no existe `omarchy-dock`.
- `appearance.dock.position.top` — Dock superior: KDE Plasma no incluye un dock como el de Omarchy (widgets en el panel); no existe `omarchy-dock`.
- `appearance.dock.position.bottom` — Dock inferior: KDE Plasma no incluye un dock como el de Omarchy (widgets en el panel); no existe `omarchy-dock`.
- `appearance.dock.position.left` — Dock izquierdo: KDE Plasma no incluye un dock como el de Omarchy (widgets en el panel); no existe `omarchy-dock`.
- `appearance.dock.position.right` — Dock derecho: KDE Plasma no incluye un dock como el de Omarchy (widgets en el panel); no existe `omarchy-dock`.
- `appearance.windows` — Ventanas: Funciones exclusivas de Hyprland (gaps, esquinas, transparencia y proporción de ventana) sin equivalente en KWin.
- `appearance.windows.gaps-on` — Activar espacios entre ventanas: Funciones exclusivas de Hyprland (gaps, esquinas, transparencia y proporción de ventana) sin equivalente en KWin.
- `appearance.windows.gaps-off` — Desactivar espacios entre ventanas: Funciones exclusivas de Hyprland (gaps, esquinas, transparencia y proporción de ventana) sin equivalente en KWin.
- `appearance.windows.corners` — Esquinas de ventana: Funciones exclusivas de Hyprland (gaps, esquinas, transparencia y proporción de ventana) sin equivalente en KWin.
- `appearance.windows.corners.theme` — Esquinas del tema: Funciones exclusivas de Hyprland (gaps, esquinas, transparencia y proporción de ventana) sin equivalente en KWin.
- `appearance.windows.corners.sharp` — Esquinas rectas: Funciones exclusivas de Hyprland (gaps, esquinas, transparencia y proporción de ventana) sin equivalente en KWin.
- `appearance.windows.corners.rounded` — Esquinas redondas: Funciones exclusivas de Hyprland (gaps, esquinas, transparencia y proporción de ventana) sin equivalente en KWin.
- `appearance.windows.transparency` — Opacidad de ventana: Funciones exclusivas de Hyprland (gaps, esquinas, transparencia y proporción de ventana) sin equivalente en KWin.
- `appearance.windows.transparency.opaque` — Ventanas opacas: Funciones exclusivas de Hyprland (gaps, esquinas, transparencia y proporción de ventana) sin equivalente en KWin.
- `appearance.windows.transparency.transparent` — Ventanas transparentes: Funciones exclusivas de Hyprland (gaps, esquinas, transparencia y proporción de ventana) sin equivalente en KWin.
- `appearance.windows.transparency.glassy` — Ventanas cristalinas: Funciones exclusivas de Hyprland (gaps, esquinas, transparencia y proporción de ventana) sin equivalente en KWin.
- `appearance.windows.one-window-ratio-on` — Activar proporción de 1 ventana: Funciones exclusivas de Hyprland (gaps, esquinas, transparencia y proporción de ventana) sin equivalente en KWin.
- `appearance.windows.one-window-ratio-off` — Desactivar proporción de 1 ventana: Funciones exclusivas de Hyprland (gaps, esquinas, transparencia y proporción de ventana) sin equivalente en KWin.
- `appearance.branding` — Marca: Marca propia de Omarchy (texto/imagen de bienvenida y del salvapantallas) sin equivalente en KDE.
- `appearance.branding.screensaver` — Protector de pantalla: Marca propia de Omarchy (texto/imagen de bienvenida y del salvapantallas) sin equivalente en KDE.
- `appearance.branding.about` — Acerca de: Marca propia de Omarchy (texto/imagen de bienvenida y del salvapantallas) sin equivalente en KDE.
- `appearance.branding.about.text` — Editar texto: Marca propia de Omarchy (texto/imagen de bienvenida y del salvapantallas) sin equivalente en KDE.
- `appearance.branding.about.image` — Desde imagen: Marca propia de Omarchy (texto/imagen de bienvenida y del salvapantallas) sin equivalente en KDE.
- `appearance.branding.about.default` — Restablecer predeterminado: Marca propia de Omarchy (texto/imagen de bienvenida y del salvapantallas) sin equivalente en KDE.
- `appearance.branding.screensaver.text` — Editar texto: Marca propia de Omarchy (texto/imagen de bienvenida y del salvapantallas) sin equivalente en KDE.
- `appearance.branding.screensaver.image` — Desde imagen: Marca propia de Omarchy (texto/imagen de bienvenida y del salvapantallas) sin equivalente en KDE.
- `appearance.branding.screensaver.default` — Restablecer predeterminado: Marca propia de Omarchy (texto/imagen de bienvenida y del salvapantallas) sin equivalente en KDE.
- `appearance.workspace-layout` — Distribución de espacios: Distribuciones de espacios de trabajo de Hyprland (dwindle/floating/scrolling), inexistentes en KWin.
- `appearance.workspace-layout.dwindle` — Mosaico: Distribuciones de espacios de trabajo de Hyprland (dwindle/floating/scrolling), inexistentes en KWin.
- `appearance.workspace-layout.floating` — Flotante: Distribuciones de espacios de trabajo de Hyprland (dwindle/floating/scrolling), inexistentes en KWin.
- `appearance.workspace-layout.scrolling` — Desplazamiento: Distribuciones de espacios de trabajo de Hyprland (dwindle/floating/scrolling), inexistentes en KWin.
## trigger

- `trigger.toggle.screensaver-on` — Activar salvapantallas: El bloqueo/salvapan­tallas de KDE se configura en Preferencias del Sistema (kcm_screenlocker); no hay un toggle equivalente.
- `trigger.toggle.screensaver-off` — Desactivar salvapantallas: El bloqueo/salvapan­tallas de KDE se configura en Preferencias del Sistema (kcm_screenlocker); no hay un toggle equivalente.
- `trigger.toggle.crash-capture-on` — Activar captura de fallos: No existe en CachyOS un daemon de captura de fallos como el de Omarchy.
- `trigger.toggle.crash-capture-off` — Captura de fallos desactivada: No existe en CachyOS un daemon de captura de fallos como el de Omarchy.
- `trigger.capture.screenrecord.stop` — Detener grabación: Spectacle no permite detener una grabación desde fuera sin perder el vídeo; se detiene desde su widget flotante.
- `trigger.capture.screenrecord.no-audio` — Sin audio: Las variantes de audio/webcam usan la API de Omarchy; `spectacle -R` no acepta opciones de audio por línea de comandos.
- `trigger.capture.screenrecord.desktop-audio` — Con audio del escritorio: Las variantes de audio/webcam usan la API de Omarchy; `spectacle -R` no acepta opciones de audio por línea de comandos.
- `trigger.capture.screenrecord.microphone` — Con audio de escritorio + micrófono: Las variantes de audio/webcam usan la API de Omarchy; `spectacle -R` no acepta opciones de audio por línea de comandos.
- `trigger.capture.screenrecord.webcam` — Con audio de escritorio + micrófono + webcam: Las variantes de audio/webcam usan la API de Omarchy; `spectacle -R` no acepta opciones de audio por línea de comandos.
- `trigger.hardware` — Hardware: Activación/desactivación de hardware de Hyprland, GPU híbrida (supergfxd no instalado) y hápticos de Dell XPS sin herramientas equivalentes en este equipo.
- `trigger.hardware.laptop-display-on` — Pantalla de la laptop activada: Activación/desactivación de hardware de Hyprland, GPU híbrida (supergfxd no instalado) y hápticos de Dell XPS sin herramientas equivalentes en este equipo.
- `trigger.hardware.laptop-display-off` — Pantalla de la laptop desactivada: Activación/desactivación de hardware de Hyprland, GPU híbrida (supergfxd no instalado) y hápticos de Dell XPS sin herramientas equivalentes en este equipo.
- `trigger.hardware.mirror-display-on` — Activar modo espejo: Activación/desactivación de hardware de Hyprland, GPU híbrida (supergfxd no instalado) y hápticos de Dell XPS sin herramientas equivalentes en este equipo.
- `trigger.hardware.mirror-display-off` — Desactivar modo espejo: Activación/desactivación de hardware de Hyprland, GPU híbrida (supergfxd no instalado) y hápticos de Dell XPS sin herramientas equivalentes en este equipo.
- `trigger.hardware.hybrid-gpu-on` — Cambiar a dGPU: Activación/desactivación de hardware de Hyprland, GPU híbrida (supergfxd no instalado) y hápticos de Dell XPS sin herramientas equivalentes en este equipo.
- `trigger.hardware.hybrid-gpu-off` — Cambiar a iGPU: Activación/desactivación de hardware de Hyprland, GPU híbrida (supergfxd no instalado) y hápticos de Dell XPS sin herramientas equivalentes en este equipo.
- `trigger.hardware.touchpad-on` — Activar panel táctil: Activación/desactivación de hardware de Hyprland, GPU híbrida (supergfxd no instalado) y hápticos de Dell XPS sin herramientas equivalentes en este equipo.
- `trigger.hardware.touchpad-off` — Desactivar panel táctil: Activación/desactivación de hardware de Hyprland, GPU híbrida (supergfxd no instalado) y hápticos de Dell XPS sin herramientas equivalentes en este equipo.
- `trigger.hardware.touchpad-haptics` — Respuesta háptica: Activación/desactivación de hardware de Hyprland, GPU híbrida (supergfxd no instalado) y hápticos de Dell XPS sin herramientas equivalentes en este equipo.
- `trigger.hardware.touchpad-haptics.low` — baja: Activación/desactivación de hardware de Hyprland, GPU híbrida (supergfxd no instalado) y hápticos de Dell XPS sin herramientas equivalentes en este equipo.
- `trigger.hardware.touchpad-haptics.mid` — media: Activación/desactivación de hardware de Hyprland, GPU híbrida (supergfxd no instalado) y hápticos de Dell XPS sin herramientas equivalentes en este equipo.
- `trigger.hardware.touchpad-haptics.high` — alta: Activación/desactivación de hardware de Hyprland, GPU híbrida (supergfxd no instalado) y hápticos de Dell XPS sin herramientas equivalentes en este equipo.
- `trigger.hardware.touchscreen-on` — Activar pantalla táctil: Activación/desactivación de hardware de Hyprland, GPU híbrida (supergfxd no instalado) y hápticos de Dell XPS sin herramientas equivalentes en este equipo.
- `trigger.hardware.touchscreen-off` — Desactivar pantalla táctil: Activación/desactivación de hardware de Hyprland, GPU híbrida (supergfxd no instalado) y hápticos de Dell XPS sin herramientas equivalentes en este equipo.
- `trigger.share.clipboard` — Portapapeles: `omarchy-menu-share` no existe; compartir se cubre ya con KDE Connect en Trigger > Compartir.
- `trigger.share.file` — Archivo: `omarchy-menu-share` no existe; compartir se cubre ya con KDE Connect en Trigger > Compartir.
- `trigger.share.folder` — Carpeta: `omarchy-menu-share` no existe; compartir se cubre ya con KDE Connect en Trigger > Compartir.
## setup

- `setup.default.dictation` — Dictado: Motores de dictado de Omarchy (Hex, Superwhisper, Voxtype) no instalados y sin equivalente en KDE.
- `setup.default.dictation.hex` — Hex: Motores de dictado de Omarchy (Hex, Superwhisper, Voxtype) no instalados y sin equivalente en KDE.
- `setup.default.dictation.superwhisper` — Superwhisper: Motores de dictado de Omarchy (Hex, Superwhisper, Voxtype) no instalados y sin equivalente en KDE.
- `setup.default.dictation.voxtype` — Voxtype: Motores de dictado de Omarchy (Hex, Superwhisper, Voxtype) no instalados y sin equivalente en KDE.
- `setup.plugin` — Plugins: Plugins del shell de Omarchy; KDE gestiona sus propios plasmoids y este widget ya es uno de ellos.
- `setup.plugin.enable` — Activar plugin: Plugins del shell de Omarchy; KDE gestiona sus propios plasmoids y este widget ya es uno de ellos.
- `setup.plugin.disable` — Desactivar plugin: Plugins del shell de Omarchy; KDE gestiona sus propios plasmoids y este widget ya es uno de ellos.
- `setup.plugin.add` — Agregar plugin: Plugins del shell de Omarchy; KDE gestiona sus propios plasmoids y este widget ya es uno de ellos.
- `setup.plugin.clone` — Clonar plugin: Plugins del shell de Omarchy; KDE gestiona sus propios plasmoids y este widget ya es uno de ellos.
- `setup.plugin.remove` — Quitar plugin: Plugins del shell de Omarchy; KDE gestiona sus propios plasmoids y este widget ya es uno de ellos.
- `setup.security.fingerprint` — Huella digital: `fprintd` no está instalado y esta instalación de Plasma 6 no trae módulo de huella dactilar.
- `setup.security.fido2` — Fido2: `pam-u2f` no está instalado; configurarlo a mano toca PAM y es delicado.
- `setup.security.secure-boot` — Arranque seguro: Requiere `omarchy-boot-secure`/`mokutil`, ausentes en CachyOS.
- `setup.config.hyprland` — Hyprland: Archivo de Hyprland; en KDE los equivalentes ya están en Configuración > Archivos de configuración.
- `setup.config.hyprsunset` — Hyprsunset: Archivo de Hyprland; en KDE la luz nocturna se ajusta con kcm_nightlight (ya en Trigger).
- `setup.config.xcompose` — XCompose: Archivo de Hyprland/XCompose; en KDE la composición de teclado se ajusta en kcm_keyboard.
- `setup.input` — Entrada: Archivo de Hyprland (`input.lua`); en KDE el teclado/ratón se ajustan en sus módulos KCM.
- `setup.region.edition` — Edición: Edición China/global propia de Omarchy (apps, espejos y atajos), sin concepto equivalente en CachyOS.
- `setup.region.edition.global` — Global: Edición China/global propia de Omarchy (apps, espejos y atajos), sin concepto equivalente en CachyOS.
- `setup.region.edition.cn` — China: Edición China/global propia de Omarchy (apps, espejos y atajos), sin concepto equivalente en CachyOS.
- `setup.network.dns.alidns` — AliDNS: Solo región China de Omarchy.
## install

## remove

- `remove.dictation` — Dictado: Espejo de los motores de dictado omitidos en Configurar > Predeterminados.
- `remove.factory-reset` — Restablecimiento de fábrica: Restablecimiento a la imagen de Omarchy (snapshots btrfs propios); CachyOS usa limine-snapper, ya enlazado en Sistema > Instantáneas.
- `remove.security.fingerprint` — Huella digital: Espejo de setup.security.fingerprint omitido.
- `remove.security.fido2` — Fido2: Espejo de setup.security.fido2 omitido.
- `remove.dictation.hex` — Hex: Espejo de los motores de dictado omitidos en Configurar > Predeterminados.
- `remove.dictation.superwhisper` — Superwhisper: Espejo de los motores de dictado omitidos en Configurar > Predeterminados.
- `remove.dictation.voxtype` — Voxtype: Espejo de los motores de dictado omitidos en Configurar > Predeterminados.
## update

- `update.omarchy` — Omarchy: Actualización del propio Omarchy; en CachyOS la ocupa «Actualizar todo» (yay + Flatpak), ya en Actualizar.
- `update.channel` — Canal: Canal estable/RC/edge/dev propio de Omarchy, sin equivalente en CachyOS.
- `update.config` — Configuración: Restablecer la configuración a los valores de Omarchy (Hyprland, Hyprsunset, Dock, Shell); en KDE no hay valores Omarchy que restaurar.
- `update.themes` — Temas extra: Temas extra del repositorio de Omarchy (`omarchy-theme-extras`), inexistente en CachyOS.
- `update.icons` — Íconos extra: Iconos extra del repositorio de Omarchy (`omarchy-icons-extras`), inexistente en CachyOS.
- `update.channel.stable` — Estable: Canal estable/RC/edge/dev propio de Omarchy, sin equivalente en CachyOS.
- `update.channel.rc` — RC: Canal estable/RC/edge/dev propio de Omarchy, sin equivalente en CachyOS.
- `update.channel.edge` — Edge: Canal estable/RC/edge/dev propio de Omarchy, sin equivalente en CachyOS.
- `update.channel.dev` — Dev: Canal estable/RC/edge/dev propio de Omarchy, sin equivalente en CachyOS.
- `update.process.browser` — Navegador: Reiniciar el navegador por la fuerza no es una operación estándar de KDE; cierra y abre la app si queda colgada (Trigger > Pruebas tiene btop).
- `update.process.hyprsunset` — Hyprsunset: Hyprsunset no existe en KDE; el equivalente (luz nocturna) ya está en Trigger > Interruptores.
- `update.config.hyprland` — Hyprland: Restablecer la configuración a los valores de Omarchy (Hyprland, Hyprsunset, Dock, Shell); en KDE no hay valores Omarchy que restaurar.
- `update.config.hyprsunset` — Hyprsunset: Restablecer la configuración a los valores de Omarchy (Hyprland, Hyprsunset, Dock, Shell); en KDE no hay valores Omarchy que restaurar.
- `update.config.tmux` — Tmux: Restablecer la configuración a los valores de Omarchy (Hyprland, Hyprsunset, Dock, Shell); en KDE no hay valores Omarchy que restaurar.
- `update.config.shell` — Shell: Restablecer la configuración a los valores de Omarchy (Hyprland, Hyprsunset, Dock, Shell); en KDE no hay valores Omarchy que restaurar.
- `update.config.dock` — Dock: Restablecer la configuración a los valores de Omarchy (Hyprland, Hyprsunset, Dock, Shell); en KDE no hay valores Omarchy que restaurar.
- `update.hardware.trackpad` — Panel táctil: `omarchy-restart-trackpad` usa quirks de libinput propios; en KDE el panel táctil se ajusta en kcm_touchpad.

## Adaptaciones aproximadas (incluidas, pero no idénticas)

- `appearance.theme`: provider `lookandfeel` de KDE (tema global), no el selector de imágenes de temas de Omarchy.
- `appearance.background` / `appearance.icons`: abren los módulos KCM de KDE en lugar de los selectores de Omarchy.
- `appearance.font`: el provider `fonts` copia el nombre de la fuente al portapapeles (no la aplica).
- `appearance.animations`: sustituye al par Animaciones activadas/desactivadas por un solo interruptor con marca.
- `trigger.capture.screenrecord.*`: se graba con `spectacle -R` (región/pantalla/ventana); sin variantes de audio/webcam.
- `trigger.reminder.*`: usa el backend de tu otro plasmoid `org.cesar.omarchyindicators` (`indicators.sh`), por lo que solo aparece si ese plasmoid está instalado.
- `setup.default.browser/terminal/editor`: escriben las claves de `kdeglobals` (BrowserApplication, TerminalApplication, TextEditorApplication) e instalan el paquete si falta; los .desktop de Zen/Ladybird son los habituales y no están verificados en este equipo.
- `setup.network.dns.*`: aplica el DNS con `nmcli` a todas las conexiones (pide confirmación en Konsole); la marca ✓ se detecta con `resolvectl`.
- `system.snapshots*`: usa `limine-snapper-list/restore` de CachyOS en lugar del provider y de los snapshots de Omarchy.
- `system.firmware`: entrada separada con `systemctl reboot --firmware` (nuestro backend no admite el intercambio con Alt de Omarchy).
- `install.style.theme/background/icons`: clones git desde una URL pedida en Konsole hacia las carpetas de usuario de Plasma; luego se aplican desde Apariencia.
- `install.service.microsoft`: crea las seis web apps con Brave (Oficina web), como el script de Omarchy pero con URL públicas estándar.
- `install.ai.desktop.herdr`: ejecuta el instalador oficial descargado de releases.herdr.dev.
- `install.gaming.geforce-now`: descarga y ejecuta el instalador `.bin` de NVIDIA, igual que el script de Omarchy sin sus helpers.
- `install.gaming.vibes` / `update.games` / `remove.gaming.vibes`: clona/actualiza/borra repos en `~/Games/vibes` con `git`, sin el lanzador «Game Vibes» de Omarchy.
- `install.windows` / `remove.windows`: port FIEL de `omarchy-windows-vm` v4.6.1 en `packaging/cesar-windows-vm` (instalado en `/usr/libexec`, root-owned): compose root-owned en `/var/lib/cesar/windows`, acciones `__priv` vía pkexec, anclas bind-mount fijadas por inode para `~/.windows` (disco) y `~/Windows` (compartido), launch/stop/status con RDP (FreeRDP3). Adaptaciones: nombres/rutas `cesar-*`, helpers de Omarchy sustituidos (`uname`, test del socket, `pacman`, `notify-send`, textos en español), escala por `kscreen-doctor` en KDE y lanzador sin `uwsm`. Requiere Docker (daemon root; sin grupo docker por defecto).
- `install.gaming.battlenet` / `remove.gaming.battlenet`: `packaging/cesar-battlenet` (en `/usr/libexec`), mismo flujo que Omarchy (umu-launcher + GE-Proton, prefijo `~/Games/battlenet`, lanzador propio con `umu-run`); sin sus helpers `lib32`/`gum` (pide confirmación por texto si hay prefijo parcial).
- `install.ai.desktop.t3-code` / `remove.ai.desktop.t3-code`: vía `yay -S t3code-bin` (también en el repo `[omarchy]`), sin emparejarlo con la paleta de Omarchy (no aplica en KDE); la entrada se deshabilita si el paquete o el AppImage de Omarchy ya están.
- `install.development.docker-dbs`: los mismos `docker run` de Omarchy (MySQL/PostgreSQL/Redis/MongoDB/MariaDB/MSSQL en loopback), pero la entrada solo se muestra con Docker presente (`when: command -v docker`), coherente con no usar Docker de momento. Sin espejo en Desinstalar (igual que en Omarchy).
- `install.preinstalls` / `remove.preinstalls`: conjunto **adoptado** para esta máquina (LibreOffice, Obsidian, Omacut, Monologue, Hype, Signed, Fantasi, Flowtunes), sin Aether/Cliamp/Omacalc/Omawrite (excluidos expresamente); marcador de estado propio en `~/.local/state/plasma-command-menu/preinstalls-removed` con la misma lógica activado/desactivado que Omarchy. Desinstalar pide confirmación y solo quita paquetes presentes.
- `install.gaming.sunshine` / `remove.gaming.sunshine` (extra, sin entrada en el menú 4.6.1 de Omarchy — solo existe su script `omarchy-install-service-sunshine`): `pacman -S sunshine` (repo CachyOS), servicio de usuario, puertos UFW de Omarchy para LAN privada/Tailscale y webapp Sunshine Admin con Brave Origin (`--ignore-certificate-errors`); el autostart es el servicio systemd de usuario, no el autostart.lua de Hyprland.
- `install.tui` / `remove.tui`: crea/borra lanzadores `.desktop` en `~/.local/share/applications` (prefijo `tui-`).
- `update.kernel`: el provider lista los kernels instalados y muestra su información; no cambia el kernel por defecto de Limine.
- Paquetes marcados «yay» en Install/Remove: se asume el mismo nombre en AUR cuando no están en los repos de CachyOS; si alguno no existiera en AUR, `yay` fallará y habrá que ajustar el nombre.
- Los glifos de la fuente propia «omarchy» (iconFont) se han sustituido por glifos Nerd Font genéricos o se han omitido: esa fuente no está en CachyOS.
- Shell: el backend ya no fija `bash`; ejecuta acciones y guardas con tu `$SHELL` (zsh) y las ventanas de Konsole se abren también con `$SHELL`. Los scripts usan sintaxis portable (`printf` + `read -r` en lugar de `read -rp`, `find` en lugar de `compgen`, `while read` en lugar de `for x in $(…)` porque zsh no divide la salida de `$(…)` por defecto).
- Aprender: manual de Omarchy, wiki de Hyprland y atajos de Herdr eliminados por ser relativos a Omarchy/Hyprland/Herdr, no a CachyOS (sus equivalentes —wiki de CachyOS, documentación de KDE y atajos de Tmux/plasma— ya están en la sección). «Comunidad» se adapta al Discord oficial de CachyOS (discord.gg/cachyos-862292009423470592, enlazado desde wiki.cachyos.org).
- Aplicaciones: abre el AppDrawer del panel (`PlasmaShell.activateLauncherMenu()` vía D-Bus, el equivalente al panel de apps del Dock de Omarchy) en lugar de listar las aplicaciones dentro de este menú; el proveedor `apps` ya no se usa para la raíz (KRunner sigue disponible en Aplicaciones → Abrir KRunner).
- Interruptores extra (no están en Omarchy): Jellyfin (habilita/deshabilita y arranca/para el servicio con pkexec; solo visible si la unidad existe), Wi-Fi, Bluetooth y Modo avión (nmcli/bluetoothctl, guardados por la presencia de las herramientas).
- Servicios: el gestor gráfico es SystemdGenie (Qt/KDE, en repos de CachyOS; se instala desde la raíz de Instalar, no es una herramienta de desarrollo) y los servicios en segundo plano propios de KDE se abren con `kcmshell6 kcm_kded` (con `systemsettings kcm_kded` la página sale en blanco en este Plasma). No hay en CachyOS un gestor systemd Kirigami/QML integrado en Plasma.
- Seguridad sin contraseña: «Sudo sin contraseña» y «Inicio de sesión sin contraseña» *activan* esas funciones (como en Omarchy) ejecutando vía pkexec el helper root-owned `/usr/libexec/cesar-security-toggle` (root:root; en el repo: `packaging/cesar-security-toggle`). El helper exige pkexec (contraseña interactiva de polkit) y deriva el usuario de PKEXEC_UID, sin argumentos; no usa sudo en ninguna parte. Las entradas solo aparecen si el helper está instalado. Desactivarlas sigue siendo cosa del indicador de Omarchy Indicators (rojo) o de `disable-sudo`/`disable-autologin` del mismo helper.

