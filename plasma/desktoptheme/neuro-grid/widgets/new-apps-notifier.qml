import QtQuick 2.15
import QtQuick.Layouts 1.15
import QtQuick.Controls 2.15
import org.kde.plasma.core 2.0 as PlasmaCore
import org.kde.plasma.components 2.0 as PlasmaComponents
import org.kde.plasma.plasmoid 2.0

Item {
    id: root
    property int newAppsCount: 0

    Rectangle {
        anchors.fill: parent
        color: newAppsCount > 0 ? "rgba(255, 0, 255, 0.15)" : "rgba(0, 0, 0, 0.75)"
        border.color: newAppsCount > 0 ? "#FF00FF" : "#00FFFF"
        border.width: newAppsCount > 0 ? 2 : 1
        radius: 16

        Column {
            anchors.centerIn: parent
            spacing: 6

            Text {
                text: newAppsCount > 0 ? "[ ! ]" : "[ ○ ]"
                color: newAppsCount > 0 ? "#FF00FF" : "#00FFFF"
                font.family: "monospace"
                font.pixelSize: 16
                font.bold: newAppsCount > 0
                horizontalAlignment: Text.AlignHCenter
            }

            Text {
                text: newAppsCount > 0 ? "[ NEW: " + newAppsCount + " ]" : "[ SYS: OK ]"
                color: newAppsCount > 0 ? "#FF00FF" : "#00FFFF"
                font.family: "monospace"
                font.pixelSize: 10
            }
        }

        MouseArea {
            anchors.fill: parent
            onClicked: newAppsCount = Math.floor(Math.random() * 3)
        }
    }
}
