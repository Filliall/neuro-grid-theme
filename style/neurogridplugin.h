#pragma once

#include <QStylePlugin>

class NeuroGridStylePlugin : public QStylePlugin
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID "org.qt-project.Qt.QStyleFactoryInterface" FILE "neurogrid.json")

public:
    explicit NeuroGridStylePlugin(QObject *parent = nullptr);
    QStyle *create(const QString &key) override;
};
