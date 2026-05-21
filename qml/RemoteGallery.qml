import QtQuick
import QtQuick.Controls

Item {
    Rectangle { anchors.fill: parent; color: "#111111" }

    Label {
        anchors { left: parent.left; top: parent.top; margins: 8 }
        text:  qsTr("Uczestnicy (%1)").arg(roomViewModel.remoteSurfaces.length)
        color: "#888888"
        font.pixelSize: 12
    }

    ScrollView {
        anchors {
            top: parent.top;       topMargin:    28
            left: parent.left;     leftMargin:   8
            right: parent.right;   rightMargin:  8
            bottom: parent.bottom; bottomMargin: 8
        }
        contentWidth:  remoteRow.implicitWidth
        contentHeight: height
        clip: true
        ScrollBar.vertical.policy:   ScrollBar.AlwaysOff
        ScrollBar.horizontal.policy: ScrollBar.AsNeeded

        Row {
            id: remoteRow
            spacing: 8
            height: parent.height

            Repeater {
                model: roomViewModel.remoteSurfaces
                delegate: ParticipantTile {
                    required property var modelData
                    surface: modelData
                    width:  240
                    height: remoteRow.height
                }
            }
        }
    }
}
