import QtQuick 2.10
import CustomElements 1.0
import "../CustomBasics"
import "../CustomControls"

Item {

    property var connection

    Text {
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.verticalCenter: parent.top
        anchors.verticalCenterOffset: 160*dp
        horizontalAlignment: Text.AlignHCenter

        text: "For EOS 3.2 and newer:
        1. Within Eos, go to Settings > System > Show Control > OSC
        2. Select the OSC version shown under 'OSC TCP Mode'

        For EOS 3.1 and older:
        1. In the Shell Settings > Network
        2. Select the OSC version shown"
    }

    ComboBox2 {
        id: oscVersionInput
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 20*dp
        width: 100*dp
        height: 40*dp
        values: [false, true]
        texts: ["OSC 1.0", "OSC 1.1"]
    }

    CustomTouchArea {
        width: 90*dp
        height: 40*dp
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        mouseOverEnabled: true
        onClick: {
            connection.protocol = oscVersionInput.getValue() ? "TCP 1.1" : "TCP 1.0"
            stackView.push("qrc:/qml/Tutorial/EosShowSettings.qml", { connection: connection })
        }
        Text {
            anchors.centerIn: parent
            text: "Next ›"
            font.bold: true
            color: "white"
        }
        Rectangle {
            anchors.fill: parent
            color: Qt.hsva(0, 0, 1, 0.5)
            visible: parent.mouseOver
        }
    }
}
