// NEURO-GRID Desktop Layout Script
// Este script é executado quando o usuário aplica o Tema Global marcando a opção "Layout da Área de Trabalho"

// 1. Cria um novo painel
var panel = new Panel();
panel.location = "bottom"; // Posição (top, bottom, left, right)
panel.height = 44;         // Altura que você especificou no seu tema
panel.hiding = "normal";   // Comportamento de ocultação

// 2. Adiciona os Widgets (Plasmoids) da esquerda para a direita

// Menu Iniciar
var kickoff = panel.addWidget("org.kde.plasma.kickoff");
kickoff.currentConfigGroup = ["General"];
kickoff.writeConfig("icon", "start-orion");

// Gerenciador de Tarefas (Apenas Ícones)
panel.addWidget("org.kde.plasma.icontasks");

// Separador invisível (empurra os próximos widgets para a direita)
panel.addWidget("org.kde.plasma.marginsseparator");

// Bandeja do Sistema (System Tray)
panel.addWidget("org.kde.plasma.systemtray");

// Seu Widget Customizado (Monitor de Apps QML)
// (Assumindo que o ID do seu widget no metadata do QML seja esse)
// panel.addWidget("org.neurogrid.appmonitor"); // Comentado temporariamente para evitar crash

// Relógio Digital
var clock = panel.addWidget("org.kde.plasma.digitalclock");
// Podemos até configurar propriedades do widget! Ex: mostrar data
clock.currentConfigGroup = ["Appearance"];
clock.writeConfig("showDate", true);
