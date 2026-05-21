import QtQuick
import QtQuick.Controls
import QtMultimedia

Item {
    required property var surface

    Rectangle {
        anchors.fill: parent
        color: "#222222"
        radius: 4
    }

    VideoOutput {
        id: tileVideo
        anchors.fill: parent
        fillMode: VideoOutput.PreserveAspectFit
        Component.onCompleted: surface.setSink(tileVideo.videoSink)
    }

    Label {
        anchors.centerIn: parent
        visible: !surface.hasFrame
        text: qsTr("Oczekiwanie na wideo…")
        color: "#aaaaaa"
        font.pixelSize: 13
    }
}
