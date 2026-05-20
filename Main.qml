import QtQuick

Window {
    width: 1280
    height: 720
    visible: true
    title: qsTr("LiveKit Preview")
    color: "black"

    // ---- Galeria wideo uczestników (przewijana poziomo) ----
    Item {
        id: galleryStrip
        anchors {
            top: parent.top
            left: parent.left
            right: parent.right
        }
        height: 190

        Rectangle {
            anchors.fill: parent
            color: "#111111"
        }

        Text {
            anchors { left: parent.left; top: parent.top; margins: 8 }
            text: "Uczestnicy"
            color: "#888888"
            font.pixelSize: 12
        }

        Flickable {
            anchors {
                top: parent.top; topMargin: 28
                left: parent.left; leftMargin: 8
                right: parent.right; rightMargin: 8
                bottom: parent.bottom; bottomMargin: 8
            }
            contentWidth: remoteRow.implicitWidth
            clip: true
            flickableDirection: Flickable.HorizontalFlick

            Row {
                id: remoteRow
                spacing: 8
                height: parent.height

                // ---- Uczestnik 1 ----
                Item {
                    width: 240
                    height: parent.height

                    Rectangle {
                        anchors.fill: parent
                        color: "#222222"
                        radius: 4
                    }

                    Image {
                        anchors.fill: parent
                        fillMode: Image.PreserveAspectFit
                        cache: false
                        smooth: true
                        source: videoSurface.frameId > 0
                                ? "image://livekit/" + videoSurface.frameId
                                : ""
                    }

                    Text {
                        anchors.centerIn: parent
                        visible: videoSurface.frameId === 0
                        text: "Uczestnik 1"
                        color: "#aaaaaa"
                        font.pixelSize: 13
                    }
                }

                // ---- Uczestnik 2 ----
                Item {
                    width: 240
                    height: parent.height

                    Rectangle {
                        anchors.fill: parent
                        color: "#222222"
                        radius: 4
                    }

                    Image {
                        anchors.fill: parent
                        fillMode: Image.PreserveAspectFit
                        cache: false
                        smooth: true
                        source: videoSurface2.frameId > 0
                                ? "image://livekit2/" + videoSurface2.frameId
                                : ""
                    }

                    Text {
                        anchors.centerIn: parent
                        visible: videoSurface2.frameId === 0
                        text: "Uczestnik 2"
                        color: "#aaaaaa"
                        font.pixelSize: 13
                    }
                }
            }
        }
    }

    // ---- Główny widok – moje wideo ----
    Item {
        anchors {
            top: galleryStrip.bottom
            topMargin: 2
            left: parent.left
            right: parent.right
            bottom: parent.bottom
        }

        Image {
            anchors.fill: parent
            fillMode: Image.PreserveAspectFit
            cache: false
            smooth: true
            source: localSurface.frameId > 0
                    ? "image://livekit-local/" + localSurface.frameId
                    : ""
        }

        Text {
            anchors.centerIn: parent
            visible: localSurface.frameId === 0
            text: "Oczekiwanie na moje wideo..."
            color: "#aaaaaa"
            font.pixelSize: 18
        }

        Text {
            anchors { left: parent.left; bottom: parent.bottom; margins: 12 }
            text: "Moje wideo"
            color: "white"
            font.pixelSize: 14
            font.bold: true
        }
    }
}
