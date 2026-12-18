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
    readonly property int rowHeight: Math.max(40, Math.round(Kirigami.Units.gridUnit * 2.25))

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

        readonly property int outerMargin: Kirigami.Units.largeSpacing
        readonly property int sectionSpacing: Kirigami.Units.largeSpacing
        readonly property int rowPaddingH: Kirigami.Units.largeSpacing
        readonly property int rowSpacing: Kirigami.Units.largeSpacing
        readonly property int iconSlotSize: Kirigami.Units.iconSizes.smallMedium
        readonly property int headerButtonSize: Math.max(28, Kirigami.Units.iconSizes.smallMedium + Kirigami.Units.smallSpacing * 2)

        readonly property int rowCount: listView.count
        readonly property int visibleRowCount: Math.max(1, Math.min(dialogRoot.maxVisibleRows, rowCount > 0 ? rowCount : 1))
        readonly property int chromeHeight: headerRow.implicitHeight
            + searchField.implicitHeight
            + footerSeparator.implicitHeight
            + footerRow.implicitHeight
            + (mainLayout.spacing * 4)
            + (contentRoot.outerMargin * 2)
        readonly property int maxDialogHeight: Math.max(240, dialogRoot.availGlobalRect.height - Kirigami.Units.gridUnit * 3)
        readonly property int maxListHeight: Math.max(dialogRoot.rowHeight, maxDialogHeight - chromeHeight)
        readonly property int clampedVisibleRows: Math.max(1, Math.min(visibleRowCount, Math.floor(maxListHeight / dialogRoot.rowHeight)))
        readonly property int listExactHeight: clampedVisibleRows * dialogRoot.rowHeight

        width: Math.min(dialogRoot.configuredWidth, Math.max(300, dialogRoot.availGlobalRect.width - Kirigami.Units.gridUnit * 2))
        height: chromeHeight + listExactHeight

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
            id: mainLayout
            anchors.fill: parent
            anchors.margins: contentRoot.outerMargin
            spacing: contentRoot.sectionSpacing

            // Cabecera con botón atrás y migas de pan
            RowLayout {
                id: headerRow
                Layout.fillWidth: true
                Layout.preferredHeight: contentRoot.headerButtonSize
                Layout.minimumHeight: contentRoot.headerButtonSize
                spacing: contentRoot.rowSpacing

                PlasmaComponents.ToolButton {
                    id: backButton
                    visible: Boolean(dialogRoot.backend && dialogRoot.backend.canGoBack && searchField.text.length === 0)
                    Layout.preferredWidth: contentRoot.headerButtonSize
                    Layout.preferredHeight: contentRoot.headerButtonSize
                    Layout.alignment: Qt.AlignVCenter
                    icon.name: "go-previous-symbolic"
                    icon.width: Kirigami.Units.iconSizes.small
                    icon.height: Kirigami.Units.iconSizes.small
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
                    Layout.alignment: Qt.AlignVCenter
                    Layout.leftMargin: backButton.visible ? 0 : contentRoot.rowPaddingH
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
                    Layout.alignment: Qt.AlignVCenter
                    implicitWidth: Kirigami.Units.iconSizes.small
                    implicitHeight: Kirigami.Units.iconSizes.small
                }

                PlasmaComponents.ToolButton {
                    Layout.preferredWidth: contentRoot.headerButtonSize
                    Layout.preferredHeight: contentRoot.headerButtonSize
                    Layout.alignment: Qt.AlignVCenter
                    icon.name: "document-edit-symbolic"
                    icon.width: Kirigami.Units.iconSizes.small
                    icon.height: Kirigami.Units.iconSizes.small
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
                Layout.preferredHeight: contentRoot.listExactHeight
                Layout.minimumHeight: contentRoot.listExactHeight
                Layout.maximumHeight: contentRoot.listExactHeight
                clip: true
                boundsBehavior: Flickable.StopAtBounds
                currentIndex: dialogRoot.backend ? dialogRoot.backend.selectedIndex : -1
                model: dialogRoot.backend ? dialogRoot.backend.model : null

                PlasmaComponents.ScrollBar.vertical: PlasmaComponents.ScrollBar {}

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
                        anchors.leftMargin: contentRoot.rowPaddingH
                        anchors.rightMargin: contentRoot.rowPaddingH
                        spacing: contentRoot.rowSpacing

                        // Icono: Kirigami.Icon si tiene iconName (apps/KDE), o glifo Nerd Font en fuente Propo sin desbordamiento
                        Item {
                            Layout.preferredWidth: contentRoot.iconSlotSize
                            Layout.minimumWidth: contentRoot.iconSlotSize
                            Layout.maximumWidth: contentRoot.iconSlotSize
                            Layout.preferredHeight: contentRoot.iconSlotSize
                            Layout.alignment: Qt.AlignVCenter

                            Kirigami.Icon {
                                anchors.centerIn: parent
                                width: contentRoot.iconSlotSize
                                height: contentRoot.iconSlotSize
                                visible: rowDelegate.iconName.length > 0
                                source: rowDelegate.iconName
                                smooth: true
                            }

                            PlasmaComponents.Label {
                                anchors.fill: parent
                                visible: rowDelegate.iconName.length === 0
                                text: rowDelegate.icon.length > 0 ? rowDelegate.icon : "•"
                                font.family: (dialogRoot.backend && dialogRoot.backend.glyphFontFamily.length > 0)
                                    ? dialogRoot.backend.glyphFontFamily
                                    : Kirigami.Theme.defaultFont.family
                                font.pixelSize: Math.round(contentRoot.iconSlotSize * 0.82)
                                fontSizeMode: Text.Fit
                                minimumPixelSize: 10
                                maximumLineCount: 1
                                padding: 0
                                leftPadding: 0
                                rightPadding: 0
                                topPadding: 0
                                bottomPadding: 0
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                            }
                        }

                        ColumnLayout {
                            Layout.fillWidth: true
                            Layout.alignment: Qt.AlignVCenter
                            spacing: 2

                            PlasmaComponents.Label {
                                Layout.fillWidth: true
                                text: rowDelegate.label
                                maximumLineCount: 1
                                elide: Text.ElideRight
                                font.weight: rowDelegate.index === listView.currentIndex ? Font.Medium : Font.Normal
                            }

                            PlasmaComponents.Label {
                                Layout.fillWidth: true
                                visible: text.length > 0
                                text: {
                                    const shutdownText = rowDelegate.id === "system.shutdown-scheduled"
                                        && dialogRoot.backend && dialogRoot.backend.scheduledShutdownActive
                                        ? dialogRoot.backend.scheduledShutdownText : "";
                                    const description = shutdownText.length > 0 ? shutdownText : rowDelegate.description;
                                    if (rowDelegate.pathHint.length > 0 && description.length > 0) {
                                        return rowDelegate.pathHint + " · " + description;
                                    }
                                    return rowDelegate.pathHint.length > 0 ? rowDelegate.pathHint : description;
                                }
                                font.pointSize: Kirigami.Theme.smallFont.pointSize
                                opacity: 0.65
                                maximumLineCount: 1
                                elide: Text.ElideRight
                            }
                        }

                        // ✓ si está marcado o si ya está instalado (fila deshabilitada de Instalar)
                        PlasmaComponents.Label {
                            visible: rowDelegate.checked || rowDelegate.disabled
                            Layout.preferredWidth: Kirigami.Units.iconSizes.small
                            Layout.alignment: Qt.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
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
                            Layout.alignment: Qt.AlignVCenter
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

            Kirigami.Separator {
                id: footerSeparator
                Layout.fillWidth: true
                opacity: 0.35
            }

            // Pie compacto con atajos
            RowLayout {
                id: footerRow
                Layout.fillWidth: true
                Layout.leftMargin: contentRoot.rowPaddingH
                Layout.rightMargin: contentRoot.rowPaddingH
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
