import QtQuick 2.15
import QtQuick.Layouts 1.15
import org.kde.plasma.plasmoid 2.0
import org.kde.plasma.core 2.0 as PlasmaCore
import org.kde.kirigami 2.20 as Kirigami

Item {
    id: root
    property var date: new Date()

    Timer {
        interval: 1000
        running: true
        repeat: true
        onTriggered: root.date = new Date()
    }

    Rectangle {
        anchors.fill: parent
        color: "#000000"
        border.color: "#00FFFF"
        border.width: 1

        Column {
            anchors.centerIn: parent
            spacing: 4

            Text {
                text: "[ TIME: " + Qt.formatTime(root.date, "hh:mm:ss") + " ]"
                color: "#00FFFF"
                font.family: "Source Code Pro, monospace"
                font.pixelSize: 14
                font.bold: true
            }

            Text {
                text: "[ DATE: " + Qt.formatDate(root.date, "yyyy-MM-dd") + " ]"
                color: "#FF00FF"
                font.family: "Source Code Pro, monospace"
                font.pixelSize: 10
            }
        }
    }
}
