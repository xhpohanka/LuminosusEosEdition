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
        1. Within Show Control
        2. Ensure that OSC Rx and Tx is enabled

        For EOS 3.1 and older:
        1. Exit the shell and launch into EOS
        2. Make sure OSC Rx and Tx is enabled
   in Show Control Settings"
    }

    CustomTouchArea {
        width: 90*dp
        height: 40*dp
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        mouseOverEnabled: true
        onClick: stackView.push("qrc:/qml/Tutorial/EosName.qml", { connection: connection })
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
