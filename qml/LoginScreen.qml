import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: loginPage
    required property var windowRoot

    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0.0; color: "#EFF6FF" }
            GradientStop { position: 1.0; color: "#E2E8F0" }
        }
    }

    RowLayout {
        anchors.centerIn: parent
        width: Math.min(parent.width - 80, 980)
        height: Math.min(parent.height - 80, 620)
        spacing: 24

        // Левая информационная панель
        Rectangle {
            Layout.fillHeight: true
            Layout.preferredWidth: 400
            radius: 18
            gradient: Gradient {
                GradientStop { position: 0.0; color: "#1E3A8A" }
                GradientStop { position: 1.0; color: "#2563EB" }
            }

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 32
                spacing: 16

                Rectangle {
                    width: 56
                    height: 56
                    radius: 14
                    color: "#3B82F6"
                    Label {
                        anchors.centerIn: parent
                        text: "СШ"
                        color: "#FFFFFF"
                        font.bold: true
                        font.pixelSize: 22
                    }
                }

                Label {
                    text: "Учет занятий\nспортивной школы"
                    color: "#FFFFFF"
                    font.pixelSize: 28
                    font.bold: true
                    lineHeight: 1.15
                }

                Label {
                    text: "Единая система для управления группами по направлениям (футбол, танцы, плавание), расписанием с проверкой конфликтов, посещаемостью и прогрессом учеников."
                    color: "#DBEAFE"
                    font.pixelSize: 14
                    wrapMode: Text.WordWrap
                    Layout.fillWidth: true
                }

                Rectangle {
                    Layout.fillWidth: true
                    height: 1
                    color: "#60A5FA"
                    opacity: 0.4
                }

                ColumnLayout {
                    spacing: 10
                    Layout.fillWidth: true

                    Repeater {
                        model: [
                            { role: "Администратор", desc: "Группы, тренеры, ученики, проверка конфликтов зала и времени" },
                            { role: "Тренер", desc: "Расписание своих групп, журнал посещаемости (Observer), отчёты" },
                            { role: "Ученик", desc: "Личное расписание, прогресс по алгоритмам Strategy, история" }
                        ]
                        delegate: RowLayout {
                            Layout.fillWidth: true
                            spacing: 10
                            Rectangle {
                                width: 8; height: 8; radius: 4
                                color: "#34D399"
                                Layout.alignment: Qt.AlignTop
                                Layout.topMargin: 6
                            }
                            ColumnLayout {
                                spacing: 2
                                Layout.fillWidth: true
                                Label {
                                    text: modelData.role
                                    color: "#FFFFFF"
                                    font.bold: true
                                    font.pixelSize: 13
                                }
                                Label {
                                    text: modelData.desc
                                    color: "#BFDBFE"
                                    font.pixelSize: 12
                                    wrapMode: Text.WordWrap
                                    Layout.fillWidth: true
                                }
                            }
                        }
                    }
                }

                Item { Layout.fillHeight: true }

                Label {
                    text: "СибГУТИ • Группа ИП-415 • Вариант 28"
                    color: "#93C5FD"
                    font.pixelSize: 12
                }
            }
        }

        // Правая карточка авторизации + быстрый вход по ролям
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 18
            color: "#FFFFFF"
            border.color: windowRoot.clrBorder
            border.width: 1

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 30
                spacing: 14

                Label {
                    text: "Вход в систему"
                    font.pixelSize: 22
                    font.bold: true
                    color: windowRoot.clrText
                }

                Label {
                    text: "Введите логин и пароль или выберите учётную запись для быстрого входа:"
                    font.pixelSize: 13
                    color: windowRoot.clrMuted
                    wrapMode: Text.WordWrap
                    Layout.fillWidth: true
                }

                GridLayout {
                    columns: 2
                    columnSpacing: 12
                    rowSpacing: 10
                    Layout.fillWidth: true

                    Label { text: "Логин:"; font.pixelSize: 13; color: windowRoot.clrText }
                    TextField {
                        id: loginField
                        Layout.fillWidth: true
                        placeholderText: "Например: admin, trainer1, student1"
                        text: "admin"
                        selectByMouse: true
                        onAccepted: appController.login(loginField.text, passwordField.text)
                    }

                    Label { text: "Пароль:"; font.pixelSize: 13; color: windowRoot.clrText }
                    TextField {
                        id: passwordField
                        Layout.fillWidth: true
                        placeholderText: "Введите пароль"
                        text: "admin"
                        echoMode: TextInput.Password
                        selectByMouse: true
                        onAccepted: appController.login(loginField.text, passwordField.text)
                    }
                }

                Button {
                    id: loginBtn
                    text: "Войти в рабочий кабинет"
                    Layout.fillWidth: true
                    Layout.preferredHeight: 42
                    contentItem: Label {
                        text: loginBtn.text
                        color: "#FFFFFF"
                        font.bold: true
                        font.pixelSize: 14
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
                    background: Rectangle {
                        radius: 10
                        color: loginBtn.down ? windowRoot.clrPrimaryDark : (loginBtn.hovered ? "#2563EB" : windowRoot.clrPrimary)
                    }
                    onClicked: appController.login(loginField.text, passwordField.text)
                }

                Rectangle {
                    Layout.fillWidth: true
                    height: 1
                    color: windowRoot.clrBorder
                }

                Label {
                    text: "Доступные профили пользователей (быстрое заполнение и вход):"
                    font.pixelSize: 12
                    font.bold: true
                    color: windowRoot.clrMuted
                }

                ListView {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    spacing: 6
                    model: appController.demoAccounts
                    ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }

                    delegate: Rectangle {
                        width: ListView.view.width - 8
                        height: 46
                        radius: 8
                        color: accMouse.containsMouse ? "#F8FAFC" : "#FFFFFF"
                        border.color: accMouse.containsMouse ? windowRoot.clrPrimary : windowRoot.clrBorder

                        RowLayout {
                            anchors.fill: parent
                            anchors.leftMargin: 12
                            anchors.rightMargin: 12
                            spacing: 10

                            Rectangle {
                                width: 98
                                height: 24
                                radius: 12
                                color: modelData.role === "admin"
                                       ? "#DBEAFE"
                                       : (modelData.role === "trainer" ? "#FEF3C7" : "#D1FAE5")
                                Label {
                                    anchors.centerIn: parent
                                    text: modelData.roleDisplay
                                    font.pixelSize: 11
                                    font.bold: true
                                    color: modelData.role === "admin"
                                           ? "#1E40AF"
                                           : (modelData.role === "trainer" ? "#92400E" : "#065F46")
                                }
                            }

                            ColumnLayout {
                                Layout.fillWidth: true
                                spacing: 1
                                Label {
                                    text: modelData.fullName
                                    font.pixelSize: 13
                                    font.bold: true
                                    color: windowRoot.clrText
                                    elide: Text.ElideRight
                                    Layout.fillWidth: true
                                }
                                Label {
                                    text: modelData.direction + " • логин: " + modelData.login
                                    font.pixelSize: 11
                                    color: windowRoot.clrMuted
                                }
                            }

                            Label {
                                text: "Войти →"
                                font.pixelSize: 12
                                font.bold: true
                                color: windowRoot.clrPrimary
                            }
                        }

                        MouseArea {
                            id: accMouse
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: {
                                loginField.text = modelData.login
                                passwordField.text = modelData.password
                                appController.login(modelData.login, modelData.password)
                            }
                        }
                    }
                }
            }
        }
    }
}
