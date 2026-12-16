pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts

import org.kde.draganddrop as DragDrop
import org.kde.iconthemes as KIconThemes
import org.kde.kcmutils as KCM
import org.kde.kirigami as Kirigami
import org.kde.ksvg as KSvg
import org.kde.plasma.core as PlasmaCore
import org.kde.plasma.plasmoid

KCM.SimpleKCM {
    id: configGeneral

    readonly property string defaultIconName: "org.cesar.commandmenu-symbolic"
    property string cfg_icon: "org.cesar.commandmenu-symbolic"
    property bool cfg_useCustomButtonImage: false
    property string cfg_customButtonImage: ""
    readonly property bool usingDefaultIcon: !cfg_useCustomButtonImage
        && (!cfg_icon || cfg_icon === defaultIconName)

    property alias cfg_positionMode: positionModeCombo.currentIndex
    property alias cfg_dialogWidth: dialogWidthSpin.value
    property alias cfg_maxVisibleRows: maxVisibleRowsSpin.value
    property alias cfg_rightClickTerminal: rightClickTerminalField.text

    Kirigami.FormLayout {
        anchors.left: parent.left
        anchors.right: parent.right

        QQC2.Button {
            id: iconButton

            Kirigami.FormData.label: "Icono del panel:"
            Accessible.name: "Configurar icono del Menú de comandos"

            implicitWidth: previewFrame.width + Kirigami.Units.smallSpacing * 2
            implicitHeight: previewFrame.height + Kirigami.Units.smallSpacing * 2

            checkable: true
            checked: dropArea.containsAcceptableDrag || iconMenu.opened

            onClicked: iconMenu.opened ? iconMenu.close() : iconMenu.open()

            DragDrop.DropArea {
                id: dropArea

                property bool containsAcceptableDrag: false

                anchors.fill: parent

                onDragEnter: event => {
                    const urlString = event.mimeData.url.toString();
                    const extensions = [".png", ".xpm", ".svg", ".svgz"];
                    containsAcceptableDrag = urlString.startsWith("file:///") && extensions.some(ext => urlString.endsWith(ext));
                    if (!containsAcceptableDrag) {
                        event.ignore();
                    }
                }

                onDragLeave: containsAcceptableDrag = false

                onDrop: event => {
                    if (containsAcceptableDrag) {
                        iconDialog.setCustomButtonImage(decodeURIComponent(event.mimeData.url.toString().substring("file://".length)));
                    }
                    containsAcceptableDrag = false;
                }
            }

            KIconThemes.IconDialog {
                id: iconDialog

                function setCustomButtonImage(image) {
                    configGeneral.cfg_customButtonImage = image || configGeneral.cfg_icon || configGeneral.defaultIconName;
                    configGeneral.cfg_useCustomButtonImage = true;
                }

                onIconNameChanged: setCustomButtonImage(iconName)
            }

            KSvg.FrameSvgItem {
                id: previewFrame
                anchors.centerIn: parent
                imagePath: Plasmoid.location === PlasmaCore.Types.Vertical || Plasmoid.location === PlasmaCore.Types.Horizontal
                    ? "widgets/panel-background"
                    : "widgets/background"
                width: Kirigami.Units.iconSizes.large + fixedMargins.left + fixedMargins.right
                height: Kirigami.Units.iconSizes.large + fixedMargins.top + fixedMargins.bottom

                Kirigami.Icon {
                    anchors.centerIn: parent
                    width: Kirigami.Units.iconSizes.large
                    height: width
                    source: configGeneral.cfg_useCustomButtonImage
                        ? configGeneral.cfg_customButtonImage
                        : (configGeneral.usingDefaultIcon
                            ? Qt.resolvedUrl("../icons/org.cesar.commandmenu-symbolic.svg")
                            : configGeneral.cfg_icon)
                    isMask: configGeneral.usingDefaultIcon
                    color: configGeneral.usingDefaultIcon ? Kirigami.Theme.textColor : "transparent"
                }
            }

            QQC2.Menu {
                id: iconMenu
                y: parent.height + Kirigami.Units.smallSpacing

                onClosed: iconButton.checked = false

                QQC2.MenuItem {
                    text: "Elegir icono…"
                    icon.name: "document-open-folder"
                    onTriggered: iconDialog.open()
                }
                QQC2.MenuItem {
                    text: "Restablecer icono predeterminado"
                    icon.name: "edit-clear"
                    onTriggered: {
                        configGeneral.cfg_icon = configGeneral.defaultIconName;
                        configGeneral.cfg_customButtonImage = "";
                        configGeneral.cfg_useCustomButtonImage = false;
                    }
                }
            }
        }

        Kirigami.Separator {
            Kirigami.FormData.isSection: true
            Kirigami.FormData.label: "Ventana y aspecto"
        }

        QQC2.ComboBox {
            id: positionModeCombo
            Kirigami.FormData.label: "Posición del menú:"
            model: [
                "Centro de la pantalla",
                "Centro superior",
                "Anclado al botón del panel"
            ]
        }

        QQC2.SpinBox {
            id: dialogWidthSpin
            Kirigami.FormData.label: "Anchura del menú (px):"
            from: 300
            to: 720
            stepSize: 20
        }

        QQC2.SpinBox {
            id: maxVisibleRowsSpin
            Kirigami.FormData.label: "Filas visibles máximas:"
            from: 6
            to: 18
            stepSize: 1
        }

        Kirigami.Separator {
            Kirigami.FormData.isSection: true
            Kirigami.FormData.label: "Integración y personalización"
        }

        QQC2.TextField {
            id: rightClickTerminalField
            Kirigami.FormData.label: "Comando al hacer clic central:"
            placeholderText: "konsole"
            Layout.fillWidth: true
        }

        QQC2.Label {
            Kirigami.FormData.label: "Menú de usuario:"
            text: "~/.config/plasma-command-menu/menu.jsonc"
            opacity: 0.8
            wrapMode: Text.WordWrap
            Layout.fillWidth: true
        }

        QQC2.Label {
            Kirigami.FormData.label: "Atajo global:"
            text: "Configúralo en la pestaña «Atajos de teclado» o mediante D-Bus:\nqdbus6 org.cesar.commandmenu /Menu toggle"
            opacity: 0.75
            wrapMode: Text.WordWrap
            Layout.fillWidth: true
        }
    }
}
