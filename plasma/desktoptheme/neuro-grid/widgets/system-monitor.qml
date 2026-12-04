import QtQuick 2.15
import QtQuick.Layouts 1.15
import org.kde.plasma.plasmoid 2.0
import org.kde.plasma.core 2.0 as PlasmaCore

Item {
    id: root

    Rectangle {
        anchors.fill: parent
        color: "#000000"
        border.color: "#00FFFF"
        border.width: 1

        Column {
            anchors.fill: parent
            anchors.margins: 8
            spacing: 6

            Text {
                text: "[ SYSTEM_MONITOR ]"
                color: "#FF00FF"
                font.family: "Source Code Pro, monospace"
                font.pixelSize: 10
                font.bold: true
            }

            Rectangle {
                width: parent.width
                height: 1
                color: "#00FFFF"
                opacity: 0.3
            }

            Row {
                spacing: 8
                Text {
                    text: "CPU:"
                    color: "#00FFFF"
                    font.family: "Source Code Pro, monospace"
                    font.pixelSize: 9
                    width: 40
                }
                Rectangle {
                    width: 60
                    height: 12
                    color: "#001010"
                    border.color: "#00FFFF"
                    border.width: 1
                    Rectangle {
                        width: parent.width * 0.45
                        height: parent.height
                        color: "#00FFFF"
                        opacity: 0.6
                    }
                }
                Text {
                    text: "45%"
                    color: "#00FFFF"
                    font.family: "Source Code Pro, monospace"
                    font.pixelSize: 9
                }
            }

            Row {
                spacing: 8
                Text {
                    text: "MEM:"
                    color: "#FF00FF"
                    font.family: "Source Code Pro, monospace"
                    font.pixelSize: 9
                    width: 40
                }
                Rectangle {
                    width: 60
                    height: 12
                    color: "#100010"
                    border.color: "#FF00FF"
                    border.width: 1
                    Rectangle {
                        width: parent.width * 0.62
                        height: parent.height
                        color: "#FF00FF"
                        opacity: 0.6
                    }
                }
                Text {
                    text: "62%"
                    color: "#FF00FF"
                    font.family: "Source Code Pro, monospace"
                    font.pixelSize: 9
                }
            }

            Row {
                spacing: 8
                Text {
                    text: "TMP:"
                    color: "#00FFFF"
                    font.family: "Source Code Pro, monospace"
                    font.pixelSize: 9
                    width: 40
                }
                Text {
                    text: "42°C"
                    color: "#00FFFF"
                    font.family: "Source Code Pro, monospace"
                    font.pixelSize: 9
                }
                Text {
                    text: "[OK]"
                    color: "#00FF80"
                    font.family: "Source Code Pro, monospace"
                    font.pixelSize: 9
                }
            }
        }
    }
}
