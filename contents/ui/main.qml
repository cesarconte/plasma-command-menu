pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts

import org.cesar.commandmenu 1.0
import org.kde.kirigami as Kirigami
import org.kde.plasma.core as PlasmaCore
import org.kde.plasma.plasmoid

PlasmoidItem {
    id: root

    property var menuWindow: null
    property double lastDeactivatedHideMs: 0
    readonly property bool menuOpen: Boolean(menuWindow && menuWindow.visible)
    readonly property string scheduledShutdownText: menuBackend.scheduledShutdownText

    Layout.minimumWidth: Kirigami.Units.iconSizes.small
    Layout.minimumHeight: Kirigami.Units.iconSizes.small
    Layout.preferredWidth: (Plasmoid.formFactor === PlasmaCore.Types.Horizontal)
        ? root.height
        : Kirigami.Units.iconSizes.large
    Layout.preferredHeight: (Plasmoid.formFactor === PlasmaCore.Types.Vertical)
        ? root.width
        : Kirigami.Units.iconSizes.large

    compactRepresentation: null
    fullRepresentation: compactRepComponent
    preferredRepresentation: fullRepresentation
    activationTogglesExpanded: false

    Plasmoid.icon: Plasmoid.configuration.useCustomButtonImage
        ? Plasmoid.configuration.customButtonImage
        : (Plasmoid.configuration.icon || "org.cesar.commandmenu-symbolic")
    Plasmoid.status: menuOpen
        ? PlasmaCore.Types.RequiresAttentionStatus
        : PlasmaCore.Types.PassiveStatus
    toolTipMainText: "Menú de comandos"
    toolTipSubText: root.scheduledShutdownText.length > 0
        ? root.scheduledShutdownText + " · clic para ver o cancelar"
        : "Clic izquierdo: menú · Clic central: terminal · Clic derecho: configurar"

    function noteMenuDeactivated() {
        lastDeactivatedHideMs = Date.now();
    }

    function toggleMenu(fromPointerClick) {
        if (!menuWindow) {
            return;
        }
        if (!menuWindow.visible) {
            if (Boolean(fromPointerClick) && (Date.now() - lastDeactivatedHideMs) < 350) {
                return;
            }
            menuWindow.pendingRoute = "root";
            menuWindow.updatePosition(true);
            menuWindow.visible = true;
        } else {
            menuWindow.visible = false;
        }
    }

    function openMenuAtRoute(route) {
        if (!menuWindow) {
            return;
        }
        const targetRoute = String(route || "root").trim() || "root";
        if (menuWindow.visible) {
            menuBackend.openMenu(targetRoute);
            menuWindow.requestActivate();
        } else {
            menuWindow.pendingRoute = targetRoute;
            menuWindow.updatePosition(true);
            menuWindow.visible = true;
        }
    }

    function launchQuickTerminal() {
        const cmd = String(Plasmoid.configuration.rightClickTerminal || "konsole").trim();
        if (cmd.length > 0) {
            menuBackend.runCommand(cmd);
        }
    }

    MenuBackend {
        id: menuBackend
        defaultMenuPath: Qt.resolvedUrl("../data/menu.jsonc")
        onCloseRequested: {
            if (root.menuWindow) {
                root.menuWindow.visible = false;
            }
        }
        onToggleRequested: root.toggleMenu(false)
        onOpenRequested: route => root.openMenuAtRoute(route)
    }

    Component {
        id: compactRepComponent
        CompactRepresentation {
            launcher: root
        }
    }

    Component {
        id: menuDialogComponent
        MenuDialog {
            launcher: root
            backend: menuBackend
        }
    }

    Plasmoid.contextualActions: [
        PlasmaCore.Action {
            text: "Abrir terminal"
            icon.name: "utilities-terminal"
            onTriggered: root.launchQuickTerminal()
        },
        PlasmaCore.Action {
            text: "Editar menú de usuario…"
            icon.name: "document-edit-symbolic"
            onTriggered: menuBackend.openUserMenuConfig()
        },
        PlasmaCore.Action {
            text: "Recargar menú"
            icon.name: "view-refresh-symbolic"
            onTriggered: menuBackend.reloadAll()
        }
    ]

    Connections {
        target: Plasmoid
        function onActivated() {
            root.toggleMenu(false);
        }
    }

    Component.onCompleted: {
        menuWindow = menuDialogComponent.createObject(root);
    }
}
