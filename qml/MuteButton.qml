import QtQuick
import QtQuick.Controls

Button {
    id: control

    required property bool   muted
    required property string labelOn
    required property string labelOff

    text: muted ? labelOff : labelOn

    background: Rectangle {
        implicitWidth:  130
        implicitHeight:  40
        radius: 8
        color: control.muted ? "#b33030" : "#2a6e2a"
        Behavior on color { ColorAnimation { duration: 120 } }
    }

    contentItem: Label {
        text:                control.text
        color:               "white"
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment:   Text.AlignVCenter
        font.pixelSize: 13
        font.bold:      true
    }
}
