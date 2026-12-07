import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs

ApplicationWindow {
    id: root
    visible: true
    width: 1240
    height: 800
    minimumWidth: 1020
    minimumHeight: 680
    title: "СпортШкола — Учет занятий спортивной школы"
    color: "#F1F5F9"

    // Общая палитра приложения
    readonly property color clrBg: "#F1F5F9"
    readonly property color clrCard: "#FFFFFF"
    readonly property color clrBorder: "#E2E8F0"
    readonly property color clrPrimary: "#1D4ED8"
    readonly property color clrPrimaryDark: "#1E3A8A"
    readonly property color clrPrimarySoft: "#DBEAFE"
    readonly property color clrSuccess: "#059669"
    readonly property color clrSuccessSoft: "#D1FAE5"
    readonly property color clrWarning: "#D97706"
    readonly property color clrWarningSoft: "#FEF3C7"
    readonly property color clrDanger: "#DC2626"
    readonly property color clrDangerSoft: "#FEE2E2"
    readonly property color clrText: "#0F172A"
    readonly property color clrMuted: "#64748B"

    function statusColor(statusCode) {
        if (statusCode === "present") return clrSuccess
        if (statusCode === "late") return clrWarning
        if (statusCode === "absent") return clrDanger
        return "#6366F1"
    }

    function statusSoftColor(statusCode) {
        if (statusCode === "present") return clrSuccessSoft
        if (statusCode === "late") return clrWarningSoft
        if (statusCode === "absent") return clrDangerSoft
        return "#E0E7FF"
    }

    function openExportDialog() {
        exportDialog.open()
    }

    function openImportDialog() {
        importDialog.open()
    }

    FileDialog {
        id: exportDialog
        title: "Экспорт расписания и посещаемости (JSON)"
        fileMode: FileDialog.SaveFile
        nameFilters: ["JSON файлы (*.json)"]
        defaultSuffix: "json"
        onAccepted: appController.exportData(selectedFile.toString())
    }

    FileDialog {
        id: importDialog
        title: "Импорт расписания и посещаемости (JSON)"
        fileMode: FileDialog.OpenFile
        nameFilters: ["JSON файлы (*.json)"]
        onAccepted: appController.importData(selectedFile.toString())
    }

    // Главная навигация между экраном входа и ролевыми интерфейсами
    StackView {
        id: mainStack
        anchors.fill: parent
        initialItem: loginComponent

        replaceEnter: Transition {
            ParallelAnimation {
                NumberAnimation { property: "opacity"; from: 0; to: 1; duration: 240; easing.type: Easing.OutCubic }
                NumberAnimation { property: "x"; from: 40; to: 0; duration: 240; easing.type: Easing.OutCubic }
            }
        }
        replaceExit: Transition {
            NumberAnimation { property: "opacity"; from: 1; to: 0; duration: 180; easing.type: Easing.InCubic }
        }
    }

    Component {
        id: loginComponent
        LoginScreen {
            windowRoot: root
        }
    }

    Component {
        id: adminComponent
        AdminView {
            windowRoot: root
        }
    }

    Component {
        id: trainerComponent
        TrainerView {
            windowRoot: root
        }
    }

    Component {
        id: studentComponent
        StudentView {
            windowRoot: root
        }
    }

    Connections {
        target: appController

        function onAuthChanged() {
            if (!appController.authenticated) {
                mainStack.replace(loginComponent)
                return
            }
            if (appController.currentUserRole === "admin") {
                mainStack.replace(adminComponent)
            } else if (appController.currentUserRole === "trainer") {
                mainStack.replace(trainerComponent)
            } else if (appController.currentUserRole === "student") {
                mainStack.replace(studentComponent)
            }
        }

        function onNotification(title, message, isError) {
            toastBanner.show(title, message, isError)
        }
    }

    // Всплывающее анимированное уведомление (Toast)
    Rectangle {
        id: toastBanner
        property string toastTitle: ""
        property string toastMessage: ""
        property bool toastError: false
        property bool shown: false

        function show(t, m, err) {
            toastTitle = t
            toastMessage = m
            toastError = err
            shown = true
            toastTimer.restart()
        }

        width: Math.min(430, root.width - 40)
        implicitHeight: toastCol.implicitHeight + 24
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.rightMargin: 20
        anchors.topMargin: shown ? 20 : -140
        opacity: shown ? 1.0 : 0.0
        radius: 12
        color: toastError ? "#FEF2F2" : "#FFFFFF"
        border.color: toastError ? clrDanger : clrPrimary
        border.width: 1.5
        z: 999

        Behavior on anchors.topMargin {
            NumberAnimation { duration: 250; easing.type: Easing.OutCubic }
        }
        Behavior on opacity {
            NumberAnimation { duration: 220 }
        }

        RowLayout {
            id: toastCol
            anchors.fill: parent
            anchors.margins: 12
            spacing: 12

            Rectangle {
                width: 6
                Layout.fillHeight: true
                radius: 3
                color: toastBanner.toastError ? root.clrDanger : root.clrSuccess
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 3
                Label {
                    text: toastBanner.toastTitle
                    font.bold: true
                    font.pixelSize: 13
                    color: toastBanner.toastError ? root.clrDanger : root.clrText
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                }
                Label {
                    text: toastBanner.toastMessage
                    font.pixelSize: 12
                    color: root.clrMuted
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                }
            }

            Button {
                text: "✕"
                flat: true
                Layout.preferredWidth: 28
                Layout.preferredHeight: 28
                onClicked: toastBanner.shown = false
            }
        }

        Timer {
            id: toastTimer
            interval: 4200
            onTriggered: toastBanner.shown = false
        }
    }
}
