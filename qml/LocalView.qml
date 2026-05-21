import QtQuick
import QtQuick.Controls
import QtMultimedia

Item {
    VideoOutput {
        id: localVideo
        anchors.fill: parent
        fillMode: VideoOutput.PreserveAspectFit
        Component.onCompleted: roomViewModel.localSurface.setSink(localVideo.videoSink)
    }

    Label {
        anchors.centerIn: parent
        visible: !roomViewModel.localSurface.hasFrame
        text: qsTr("Oczekiwanie na obraz z kamery\u2026")
        color: "#aaaaaa"
        font.pixelSize: 18
    }

    Label {
        anchors {
            left: parent.left
            bottom: controlBar.top
            margins: 12
        }
        text: qsTr("Moje wideo")
        color: "white"
        font.pixelSize: 14
        font.bold: true
    }

    Row {
        id: controlBar
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 16
        spacing: 12

        MuteButton {
            muted: roomViewModel.audioMuted
            labelOn: qsTr("Mikrofon ON\u0141")
            labelOff: qsTr("Mikrofon OFF\u0141")
            onClicked: roomViewModel.toggleAudio()
        }

        MuteButton {
            muted: roomViewModel.videoMuted
            labelOn: qsTr("Kamera ON\u0141")
            labelOff: qsTr("Kamera OFF\u0141")
            onClicked: roomViewModel.toggleVideo()
        }
    }
}
