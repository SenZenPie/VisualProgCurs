import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: reportPanel
    required property var windowRoot
    property bool allowImport: true

    ScrollView {
        anchors.fill: parent
        contentWidth: availableWidth
        clip: true

        ColumnLayout {
            width: parent.width
            spacing: 18

            // Верхняя панель: выбор стратегии Strategy и кнопки Импорт/Экспорт
            Rectangle {
                Layout.fillWidth: true
                implicitHeight: stratRow.implicitHeight + 24
                radius: 12
                color: windowRoot.clrCard
                border.color: windowRoot.clrBorder

                RowLayout {
                    id: stratRow
                    anchors.fill: parent
                    anchors.margins: 12
                    spacing: 12

                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 2
                        Label {
                            text: "Алгоритм расчёта прогресса (паттерн Strategy)"
                            font.bold: true
                            font.pixelSize: 13
                            color: windowRoot.clrText
                        }
                        Label {
                            text: appController.progressStrategyDescription
                            font.pixelSize: 12
                            color: windowRoot.clrMuted
                            wrapMode: Text.WordWrap
                            Layout.fillWidth: true
                        }
                    }

                    ComboBox {
                        id: strategyBox
                        Layout.preferredWidth: 270
                        textRole: "name"
                        valueRole: "id"
                        model: appController.strategyList
                        currentIndex: {
                            for (var i = 0; i < appController.strategyList.length; ++i) {
                                if (appController.strategyList[i].id === appController.progressStrategyId)
                                    return i
                            }
                            return 0
                        }
                        onActivated: {
                            appController.setProgressStrategy(appController.strategyList[currentIndex].id)
                        }
                    }

                    Button {
                        text: "Экспорт JSON"
                        onClicked: windowRoot.openExportDialog()
                    }

                    Button {
                        visible: reportPanel.allowImport
                        text: "Импорт JSON"
                        onClicked: windowRoot.openImportDialog()
                    }
                }
            }

            // KPI-карточки общей сводки
            GridLayout {
                Layout.fillWidth: true
                columns: 4
                columnSpacing: 14
                rowSpacing: 14

                Repeater {
                    model: [
                        { title: "Всего групп", value: appController.overallSummary.groupsCount, sub: "активных направлений", accent: "#1D4ED8" },
                        { title: "Учеников", value: appController.overallSummary.studentsCount, sub: "тренеров: " + appController.overallSummary.trainersCount, accent: "#059669" },
                        { title: "Средняя посещаемость", value: appController.overallSummary.avgAttendance + "%", sub: "записей: " + appController.overallSummary.recordsCount, accent: "#D97706" },
                        { title: "Средний прогресс", value: appController.overallSummary.avgProgress + "%", sub: appController.progressStrategyName, accent: "#7C3AED" }
                    ]
                    delegate: Rectangle {
                        Layout.fillWidth: true
                        height: 92
                        radius: 12
                        color: windowRoot.clrCard
                        border.color: windowRoot.clrBorder

                        ColumnLayout {
                            anchors.fill: parent
                            anchors.margins: 14
                            spacing: 4

                            Label {
                                text: modelData.title
                                font.pixelSize: 12
                                color: windowRoot.clrMuted
                            }
                            Label {
                                text: modelData.value !== undefined ? String(modelData.value) : "0"
                                font.pixelSize: 24
                                font.bold: true
                                color: modelData.accent
                            }
                            Label {
                                text: modelData.sub
                                font.pixelSize: 11
                                color: windowRoot.clrMuted
                                elide: Text.ElideRight
                                Layout.fillWidth: true
                            }
                        }
                    }
                }
            }

            // Диаграмма посещаемости по направлениям и группам
            RowLayout {
                Layout.fillWidth: true
                spacing: 16

                // По направлениям
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredWidth: 1
                    implicitHeight: dirCol.implicitHeight + 28
                    radius: 12
                    color: windowRoot.clrCard
                    border.color: windowRoot.clrBorder

                    ColumnLayout {
                        id: dirCol
                        anchors.fill: parent
                        anchors.margins: 14
                        spacing: 10

                        Label {
                            text: "Посещаемость по направлениям"
                            font.bold: true
                            font.pixelSize: 15
                            color: windowRoot.clrText
                        }

                        Repeater {
                            model: appController.directionReport
                            delegate: ColumnLayout {
                                Layout.fillWidth: true
                                spacing: 4

                                RowLayout {
                                    Layout.fillWidth: true
                                    Label {
                                        text: modelData.direction + " (групп: " + modelData.groupsCount + ")"
                                        font.pixelSize: 13
                                        font.bold: true
                                        color: windowRoot.clrText
                                        Layout.fillWidth: true
                                    }
                                    Label {
                                        text: modelData.attendanceRate + "%"
                                        font.pixelSize: 13
                                        font.bold: true
                                        color: windowRoot.clrPrimary
                                    }
                                }

                                Rectangle {
                                    Layout.fillWidth: true
                                    height: 12
                                    radius: 6
                                    color: "#E2E8F0"

                                    Rectangle {
                                        height: parent.height
                                        radius: 6
                                        width: parent.width * Math.min(1.0, Math.max(0.0, modelData.attendanceRate / 100.0))
                                        color: modelData.attendanceRate >= 80 ? windowRoot.clrSuccess
                                               : (modelData.attendanceRate >= 60 ? windowRoot.clrWarning : windowRoot.clrDanger)
                                        Behavior on width { NumberAnimation { duration: 400; easing.type: Easing.OutCubic } }
                                    }
                                }
                            }
                        }
                    }
                }

                // По группам
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredWidth: 1.4
                    implicitHeight: grpCol.implicitHeight + 28
                    radius: 12
                    color: windowRoot.clrCard
                    border.color: windowRoot.clrBorder

                    ColumnLayout {
                        id: grpCol
                        anchors.fill: parent
                        anchors.margins: 14
                        spacing: 10

                        Label {
                            text: "Отчёт посещаемости по группам"
                            font.bold: true
                            font.pixelSize: 15
                            color: windowRoot.clrText
                        }

                        Repeater {
                            model: appController.groupReport
                            delegate: Rectangle {
                                Layout.fillWidth: true
                                height: 54
                                radius: 8
                                color: "#F8FAFC"
                                border.color: windowRoot.clrBorder

                                RowLayout {
                                    anchors.fill: parent
                                    anchors.margins: 10
                                    spacing: 10

                                    ColumnLayout {
                                        Layout.fillWidth: true
                                        spacing: 2
                                        Label {
                                            text: modelData.groupName + " • " + modelData.direction
                                            font.bold: true
                                            font.pixelSize: 13
                                            color: windowRoot.clrText
                                        }
                                        Label {
                                            text: "Тренер: " + modelData.trainerName +
                                                  " | Прис: " + modelData.presentCount +
                                                  ", Опозд: " + modelData.lateCount +
                                                  ", Проп: " + modelData.absentCount
                                            font.pixelSize: 11
                                            color: windowRoot.clrMuted
                                        }
                                    }

                                    Rectangle {
                                        width: 64
                                        height: 28
                                        radius: 14
                                        color: modelData.attendanceRate >= 80 ? windowRoot.clrSuccessSoft
                                               : (modelData.attendanceRate >= 60 ? windowRoot.clrWarningSoft : windowRoot.clrDangerSoft)
                                        Label {
                                            anchors.centerIn: parent
                                            text: modelData.attendanceRate + "%"
                                            font.bold: true
                                            font.pixelSize: 12
                                            color: modelData.attendanceRate >= 80 ? windowRoot.clrSuccess
                                                   : (modelData.attendanceRate >= 60 ? windowRoot.clrWarning : windowRoot.clrDanger)
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }

            // Рейтинг прогресса учеников
            Rectangle {
                Layout.fillWidth: true
                implicitHeight: progCol.implicitHeight + 28
                radius: 12
                color: windowRoot.clrCard
                border.color: windowRoot.clrBorder

                ColumnLayout {
                    id: progCol
                    anchors.fill: parent
                    anchors.margins: 14
                    spacing: 10

                    Label {
                        text: "Рейтинг прогресса и статусов учеников (" + appController.progressStrategyName + ")"
                        font.bold: true
                        font.pixelSize: 15
                        color: windowRoot.clrText
                    }

                    Repeater {
                        model: appController.studentProgressReport
                        delegate: Rectangle {
                            Layout.fillWidth: true
                            height: 48
                            radius: 8
                            color: index % 2 === 0 ? "#F8FAFC" : "#FFFFFF"
                            border.color: windowRoot.clrBorder

                            RowLayout {
                                anchors.fill: parent
                                anchors.leftMargin: 12
                                anchors.rightMargin: 12
                                spacing: 12

                                Label {
                                    text: "#" + (index + 1)
                                    font.bold: true
                                    color: windowRoot.clrMuted
                                    Layout.preferredWidth: 26
                                }
                                Label {
                                    text: modelData.fullName
                                    font.bold: true
                                    font.pixelSize: 13
                                    color: windowRoot.clrText
                                    Layout.preferredWidth: 180
                                    elide: Text.ElideRight
                                }
                                Label {
                                    text: modelData.direction
                                    font.pixelSize: 12
                                    color: windowRoot.clrMuted
                                    Layout.preferredWidth: 95
                                }
                                Rectangle {
                                    Layout.preferredWidth: 145
                                    height: 24
                                    radius: 12
                                    color: modelData.progressPercent >= 80 ? windowRoot.clrSuccessSoft
                                           : (modelData.progressPercent >= 60 ? windowRoot.clrWarningSoft : windowRoot.clrDangerSoft)
                                    Label {
                                        anchors.centerIn: parent
                                        text: modelData.statusLabel
                                        font.pixelSize: 11
                                        font.bold: true
                                        color: modelData.progressPercent >= 80 ? windowRoot.clrSuccess
                                               : (modelData.progressPercent >= 60 ? windowRoot.clrWarning : windowRoot.clrDanger)
                                    }
                                }
                                Rectangle {
                                    Layout.fillWidth: true
                                    height: 10
                                    radius: 5
                                    color: "#E2E8F0"
                                    Rectangle {
                                        height: parent.height
                                        radius: 5
                                        width: parent.width * Math.min(1.0, Math.max(0.0, modelData.progressPercent / 100.0))
                                        color: windowRoot.clrPrimary
                                        Behavior on width { NumberAnimation { duration: 350 } }
                                    }
                                }
                                Label {
                                    text: modelData.progressPercent + "%"
                                    font.bold: true
                                    font.pixelSize: 13
                                    color: windowRoot.clrText
                                    Layout.preferredWidth: 54
                                    horizontalAlignment: Text.AlignRight
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
