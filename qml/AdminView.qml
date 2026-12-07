import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: adminView
    required property var windowRoot
    property int activeTab: 0

    // Состояние модального диалога редактирования группы
    property int editGroupId: -1
    property var selectedDays: ["Пн", "Ср", "Пт"]
    property string groupDialogError: ""

    // Состояние диалога состава учеников группы
    property int rosterGroupId: -1
    property string rosterGroupName: ""

    function applyGroupFilters() {
        var dir = groupDirCombo.currentText
        var trId = groupTrainerCombo.currentIndex > 0
                   ? appController.trainerChoices[groupTrainerCombo.currentIndex - 1].id
                   : -1
        appController.filterGroups(dir, trId, groupSearchField.text)
    }

    function applyAttendanceFilters() {
        var dir = attDirCombo.currentText
        var trId = attTrainerCombo.currentIndex > 0
                   ? appController.trainerChoices[attTrainerCombo.currentIndex - 1].id
                   : -1
        appController.filterAttendance(attSearchField.text, -1, attDateField.text, dir, trId)
    }

    function openCreateGroupDialog() {
        editGroupId = -1
        grpNameField.text = ""
        grpDirCombo.currentIndex = 0
        grpTrainerCombo.currentIndex = 0
        selectedDays = ["Пн", "Ср", "Пт"]
        grpStartField.text = "16:00"
        grpEndField.text = "17:30"
        grpHallField.text = "Манеж №1"
        groupDialogError = ""
        groupDialog.open()
    }

    function openEditGroupDialog(g) {
        editGroupId = g.groupId
        grpNameField.text = g.name
        var dirIdx = appController.availableDirections.indexOf(g.direction)
        grpDirCombo.currentIndex = dirIdx >= 0 ? dirIdx : 0
        var tIdx = 0
        for (var i = 0; i < appController.trainerChoices.length; ++i) {
            if (appController.trainerChoices[i].id === g.trainerId) { tIdx = i; break }
        }
        grpTrainerCombo.currentIndex = tIdx
        selectedDays = g.days.slice()
        grpStartField.text = g.timeStart
        grpEndField.text = g.timeEnd
        grpHallField.text = g.hall
        groupDialogError = ""
        groupDialog.open()
    }

    RowLayout {
        anchors.fill: parent
        spacing: 0

        // Боковая панель навигации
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
                    height: 62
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
                            text: "Роль: " + appController.currentUserRoleDisplay
                            color: "#93C5FD"
                            font.pixelSize: 11
                        }
                    }
                }

                Rectangle { Layout.fillWidth: true; height: 1; color: "#334155" }

                Repeater {
                    model: [
                        { title: "Группы и расписание", tab: 0 },
                        { title: "Тренеры и ученики", tab: 1 },
                        { title: "Журнал посещаемости", tab: 2 },
                        { title: "Отчёты и экспорт", tab: 3 }
                    ]
                    delegate: Rectangle {
                        Layout.fillWidth: true
                        height: 44
                        radius: 10
                        color: adminView.activeTab === modelData.tab ? "#2563EB" : (navMouse.containsMouse ? "#1E293B" : "transparent")
                        Behavior on color { ColorAnimation { duration: 150 } }

                        Label {
                            anchors.verticalCenter: parent.verticalCenter
                            anchors.left: parent.left
                            anchors.leftMargin: 14
                            text: modelData.title
                            color: adminView.activeTab === modelData.tab ? "#FFFFFF" : "#CBD5E1"
                            font.bold: adminView.activeTab === modelData.tab
                            font.pixelSize: 13
                        }

                        MouseArea {
                            id: navMouse
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: adminView.activeTab = modelData.tab
                        }
                    }
                }

                Item { Layout.fillHeight: true }

                Button {
                    text: "Сбросить демо-данные"
                    Layout.fillWidth: true
                    onClicked: appController.resetDemoData()
                }

                Button {
                    text: "Сменить пользователя"
                    Layout.fillWidth: true
                    onClicked: appController.logout()
                }
            }
        }

        // Основная рабочая область
        StackLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            currentIndex: adminView.activeTab

            // ============================================================
            // ВКЛАДКА 0: Группы и расписание (проверка конфликтов)
            // ============================================================
            Item {
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 22
                    spacing: 14

                    RowLayout {
                        Layout.fillWidth: true
                        ColumnLayout {
                            spacing: 2
                            Layout.fillWidth: true
                            Label { text: "Управление группами и расписанием"; font.pixelSize: 22; font.bold: true; color: windowRoot.clrText }
                            Label { text: "ScheduleManager автоматически проверяет конфликты залов и занятости тренеров"; font.pixelSize: 12; color: windowRoot.clrMuted }
                        }
                        Button {
                            text: "+ Создать группу"
                            highlighted: true
                            onClicked: openCreateGroupDialog()
                        }
                    }

                    // Панель фильтрации и поиска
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
                                id: groupSearchField
                                Layout.fillWidth: true
                                placeholderText: "Поиск по названию группы, залу, дню, тренеру..."
                                selectByMouse: true
                                onTextChanged: applyGroupFilters()
                            }

                            ComboBox {
                                id: groupDirCombo
                                Layout.preferredWidth: 165
                                model: ["Все"].concat(appController.availableDirections)
                                onActivated: applyGroupFilters()
                            }

                            ComboBox {
                                id: groupTrainerCombo
                                Layout.preferredWidth: 205
                                model: {
                                    var arr = ["Все тренеры"]
                                    for (var i = 0; i < appController.trainerChoices.length; ++i)
                                        arr.push(appController.trainerChoices[i].name)
                                    return arr
                                }
                                onActivated: applyGroupFilters()
                            }
                        }
                    }

                    // Список групп (QAbstractListModel: GroupListModel)
                    ListView {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        spacing: 10
                        model: appController.groupModel
                        ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }

                        delegate: Rectangle {
                            width: ListView.view.width - 8
                            height: 92
                            radius: 12
                            color: windowRoot.clrCard
                            border.color: windowRoot.clrBorder

                            RowLayout {
                                anchors.fill: parent
                                anchors.margins: 14
                                spacing: 14

                                Rectangle {
                                    width: 6
                                    Layout.fillHeight: true
                                    radius: 3
                                    color: model.direction === "Футбол" ? "#059669"
                                           : (model.direction === "Танцы" ? "#DB2777" : "#2563EB")
                                }

                                ColumnLayout {
                                    Layout.fillWidth: true
                                    spacing: 4
                                    RowLayout {
                                        spacing: 8
                                        Label { text: model.name; font.bold: true; font.pixelSize: 15; color: windowRoot.clrText }
                                        Rectangle {
                                            width: dirLbl.implicitWidth + 16; height: 22; radius: 11; color: windowRoot.clrPrimarySoft
                                            Label { id: dirLbl; anchors.centerIn: parent; text: model.direction; font.pixelSize: 11; font.bold: true; color: windowRoot.clrPrimary }
                                        }
                                    }
                                    Label {
                                        text: "Тренер: " + model.trainerName + "  •  Учеников: " + model.studentCount
                                        font.pixelSize: 12
                                        color: windowRoot.clrMuted
                                    }
                                    Label {
                                        text: "Расписание: " + model.scheduleSummary
                                        font.pixelSize: 12
                                        font.bold: true
                                        color: windowRoot.clrText
                                    }
                                }

                                Button {
                                    text: "Состав (" + model.studentCount + ")"
                                    onClicked: {
                                        rosterGroupId = model.groupId
                                        rosterGroupName = model.name
                                        rosterDialog.open()
                                    }
                                }
                                Button {
                                    text: "Изменить"
                                    onClicked: openEditGroupDialog({
                                        groupId: model.groupId,
                                        name: model.name,
                                        direction: model.direction,
                                        trainerId: model.trainerId,
                                        days: model.days,
                                        timeStart: model.timeStart,
                                        timeEnd: model.timeEnd,
                                        hall: model.hall
                                    })
                                }
                                Button {
                                    text: "Удалить"
                                    onClicked: appController.deleteGroup(model.groupId)
                                }
                            }
                        }
                    }
                }
            }

            // ============================================================
            // ВКЛАДКА 1: Тренеры и ученики (добавление / удаление)
            // ============================================================
            Item {
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 22
                    spacing: 14

                    RowLayout {
                        Layout.fillWidth: true
                        Label {
                            text: "Управление тренерами и учениками"
                            font.pixelSize: 22
                            font.bold: true
                            color: windowRoot.clrText
                            Layout.fillWidth: true
                        }
                        Button { text: "+ Добавить тренера"; onClicked: { trainerErrLabel.text = ""; addTrainerDialog.open() } }
                        Button { text: "+ Добавить ученика"; highlighted: true; onClicked: { studentErrLabel.text = ""; addStudentDialog.open() } }
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        spacing: 16

                        // Колонка тренеров
                        Rectangle {
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            radius: 12
                            color: windowRoot.clrCard
                            border.color: windowRoot.clrBorder

                            ColumnLayout {
                                anchors.fill: parent
                                anchors.margins: 14
                                spacing: 10

                                Label { text: "Тренеры школы"; font.bold: true; font.pixelSize: 16; color: windowRoot.clrText }

                                TextField {
                                    Layout.fillWidth: true
                                    placeholderText: "Поиск тренера по ФИО или направлению..."
                                    selectByMouse: true
                                    onTextChanged: appController.filterTrainers("Все", text)
                                }

                                ListView {
                                    Layout.fillWidth: true
                                    Layout.fillHeight: true
                                    clip: true
                                    spacing: 8
                                    model: appController.trainerModel
                                    ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }

                                    delegate: Rectangle {
                                        width: ListView.view.width - 8
                                        height: 68
                                        radius: 10
                                        color: "#F8FAFC"
                                        border.color: windowRoot.clrBorder

                                        RowLayout {
                                            anchors.fill: parent
                                            anchors.margins: 10
                                            spacing: 10

                                            ColumnLayout {
                                                Layout.fillWidth: true
                                                spacing: 2
                                                Label { text: model.fullName; font.bold: true; font.pixelSize: 13; color: windowRoot.clrText }
                                                Label { text: model.direction + " • " + model.extraInfo; font.pixelSize: 11; color: windowRoot.clrMuted }
                                                Label { text: "Логин: " + model.login + " • " + model.phone; font.pixelSize: 11; color: windowRoot.clrMuted }
                                            }

                                            Button {
                                                text: "Удалить"
                                                onClicked: appController.deleteTrainer(model.userId)
                                            }
                                        }
                                    }
                                }
                            }
                        }

                        // Колонка учеников
                        Rectangle {
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            radius: 12
                            color: windowRoot.clrCard
                            border.color: windowRoot.clrBorder

                            ColumnLayout {
                                anchors.fill: parent
                                anchors.margins: 14
                                spacing: 10

                                Label { text: "Ученики школы"; font.bold: true; font.pixelSize: 16; color: windowRoot.clrText }

                                RowLayout {
                                    Layout.fillWidth: true
                                    spacing: 8
                                    TextField {
                                        id: studSearchField
                                        Layout.fillWidth: true
                                        placeholderText: "Поиск ученика..."
                                        selectByMouse: true
                                        onTextChanged: appController.filterStudents(studDirFilter.currentText, text)
                                    }
                                    ComboBox {
                                        id: studDirFilter
                                        Layout.preferredWidth: 140
                                        model: ["Все"].concat(appController.availableDirections)
                                        onActivated: appController.filterStudents(currentText, studSearchField.text)
                                    }
                                }

                                ListView {
                                    Layout.fillWidth: true
                                    Layout.fillHeight: true
                                    clip: true
                                    spacing: 8
                                    model: appController.studentModel
                                    ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }

                                    delegate: Rectangle {
                                        width: ListView.view.width - 8
                                        height: 70
                                        radius: 10
                                        color: "#F8FAFC"
                                        border.color: windowRoot.clrBorder

                                        RowLayout {
                                            anchors.fill: parent
                                            anchors.margins: 10
                                            spacing: 10

                                            ColumnLayout {
                                                Layout.fillWidth: true
                                                spacing: 2
                                                Label { text: model.fullName + " (" + model.direction + ")"; font.bold: true; font.pixelSize: 13; color: windowRoot.clrText }
                                                Label { text: model.extraInfo + " • Прогресс: " + model.progressPercent + "%"; font.pixelSize: 11; color: windowRoot.clrPrimary }
                                                Label { text: "Логин: " + model.login + " • " + model.phone; font.pixelSize: 11; color: windowRoot.clrMuted }
                                            }

                                            Button {
                                                text: "Удалить"
                                                onClicked: appController.deleteStudent(model.userId)
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }

            // ============================================================
            // ВКЛАДКА 2: Общий журнал посещаемости (AttendanceTableModel)
            // ============================================================
            Item {
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 22
                    spacing: 14

                    Label { text: "Журнал посещаемости (поиск по ученику, группе, дате)"; font.pixelSize: 22; font.bold: true; color: windowRoot.clrText }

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
                                id: attSearchField
                                Layout.fillWidth: true
                                placeholderText: "Поиск по ученику, группе или примечанию..."
                                selectByMouse: true
                                onTextChanged: applyAttendanceFilters()
                            }
                            TextField {
                                id: attDateField
                                Layout.preferredWidth: 135
                                placeholderText: "Дата (ГГГГ-ММ-ДД)"
                                selectByMouse: true
                                onTextChanged: applyAttendanceFilters()
                            }
                            ComboBox {
                                id: attDirCombo
                                Layout.preferredWidth: 145
                                model: ["Все"].concat(appController.availableDirections)
                                onActivated: applyAttendanceFilters()
                            }
                            ComboBox {
                                id: attTrainerCombo
                                Layout.preferredWidth: 180
                                model: {
                                    var arr = ["Все тренеры"]
                                    for (var i = 0; i < appController.trainerChoices.length; ++i)
                                        arr.push(appController.trainerChoices[i].name)
                                    return arr
                                }
                                onActivated: applyAttendanceFilters()
                            }
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        radius: 12
                        color: windowRoot.clrCard
                        border.color: windowRoot.clrBorder

                        ColumnLayout {
                            anchors.fill: parent
                            spacing: 0

                            Rectangle {
                                Layout.fillWidth: true
                                height: 38
                                color: "#F8FAFC"
                                radius: 12
                                RowLayout {
                                    anchors.fill: parent
                                    anchors.leftMargin: 14
                                    anchors.rightMargin: 14
                                    Label { text: "Дата"; font.bold: true; font.pixelSize: 12; color: windowRoot.clrMuted; Layout.preferredWidth: 95 }
                                    Label { text: "Ученик"; font.bold: true; font.pixelSize: 12; color: windowRoot.clrMuted; Layout.preferredWidth: 170 }
                                    Label { text: "Группа"; font.bold: true; font.pixelSize: 12; color: windowRoot.clrMuted; Layout.preferredWidth: 165 }
                                    Label { text: "Направление"; font.bold: true; font.pixelSize: 12; color: windowRoot.clrMuted; Layout.preferredWidth: 95 }
                                    Label { text: "Статус"; font.bold: true; font.pixelSize: 12; color: windowRoot.clrMuted; Layout.preferredWidth: 125 }
                                    Label { text: "Оценка / Комментарий"; font.bold: true; font.pixelSize: 12; color: windowRoot.clrMuted; Layout.fillWidth: true }
                                }
                            }

                            ListView {
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                                clip: true
                                model: appController.attendanceModel
                                ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }

                                delegate: Rectangle {
                                    width: ListView.view.width
                                    height: 44
                                    color: index % 2 === 0 ? "#FFFFFF" : "#F8FAFC"

                                    RowLayout {
                                        anchors.fill: parent
                                        anchors.leftMargin: 14
                                        anchors.rightMargin: 14
                                        Label { text: model.date; font.pixelSize: 12; color: windowRoot.clrText; Layout.preferredWidth: 95 }
                                        Label { text: model.studentName; font.bold: true; font.pixelSize: 12; color: windowRoot.clrText; Layout.preferredWidth: 170; elide: Text.ElideRight }
                                        Label { text: model.groupName; font.pixelSize: 12; color: windowRoot.clrText; Layout.preferredWidth: 165; elide: Text.ElideRight }
                                        Label { text: model.direction; font.pixelSize: 12; color: windowRoot.clrMuted; Layout.preferredWidth: 95 }
                                        Rectangle {
                                            Layout.preferredWidth: 115
                                            height: 24
                                            radius: 12
                                            color: windowRoot.statusSoftColor(model.statusCode)
                                            Label {
                                                anchors.centerIn: parent
                                                text: model.statusDisplay
                                                font.pixelSize: 11
                                                font.bold: true
                                                color: windowRoot.statusColor(model.statusCode)
                                            }
                                        }
                                        Label {
                                            text: "★" + model.skillScore + "  " + model.note
                                            font.pixelSize: 12
                                            color: windowRoot.clrMuted
                                            Layout.fillWidth: true
                                            elide: Text.ElideRight
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }

            // ============================================================
            // ВКЛАДКА 3: Отчёты и экспорт/импорт
            // ============================================================
            Item {
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 22
                    spacing: 14
                    Label { text: "Аналитика, отчёты и импорт/экспорт данных"; font.pixelSize: 22; font.bold: true; color: windowRoot.clrText }
                    ReportPanel {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        windowRoot: adminView.windowRoot
                        allowImport: true
                    }
                }
            }
        }
    }

    // ==================== Диалог создания/редактирования группы ====================
    Dialog {
        id: groupDialog
        title: editGroupId > 0 ? "Редактирование группы" : "Создание новой группы"
        modal: true
        anchors.centerIn: parent
        width: 500
        standardButtons: Dialog.Cancel

        ColumnLayout {
            width: parent.width
            spacing: 10

            Label { text: "Название группы:"; font.bold: true; font.pixelSize: 12 }
            TextField { id: grpNameField; Layout.fillWidth: true; placeholderText: "Например: Футбол Юниор-2"; selectByMouse: true }

            RowLayout {
                Layout.fillWidth: true
                spacing: 10
                ColumnLayout {
                    Layout.fillWidth: true
                    Label { text: "Направление:"; font.bold: true; font.pixelSize: 12 }
                    ComboBox { id: grpDirCombo; Layout.fillWidth: true; model: appController.availableDirections }
                }
                ColumnLayout {
                    Layout.fillWidth: true
                    Label { text: "Тренер:"; font.bold: true; font.pixelSize: 12 }
                    ComboBox {
                        id: grpTrainerCombo
                        Layout.fillWidth: true
                        textRole: "name"
                        model: appController.trainerChoices
                    }
                }
            }

            Label { text: "Дни недели:"; font.bold: true; font.pixelSize: 12 }
            RowLayout {
                Layout.fillWidth: true
                spacing: 6
                Repeater {
                    model: ["Пн", "Вт", "Ср", "Чт", "Пт", "Сб", "Вс"]
                    delegate: Button {
                        text: modelData
                        checkable: true
                        checked: adminView.selectedDays.indexOf(modelData) >= 0
                        Layout.fillWidth: true
                        onClicked: {
                            var copy = adminView.selectedDays.slice()
                            var idx = copy.indexOf(modelData)
                            if (idx >= 0) copy.splice(idx, 1)
                            else copy.push(modelData)
                            adminView.selectedDays = copy
                        }
                    }
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 10
                ColumnLayout {
                    Layout.fillWidth: true
                    Label { text: "Начало (ЧЧ:ММ):"; font.bold: true; font.pixelSize: 12 }
                    TextField { id: grpStartField; Layout.fillWidth: true; text: "16:00"; selectByMouse: true }
                }
                ColumnLayout {
                    Layout.fillWidth: true
                    Label { text: "Окончание (ЧЧ:ММ):"; font.bold: true; font.pixelSize: 12 }
                    TextField { id: grpEndField; Layout.fillWidth: true; text: "17:30"; selectByMouse: true }
                }
                ColumnLayout {
                    Layout.fillWidth: true
                    Label { text: "Зал / площадка:"; font.bold: true; font.pixelSize: 12 }
                    TextField { id: grpHallField; Layout.fillWidth: true; text: "Манеж №1"; selectByMouse: true }
                }
            }

            Label {
                visible: adminView.groupDialogError.length > 0
                text: adminView.groupDialogError
                color: windowRoot.clrDanger
                wrapMode: Text.WordWrap
                font.bold: true
                font.pixelSize: 12
                Layout.fillWidth: true
            }

            Button {
                text: "Проверить конфликты и сохранить"
                highlighted: true
                Layout.fillWidth: true
                onClicked: {
                    var tid = grpTrainerCombo.currentIndex >= 0 && appController.trainerChoices.length > 0
                              ? appController.trainerChoices[grpTrainerCombo.currentIndex].id
                              : 0
                    var res = appController.saveGroup(editGroupId,
                                                      grpNameField.text,
                                                      grpDirCombo.currentText,
                                                      tid,
                                                      adminView.selectedDays,
                                                      grpStartField.text,
                                                      grpEndField.text,
                                                      grpHallField.text)
                    if (res.ok) {
                        groupDialog.close()
                    } else {
                        adminView.groupDialogError = res.message
                    }
                }
            }
        }
    }

    // ==================== Диалог состава учеников группы ====================
    Dialog {
        id: rosterDialog
        title: "Состав группы: " + adminView.rosterGroupName
        modal: true
        anchors.centerIn: parent
        width: 440
        height: 440
        standardButtons: Dialog.Close

        ListView {
            anchors.fill: parent
            clip: true
            spacing: 6
            model: appController.studentModel
            ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }

            delegate: Rectangle {
                width: ListView.view.width - 8
                height: 44
                radius: 8
                color: "#F8FAFC"
                border.color: windowRoot.clrBorder

                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 10
                    anchors.rightMargin: 10
                    CheckBox {
                        id: memberChk
                        text: model.fullName + " (" + model.direction + ")"
                        checked: appController.isStudentInGroup(adminView.rosterGroupId, model.userId)
                        onToggled: appController.toggleStudentInGroup(adminView.rosterGroupId, model.userId)
                    }
                }
            }
        }
    }

    // ==================== Диалог добавления тренера ====================
    Dialog {
        id: addTrainerDialog
        title: "Новый тренер"
        modal: true
        anchors.centerIn: parent
        width: 440
        standardButtons: Dialog.Cancel

        ColumnLayout {
            width: parent.width
            spacing: 8
            TextField { id: trName; Layout.fillWidth: true; placeholderText: "ФИО тренера"; selectByMouse: true }
            RowLayout {
                Layout.fillWidth: true
                TextField { id: trLogin; Layout.fillWidth: true; placeholderText: "Логин (напр. trainer4)"; selectByMouse: true }
                TextField { id: trPass; Layout.fillWidth: true; placeholderText: "Пароль"; text: "1234"; selectByMouse: true }
            }
            RowLayout {
                Layout.fillWidth: true
                ComboBox { id: trDir; Layout.fillWidth: true; model: appController.availableDirections }
                SpinBox { id: trExp; from: 0; to: 50; value: 5 }
            }
            TextField { id: trQual; Layout.fillWidth: true; placeholderText: "Квалификация"; text: "Тренер I категории"; selectByMouse: true }
            TextField { id: trPhone; Layout.fillWidth: true; placeholderText: "Телефон"; text: "+7 (913) 555-00-00"; selectByMouse: true }
            Label { id: trainerErrLabel; color: windowRoot.clrDanger; wrapMode: Text.WordWrap; Layout.fillWidth: true }
            Button {
                text: "Добавить тренера"
                highlighted: true
                Layout.fillWidth: true
                onClicked: {
                    var res = appController.addTrainer(trLogin.text, trPass.text, trName.text, trDir.currentText, trExp.value, trQual.text, trPhone.text)
                    if (res.ok) {
                        trName.text = ""; trLogin.text = ""
                        addTrainerDialog.close()
                    } else {
                        trainerErrLabel.text = res.message
                    }
                }
            }
        }
    }

    // ==================== Диалог добавления ученика ====================
    Dialog {
        id: addStudentDialog
        title: "Новый ученик"
        modal: true
        anchors.centerIn: parent
        width: 440
        standardButtons: Dialog.Cancel

        ColumnLayout {
            width: parent.width
            spacing: 8
            TextField { id: stName; Layout.fillWidth: true; placeholderText: "ФИО ученика"; selectByMouse: true }
            RowLayout {
                Layout.fillWidth: true
                TextField { id: stLogin; Layout.fillWidth: true; placeholderText: "Логин (напр. student7)"; selectByMouse: true }
                TextField { id: stPass; Layout.fillWidth: true; placeholderText: "Пароль"; text: "1234"; selectByMouse: true }
            }
            RowLayout {
                Layout.fillWidth: true
                ComboBox { id: stDir; Layout.fillWidth: true; model: appController.availableDirections }
                SpinBox { id: stAge; from: 6; to: 50; value: 14 }
            }
            TextField { id: stPhone; Layout.fillWidth: true; placeholderText: "Телефон"; text: "+7 (913) 555-00-00"; selectByMouse: true }
            Label { id: studentErrLabel; color: windowRoot.clrDanger; wrapMode: Text.WordWrap; Layout.fillWidth: true }
            Button {
                text: "Добавить ученика"
                highlighted: true
                Layout.fillWidth: true
                onClicked: {
                    var res = appController.addStudent(stLogin.text, stPass.text, stName.text, stDir.currentText, stAge.value, stPhone.text)
                    if (res.ok) {
                        stName.text = ""; stLogin.text = ""
                        addStudentDialog.close()
                    } else {
                        studentErrLabel.text = res.message
                    }
                }
            }
        }
    }
}
