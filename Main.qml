import QtQuick

Window {
    width: 1280
    height: 720
    visible: true
    title: qsTr("LiveKit Video")
    color: "black"

    RemoteGallery {
        id: galleryStrip
        anchors {
            top: parent.top
            left: parent.left
            right: parent.right
        }
        height: 190
    }

    LocalView {
        anchors {
            top: galleryStrip.bottom
            topMargin: 2
            left: parent.left
            right: parent.right
            bottom: parent.bottom
        }
    }
}
