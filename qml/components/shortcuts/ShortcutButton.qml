
import QtQuick

Item {
    id: root

    property string label: ""
    property string icon: "◆"

    signal clicked()
    signal interactionStarted()

    width: 30
    height: 30

    Text {
        anchors.centerIn: parent

        text: root.icon
        color: mouseArea.containsMouse ? "#FFFFFF" : "#B8B8BD"

        font.pixelSize: 19
        font.weight: Font.Medium

        Behavior on color {
            ColorAnimation {
                duration: 150
            }
        }
    }

    MouseArea {
        id: mouseArea

        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor

        onPressed: root.interactionStarted()
        onClicked: root.clicked()
    }
}
