#pragma once

#include <QProxyStyle>
#include <QPainterPath>
#include <QColor>

class NeuroGridStyle : public QProxyStyle
{
    Q_OBJECT

public:
    NeuroGridStyle();
    ~NeuroGridStyle() override = default;

    void polish(QWidget *widget) override;
    void unpolish(QWidget *widget) override;
    QPalette standardPalette() const override;

    int pixelMetric(PixelMetric metric,
                    const QStyleOption *option = nullptr,
                    const QWidget *widget = nullptr) const override;

    int styleHint(StyleHint hint,
                  const QStyleOption *option = nullptr,
                  const QWidget *widget = nullptr,
                  QStyleHintReturn *returnData = nullptr) const override;

    QSize sizeFromContents(ContentsType type,
                           const QStyleOption *option,
                           const QSize &size,
                           const QWidget *widget) const override;

    void drawPrimitive(PrimitiveElement element,
                       const QStyleOption *option,
                       QPainter *painter,
                       const QWidget *widget = nullptr) const override;

    void drawControl(ControlElement element,
                     const QStyleOption *option,
                     QPainter *painter,
                     const QWidget *widget = nullptr) const override;

    void drawComplexControl(ComplexControl control,
                            const QStyleOptionComplex *option,
                            QPainter *painter,
                            const QWidget *widget = nullptr) const override;

private:
    // Signature cyberpunk palette helpers
    static QColor neonCyan();
    static QColor neonMagenta();
    static QColor neonViolet();
    static QColor surfaceDeep();
    static QColor surfaceBase();
    static QColor surfaceRaised();
    static QColor surfaceHover();
    static QColor borderRest();
    static QColor textPrimary();
    static QColor textMuted();

    // Procedural sci-fi HUD geometry helpers
    static QPainterPath chamferedPath(const QRectF &r, qreal tl, qreal tr, qreal br, qreal bl);
    static QPainterPath cyberButtonPath(const QRectF &r, qreal bevel = 7.0);
    static QPainterPath hexPath(const QRectF &r);

    static void drawNeonPath(QPainter *p,
                             const QPainterPath &path,
                             const QColor &color,
                             qreal width = 1.2,
                             bool glow = false,
                             int glowAlpha = 52);

    static void drawCornerTicks(QPainter *p,
                                const QRectF &r,
                                const QColor &color,
                                qreal len = 5.0);

    static void drawChevron(QPainter *p,
                            const QRectF &r,
                            bool up,
                            const QColor &color);
};
