pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts

import org.kde.kirigami as Kirigami
import org.kde.plasma.core as PlasmaCore
import org.kde.plasma.plasmoid

Item {
    id: compactRoot

    property var launcher: null

    readonly property bool inPanel: Plasmoid.formFactor === PlasmaCore.Types.Horizontal
        || Plasmoid.formFactor === PlasmaCore.Types.Vertical
    readonly property string defaultIconName: "org.cesar.commandmenu-symbolic"
    readonly property bool useCustomButtonImage: Plasmoid.configuration.useCustomButtonImage
        && String(Plasmoid.configuration.customButtonImage).length > 0
    readonly property bool usingDefaultIcon: !compactRoot.useCustomButtonImage
        && (!Plasmoid.configuration.icon || Plasmoid.configuration.icon === compactRoot.defaultIconName)
    readonly property bool menuOpen: Boolean(launcher && launcher.menuOpen)
    readonly property string scheduledShutdownText: (launcher && launcher.scheduledShutdownText)
        ? launcher.scheduledShutdownText : ""

    visible: true
    Layout.minimumWidth: Kirigami.Units.iconSizes.small
    Layout.minimumHeight: Kirigami.Units.iconSizes.small
    Layout.fillHeight: inPanel && Plasmoid.formFactor === PlasmaCore.Types.Horizontal
    Layout.fillWidth: inPanel && Plasmoid.formFactor === PlasmaCore.Types.Vertical
    Layout.preferredWidth: (inPanel && Plasmoid.formFactor === PlasmaCore.Types.Horizontal)
        ? compactRoot.height
        : Kirigami.Units.iconSizes.large
    Layout.preferredHeight: (inPanel && Plasmoid.formFactor === PlasmaCore.Types.Vertical)
        ? compactRoot.width
        : Kirigami.Units.iconSizes.large

    activeFocusOnTab: true
    Accessible.role: Accessible.Button
    Accessible.name: "Menú de comandos"
    Accessible.description: compactRoot.scheduledShutdownText.length > 0
        ? compactRoot.scheduledShutdownText + ". Abrir el menú para ver o cancelar"
        : "Abrir o cerrar el menú jerárquico de comandos"
    Accessible.onPressAction: {
        if (compactRoot.launcher) {
            compactRoot.launcher.toggleMenu(false);
        }
    }

    Rectangle {
        anchors.fill: parent
        radius: Kirigami.Units.cornerRadius
        color: {
            if (compactRoot.menuOpen) {
                return Qt.alpha(Kirigami.Theme.highlightColor, 0.22);
            }
            if (hoverHandler.hovered || compactRoot.activeFocus) {
                return Qt.alpha(Kirigami.Theme.highlightColor, 0.16);
            }
            return "transparent";
        }
        border.width: compactRoot.activeFocus ? 1 : 0
        border.color: Kirigami.Theme.focusColor

        Behavior on color {
            ColorAnimation { duration: Kirigami.Units.shortDuration }
        }
    }

    Kirigami.Icon {
        id: buttonIcon
        readonly property int iconPad: Math.round(Kirigami.Units.smallSpacing / 2)
        anchors.centerIn: parent
        width: Math.max(Kirigami.Units.iconSizes.small, Math.min(parent.width, parent.height) - iconPad * 2)
        height: width
        source: compactRoot.useCustomButtonImage
            ? Plasmoid.configuration.customButtonImage
            : (compactRoot.usingDefaultIcon
                ? Qt.resolvedUrl("../icons/org.cesar.commandmenu-symbolic.svg")
                : Plasmoid.configuration.icon)
        isMask: compactRoot.usingDefaultIcon
        color: compactRoot.usingDefaultIcon ? Kirigami.Theme.textColor : "transparent"
        active: hoverHandler.hovered || compactRoot.menuOpen
        smooth: true
    }

    Rectangle {
        visible: compactRoot.scheduledShutdownText.length > 0
        anchors.top: buttonIcon.top
        anchors.right: buttonIcon.right
        anchors.topMargin: -Math.round(Kirigami.Units.smallSpacing / 2)
        anchors.rightMargin: -Math.round(Kirigami.Units.smallSpacing / 2)
        readonly property int dotSize: Math.max(7, Kirigami.Units.smallSpacing)
        width: dotSize
        height: dotSize
        radius: width / 2
        color: Kirigami.Theme.positiveTextColor
        border.width: 1
        border.color: Kirigami.Theme.backgroundColor
        z: 2
    }

    HoverHandler {
        id: hoverHandler
        cursorShape: Qt.PointingHandCursor
    }

    TapHandler {
        acceptedButtons: Qt.LeftButton
        onTapped: {
            if (compactRoot.launcher) {
                compactRoot.launcher.toggleMenu(true);
            }
        }
    }

    TapHandler {
        acceptedButtons: Qt.MiddleButton
        onTapped: {
            if (compactRoot.launcher) {
                compactRoot.launcher.launchQuickTerminal();
            }
        }
    }

    Keys.onReturnPressed: event => {
        event.accepted = true;
        if (compactRoot.launcher) {
            compactRoot.launcher.toggleMenu(false);
        }
    }

    Keys.onSpacePressed: event => {
        event.accepted = true;
        if (compactRoot.launcher) {
            compactRoot.launcher.toggleMenu(false);
        }
    }
}
