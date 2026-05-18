import QtQuick

Window {
    width: 1280
    height: 720
    visible: true
    title: qsTr("LiveKit Preview")
    color: "black"

    // Podgląd wideo — source zmienia się przy każdej nowej ramce,
    // "cache: false" wymusza ponowne pobranie z image providera
    Image {
        id: videoImage
        anchors.fill: parent
        fillMode: Image.PreserveAspectFit
        cache: false
        smooth: true
        source: videoSurface.frameId > 0
                ? "image://livekit/" + videoSurface.frameId
                : ""
    }

    // Placeholder widoczny przed pierwszą ramką
    Column {
        anchors.centerIn: parent
        spacing: 12
        visible: videoSurface.frameId === 0

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: "Oczekiwanie na wideo..."
            color: "#aaaaaa"
            font.pixelSize: 22
        }

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: "Połączono z pokojem LiveKit"
            color: "#666666"
            font.pixelSize: 14
        }
    }

    // Licznik klatek (prawy dolny róg)
    Text {
        anchors {
            right: parent.right
            bottom: parent.bottom
            margins: 10
        }
        text: "Ramka #" + videoSurface.frameId
        color: "#44ffffff"
        font.pixelSize: 12
        visible: videoSurface.frameId > 0
    }
}
