import QtQuick

Window {
    width: 1280
    height: 720
    visible: true
    title: qsTr("LiveKit Video")
    color: "black"

    // ---- Galeria zdalnych uczestników (przewijana poziomo) ----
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
            text: "Uczestnicy (" + roomViewModel.remoteSurfaces.length + ")"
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

                Repeater {
                    model: roomViewModel.remoteSurfaces

                    Item {
                        required property var modelData
                        width: 240
                        height: remoteRow.height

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
                            source: modelData.source
                        }

                        Text {
                            anchors.centerIn: parent
                            visible: modelData.source === ""
                            text: "Oczekiwanie na wideo..."
                            color: "#aaaaaa"
                            font.pixelSize: 13
                        }
                    }
                }
            }
        }
    }

    // ---- Mój lokalny podgląd wideo (widok główny) ----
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
            source: roomViewModel.localSurface ? roomViewModel.localSurface.source : ""
        }

        Text {
            anchors.centerIn: parent
            visible: !roomViewModel.localSurface || roomViewModel.localSurface.source === ""
            text: "Oczekiwanie na obraz z kamery..."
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

        // ---- Pasek sterowania (mikrofon / kamera) ----
        Row {
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 16
            spacing: 16

            // Przycisk mikrofonu
            Rectangle {
                width: 120; height: 40
                radius: 8
                color: roomViewModel.audioMuted ? "#cc3333" : "#333333"

                Text {
                    anchors.centerIn: parent
                    text: roomViewModel.audioMuted ? "Mikrofon WYŁ" : "Mikrofon WŁ"
                    color: "white"
                    font.pixelSize: 13
                    font.bold: true
                }

                MouseArea {
                    anchors.fill: parent
                    onClicked: roomViewModel.toggleAudio()
                    cursorShape: Qt.PointingHandCursor
                }
            }

            // Przycisk kamery
            Rectangle {
                width: 120; height: 40
                radius: 8
                color: roomViewModel.videoMuted ? "#cc3333" : "#333333"

                Text {
                    anchors.centerIn: parent
                    text: roomViewModel.videoMuted ? "Kamera WYŁ" : "Kamera WŁ"
                    color: "white"
                    font.pixelSize: 13
                    font.bold: true
                }

                MouseArea {
                    anchors.fill: parent
                    onClicked: roomViewModel.toggleVideo()
                    cursorShape: Qt.PointingHandCursor
                }
            }
        }
    }
}
