
import QtQuick
import QtQuick.Window

Window {
    id: islandWindow

    width: 440
    height: 150

    x: (Screen.width - width) / 2
    y: Screen.virtualY + 8

    visible: true
    color: "transparent"

    flags: Qt.FramelessWindowHint
           | Qt.WindowStaysOnTopHint
           | Qt.Tool

    property bool expanded: false

    Rectangle {
        id: island

        anchors.top: parent.top
        anchors.horizontalCenter: parent.horizontalCenter

        width: islandWindow.expanded ? 430 : 320
        height: islandWindow.expanded ? 145 : 34

        
        radius: height / 2

        gradient: Gradient {
            GradientStop {
                position: 0.0
                color: "#E018191D"
            }

            GradientStop {
                position: 1.0
                color: "#C8101115"
            }
        }

        border.color: "#45FFFFFF"
        border.width: 1

        Behavior on width {
            NumberAnimation {
                duration: 350
                easing.type: Easing.OutCubic
            }
        }

        Behavior on height {
            NumberAnimation {
                duration: 350
                easing.type: Easing.OutCubic
            }
        }

        Rectangle {
            width: parent.width - 50
            height: 1

            anchors.top: parent.top
            anchors.horizontalCenter: parent.horizontalCenter

            color: "#30FFFFFF"
            radius: 1
        }

        Column {
            anchors.centerIn: parent
            spacing: 8

            Text {
                anchors.horizontalCenter: parent.horizontalCenter

                text: islandWindow.expanded
                      ? "DYNAMIC ISLAND"
                      : "DI"

                color: "#FFFFFF"
                font.pixelSize: 13
                font.bold: true
            }

            Text {
                visible: islandWindow.expanded

                anchors.horizontalCenter: parent.horizontalCenter

                text: "Sua central de atividades"

                color: "#A0A1A8"
                font.pixelSize: 12
            }
        }

        TapHandler {
            acceptedButtons: Qt.LeftButton

            onTapped: {
                islandWindow.expanded = !islandWindow.expanded
            }
        }

        DragHandler {
            target: null
            acceptedButtons: Qt.LeftButton

            onActiveChanged: {
                if (active) {
                    islandWindow.startSystemMove()
                }
            }
        }
    }
}
