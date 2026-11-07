import QtQuick
import QtQuick.Window

Window {
    id: islandWindow

    width: 450
    height: 600

    x: (Screen.width - width) / 2
    y: Screen.virtualY + 8

    visible: true
    color: "transparent"

    flags: Qt.FramelessWindowHint |
           Qt.WindowStaysOnTopHint |
           Qt.Tool

    property bool expanded: false
    property bool suppressIslandTap: false

    readonly property bool musicPlaying:
        musicController.playbackStatus === "Playing"

    function formatTime(seconds) {
        const value = Math.max(0, Math.floor(seconds))
        const minutes = Math.floor(value / 60)
        const remaining = value % 60

        return minutes + ":" + remaining.toString().padStart(2, "0")
    }

    function releaseIslandTap() {
    Qt.callLater(function() {
        islandWindow.suppressIslandTap = false
        })
    }

    Rectangle {
        id: island

        width: islandWindow.expanded ? 430 : 280

        height: islandWindow.expanded
                ? (islandWindow.musicPlaying ? 235 : 125)
                : 38

        anchors.horizontalCenter: parent.horizontalCenter
        y: 4

        radius: islandWindow.expanded ? 25 : 22

        color: "#111214"

        border.width: 1
        border.color: "#38393d"

        clip: true

        Behavior on width {
            NumberAnimation {
                duration: 280
                easing.type: Easing.OutCubic
            }
        }

        Behavior on height {
            NumberAnimation {
                duration: 280
                easing.type: Easing.OutCubic
            }
        }

        Behavior on radius {
            NumberAnimation {
                duration: 280
                easing.type: Easing.OutCubic
            }
        }

        // Background gradient
        Rectangle {
            anchors.fill: parent
            radius: parent.radius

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

        // Top reflection
        Rectangle {
            width: parent.width - 30
            height: 1

            anchors.top: parent.top
            anchors.horizontalCenter: parent.horizontalCenter

            color: "#65ffffff"
            opacity: 0.35
        }

        // Window dragging
        DragHandler {
            id: dragHandler

            target: null

            onActiveChanged: {
                if (active)
                    islandWindow.startSystemMove()
            }
        }

        // Compact content
        Item {
            id: compactContent

            anchors.fill: parent

            visible: !islandWindow.expanded

            // Audio waveform
            Row {
                anchors.left: parent.left
                anchors.leftMargin: 18
                anchors.verticalCenter: parent.verticalCenter

                spacing: 4

                Repeater {
                    model: 5

                    delegate: Item {
                        id: waveContainer

                        width: 4
                        height: 24

                        property int barIndex: index

                        Rectangle {
                            width: 4
                            height: 5

                            anchors.centerIn: parent

                            radius: 2

                            color: islandWindow.musicPlaying
                                   ? "#eeeeee"
                                   : "#777777"

                            SequentialAnimation on height {
                                running: islandWindow.musicPlaying
                                loops: Animation.Infinite

                                NumberAnimation {
                                    to: 19 - (waveContainer.barIndex % 3) * 3
                                    duration: 220 + waveContainer.barIndex * 65
                                    easing.type: Easing.InOutSine
                                }

                                NumberAnimation {
                                    to: 4 + (waveContainer.barIndex % 2) * 2
                                    duration: 260 + waveContainer.barIndex * 45
                                    easing.type: Easing.InOutSine
                                }
                            }

                            Behavior on height {
                                NumberAnimation {
                                    duration: 180
                                    easing.type: Easing.OutCubic
                                }
                            }
                        }
                    }
                }
            }

            // Compact shortcuts
            Row {
                anchors.right: parent.right
                anchors.rightMargin: 12
                anchors.verticalCenter: parent.verticalCenter

                spacing: 6

                Repeater {
                    model: Math.min(shortcutModel.count, 2)

                    delegate: ShortcutButton {
                        width: 30
                        height: 30

                        label: shortcutModel.get(index).name
                        icon: shortcutModel.get(index).icon

                        onInteractionStarted: {
                            islandWindow.suppressIslandTap = true
                        }

                        onClicked: {
                            // Shortcut opening will be implemented later.
                            islandWindow.releaseIslandTap()
                            shortcutManager.openShortcut(index)
                        }
                    }
                }

                // Add shortcut
                ShortcutButton {
                    width: 30
                    height: 30

                    visible: shortcutModel.count < 2

                    label: "Adicionar atalho"
                    icon: "+"

                    onInteractionStarted: {
                        islandWindow.suppressIslandTap = true
                    }

                    onClicked: {
                        islandWindow.expanded = true
                        shortcutPopup.opened = true

                        islandWindow.releaseIslandTap()
                    }
                }
            }
        }

        // Expanded content
        Column {
            id: expandedContent

            anchors.fill: parent
            anchors.margins: 15

            spacing: 8

            visible: islandWindow.expanded

            // Music player
            Column {
                id: musicPlayer

                width: parent.width

                spacing: 8

                visible: islandWindow.musicPlaying

                // Album artwork and track information
                Row {
                    width: parent.width
                    height: 60

                    spacing: 13

                    Rectangle {
                        width: 60
                        height: 60

                        radius: 12
                        color: "#25262a"

                        clip: true

                        Image {
                            anchors.fill: parent

                            source: musicController.artUrl

                            visible: musicController.artUrl.length > 0

                            fillMode: Image.PreserveAspectCrop
                            asynchronous: true
                        }

                        Text {
                            anchors.centerIn: parent

                            text: "♫"

                            color: "#ffffff"
                            font.pixelSize: 27

                            visible: musicController.artUrl.length === 0
                        }
                    }

                    Column {
                        width: parent.width - 73

                        anchors.verticalCenter: parent.verticalCenter

                        spacing: 5

                        Text {
                            width: parent.width

                            text: musicController.title.length > 0
                                  ? musicController.title
                                  : "Reproduzindo áudio"

                            color: "#ffffff"

                            font.pixelSize: 14
                            font.bold: true

                            elide: Text.ElideRight
                        }

                        Text {
                            width: parent.width

                            text: musicController.artist.length > 0
                                  ? musicController.artist
                                  : "Artista desconhecido"

                            color: "#999a9e"

                            font.pixelSize: 11

                            elide: Text.ElideRight
                        }
                    }
                }

                // Playback controls
                Row {
                    width: parent.width
                    height: 25

                    spacing: 22

                    Item {
                        width: 25
                        height: 25

                        Text {
                            anchors.centerIn: parent

                            text: "◀"

                            color: musicController.canGoPrevious
                                   ? "#dddddd"
                                   : "#55565a"

                            font.pixelSize: 13
                        }

                        MouseArea {
                            anchors.fill: parent

                            enabled: musicController.canGoPrevious

                            onClicked: musicController.previous()
                        }
                    }

                    Item {
                        width: 28
                        height: 25

                        Text {
                            anchors.centerIn: parent

                            text: musicController.playbackStatus === "Playing"
                                  ? "Ⅱ"
                                  : "▶"

                            color: "#ffffff"

                            font.pixelSize: 17
                            font.bold: true
                        }

                        MouseArea {
                            anchors.fill: parent

                            enabled: musicController.hasPlayer

                            onClicked: musicController.togglePlayback()
                        }
                    }

                    Item {
                        width: 25
                        height: 25

                        Text {
                            anchors.centerIn: parent

                            text: "▶|"

                            color: musicController.canGoNext
                                   ? "#dddddd"
                                   : "#55565a"

                            font.pixelSize: 13
                        }

                        MouseArea {
                            anchors.fill: parent

                            enabled: musicController.canGoNext

                            onClicked: musicController.next()
                        }
                    }

                    Text {
                        text: musicController.playbackStatus

                        color: "#77797d"

                        font.pixelSize: 10

                        height: 25

                        verticalAlignment: Text.AlignVCenter
                    }
                }

                // Playback progress
                Row {
                    width: parent.width
                    height: 12

                    spacing: 8

                    Text {
                        text: formatTime(musicController.position)

                        color: "#888888"
                        font.pixelSize: 9

                        height: 12

                        verticalAlignment: Text.AlignVCenter
                    }

                    Rectangle {
                        id: progressBar

                        width: parent.width - 85
                        height: 3

                        radius: 3
                        color: "#393a3e"

                        y: (parent.height - height) / 2

                        Rectangle {
                            width: musicController.duration > 0
                                   ? progressBar.width *
                                     Math.max(
                                         0,
                                         Math.min(
                                             1,
                                             musicController.position /
                                             musicController.duration
                                         )
                                     )
                                   : 0

                            height: parent.height

                            radius: 3
                            color: "#eeeeee"
                        }

                        MouseArea {
                            anchors.fill: parent

                            enabled: musicController.canSeek

                            onClicked: function(mouse) {
                                if (musicController.duration > 0) {
                                    const percentage = Math.max(
                                        0,
                                        Math.min(1, mouse.x / width)
                                    )

                                    musicController.seek(
                                        percentage * musicController.duration
                                    )
                                }
                            }
                        }
                    }

                    Text {
                        text: formatTime(musicController.duration)

                        color: "#888888"
                        font.pixelSize: 9

                        height: 12

                        verticalAlignment: Text.AlignVCenter
                    }
                }
            }

            // Expanded shortcuts
            Row {
                width: parent.width

                spacing: 8

                Repeater {
                    model: shortcutModel

                    delegate: ShortcutButton {
                        width: 36
                        height: 36

                        label: shortcutModel.get(index).name
                        icon: shortcutModel.get(index).icon

                        onInteractionStarted: {
                            islandWindow.suppressIslandTap = true
                        }

                        onClicked: {
                            // Shortcut opening will be implemented later.
                            islandWindow.releaseIslandTap()
                        }
                    }
                }

                // Add shortcut
                ShortcutButton {
                    width: 36
                    height: 36

                    label: "Adicionar atalho"
                    icon: "+"

                    onInteractionStarted: {
                        islandWindow.suppressIslandTap = true
                    }

                    onClicked: {
                        shortcutPopup.opened = true

                        islandWindow.releaseIslandTap()
                    }
                }
            }

            // Close button
            Item {
                width: 20
                height: 20

                anchors.right: parent.right

                Text {
                    anchors.centerIn: parent

                    text: "×"

                    color: "#888888"
                    font.pixelSize: 20
                }

                MouseArea {
                    anchors.fill: parent

                    onPressed: {
                        islandWindow.suppressIslandTap = true
                    }

                    onClicked: {
                        islandWindow.expanded = false
                        islandWindow.releaseIslandTap()
                    }
                }
            }
        }

        // Toggle expansion and collapse
        TapHandler {
            id: islandTapHandler

            onTapped: {
                if (islandWindow.suppressIslandTap)
                    return

                islandWindow.expanded = !islandWindow.expanded
            }
        }
    }

    // Shortcut popup
    ShortcutPopup {
        id: shortcutPopup

        manager: shortcutManager

        x: (islandWindow.width - width) / 2
        y: island.y + island.height + 12
    }
}
