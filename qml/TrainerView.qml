import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: trainerView
    required property var windowRoot
    property int activeTab: 0

    property int selectedGroupId: -1
    property string markDate: appController.todayDateString()
    property var attendanceRows: []

    function ensureSelectedGroup() {
        var choices = appController.groupChoices
        if (choices.length > 0 && selectedGroupId <= 0) {
            selectedGroupId = choices[0].id
        }
        reloadSheet()
    }

    function reloadSheet() {
        if (selectedGroupId > 0) {
            attendanceRows = appController.attendanceSheetForGroup(selectedGroupId, markDate)
        } else {
            attendanceRows = []
        }
    }

    Component.onCompleted: ensureSelectedGroup()

    Connections {
        target: appController
        function onDataChanged() { reloadSheet() }
    }

    RowLayout {
        anchors.fill: parent
        spacing: 0

        // Боковая панель тренера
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
                    height: 68
                    radius: 10
                    color: "#1E293B"
                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 10
                        spacing: 2
                        Label {
                            text: appController.currentUserName
                            color: "#FFFFFF"
                            font.bold: true
                            font.pixelSize: 13
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }
                        Label {
                            text: "Тренер • " + appController.currentUserDirection
                            color: "#FCD34D"
                            font.pixelSize: 11
                        }
                    }
                }

                Rectangle { Layout.fillWidth: true; height: 1; color: "#334155" }

                Repeater {
                    model: [
                        { title: "Мои группы и расписание", tab: 0 },
                        { title: "Отметка посещаемости", tab: 1 },
                        { title: "Поиск по журналу", tab: 2 },
                        { title: "Отчёты по группам", tab: 3 }
                    ]
                    delegate: Rectangle {
                        Layout.fillWidth: true
                        height: 44
                        radius: 10
                        color: trainerView.activeTab === modelData.tab ? "#2563EB" : (trNavMouse.containsMouse ? "#1E293B" : "transparent")
                        Behavior on color { ColorAnimation { duration: 150 } }

                        Label {
                            anchors.verticalCenter: parent.verticalCenter
                            anchors.left: parent.left
                            anchors.leftMargin: 14
                            text: modelData.title
                            color: trainerView.activeTab === modelData.tab ? "#FFFFFF" : "#CBD5E1"
                            font.bold: trainerView.activeTab === modelData.tab
                            font.pixelSize: 13
                        }

                        MouseArea {
                            id: trNavMouse
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: {
                                trainerView.activeTab = modelData.tab
                                if (modelData.tab === 1) ensureSelectedGroup()
                            }
                        }
                    }
                }

                Item { Layout.fillHeight: true }

                Button {
                    text: "Сменить пользователя"
                    Layout.fillWidth: true
                    onClicked: appController.logout()
                }
            }
        }

        // Рабочие экраны тренера
        StackLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            currentIndex: trainerView.activeTab

            // ============================================================
            // ВКЛАДКА 0: Расписание своих групп
            // ============================================================
            Item {
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 22
                    spacing: 14

                    Label { text: "Расписание моих групп"; font.pixelSize: 22; font.bold: true; color: windowRoot.clrText }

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
                                Layout.fillWidth: true
                                placeholderText: "Поиск среди моих групп (название, день, зал)..."
                                selectByMouse: true
                                onTextChanged: appController.filterGroups(trDirBox.currentText, -1, text)
                            }
                            ComboBox {
                                id: trDirBox
                                Layout.preferredWidth: 165
                                model: ["Все"].concat(appController.availableDirections)
                                onActivated: appController.filterGroups(currentText, -1, "")
                            }
                        }
                    }

                    ListView {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        spacing: 10
                        model: appController.groupModel
                        ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }

                        delegate: Rectangle {
                            width: ListView.view.width - 8
                            height: 94
                            radius: 12
                            color: windowRoot.clrCard
                            border.color: windowRoot.clrBorder

                            RowLayout {
                                anchors.fill: parent
                                anchors.margins: 16
                                spacing: 14

                                ColumnLayout {
                                    Layout.fillWidth: true
                                    spacing: 4
                                    Label { text: model.name + " (" + model.direction + ")"; font.bold: true; font.pixelSize: 16; color: windowRoot.clrText }
                                    Label { text: "Расписание: " + model.scheduleSummary; font.pixelSize: 13; color: windowRoot.clrPrimary; font.bold: true }
                                    Label { text: "Зачислено учеников: " + model.studentCount; font.pixelSize: 12; color: windowRoot.clrMuted }
                                }

                                Button {
                                    text: "Отметить посещаемость →"
                                    highlighted: true
                                    onClicked: {
                                        trainerView.selectedGroupId = model.groupId
                                        trainerView.reloadSheet()
                                        trainerView.activeTab = 1
                                    }
                                }
                            }
                        }
                    }
                }
            }

            // ============================================================
            // ВКЛАДКА 1: Учёт посещаемости (паттерн Observer)
            // ============================================================
            Item {
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 22
                    spacing: 14

                    ColumnLayout {
                        spacing: 2
                        Label { text: "Учёт посещаемости учеников"; font.pixelSize: 22; font.bold: true; color: windowRoot.clrText }
                        Label { text: "При сохранении отметки паттерн Observer автоматически пересчитывает статус и прогресс ученика"; font.pixelSize: 12; color: windowRoot.clrMuted }
                    }

                    // Панель выбора группы и даты
                    Rectangle {
                        Layout.fillWidth: true
                        height: 60
                        radius: 12
                        color: windowRoot.clrCard
                        border.color: windowRoot.clrBorder

                        RowLayout {
                            anchors.fill: parent
                            anchors.margins: 10
                            spacing: 12

                            Label { text: "Группа:"; font.bold: true; font.pixelSize: 13 }
                            ComboBox {
                                id: markGroupBox
                                Layout.preferredWidth: 260
                                textRole: "name"
                                model: appController.groupChoices
                                currentIndex: {
                                    for (var i = 0; i < appController.groupChoices.length; ++i) {
                                        if (appController.groupChoices[i].id === trainerView.selectedGroupId)
                                            return i
                                    }
                                    return 0
                                }
                                onActivated: {
                                    trainerView.selectedGroupId = appController.groupChoices[currentIndex].id
                                    trainerView.reloadSheet()
                                }
                            }

                            Label { text: "Дата (ГГГГ-ММ-ДД):"; font.bold: true; font.pixelSize: 13 }
                            TextField {
                                id: markDateField
                                Layout.preferredWidth: 140
                                text: trainerView.markDate
                                selectByMouse: true
                                onTextChanged: {
                                    trainerView.markDate = text
                                    trainerView.reloadSheet()
                                }
                            }

                            Button {
                                text: "Сегодня"
                                onClicked: {
                                    markDateField.text = appController.todayDateString()
                                }
                            }

                            Item { Layout.fillWidth: true }
                        }
                    }

                    // Ведомость учеников группы
                    ListView {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        spacing: 10
                        model: trainerView.attendanceRows
                        ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }

                        delegate: Rectangle {
                            id: studentCard
                            width: ListView.view.width - 8
                            height: 104
                            radius: 12
                            color: windowRoot.clrCard
                            border.color: modelData.alreadyMarked ? windowRoot.clrSuccess : windowRoot.clrBorder

                            property string chosenStatus: modelData.attendanceStatus
                            property int chosenScore: modelData.skillScore

                            ColumnLayout {
                                anchors.fill: parent
                                anchors.margins: 12
                                spacing: 8

                                RowLayout {
                                    Layout.fillWidth: true
                                    spacing: 10

                                    Label {
                                        text: modelData.fullName
                                        font.bold: true
                                        font.pixelSize: 15
                                        color: windowRoot.clrText
                                    }

                                    Rectangle {
                                        width: stBadgeLbl.implicitWidth + 16
                                        height: 24
                                        radius: 12
                                        color: modelData.progressPercent >= 80 ? windowRoot.clrSuccessSoft
                                               : (modelData.progressPercent >= 60 ? windowRoot.clrWarningSoft : windowRoot.clrDangerSoft)
                                        Label {
                                            id: stBadgeLbl
                                            anchors.centerIn: parent
                                            text: modelData.statusLabel + " (" + modelData.progressPercent + "%)"
                                            font.pixelSize: 11
                                            font.bold: true
                                            color: modelData.progressPercent >= 80 ? windowRoot.clrSuccess
                                                   : (modelData.progressPercent >= 60 ? windowRoot.clrWarning : windowRoot.clrDanger)
                                        }
                                    }

                                    Item { Layout.fillWidth: true }

                                    Label {
                                        text: modelData.alreadyMarked ? "✓ Отмечено за " + trainerView.markDate : "Ожидает отметки"
                                        font.pixelSize: 11
                                        color: modelData.alreadyMarked ? windowRoot.clrSuccess : windowRoot.clrMuted
                                    }
                                }

                                RowLayout {
                                    Layout.fillWidth: true
                                    spacing: 8

                                    Repeater {
                                        model: [
                                            { code: "present", label: "Присутствовал" },
                                            { code: "late",    label: "Опоздал" },
                                            { code: "absent",  label: "Отсутствовал" },
                                            { code: "excused", label: "Уваж. причина" }
                                        ]
                                        delegate: Button {
                                            text: modelData.label
                                            checkable: true
                                            checked: studentCard.chosenStatus === modelData.code
                                            onClicked: studentCard.chosenStatus = modelData.code
                                        }
                                    }

                                    Label { text: "Оценка:"; font.pixelSize: 12; color: windowRoot.clrMuted }
                                    SpinBox {
                                        id: scoreSpin
                                        from: 1; to: 5
                                        value: studentCard.chosenScore
                                        Layout.preferredWidth: 96
                                        onValueModified: studentCard.chosenScore = value
                                    }

                                    TextField {
                                        id: noteField
                                        Layout.fillWidth: true
                                        placeholderText: "Комментарий тренера..."
                                        text: modelData.note
                                        selectByMouse: true
                                    }

                                    Button {
                                        text: "Сохранить"
                                        highlighted: true
                                        onClicked: {
                                            appController.markAttendance(trainerView.selectedGroupId,
                                                                         modelData.studentId,
                                                                         trainerView.markDate,
                                                                         studentCard.chosenStatus,
                                                                         scoreSpin.value,
                                                                         noteField.text)
                                        }
                                    }
                                }
                            }
                        }
                    }

                    // Лента событий паттерна Observer
                    Rectangle {
                        Layout.fillWidth: true
                        height: 92
                        radius: 12
                        color: "#F8FAFC"
                        border.color: windowRoot.clrBorder

                        ColumnLayout {
                            anchors.fill: parent
                            anchors.margins: 10
                            spacing: 4
                            Label {
                                text: "Журнал событий паттерна Observer (автоматические уведомления)"
                                font.bold: true
                                font.pixelSize: 12
                                color: windowRoot.clrPrimary
                            }
                            ListView {
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                                clip: true
                                model: appController.activityLog
                                delegate: Label {
                                    text: "• " + modelData
                                    font.pixelSize: 11
                                    color: windowRoot.clrText
                                }
                            }
                        }
                    }
                }
            }

            // ============================================================
            // ВКЛАДКА 2: Поиск по ученику, группе, дате
            // ============================================================
            Item {
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 22
                    spacing: 14

                    Label { text: "Поиск посещаемости по ученику, группе и дате"; font.pixelSize: 22; font.bold: true; color: windowRoot.clrText }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 58
                        radius: 12
                        color: windowRoot.clrCard
                        border.color: windowRoot.clrBorder

                        RowLayout {
                            anchors.fill: parent
                            anchors.margins: 10
                            spacing: 10
                            TextField {
                                id: trAttSearch
                                Layout.fillWidth: true
                                placeholderText: "Ученик, группа или комментарий..."
                                selectByMouse: true
                                onTextChanged: appController.filterAttendance(text, -1, trAttDate.text, "Все", -1)
                            }
                            TextField {
                                id: trAttDate
                                Layout.preferredWidth: 150
                                placeholderText: "Дата (ГГГГ-ММ-ДД)"
                                selectByMouse: true
                                onTextChanged: appController.filterAttendance(trAttSearch.text, -1, text, "Все", -1)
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
                                height: 44
                                color: index % 2 === 0 ? "#FFFFFF" : "#F8FAFC"

                                RowLayout {
                                    anchors.fill: parent
                                    anchors.leftMargin: 12
                                    anchors.rightMargin: 12
                                    Label { text: model.date; font.pixelSize: 12; Layout.preferredWidth: 95 }
                                    Label { text: model.studentName; font.bold: true; font.pixelSize: 12; Layout.preferredWidth: 170 }
                                    Label { text: model.groupName; font.pixelSize: 12; Layout.preferredWidth: 170 }
                                    Rectangle {
                                        Layout.preferredWidth: 115; height: 24; radius: 12
                                        color: windowRoot.statusSoftColor(model.statusCode)
                                        Label {
                                            anchors.centerIn: parent
                                            text: model.statusDisplay
                                            font.pixelSize: 11; font.bold: true
                                            color: windowRoot.statusColor(model.statusCode)
                                        }
                                    }
                                    Label { text: "★" + model.skillScore + "  " + model.note; font.pixelSize: 12; color: windowRoot.clrMuted; Layout.fillWidth: true; elide: Text.ElideRight }
                                }
                            }
                        }
                    }
                }
            }

            // ============================================================
            // ВКЛАДКА 3: Отчёты по группам
            // ============================================================
            Item {
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 22
                    spacing: 14
                    Label { text: "Отчёты по посещаемости и прогрессу моих учеников"; font.pixelSize: 22; font.bold: true; color: windowRoot.clrText }
                    ReportPanel {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        windowRoot: trainerView.windowRoot
                        allowImport: true
                    }
                }
            }
        }
    }
}
