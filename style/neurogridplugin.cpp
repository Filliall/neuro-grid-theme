#include "neurogridplugin.h"
#include "neurogridstyle.h"

NeuroGridStylePlugin::NeuroGridStylePlugin(QObject *parent)
    : QStylePlugin(parent)
{
}

QStyle *NeuroGridStylePlugin::create(const QString &key)
{
    const QString lower = key.toLower();
    if (lower == QLatin1String("neuro-grid") || lower == QLatin1String("neurogrid")) {
        return new NeuroGridStyle();
    }
    return nullptr;
}
