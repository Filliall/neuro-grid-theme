#include "neurogridstyle.h"

#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMenuBar>
#include <QProgressBar>
#include <QPushButton>
#include <QRadioButton>
#include <QSlider>
#include <QSpinBox>
#include <QStyleFactory>
#include <QTabWidget>
#include <QTextStream>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QString screenshotPath;
    bool testPlugin = false;
    for (int i = 1; i < argc; ++i) {
        const QString a = QString::fromLocal8Bit(argv[i]);
        if (a == QStringLiteral("--screenshot") && i + 1 < argc) {
            screenshotPath = QString::fromLocal8Bit(argv[++i]);
        } else if (a == QStringLiteral("--test-plugin")) {
            testPlugin = true;
        }
    }

    if (testPlugin) {
        QTextStream out(stdout);
        const QStringList keys = QStyleFactory::keys();
        out << "QStyleFactory::keys() = " << keys.join(QStringLiteral(", ")) << "\n";
        QStyle *loaded = QStyleFactory::create(QStringLiteral("Neuro-Grid"));
        if (!loaded) {
            out << "ERROR: failed to load Neuro-Grid plugin!\n";
            return 1;
        }
        out << "OK: dynamically loaded plugin style: " << loaded->objectName() << "\n";
        delete loaded;
        return 0;
    }

    auto *style = new NeuroGridStyle();
    app.setStyle(style);
    app.setPalette(style->standardPalette());

    QWidget win;
    win.setWindowTitle(QStringLiteral("NEURO-GRID // Qt6 Application Style Showcase"));
    win.resize(780, 520);

    auto *root = new QVBoxLayout(&win);
    root->setContentsMargins(0, 0, 0, 12);
    root->setSpacing(10);

    // Menu bar
    auto *menuBar = new QMenuBar(&win);
    auto *fileMenu = menuBar->addMenu(QStringLiteral("&System"));
    fileMenu->addAction(QStringLiteral("Neural Link"));
    fileMenu->addSeparator();
    fileMenu->addAction(QStringLiteral("Disconnect"));
    menuBar->addMenu(QStringLiteral("&Modules"));
    menuBar->addMenu(QStringLiteral("&Telemetry"));
    root->addWidget(menuBar);

    // Main content
    auto *content = new QWidget(&win);
    auto *contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(16, 6, 16, 6);
    contentLayout->setSpacing(12);

    auto *tabs = new QTabWidget(content);

    // Tab 1: Controls
    auto *tab1 = new QWidget();
    auto *t1Layout = new QVBoxLayout(tab1);
    t1Layout->setSpacing(12);

    // Buttons row
    auto *btnGroup = new QGroupBox(QStringLiteral("COMMAND INTERFACE"), tab1);
    auto *btnRow = new QHBoxLayout(btnGroup);
    auto *btnDefault = new QPushButton(QStringLiteral("INITIALIZE"), btnGroup);
    btnDefault->setDefault(true);
    auto *btnNormal = new QPushButton(QStringLiteral("SCAN GRID"), btnGroup);
    auto *btnCheck = new QPushButton(QStringLiteral("OVERCLOCK"), btnGroup);
    btnCheck->setCheckable(true);
    btnCheck->setChecked(true);
    auto *btnDisabled = new QPushButton(QStringLiteral("OFFLINE"), btnGroup);
    btnDisabled->setEnabled(false);
    btnRow->addWidget(btnDefault);
    btnRow->addWidget(btnNormal);
    btnRow->addWidget(btnCheck);
    btnRow->addWidget(btnDisabled);
    t1Layout->addWidget(btnGroup);

    // Middle split: Toggles + Inputs
    auto *midRow = new QHBoxLayout();

    auto *togGroup = new QGroupBox(QStringLiteral("NEURAL SWITCHES"), tab1);
    auto *togLay = new QVBoxLayout(togGroup);
    auto *cb1 = new QCheckBox(QStringLiteral("Enable Neon Telemetry"), togGroup);
    cb1->setChecked(true);
    auto *cb2 = new QCheckBox(QStringLiteral("Hardware Raytracing"), togGroup);
    auto *rb1 = new QRadioButton(QStringLiteral("Orion Core (Wayland)"), togGroup);
    rb1->setChecked(true);
    auto *rb2 = new QRadioButton(QStringLiteral("Legacy X11 Bridge"), togGroup);
    togLay->addWidget(cb1);
    togLay->addWidget(cb2);
    togLay->addWidget(rb1);
    togLay->addWidget(rb2);
    midRow->addWidget(togGroup);

    auto *inGroup = new QGroupBox(QStringLiteral("PARAMETERS"), tab1);
    auto *inLay = new QVBoxLayout(inGroup);
    auto *le = new QLineEdit(QStringLiteral("orion-os://mintaka-1.0.5"), inGroup);
    le->setFocus();
    auto *combo = new QComboBox(inGroup);
    combo->addItems({QStringLiteral("Neuro-Grid Cyber"), QStringLiteral("Breeze"), QStringLiteral("Oxygen")});
    auto *spin = new QSpinBox(inGroup);
    spin->setRange(0, 9999);
    spin->setValue(2060);
    spin->setSuffix(QStringLiteral(" MHz"));
    inLay->addWidget(le);
    inLay->addWidget(combo);
    inLay->addWidget(spin);
    midRow->addWidget(inGroup);

    t1Layout->addLayout(midRow);

    // Sliders & Progress
    auto *barGroup = new QGroupBox(QStringLiteral("POWER && LINK STATUS"), tab1);
    auto *barLay = new QVBoxLayout(barGroup);
    auto *slider = new QSlider(Qt::Horizontal, barGroup);
    slider->setRange(0, 100);
    slider->setValue(68);
    auto *pbar = new QProgressBar(barGroup);
    pbar->setRange(0, 100);
    pbar->setValue(74);
    barLay->addWidget(slider);
    barLay->addWidget(pbar);
    t1Layout->addWidget(barGroup);

    tabs->addTab(tab1, QStringLiteral("HUD Controls"));

    // Tab 2: List view
    auto *list = new QListWidget();
    list->addItems({
        QStringLiteral("kernel-7.3.7-orion-os [ACTIVE]"),
        QStringLiteral("nvidia-rtx-2060-mobile [ONLINE]"),
        QStringLiteral("kde-plasma-6.4.4 [READY]"),
        QStringLiteral("orionfiles-native [MOUNTED]")
    });
    list->setCurrentRow(1);
    tabs->addTab(list, QStringLiteral("Node Matrix"));
    tabs->addTab(new QWidget(), QStringLiteral("Diagnostics"));

    contentLayout->addWidget(tabs);
    root->addWidget(content);

    win.show();

    if (!screenshotPath.isEmpty()) {
        QTimer::singleShot(150, [&]() {
            win.grab().save(screenshotPath);
            app.quit();
        });
    }

    return app.exec();
}
