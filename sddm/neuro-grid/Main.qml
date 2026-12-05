import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root
    anchors.fill: parent

    // Propriedades e Timer para o Relógio
    property string timeString: Qt.formatTime(new Date(), "hh:mm")
    property string dateString: Qt.formatDate(new Date(), "yyyy.MM.dd")
    property int currentSessionIndex: sessionModel.lastIndex >= 0 ? sessionModel.lastIndex : 0

    function triggerLogin() {
        var idx = sessionCombo.currentIndex >= 0 ? sessionCombo.currentIndex : currentSessionIndex
        sddm.login(nameField.text, passwordField.text, idx)
    }

    Component.onCompleted: {
        // Garante foco direto no campo de senha ao abrir a tela de login
        passwordField.forceActiveFocus()
    }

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

        anchors {
            left: parent.left
            top: parent.top
            bottom: parent.bottom
            margins: 40
        }

        border.color: "#00FFFF"
        border.width: 2
        radius: 12

        gradient: Gradient {
            GradientStop { position: 0.0; color: "#4000FFFF" }
            GradientStop { position: 0.3; color: "#90000000" }
            GradientStop { position: 1.0; color: "#CC000000" }
        }

        ColumnLayout {
            anchors.centerIn: parent
            width: parent.width * 0.78
            spacing: 18

            // Título
            ColumnLayout {
                spacing: 4
                Layout.alignment: Qt.AlignHCenter
                Text {
                    text: "ORION OS"
                    font.family: nasalization.status === FontLoader.Ready ? nasalization.name : "monospace"
                    font.pixelSize: 54
                    color: "#00FFFF"
                    Layout.alignment: Qt.AlignHCenter
                }
                Text {
                    text: "[ NEURAL_NET AUTHENTICATION ]"
                    font.family: nasalization.status === FontLoader.Ready ? nasalization.name : "monospace"
                    font.pixelSize: 13
                    color: "#FF00FF"
                    Layout.alignment: Qt.AlignHCenter
                }
            }

            // Avatar / Logo do Sistema (Hexágono Neon)
            Image {
                Layout.alignment: Qt.AlignHCenter
                Layout.topMargin: 4
                Layout.bottomMargin: 4
                source: "logo.png"
                sourceSize.width: 88
                sourceSize.height: 88
                fillMode: Image.PreserveAspectFit

                SequentialAnimation on opacity {
                    loops: Animation.Infinite
                    NumberAnimation { from: 0.55; to: 1.0; duration: 2000; easing.type: Easing.InOutSine }
                    NumberAnimation { from: 1.0; to: 0.55; duration: 2000; easing.type: Easing.InOutSine }
                }
            }

            // Campo de Usuário
            TextField {
                id: nameField
                Layout.fillWidth: true
                text: userModel.lastUser
                placeholderText: "Usuário"
                placeholderTextColor: "#7000FFFF"
                font.family: nasalization.status === FontLoader.Ready ? nasalization.name : "monospace"
                font.pixelSize: 17
                color: "#FFFFFF"
                background: Rectangle {
                    color: "#55000000"
                    border.color: nameField.activeFocus ? "#FF00FF" : "#00FFFF"
                    border.width: 1
                    radius: 4
                }
                padding: 11
                KeyNavigation.tab: passwordField
                Keys.onReturnPressed: passwordField.forceActiveFocus()
            }

            // Campo de Senha
            TextField {
                id: passwordField
                Layout.fillWidth: true
                echoMode: TextInput.Password
                placeholderText: "Senha"
                placeholderTextColor: "#7000FFFF"
                font.family: nasalization.status === FontLoader.Ready ? nasalization.name : "monospace"
                font.pixelSize: 17
                color: "#FFFFFF"
                background: Rectangle {
                    color: "#55000000"
                    border.color: passwordField.activeFocus ? "#FF00FF" : "#00FFFF"
                    border.width: 1
                    radius: 4
                }
                padding: 11
                KeyNavigation.tab: sessionCombo
                Keys.onReturnPressed: root.triggerLogin()
                Keys.onEnterPressed: root.triggerLogin()
            }

            // Seletor de Ambiente Gráfico (KDE Plasma / GNOME / XFCE4)
            ColumnLayout {
                Layout.fillWidth: true
                spacing: 5

                Text {
                    text: "AMBIENTE GRÁFICO / SESSÃO"
                    font.family: nasalization.status === FontLoader.Ready ? nasalization.name : "monospace"
                    font.pixelSize: 11
                    color: "#00FFFF"
                    opacity: 0.85
                }

                ComboBox {
                    id: sessionCombo
                    Layout.fillWidth: true
                    model: sessionModel
                    textRole: "name"
                    currentIndex: root.currentSessionIndex
                    onActivated: function(index) {
                        root.currentSessionIndex = index
                        passwordField.forceActiveFocus()
                    }

                    font.family: nasalization.status === FontLoader.Ready ? nasalization.name : "monospace"
                    font.pixelSize: 14

                    contentItem: Text {
                        leftPadding: 10
                        rightPadding: sessionCombo.indicator.width + 10
                        text: sessionCombo.displayText
                        font: sessionCombo.font
                        color: "#E8FFFF"
                        verticalAlignment: Text.AlignVCenter
                        elide: Text.ElideRight
                    }

                    indicator: Text {
                        x: sessionCombo.width - width - 10
                        y: (sessionCombo.availableHeight - height) / 2
                        text: "▼"
                        color: sessionCombo.hovered || sessionCombo.pressed ? "#FF00FF" : "#00FFFF"
                        font.pixelSize: 12
                    }

                    background: Rectangle {
                        implicitHeight: 40
                        color: sessionCombo.hovered ? "#700A1424" : "#55000000"
                        border.color: sessionCombo.popup.visible || sessionCombo.hovered ? "#FF00FF" : "#00FFFF"
                        border.width: 1
                        radius: 4
                    }

                    delegate: ItemDelegate {
                        width: sessionCombo.width
                        contentItem: Text {
                            text: model.name
                            color: highlighted ? "#000000" : "#E8FFFF"
                            font: sessionCombo.font
                            elide: Text.ElideRight
                            verticalAlignment: Text.AlignVCenter
                        }
                        highlighted: sessionCombo.highlightedIndex === index
                        background: Rectangle {
                            color: highlighted ? "#00FFFF" : "#EE080C18"
                        }
                    }

                    popup: Popup {
                        y: sessionCombo.height + 2
                        width: sessionCombo.width
                        implicitHeight: Math.min(contentItem.implicitHeight + 4, 240)
                        padding: 2

                        contentItem: ListView {
                            clip: true
                            implicitHeight: contentHeight
                            model: sessionCombo.popup.visible ? sessionCombo.delegateModel : null
                            currentIndex: sessionCombo.highlightedIndex
                            ScrollIndicator.vertical: ScrollIndicator { }
                        }

                        background: Rectangle {
                            color: "#F0080C18"
                            border.color: "#00FFFF"
                            border.width: 1
                            radius: 4
                        }
                    }
                }
            }

            // Botão de Login
            Button {
                id: loginButton
                Layout.fillWidth: true
                Layout.topMargin: 4
                text: "INITIALIZE LOGIN"
                font.family: nasalization.status === FontLoader.Ready ? nasalization.name : "monospace"
                font.pixelSize: 17

                contentItem: Text {
                    text: parent.text
                    font: parent.font
                    color: parent.down ? "#000000" : "#00FFFF"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
                background: Rectangle {
                    implicitHeight: 44
                    color: parent.down ? "#00FFFF" : (parent.hovered ? "#4000FFFF" : "#25000000")
                    border.color: parent.hovered ? "#FF00FF" : "#00FFFF"
                    border.width: 1.5
                    radius: 4
                }

                onClicked: root.triggerLogin()
            }

            // Mensagem de Erro (Aparece em magenta se errar a senha)
            Text {
                text: textConstants.loginFailed
                font.family: nasalization.status === FontLoader.Ready ? nasalization.name : "monospace"
                color: "#FF00FF"
                font.pixelSize: 13
                opacity: sddm.loginFailed ? 1 : 0
                Layout.alignment: Qt.AlignHCenter
            }
        }

        // Controles de Energia no rodapé do Card
        Row {
            anchors.bottom: parent.bottom
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottomMargin: 20
            spacing: 40

            Text {
                text: "REBOOT"
                color: rebootMouse.containsMouse ? "#FFFFFF" : "#00FFFF"
                font.family: nasalization.status === FontLoader.Ready ? nasalization.name : "monospace"
                MouseArea {
                    id: rebootMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: sddm.reboot()
                }
            }
            Text {
                text: "SHUTDOWN"
                color: shutMouse.containsMouse ? "#FFFFFF" : "#FF00FF"
                font.family: nasalization.status === FontLoader.Ready ? nasalization.name : "monospace"
                MouseArea {
                    id: shutMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: sddm.powerOff()
                }
            }
        }
    }
}
