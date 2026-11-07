
import QtQuick

Item {
    id: root

    property bool opened: false
    property var manager: null

    signal shortcutAdded()

    visible: opened

    width: 430
    height: 190

    Rectangle {
        anchors.fill: parent

        radius: 25

        color: "#111214"

        border.width: 1
        border.color: "#38393d"

        gradient: Gradient {
            GradientStop {
                position: 0.0
                color: "#242528"
            }

            GradientStop {
                position: 0.45
                color: "#151619"
            }

            GradientStop {
                position: 1.0
                color: "#090a0c"
            }
        }
    }

    Column {
        anchors.fill: parent
        anchors.margins: 20

        spacing: 10

        Text {
            text: "Adicionar atalho"

            color: "#ffffff"

            font.pixelSize: 16
            font.bold: true
        }

        TextInput {
            id: nameInput

            width: parent.width
            height: 32

            color: "#ffffff"
            font.pixelSize: 12

            verticalAlignment: TextInput.AlignVCenter

            clip: true

            Text {
                anchors.fill: parent

                text: "Nome do atalho"
                color: "#77797d"

                font.pixelSize: 12

                verticalAlignment: Text.AlignVCenter

                visible: nameInput.text.length === 0
                         && !nameInput.activeFocus
            }

            Rectangle {
                anchors.bottom: parent.bottom

                width: parent.width
                height: 1

                color: "#45464b"
            }
        }

        TextInput {
            id: targetInput

            width: parent.width
            height: 32

            color: "#ffffff"
            font.pixelSize: 12

            verticalAlignment: TextInput.AlignVCenter

            clip: true

            Text {
                anchors.fill: parent

                text: "Endereço do site"
                color: "#77797d"

                font.pixelSize: 12

                verticalAlignment: Text.AlignVCenter

                visible: targetInput.text.length === 0
                         && !targetInput.activeFocus
            }

            Rectangle {
                anchors.bottom: parent.bottom

                width: parent.width
                height: 1

                color: "#45464b"
            }

            onAccepted: addButtonMouseArea.clicked(null)
        }

        Text {
            id: errorText

            width: parent.width
            height: 14

            text: ""

            color: "#ff7777"
            font.pixelSize: 10

            visible: text.length > 0
        }

        Row {
            width: parent.width
            height: 32

            spacing: 10

            Rectangle {
                width: (parent.width - 10) / 2
                height: 32

                radius: 9

                color: "#eeeeee"

                Text {
                    anchors.centerIn: parent

                    text: "Adicionar"

                    color: "#111214"

                    font.pixelSize: 11
                    font.bold: true
                }

                MouseArea {
                    id: addButtonMouseArea

                    anchors.fill: parent

                    cursorShape: Qt.PointingHandCursor

                    onClicked: {
                        const name = nameInput.text.trim()
                        const target = targetInput.text.trim()

                        if (name.length === 0 || target.length === 0) {
                            errorText.text = "Preencha os dois campos."
                            return
                        }

                        if (!root.manager) {
                            errorText.text = "Gerenciador indisponível."
                            return
                        }

                        const added = root.manager.addShortcut(
                            name,
                            "website",
                            target,
                            "◆"
                        )

                        if (!added) {
                            errorText.text = "Não foi possível adicionar."
                            return
                        }

                        nameInput.text = ""
                        targetInput.text = ""
                        errorText.text = ""

                        root.opened = false
                        root.shortcutAdded()
                    }
                }
            }

            Rectangle {
                width: (parent.width - 10) / 2
                height: 32

                radius: 9

                color: "#292a2f"

                border.width: 1
                border.color: "#45464b"

                Text {
                    anchors.centerIn: parent

                    text: "Cancelar"

                    color: "#dddddd"

                    font.pixelSize: 11
                }

                MouseArea {
                    anchors.fill: parent

                    cursorShape: Qt.PointingHandCursor

                    onClicked: {
                        nameInput.text = ""
                        targetInput.text = ""
                        errorText.text = ""

                        root.opened = false
                    }
                }
            }
        }
    }
}
