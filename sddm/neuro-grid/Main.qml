import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root
    anchors.fill: parent

    // Propriedades e Timer para o Relógio
    property string timeString: Qt.formatTime(new Date(), "hh:mm")
    property string dateString: Qt.formatDate(new Date(), "yyyy.MM.dd")

    Timer {
        interval: 1000
        running: true
        repeat: true
        onTriggered: {
            timeString = Qt.formatTime(new Date(), "hh:mm")
            dateString = Qt.formatDate(new Date(), "yyyy.MM.dd")
        }
    }

    // 1. Carrega a Fonte Nasalization
    FontLoader {
        id: nasalization
        source: config.font
    }

    // 2. Imagem de Fundo (Puxa do theme.conf)
    Image {
        id: background
        anchors.fill: parent
        source: config.background
        fillMode: Image.PreserveAspectCrop
    }

    // Relógio e Data no Topo Direito (Estilo Cyberpunk)
    Column {
        anchors {
            top: parent.top
            right: parent.right
            margins: 50
        }
        
        Text {
            text: timeString
            font.family: nasalization.status === FontLoader.Ready ? nasalization.name : "monospace"
            font.pixelSize: 84
            color: "#00FFFF"
            anchors.right: parent.right
        }
        Text {
            text: "[ " + dateString + " ]"
            font.family: nasalization.status === FontLoader.Ready ? nasalization.name : "monospace"
            font.pixelSize: 24
            color: "#FF00FF"
            anchors.right: parent.right
        }
    }

    // 3. Card de Login Lateral com Efeito Gloss Sci-Fi
    Rectangle {
        id: loginCard
        width: 450
        
        // Fixa na lateral esquerda
        anchors {
            left: parent.left
            top: parent.top
            bottom: parent.bottom
            margins: 40 // Espaço para não encostar na borda da tela
        }

        border.color: "#00FFFF" // Borda Ciano Neon
        border.width: 2
        radius: 12

        // Degradê sutil translúcido para o efeito Sci-Fi Glass
        gradient: Gradient {
            GradientStop { position: 0.0; color: "#4000FFFF" } // Ciano bem leve e transparente no topo
            GradientStop { position: 0.3; color: "#90000000" } // Fica preto rápido
            GradientStop { position: 1.0; color: "#CC000000" } // Preto escuro na base
        }

        ColumnLayout {
            anchors.centerIn: parent
            width: parent.width * 0.75
            spacing: 30

            // Título
            ColumnLayout {
                spacing: 5
                Layout.alignment: Qt.AlignHCenter
                Text {
                    text: "ORION OS"
                    font.family: nasalization.status === FontLoader.Ready ? nasalization.name : "monospace"
                    font.pixelSize: 58
                    color: "#00FFFF"
                    Layout.alignment: Qt.AlignHCenter
                }
                Text {
                    text: "[ NEURAL_NET AUTHENTICATION ]"
                    font.family: nasalization.status === FontLoader.Ready ? nasalization.name : "monospace"
                    font.pixelSize: 14
                    color: "#FF00FF"
                    Layout.alignment: Qt.AlignHCenter
                }
            }

            // Avatar / Logo do Sistema (Hexágono Neon)
            Image {
                Layout.alignment: Qt.AlignHCenter
                Layout.topMargin: 10
                Layout.bottomMargin: 10
                source: "logo.png"
                sourceSize.width: 100
                sourceSize.height: 100
                fillMode: Image.PreserveAspectFit
                
                // Efeito de pulsação suave no avatar
                SequentialAnimation on opacity {
                    loops: Animation.Infinite
                    NumberAnimation { from: 0.5; to: 1.0; duration: 2000; easing.type: Easing.InOutSine }
                    NumberAnimation { from: 1.0; to: 0.5; duration: 2000; easing.type: Easing.InOutSine }
                }
            }

            // Campo de Usuário
            TextField {
                id: nameField
                Layout.fillWidth: true
                text: userModel.lastUser // Preenche com o último usuário logado
                font.family: nasalization.status === FontLoader.Ready ? nasalization.name : "monospace"
                font.pixelSize: 18
                color: "#FFFFFF"
                background: Rectangle {
                    color: "#40000000"
                    border.color: nameField.activeFocus ? "#FF00FF" : "#00FFFF"
                    border.width: 1
                }
                padding: 12
            }

            // Campo de Senha
            TextField {
                id: passwordField
                Layout.fillWidth: true
                echoMode: TextInput.Password
                font.family: nasalization.status === FontLoader.Ready ? nasalization.name : "monospace"
                font.pixelSize: 18
                color: "#FFFFFF"
                background: Rectangle {
                    color: "#40000000"
                    border.color: passwordField.activeFocus ? "#FF00FF" : "#00FFFF"
                    border.width: 1
                }
                padding: 12
                // Aperta ENTER para logar
                Keys.onReturnPressed: sddm.login(nameField.text, passwordField.text, sessionModel.lastIndex)
            }

            // Botão de Login
            Button {
                Layout.fillWidth: true
                text: "INITIALIZE LOGIN"
                font.family: nasalization.status === FontLoader.Ready ? nasalization.name : "monospace"
                font.pixelSize: 18
                
                contentItem: Text {
                    text: parent.text
                    font: parent.font
                    color: parent.down ? "#000000" : "#00FFFF"
                    horizontalAlignment: Text.AlignHCenter
                }
                background: Rectangle {
                    color: parent.down ? "#00FFFF" : "#20000000"
                    border.color: "#00FFFF"
                    border.width: 1
                }
                
                onClicked: sddm.login(nameField.text, passwordField.text, sessionModel.lastIndex)
            }

            // Mensagem de Erro (Aparece em magenta se errar a senha)
            Text {
                text: textConstants.loginFailed
                font.family: nasalization.status === FontLoader.Ready ? nasalization.name : "monospace"
                color: "#FF00FF"
                font.pixelSize: 14
                opacity: sddm.loginFailed ? 1 : 0
                Layout.alignment: Qt.AlignHCenter
            }
        }
        
        // Controles de Energia Básicos no rodapé do Card
        Row {
            anchors.bottom: parent.bottom
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottomMargin: 20
            spacing: 40
            
            Text { text: "REBOOT"; color: "#00FFFF"; font.family: nasalization.status === FontLoader.Ready ? nasalization.name : "monospace"; MouseArea { anchors.fill: parent; onClicked: sddm.reboot() } }
            Text { text: "SHUTDOWN"; color: "#FF00FF"; font.family: nasalization.status === FontLoader.Ready ? nasalization.name : "monospace"; MouseArea { anchors.fill: parent; onClicked: sddm.powerOff() } }
        }
    }
}
