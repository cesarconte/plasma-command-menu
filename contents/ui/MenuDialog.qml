pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts

import org.kde.kirigami as Kirigami
import org.kde.plasma.components 3.0 as PlasmaComponents
import org.kde.plasma.core as PlasmaCore
import org.kde.plasma.plasmoid

PlasmaCore.Dialog {
    id: dialogRoot

    objectName: "commandMenuDialog"

    property var launcher: null
    property var backend: null
    property string pendingRoute: "root"

    readonly property int posMode: Number(Plasmoid.configuration.positionMode)
    readonly property int configuredWidth: Math.max(300, Number(Plasmoid.configuration.dialogWidth) || 400)
    readonly property int maxVisibleRows: Math.max(6, Number(Plasmoid.configuration.maxVisibleRows) || 10)
    readonly property int rowHeight: Math.max(34, Kirigami.Units.gridUnit * 2)

    hideOnWindowDeactivate: true
    location: posMode === 2 ? Plasmoid.location : PlasmaCore.Types.Floating

    readonly property rect availGlobalRect: {
        const screen = (launcher && launcher.screenGeometry && launcher.screenGeometry.width > 0 && launcher.screenGeometry.height > 0)
            ? launcher.screenGeometry
            : Qt.rect(0, 0, 1920, 1080);
        const avail = (launcher && launcher.availableScreenRect && launcher.availableScreenRect.width > 0 && launcher.availableScreenRect.height > 0)
            ? launcher.availableScreenRect
            : Qt.rect(0, 0, screen.width, screen.height);
        return Qt.rect(screen.x + avail.x, screen.y + avail.y, avail.width, avail.height);
    }

    function updatePosition(force) {
        if (!visible && !force) {
            return;
        }
        const winW = width > 0 ? width : contentRoot.width;
        const winH = height > 0 ? height : contentRoot.height;
        const pos = computePopupPosition(winW, winH);
        x = pos.x;
        y = pos.y;
    }

    function computePopupPosition(winW, winH) {
        const avail = availGlobalRect;
        const margin = Kirigami.Units.largeSpacing;
        let px = avail.x + Math.round((avail.width - winW) / 2);
        let py = avail.y + Math.round((avail.height - winH) / 2);

        if (posMode === 1) {
            // Centro superior
            px = avail.x + Math.round((avail.width - winW) / 2);
            py = avail.y + Kirigami.Units.gridUnit * 3;
        } else if (posMode === 2) {
            // Anclado al botón del panel
            const launcherGlobal = launcher ? launcher.mapToGlobal(0, 0) : Qt.point(avail.x, avail.y);
            if (Plasmoid.location === PlasmaCore.Types.LeftEdge) {
                px = avail.x + margin;
                py = launcherGlobal.y;
            } else if (Plasmoid.location === PlasmaCore.Types.RightEdge) {
                px = avail.x + avail.width - winW - margin;
                py = launcherGlobal.y;
            } else if (Plasmoid.location === PlasmaCore.Types.BottomEdge) {
                px = launcherGlobal.x;
                py = avail.y + avail.height - winH - margin;
            } else {
                px = launcherGlobal.x;
                py = avail.y + margin;
            }
        }

        px = Math.max(avail.x + margin, Math.min(px, avail.x + avail.width - winW - margin));
        py = Math.max(avail.y + margin, Math.min(py, avail.y + avail.height - winH - margin));
        return Qt.point(Math.round(px), Math.round(py));
    }

    onWindowDeactivated: {
        if (launcher && launcher.noteMenuDeactivated) {
            launcher.noteMenuDeactivated();
        }
    }

    onVisibleChanged: {
        if (visible) {
            if (backend) {
                backend.openMenu(pendingRoute || "root");
            }
            pendingRoute = "root";
            updatePosition(false);
            requestActivate();
            Qt.callLater(function() {
                searchField.forceActiveFocus(Qt.ShortcutFocusReason);
            });
        } else {
            if (backend) {
                backend.filterText = "";
            }
        }
    }

    onWidthChanged: updatePosition(false)
    onHeightChanged: updatePosition(false)

    FocusScope {
        id: contentRoot
        focus: true

        readonly property int pad: Kirigami.Units.largeSpacing
        readonly property int rowCount: listView.count
        readonly property int visibleRowCount: Math.max(1, Math.min(dialogRoot.maxVisibleRows, rowCount > 0 ? rowCount : 1))
        readonly property int listDesiredHeight: visibleRowCount * dialogRoot.rowHeight

        width: Math.min(dialogRoot.configuredWidth, Math.max(300, dialogRoot.availGlobalRect.width - Kirigami.Units.gridUnit * 2))
        height: Math.min(
            Math.max(240, dialogRoot.availGlobalRect.height - Kirigami.Units.gridUnit * 3),
            headerRow.height + searchField.height + listDesiredHeight + footerRow.height + pad * 5
        )

        Keys.onPressed: event => {
            if (!dialogRoot.backend) {
                return;
            }
            if (event.key === Qt.Key_Up || ((event.modifiers & Qt.ControlModifier) && event.key === Qt.Key_K)) {
                dialogRoot.backend.moveSelection(-1);
                listView.positionViewAtIndex(dialogRoot.backend.selectedIndex, ListView.Contain);
                event.accepted = true;
            } else if (event.key === Qt.Key_Down || ((event.modifiers & Qt.ControlModifier) && event.key === Qt.Key_J)) {
                dialogRoot.backend.moveSelection(1);
                listView.positionViewAtIndex(dialogRoot.backend.selectedIndex, ListView.Contain);
                event.accepted = true;
            } else if (event.key === Qt.Key_Return || event.key === Qt.Key_Enter) {
                dialogRoot.backend.activateRow(dialogRoot.backend.selectedIndex);
                event.accepted = true;
            } else if (event.key === Qt.Key_Right && searchField.text.length === 0) {
                dialogRoot.backend.activateRow(dialogRoot.backend.selectedIndex);
                event.accepted = true;
            } else if (event.key === Qt.Key_Left && searchField.text.length === 0) {
                dialogRoot.backend.navigateBack();
                event.accepted = true;
            } else if (event.key === Qt.Key_Backspace && searchField.text.length === 0) {
                dialogRoot.backend.navigateBack();
                event.accepted = true;
            } else if (event.key === Qt.Key_Escape) {
                if (searchField.text.length > 0) {
                    searchField.text = "";
                    dialogRoot.backend.filterText = "";
                } else if (dialogRoot.backend.canGoBack) {
                    dialogRoot.backend.navigateBack();
                } else {
                    dialogRoot.visible = false;
                }
                event.accepted = true;
            } else if ((event.modifiers & Qt.ControlModifier) && event.key === Qt.Key_R) {
                dialogRoot.backend.reloadAll();
                event.accepted = true;
            }
        }

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: contentRoot.pad
            spacing: Kirigami.Units.smallSpacing

            // Cabecera con botón atrás y migas de pan
            RowLayout {
                id: headerRow
                Layout.fillWidth: true
                spacing: Kirigami.Units.smallSpacing

                PlasmaComponents.ToolButton {
                    visible: Boolean(dialogRoot.backend && dialogRoot.backend.canGoBack && searchField.text.length === 0)
                    icon.name: "go-previous-symbolic"
                    display: PlasmaComponents.AbstractButton.IconOnly
                    PlasmaComponents.ToolTip.text: "Volver (Esc / Retroceso)"
                    onClicked: {
                        if (dialogRoot.backend) {
                            dialogRoot.backend.navigateBack();
                            searchField.forceActiveFocus();
                        }
                    }
                }

                Kirigami.Heading {
                    Layout.fillWidth: true
                    level: 4
                    elide: Text.ElideRight
                    text: {
                        if (!dialogRoot.backend) return "Ir…";
                        if (searchField.text.trim().length > 0) return "Buscar en todo el menú";
                        return dialogRoot.backend.breadcrumb.length > 0
                            ? dialogRoot.backend.breadcrumb
                            : dialogRoot.backend.activeTitle;
                    }
                }

                PlasmaComponents.BusyIndicator {
                    visible: Boolean(dialogRoot.backend && dialogRoot.backend.loading)
                    running: visible
                    implicitWidth: Kirigami.Units.iconSizes.small
                    implicitHeight: Kirigami.Units.iconSizes.small
                }

                PlasmaComponents.ToolButton {
                    icon.name: "document-edit-symbolic"
                    display: PlasmaComponents.AbstractButton.IconOnly
                    PlasmaComponents.ToolTip.text: "Editar ~/.config/plasma-command-menu/menu.jsonc"
                    onClicked: {
                        if (dialogRoot.backend) {
                            dialogRoot.backend.openUserMenuConfig();
                            dialogRoot.visible = false;
                        }
                    }
                }
            }

            // Campo de búsqueda instantánea bilingüe
            PlasmaComponents.TextField {
                id: searchField
                Layout.fillWidth: true
                placeholderText: "Buscar comandos, ajustes, apps…"
                clearButtonShown: true
                text: dialogRoot.backend ? dialogRoot.backend.filterText : ""
                onTextChanged: {
                    if (dialogRoot.backend && dialogRoot.backend.filterText !== text) {
                        dialogRoot.backend.filterText = text;
                    }
                }
            }

            // Lista principal de elementos
            ListView {
                id: listView
                Layout.fillWidth: true
                Layout.fillHeight: true
                clip: true
                boundsBehavior: Flickable.StopAtBounds
                currentIndex: dialogRoot.backend ? dialogRoot.backend.selectedIndex : -1
                model: dialogRoot.backend ? dialogRoot.backend.model : null

                highlightMoveDuration: Kirigami.Units.veryShortDuration
                highlight: Rectangle {
                    radius: Kirigami.Units.cornerRadius
                    color: Qt.alpha(Kirigami.Theme.highlightColor, 0.24)
                    border.width: 1
                    border.color: Qt.alpha(Kirigami.Theme.highlightColor, 0.65)
                }

                delegate: Item {
                    id: rowDelegate

                    required property int index
                    required property string id
                    required property string label
                    required property string icon
                    required property string iconName
                    required property string kind
                    required property string description
                    required property string pathHint
                    required property bool checked
                    required property bool disabled
                    required property bool hasChildren

                    width: listView.width
                    height: dialogRoot.rowHeight
                    opacity: disabled ? 0.45 : 1.0

                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: Kirigami.Units.smallSpacing
                        anchors.rightMargin: Kirigami.Units.smallSpacing
                        spacing: Kirigami.Units.smallSpacing

                        // Icono: Kirigami.Icon si tiene iconName (apps/KDE), o glifo Nerd Font
                        Item {
                            Layout.preferredWidth: Kirigami.Units.iconSizes.smallMedium
                            Layout.preferredHeight: Kirigami.Units.iconSizes.smallMedium

                            Kirigami.Icon {
                                anchors.fill: parent
                                visible: rowDelegate.iconName.length > 0
                                source: rowDelegate.iconName
                                smooth: true
                            }

                            PlasmaComponents.Label {
                                anchors.centerIn: parent
                                visible: rowDelegate.iconName.length === 0
                                text: rowDelegate.icon.length > 0 ? rowDelegate.icon : "•"
                                font.pixelSize: Math.round(Kirigami.Units.iconSizes.smallMedium * 0.85)
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                            }
                        }

                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: 0

                            PlasmaComponents.Label {
                                Layout.fillWidth: true
                                text: rowDelegate.label
                                elide: Text.ElideRight
                                font.weight: rowDelegate.index === listView.currentIndex ? Font.Medium : Font.Normal
                            }

                            PlasmaComponents.Label {
                                Layout.fillWidth: true
                                visible: text.length > 0
                                text: {
                                    if (rowDelegate.pathHint.length > 0 && rowDelegate.description.length > 0) {
                                        return rowDelegate.pathHint + " · " + rowDelegate.description;
                                    }
                                    return rowDelegate.pathHint.length > 0 ? rowDelegate.pathHint : rowDelegate.description;
                                }
                                font.pointSize: Kirigami.Theme.smallFont.pointSize
                                opacity: 0.65
                                elide: Text.ElideRight
                            }
                        }

                        // ✓ si está marcado o si ya está instalado (fila deshabilitada de Instalar, como en Omarchy)
                        PlasmaComponents.Label {
                            visible: rowDelegate.checked || rowDelegate.disabled
                            text: "✓"
                            color: rowDelegate.checked
                                ? Kirigami.Theme.positiveTextColor
                                : Qt.alpha(Kirigami.Theme.textColor, 0.55)
                            font.bold: true
                        }

                        Kirigami.Icon {
                            visible: rowDelegate.kind === "menu" || rowDelegate.hasChildren
                            source: "go-next-symbolic"
                            Layout.preferredWidth: Kirigami.Units.iconSizes.small
                            Layout.preferredHeight: Kirigami.Units.iconSizes.small
                            opacity: 0.7
                        }
                    }

                    HoverHandler {
                        cursorShape: rowDelegate.disabled ? Qt.ArrowCursor : Qt.PointingHandCursor
                        onHoveredChanged: {
                            if (hovered && dialogRoot.backend) {
                                dialogRoot.backend.selectedIndex = rowDelegate.index;
                            }
                        }
                    }

                    TapHandler {
                        acceptedButtons: Qt.LeftButton
                        onTapped: {
                            if (dialogRoot.backend && !rowDelegate.disabled) {
                                dialogRoot.backend.selectedIndex = rowDelegate.index;
                                dialogRoot.backend.activateRow(rowDelegate.index);
                                searchField.forceActiveFocus();
                            }
                        }
                    }
                }

                PlasmaComponents.Label {
                    anchors.centerIn: parent
                    visible: listView.count === 0
                    text: "Sin resultados"
                    opacity: 0.6
                }
            }

            // Pie compacto con atajos
            RowLayout {
                id: footerRow
                Layout.fillWidth: true
                spacing: Kirigami.Units.mediumSpacing

                PlasmaComponents.Label {
                    Layout.fillWidth: true
                    text: "↑↓ mover · Intro abrir · Esc volver/cerrar · Ctrl+R recargar"
                    font.pointSize: Kirigami.Theme.smallFont.pointSize
                    opacity: 0.6
                    elide: Text.ElideRight
                }
            }
        }
    }
}
