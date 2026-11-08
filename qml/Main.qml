
import QtQuick
import QtQuick.Window

Window {
    id: islandWindow

    width: Screen.width
    height: Screen.height

    x: Screen.virtualX
    y: Screen.virtualY

    visible: false
    color: "transparent"

    flags: Qt.FramelessWindowHint |
           Qt.WindowStaysOnTopHint |
           Qt.Tool

    property bool expanded: false

    readonly property bool musicPlaying:
        musicController.playbackStatus === "Playing"

    function formatTime(seconds) {
        const value = Math.max(0, Math.floor(seconds))
        const minutes = Math.floor(value / 60)
        const remaining = value % 60

        return minutes + ":" + remaining.toString().padStart(2, "0")
    }

    function updateInputRegion() {
        if (typeof layerShellController === "undefined")
            return

        if (!islandWindow.visible)
            return

        layerShellController.updateInputRegion(
            island.x,
            island.y,
            island.width,
            island.height,
            shortcutPopup.x,
            shortcutPopup.y,
            shortcutPopup.width,
            shortcutPopup.height,
            shortcutPopup.opened
        )
    }

    Component.onCompleted: {
        Qt.callLater(updateInputRegion)
    }

    Rectangle {
        id: island

        width: islandWindow.expanded ? 430 : 280

        height: islandWindow.expanded
                ? (islandWindow.musicPlaying ? 285 : 170)
                : 38

        property real centerX: islandWindow.width / 2
        property real positionY: 8

        x: centerX - width / 2
        y: positionY

        property real dragStartCenterX: 0
        property real dragStartY: 0

        radius: islandWindow.expanded ? 25 : 22

        color: "#111214"

        border.width: 1
        border.color: "#38393d"

        clip: true

        onXChanged: {
            if (!islandDragHandler.active)
                Qt.callLater(islandWindow.updateInputRegion)
        }

        onYChanged: {
            if (!islandDragHandler.active)
                Qt.callLater(islandWindow.updateInputRegion)
        }

        onWidthChanged: {
            if (!islandDragHandler.active)
                Qt.callLater(islandWindow.updateInputRegion)
        }

        onHeightChanged: {
            if (!islandDragHandler.active)
                Qt.callLater(islandWindow.updateInputRegion)
        }

        DragHandler {
            id: islandDragHandler

            target: null
            acceptedButtons: Qt.LeftButton

            grabPermissions: PointerHandler.CanTakeOverFromAnything

            onActiveChanged: {
                if (active) {
                    island.dragStartCenterX = island.centerX
                    island.dragStartY = island.positionY
                } else {
                    Qt.callLater(islandWindow.updateInputRegion)
                }
            }

            onTranslationChanged: {
                if (!active)
                    return

                const halfWidth = island.width / 2

                const minCenterX = halfWidth
                const maxCenterX = islandWindow.width - halfWidth

                const maxY = Math.max(
                    0,
                    islandWindow.height - island.height
                )

                island.centerX = Math.max(
                    minCenterX,
                    Math.min(
                        maxCenterX,
                        island.dragStartCenterX + translation.x
                    )
                )

                island.positionY = Math.max(
                    0,
                    Math.min(
                        maxY,
                        island.dragStartY + translation.y
                    )
                )
            }
        }

        Component.onCompleted: {
            Qt.callLater(islandWindow.updateInputRegion)
        }

        onVisibleChanged: {
            if (visible)
                Qt.callLater(islandWindow.updateInputRegion)
        }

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

        MouseArea {
            id: backgroundMouseArea

            anchors.fill: parent
            z: 1

            acceptedButtons: Qt.LeftButton
            preventStealing: false

            onClicked: {
                islandWindow.expanded = !islandWindow.expanded
            }
        }

        Rectangle {
            width: parent.width - 30
            height: 1

            anchors.top: parent.top
            anchors.horizontalCenter: parent.horizontalCenter

            color: "#65ffffff"
            opacity: 0.35

            z: 2
        }

        // ======================================
        // COMPACT CONTENT
        // ======================================

        Item {
            id: compactContent

            anchors.fill: parent
            visible: !islandWindow.expanded

            z: 3

            // Volume icon - first position
            Item {
                id: compactVolumeIcon

                width: 18
                height: 20

                anchors.left: parent.left
                anchors.leftMargin: 14
                anchors.verticalCenter: parent.verticalCenter

                property bool isMuted:
                    volumeController.muted ||
                    volumeController.volume === 0

                property bool isLow:
                    volumeController.volume < 35

                Canvas {
                    id: compactVolumeCanvas

                    anchors.fill: parent

                    onPaint: {
                        const ctx = getContext("2d")
                        ctx.clearRect(0, 0, width, height)

                        ctx.strokeStyle = compactVolumeIcon.isMuted
                                         ? "#77797d"
                                         : "#eeeeee"

                        ctx.fillStyle = ctx.strokeStyle
                        ctx.lineWidth = 1.6
                        ctx.lineCap = "round"
                        ctx.lineJoin = "round"

                        ctx.beginPath()
                        ctx.moveTo(1, 7)
                        ctx.lineTo(5, 7)
                        ctx.lineTo(9, 4)
                        ctx.lineTo(9, 16)
                        ctx.lineTo(5, 13)
                        ctx.lineTo(1, 13)
                        ctx.closePath()
                        ctx.fill()

                        if (compactVolumeIcon.isMuted) {
                            ctx.beginPath()
                            ctx.moveTo(12, 8)
                            ctx.lineTo(17, 13)
                            ctx.moveTo(17, 8)
                            ctx.lineTo(12, 13)
                            ctx.stroke()
                        } else {
                            ctx.beginPath()
                            ctx.arc(8, 10, 5, -0.8, 0.8)
                            ctx.stroke()

                            if (!compactVolumeIcon.isLow) {
                                ctx.beginPath()
                                ctx.arc(8, 10, 8, -0.8, 0.8)
                                ctx.stroke()
                            }
                        }
                    }
                }

                Connections {
                    target: volumeController

                    function onVolumeChanged() {
                        compactVolumeCanvas.requestPaint()
                    }

                    function onMutedChanged() {
                        compactVolumeCanvas.requestPaint()
                    }
                }

                Component.onCompleted: {
                    compactVolumeCanvas.requestPaint()
                }
            }

            // Music animation - second position
            Row {
                anchors.left: compactVolumeIcon.right
                anchors.leftMargin: 10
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

                        onClicked: {
                            const opened = shortcutManager.openShortcut(index)

                            if (!opened)
                                console.warn("Could not open shortcut:", index)
                        }
                    }
                }

                ShortcutButton {
                    width: 30
                    height: 30

                    visible: shortcutModel.count < 2

                    label: "Adicionar atalho"
                    icon: "+"

                    onClicked: {
                        islandWindow.expanded = true
                        shortcutPopup.opened = true
                    }
                }
            }
        }

        // ======================================
        // EXPANDED CONTENT
        // ======================================

        Column {
            id: expandedContent

            anchors.fill: parent
            anchors.margins: 15

            spacing: 8

            visible: islandWindow.expanded

            z: 3

            // ======================================
            // MUSIC PLAYER
            // ======================================

            Column {
                id: musicPlayer

                width: parent.width

                spacing: 8

                visible: islandWindow.musicPlaying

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

                            onClicked: {
                                musicController.previous()
                            }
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

                            onClicked: {
                                musicController.togglePlayback()
                            }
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

                            onClicked: {
                                musicController.next()
                            }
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

            // ======================================
            // SYSTEM VOLUME CONTROL
            // ======================================

            Row {
                id: volumeControl

                width: parent.width
                height: 34

                spacing: 8

                // Clickable volume icon - expanded mode only
                Item {
                    id: expandedVolumeIcon

                    width: 24
                    height: 30

                    anchors.verticalCenter: parent.verticalCenter

                    property bool isMuted:
                        volumeController.muted ||
                        volumeController.volume === 0

                    property bool isLow:
                        volumeController.volume < 35

                    Canvas {
                        id: expandedVolumeCanvas

                        width: 18
                        height: 20

                        anchors.centerIn: parent

                        onPaint: {
                            const ctx = getContext("2d")
                            ctx.clearRect(0, 0, width, height)

                            ctx.strokeStyle = expandedVolumeIcon.isMuted
                                             ? "#77797d"
                                             : "#eeeeee"

                            ctx.fillStyle = ctx.strokeStyle
                            ctx.lineWidth = 1.6
                            ctx.lineCap = "round"
                            ctx.lineJoin = "round"

                            ctx.beginPath()
                            ctx.moveTo(1, 7)
                            ctx.lineTo(5, 7)
                            ctx.lineTo(9, 4)
                            ctx.lineTo(9, 16)
                            ctx.lineTo(5, 13)
                            ctx.lineTo(1, 13)
                            ctx.closePath()
                            ctx.fill()

                            if (expandedVolumeIcon.isMuted) {
                                ctx.beginPath()
                                ctx.moveTo(12, 8)
                                ctx.lineTo(17, 13)
                                ctx.moveTo(17, 8)
                                ctx.lineTo(12, 13)
                                ctx.stroke()
                            } else {
                                ctx.beginPath()
                                ctx.arc(8, 10, 5, -0.8, 0.8)
                                ctx.stroke()

                                if (!expandedVolumeIcon.isLow) {
                                    ctx.beginPath()
                                    ctx.arc(8, 10, 8, -0.8, 0.8)
                                    ctx.stroke()
                                }
                            }
                        }
                    }

                    Connections {
                        target: volumeController

                        function onVolumeChanged() {
                            expandedVolumeCanvas.requestPaint()
                        }

                        function onMutedChanged() {
                            expandedVolumeCanvas.requestPaint()
                        }
                    }

                    MouseArea {
                        anchors.fill: parent

                        acceptedButtons: Qt.LeftButton
                        cursorShape: Qt.PointingHandCursor

                        onClicked: {
                            volumeController.toggleMute()
                        }
                    }

                    Component.onCompleted: {
                        expandedVolumeCanvas.requestPaint()
                    }
                }

                Item {
                    id: volumeSlider

                    width: parent.width - 115
                    height: parent.height

                    function updateVolume(mouseX) {
                        const percentage = Math.max(
                            0,
                            Math.min(1, mouseX / width)
                        )

                        volumeController.setVolume(
                            Math.round(percentage * 100)
                        )
                    }

                    Rectangle {
                        width: parent.width
                        height: 5

                        anchors.verticalCenter: parent.verticalCenter

                        radius: 4
                        color: "#393a3e"

                        Rectangle {
                            width: parent.width *
                                   (volumeController.volume / 100)

                            height: parent.height

                            radius: 4
                            color: "#eeeeee"

                            Behavior on width {
                                NumberAnimation {
                                    duration: 100
                                    easing.type: Easing.OutCubic
                                }
                            }
                        }

                        Rectangle {
                            width: 13
                            height: 13

                            radius: 7

                            x: Math.max(
                                0,
                                Math.min(
                                    parent.width - width,
                                    parent.width *
                                    (volumeController.volume / 100) -
                                    width / 2
                                )
                            )

                            anchors.verticalCenter: parent.verticalCenter

                            color: "#ffffff"

                            border.width: 1
                            border.color: "#aaaaaa"
                        }
                    }

                    MouseArea {
                        anchors.fill: parent

                        acceptedButtons: Qt.LeftButton

                        onPressed: function(mouse) {
                            volumeSlider.updateVolume(mouse.x)
                        }

                        onPositionChanged: function(mouse) {
                            if (pressed)
                                volumeSlider.updateVolume(mouse.x)
                        }
                    }
                }

                Text {
                    width: 35
                    height: parent.height

                    text: volumeController.volume + "%"

                    color: "#dddddd"

                    font.pixelSize: 11
                    font.bold: true

                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignRight
                }
            }

            // ======================================
            // SHORTCUTS
            // ======================================

            Row {
                width: parent.width

                spacing: 8

                Repeater {
                    model: Math.min(shortcutModel.count, 5)

                    delegate: ShortcutButton {
                        width: 36
                        height: 36

                        label: shortcutModel.get(index).name
                        icon: shortcutModel.get(index).icon

                        onClicked: {
                            const opened = shortcutManager.openShortcut(index)

                            if (!opened)
                                console.warn("Could not open shortcut:", index)
                        }
                    }
                }

                ShortcutButton {
                    width: 36
                    height: 36

                    visible: shortcutModel.count < 5

                    label: "Adicionar atalho"
                    icon: "+"

                    onClicked: {
                        shortcutPopup.opened = true
                    }
                }
            }

            // ======================================
            // CLOSE BUTTON
            // ======================================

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

                    onClicked: {
                        islandWindow.expanded = false
                    }
                }
            }
        }
    }

    ShortcutPopup {
        id: shortcutPopup

        manager: shortcutManager

        x: island.x + (island.width - width) / 2
        y: island.y + island.height + 12

        onOpenedChanged: {
            Qt.callLater(islandWindow.updateInputRegion)
        }
    }

    onExpandedChanged: {
        Qt.callLater(updateInputRegion)
    }
}
