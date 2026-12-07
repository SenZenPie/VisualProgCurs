import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: studentView
    required property var windowRoot
    property int activeTab: 0

    RowLayout {
        anchors.fill: parent
        spacing: 0

        // Боковая панель ученика
        Rectangle {
            Layout.preferredWidth: 250
            Layout.fillHeight: true
            color: "#0F172A"

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 18
                spacing: 10

                Label {
                    text: "СпортШкола"
                    color: "#FFFFFF"
                    font.pixelSize: 20
                    font.bold: true
                }

                Rectangle {
                    Layout.fillWidth: true
                    height: 82
                    radius: 10
                    color: "#1E293B"
                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 10
                        spacing: 3
                        Label {
                            text: appController.currentUserName
                            color: "#FFFFFF"
                            font.bold: true
                            font.pixelSize: 13
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }
                        Label {
                            text: "Ученик • " + appController.currentUserDirection
                            color: "#6EE7B7"
                            font.pixelSize: 11
                        }
                        Label {
                            text: appController.currentUserStatus + " • " + appController.currentUserProgress + "%"
                            color: "#93C5FD"
                            font.pixelSize: 11
                            font.bold: true
                        }
                    }
                }

                Rectangle { Layout.fillWidth: true; height: 1; color: "#334155" }

                Repeater {
                    model: [
                        { title: "Моё расписание", tab: 0 },
                        { title: "Мой прогресс (Strategy)", tab: 1 },
                        { title: "История посещаемости", tab: 2 }
                    ]
                    delegate: Rectangle {
                        Layout.fillWidth: true
                        height: 44
                        radius: 10
                        color: studentView.activeTab === modelData.tab ? "#2563EB" : (stNavMouse.containsMouse ? "#1E293B" : "transparent")
                        Behavior on color { ColorAnimation { duration: 150 } }

                        Label {
                            anchors.verticalCenter: parent.verticalCenter
                            anchors.left: parent.left
                            anchors.leftMargin: 14
                            text: modelData.title
                            color: studentView.activeTab === modelData.tab ? "#FFFFFF" : "#CBD5E1"
                            font.bold: studentView.activeTab === modelData.tab
                            font.pixelSize: 13
                        }

                        MouseArea {
                            id: stNavMouse
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: studentView.activeTab = modelData.tab
                        }
                    }
                }

                Item { Layout.fillHeight: true }

                Button {
                    text: "Экспорт расписания (JSON)"
                    Layout.fillWidth: true
                    onClicked: windowRoot.openExportDialog()
                }

                Button {
                    text: "Сменить пользователя"
                    Layout.fillWidth: true
                    onClicked: appController.logout()
                }
            }
        }

        // Рабочие экраны ученика
        StackLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            currentIndex: studentView.activeTab

            // ============================================================
            // ВКЛАДКА 0: Моё расписание занятий
            // ============================================================
            Item {
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 22
                    spacing: 14

                    ColumnLayout {
                        spacing: 2
                        Label { text: "Моё расписание тренировок"; font.pixelSize: 22; font.bold: true; color: windowRoot.clrText }
                        Label { text: "Группы, в которые вы зачислены, с указанием дней недели, времени, зала и тренера"; font.pixelSize: 12; color: windowRoot.clrMuted }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 54
                        radius: 12
                        color: windowRoot.clrCard
                        border.color: windowRoot.clrBorder

                        RowLayout {
                            anchors.fill: parent
                            anchors.margins: 10
                            spacing: 10
                            TextField {
                                id: stGrpSearch
                                Layout.fillWidth: true
                                placeholderText: "Поиск по группе, дню недели или залу..."
                                selectByMouse: true
                                onTextChanged: appController.filterGroups(stGrpDir.currentText, -1, text)
                            }
                            ComboBox {
                                id: stGrpDir
                                Layout.preferredWidth: 165
                                model: ["Все"].concat(appController.availableDirections)
                                onActivated: appController.filterGroups(currentText, -1, stGrpSearch.text)
                            }
                        }
                    }

                    ListView {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        spacing: 12
                        model: appController.groupModel
                        ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }

                        delegate: Rectangle {
                            width: ListView.view.width - 8
                            height: 100
                            radius: 12
                            color: windowRoot.clrCard
                            border.color: windowRoot.clrBorder

                            RowLayout {
                                anchors.fill: parent
                                anchors.margins: 16
                                spacing: 14

                                Rectangle {
                                    width: 6
                                    Layout.fillHeight: true
                                    radius: 3
                                    color: windowRoot.clrPrimary
                                }

                                ColumnLayout {
                                    Layout.fillWidth: true
                                    spacing: 4
                                    RowLayout {
                                        spacing: 10
                                        Label { text: model.name; font.bold: true; font.pixelSize: 16; color: windowRoot.clrText }
                                        Rectangle {
                                            width: sdLbl.implicitWidth + 16; height: 22; radius: 11; color: windowRoot.clrPrimarySoft
                                            Label { id: sdLbl; anchors.centerIn: parent; text: model.direction; font.pixelSize: 11; font.bold: true; color: windowRoot.clrPrimary }
                                        }
                                    }
                                    Label { text: "Тренер: " + model.trainerName; font.pixelSize: 13; color: windowRoot.clrMuted }
                                    Label { text: "Занятия: " + model.scheduleSummary; font.pixelSize: 13; font.bold: true; color: windowRoot.clrPrimary }
                                }
                            }
                        }
                    }
                }
            }

            // ============================================================
            // ВКЛАДКА 1: Мой прогресс (паттерн Strategy)
            // ============================================================
            Item {
                ScrollView {
                    anchors.fill: parent
                    contentWidth: availableWidth
                    clip: true

                    ColumnLayout {
                        width: parent.width - 44
                        x: 22
                        y: 22
                        spacing: 16

                        Label { text: "Мой спортивный прогресс"; font.pixelSize: 22; font.bold: true; color: windowRoot.clrText }

                        // Главная карточка прогресса
                        Rectangle {
                            Layout.fillWidth: true
                            height: 140
                            radius: 14
                            gradient: Gradient {
                                GradientStop { position: 0.0; color: "#1E3A8A" }
                                GradientStop { position: 1.0; color: "#2563EB" }
                            }

                            ColumnLayout {
                                anchors.fill: parent
                                anchors.margins: 22
                                spacing: 10

                                RowLayout {
                                    Layout.fillWidth: true
                                    ColumnLayout {
                                        Layout.fillWidth: true
                                        spacing: 2
                                        Label { text: "Текущий статус (Observer): " + appController.currentUserStatus; color: "#BFDBFE"; font.pixelSize: 13 }
                                        Label { text: "Прогресс: " + appController.currentUserProgress + "%"; color: "#FFFFFF"; font.pixelSize: 30; font.bold: true }
                                    }
                                    Rectangle {
                                        width: stratTag.implicitWidth + 24; height: 32; radius: 16; color: "#1D4ED8"
                                        border.color: "#93C5FD"
                                        Label {
                                            id: stratTag
                                            anchors.centerIn: parent
                                            text: "Стратегия: " + appController.progressStrategyName
                                            color: "#FFFFFF"
                                            font.pixelSize: 12
                                            font.bold: true
                                        }
                                    }
                                }

                                Rectangle {
                                    Layout.fillWidth: true
                                    height: 14
                                    radius: 7
                                    color: "#1E40AF"
                                    Rectangle {
                                        height: parent.height
                                        radius: 7
                                        width: parent.width * Math.min(1.0, Math.max(0.0, appController.currentUserProgress / 100.0))
                                        color: "#34D399"
                                        Behavior on width { NumberAnimation { duration: 450; easing.type: Easing.OutCubic } }
                                    }
                                }
                            }
                        }

                        // KPI ученика
                        GridLayout {
                            Layout.fillWidth: true
                            columns: 4
                            columnSpacing: 14
                            Repeater {
                                model: [
                                    { t: "Всего занятий", v: appController.currentStudentStats.totalSessions, c: "#1D4ED8" },
                                    { t: "Посещено", v: appController.currentStudentStats.presentCount, c: "#059669" },
                                    { t: "Средняя оценка", v: appController.currentStudentStats.avgScore + " / 5", c: "#D97706" },
                                    { t: "Серия без пропусков", v: appController.currentStudentStats.currentStreak + " зан.", c: "#7C3AED" }
                                ]
                                delegate: Rectangle {
                                    Layout.fillWidth: true
                                    height: 84
                                    radius: 12
                                    color: windowRoot.clrCard
                                    border.color: windowRoot.clrBorder
                                    ColumnLayout {
                                        anchors.fill: parent
                                        anchors.margins: 14
                                        Label { text: modelData.t; font.pixelSize: 12; color: windowRoot.clrMuted }
                                        Label { text: modelData.v !== undefined ? String(modelData.v) : "0"; font.pixelSize: 22; font.bold: true; color: modelData.c }
                                    }
                                }
                            }
                        }

                        // Переключатель и сравнение стратегий расчёта прогресса (Strategy)
                        Rectangle {
                            Layout.fillWidth: true
                            implicitHeight: stStratCol.implicitHeight + 28
                            radius: 12
                            color: windowRoot.clrCard
                            border.color: windowRoot.clrBorder

                            ColumnLayout {
                                id: stStratCol
                                anchors.fill: parent
                                anchors.margins: 16
                                spacing: 12

                                Label {
                                    text: "Способ расчёта прогресса (паттерн Strategy) — выберите алгоритм:"
                                    font.bold: true
                                    font.pixelSize: 15
                                    color: windowRoot.clrText
                                }

                                Repeater {
                                    model: [
                                        {
                                            id: "attendance_rate",
                                            name: "По доле посещений",
                                            desc: "Присутствие = 100%, опоздание = 70%, пропуск = 0%, уваж. причина не штрафуется.",
                                            val: appController.currentStudentStats.rateProgress || 0
                                        },
                                        {
                                            id: "weighted_score",
                                            name: "Комплексный (посещения + оценки)",
                                            desc: "50% веса — регулярность посещений, 50% — средняя оценка навыков тренером (1–5).",
                                            val: appController.currentStudentStats.weightedProgress || 0
                                        },
                                        {
                                            id: "streak_bonus",
                                            name: "С бонусом за серию занятий",
                                            desc: "Базовая посещаемость + до 15% бонуса за непрерывную серию посещений без пропусков.",
                                            val: appController.currentStudentStats.streakProgress || 0
                                        }
                                    ]
                                    delegate: Rectangle {
                                        Layout.fillWidth: true
                                        height: 76
                                        radius: 10
                                        color: appController.progressStrategyId === modelData.id ? "#EFF6FF" : "#F8FAFC"
                                        border.color: appController.progressStrategyId === modelData.id ? windowRoot.clrPrimary : windowRoot.clrBorder
                                        border.width: appController.progressStrategyId === modelData.id ? 2 : 1

                                        RowLayout {
                                            anchors.fill: parent
                                            anchors.margins: 12
                                            spacing: 14

                                            ColumnLayout {
                                                Layout.fillWidth: true
                                                spacing: 3
                                                Label { text: modelData.name; font.bold: true; font.pixelSize: 14; color: windowRoot.clrText }
                                                Label { text: modelData.desc; font.pixelSize: 11; color: windowRoot.clrMuted; wrapMode: Text.WordWrap; Layout.fillWidth: true }
                                            }

                                            Label {
                                                text: modelData.val + "%"
                                                font.bold: true
                                                font.pixelSize: 18
                                                color: windowRoot.clrPrimary
                                                Layout.preferredWidth: 70
                                                horizontalAlignment: Text.AlignRight
                                            }

                                            Button {
                                                text: appController.progressStrategyId === modelData.id ? "Активна" : "Выбрать"
                                                highlighted: appController.progressStrategyId === modelData.id
                                                onClicked: appController.setProgressStrategy(modelData.id)
                                            }
                                        }
                                    }
                                }
                            }
                        }

                        Item { height: 20 }
                    }
                }
            }

            // ============================================================
            // ВКЛАДКА 2: История личной посещаемости
            // ============================================================
            Item {
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 22
                    spacing: 14

                    Label { text: "Моя история посещаемости и оценок"; font.pixelSize: 22; font.bold: true; color: windowRoot.clrText }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 54
                        radius: 12
                        color: windowRoot.clrCard
                        border.color: windowRoot.clrBorder

                        RowLayout {
                            anchors.fill: parent
                            anchors.margins: 10
                            spacing: 10
                            TextField {
                                id: stAttSearch
                                Layout.fillWidth: true
                                placeholderText: "Поиск по группе или комментарию тренера..."
                                selectByMouse: true
                                onTextChanged: appController.filterAttendance(text, -1, stAttDate.text, "Все", -1)
                            }
                            TextField {
                                id: stAttDate
                                Layout.preferredWidth: 150
                                placeholderText: "Дата (ГГГГ-ММ-ДД)"
                                selectByMouse: true
                                onTextChanged: appController.filterAttendance(stAttSearch.text, -1, text, "Все", -1)
                            }
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        radius: 12
                        color: windowRoot.clrCard
                        border.color: windowRoot.clrBorder

                        ListView {
                            anchors.fill: parent
                            anchors.margins: 8
                            clip: true
                            model: appController.attendanceModel
                            ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }

                            delegate: Rectangle {
                                width: ListView.view.width
                                height: 46
                                color: index % 2 === 0 ? "#FFFFFF" : "#F8FAFC"

                                RowLayout {
                                    anchors.fill: parent
                                    anchors.leftMargin: 12
                                    anchors.rightMargin: 12
                                    Label { text: model.date; font.pixelSize: 12; Layout.preferredWidth: 100 }
                                    Label { text: model.groupName; font.bold: true; font.pixelSize: 12; Layout.preferredWidth: 180 }
                                    Label { text: model.direction; font.pixelSize: 12; color: windowRoot.clrMuted; Layout.preferredWidth: 100 }
                                    Rectangle {
                                        Layout.preferredWidth: 120; height: 24; radius: 12
                                        color: windowRoot.statusSoftColor(model.statusCode)
                                        Label {
                                            anchors.centerIn: parent
                                            text: model.statusDisplay
                                            font.pixelSize: 11; font.bold: true
                                            color: windowRoot.statusColor(model.statusCode)
                                        }
                                    }
                                    Label { text: "Оценка: ★" + model.skillScore + "  " + model.note; font.pixelSize: 12; color: windowRoot.clrMuted; Layout.fillWidth: true; elide: Text.ElideRight }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
