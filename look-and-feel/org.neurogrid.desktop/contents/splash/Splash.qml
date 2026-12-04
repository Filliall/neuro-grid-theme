import QtQuick
import QtQuick.Layouts

Item {
    id: root
    anchors.fill: parent

    property int stage: 0

    FontLoader {
        id: nasalizationFont
        source: "NasalizationRg.otf"
    }

    Image {
        anchors.fill: parent
        source: "orion-splash-background.png"
        fillMode: Image.PreserveAspectCrop
    }

    Rectangle {
        anchors.fill: parent
        color: "#cc030707"
    }

    Canvas {
        anchors.fill: parent
        onPaint: {
            var ctx = getContext("2d");
            ctx.strokeStyle = "#1e4040";
            ctx.lineWidth = 1;
            ctx.setLineDash([4, 4]);

            ctx.beginPath();
            for (var y = 0; y < height; y += 40) {
                ctx.moveTo(0, y);
                ctx.lineTo(width, y);
            }
            for (var x = 0; x < width; x += 40) {
                ctx.moveTo(x, 0);
                ctx.lineTo(x, height);
            }
            ctx.stroke();
        }
    }

    Column {
        anchors.centerIn: parent
        spacing: 24

        Item {
            anchors.horizontalCenter: parent.horizontalCenter
            width: mainText.implicitWidth
            height: mainText.implicitHeight

            Text {
                id: glitchText
                text: "Orion Os"
                color: "#FF00FF"
                font.family: nasalizationFont.status === FontLoader.Ready ? nasalizationFont.name : "monospace"
                font.pixelSize: 64
                font.bold: true
                font.letterSpacing: 5
                opacity: 0
            }

            Text {
                id: mainText
                text: "Orion Os"
                color: "#00FFFF"
                font.family: nasalizationFont.status === FontLoader.Ready ? nasalizationFont.name : "monospace"
                font.pixelSize: 64
                font.bold: true
                font.letterSpacing: 5

                SequentialAnimation on opacity {
                    loops: Animation.Infinite
                    NumberAnimation { from: 0.2; to: 1.0; duration: 1500; easing.type: Easing.InOutSine }
                    NumberAnimation { from: 1.0; to: 0.2; duration: 1500; easing.type: Easing.InOutSine }
                }
            }

            Timer {
                interval: 2800
                running: true
                repeat: true
                onTriggered: glitchAnim.start()
            }

            SequentialAnimation {
                id: glitchAnim
                PropertyAction { target: glitchText; property: "opacity"; value: 0.9 }
                PropertyAction { target: glitchText; property: "x"; value: 6 }
                PropertyAction { target: mainText; property: "x"; value: -4 }
                PauseAnimation { duration: 40 }

                PropertyAction { target: glitchText; property: "opacity"; value: 0.5 }
                PropertyAction { target: glitchText; property: "x"; value: -5 }
                PropertyAction { target: mainText; property: "x"; value: 5 }
                PauseAnimation { duration: 40 }

                PropertyAction { target: glitchText; property: "opacity"; value: 0 }
                PropertyAction { target: glitchText; property: "x"; value: 0 }
                PropertyAction { target: mainText; property: "x"; value: 0 }
            }
        }

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: "[ STARTING NEURAL INTERFACE... ]"
            color: "#FF00FF"
            font.family: nasalizationFont.status === FontLoader.Ready ? nasalizationFont.name : "monospace"
            font.pixelSize: 14
            font.bold: true
            opacity: 0.85
        }

        Rectangle {
            anchors.horizontalCenter: parent.horizontalCenter
            width: 300
            height: 6
            color: "transparent"
            border.color: "#FF00FF"
            border.width: 1

            Rectangle {
                height: parent.height
                color: "#FF00FF"
                width: (parent.width / 6) * root.stage

                Behavior on width {
                    NumberAnimation { duration: 300; easing.type: Easing.OutCubic }
                }
            }
        }
    }
}
