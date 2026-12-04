#include "neurogridstyle.h"

#include <QAbstractButton>
#include <QAbstractSlider>
#include <QAbstractSpinBox>
#include <QComboBox>
#include <QHeaderView>
#include <QLineEdit>
#include <QLinearGradient>
#include <QPainter>
#include <QPen>
#include <QStyleOption>
#include <QStyleOptionButton>
#include <QStyleOptionComboBox>
#include <QStyleOptionGroupBox>
#include <QStyleOptionHeader>
#include <QStyleOptionMenuItem>
#include <QStyleOptionProgressBar>
#include <QStyleOptionSlider>
#include <QStyleOptionSpinBox>
#include <QStyleOptionTab>
#include <QStyleOptionToolButton>
#include <QStyleOptionViewItem>
#include <QTabBar>
#include <QWidget>
#include <QtMath>

// ============================================================================
// Palette constants
// ============================================================================

QColor NeuroGridStyle::neonCyan()      { return QColor(0, 255, 255); }       // #00FFFF
QColor NeuroGridStyle::neonMagenta()   { return QColor(255, 0, 255); }       // #FF00FF
QColor NeuroGridStyle::neonViolet()    { return QColor(124, 58, 237); }      // #7C3AED
QColor NeuroGridStyle::surfaceDeep()   { return QColor(7, 11, 18); }         // #070B12
QColor NeuroGridStyle::surfaceBase()   { return QColor(10, 16, 26); }        // #0A101A
QColor NeuroGridStyle::surfaceRaised() { return QColor(15, 24, 38); }        // #0F1826
QColor NeuroGridStyle::surfaceHover()  { return QColor(20, 34, 54); }        // #142236
QColor NeuroGridStyle::borderRest()    { return QColor(28, 72, 88); }        // #1C4858
QColor NeuroGridStyle::textPrimary()   { return QColor(232, 252, 255); }     // #E8FCFF
QColor NeuroGridStyle::textMuted()     { return QColor(114, 160, 174); }     // #72A0AE

// ============================================================================
// Construction & Polish
// ============================================================================

NeuroGridStyle::NeuroGridStyle()
    : QProxyStyle(QStringLiteral("fusion"))
{
    setObjectName(QStringLiteral("Neuro-Grid"));
}

void NeuroGridStyle::polish(QWidget *widget)
{
    QProxyStyle::polish(widget);
    if (!widget) {
        return;
    }
    if (qobject_cast<QAbstractButton *>(widget)
        || qobject_cast<QComboBox *>(widget)
        || qobject_cast<QAbstractSlider *>(widget)
        || qobject_cast<QAbstractSpinBox *>(widget)
        || qobject_cast<QLineEdit *>(widget)
        || qobject_cast<QTabBar *>(widget)
        || qobject_cast<QHeaderView *>(widget)) {
        widget->setAttribute(Qt::WA_Hover, true);
    }
}

void NeuroGridStyle::unpolish(QWidget *widget)
{
    QProxyStyle::unpolish(widget);
}

QPalette NeuroGridStyle::standardPalette() const
{
    QPalette pal;
    pal.setColor(QPalette::Window, surfaceDeep());
    pal.setColor(QPalette::WindowText, textPrimary());
    pal.setColor(QPalette::Base, surfaceBase());
    pal.setColor(QPalette::AlternateBase, QColor(12, 20, 32));
    pal.setColor(QPalette::ToolTipBase, QColor(8, 13, 22));
    pal.setColor(QPalette::ToolTipText, textPrimary());
    pal.setColor(QPalette::Text, textPrimary());
    pal.setColor(QPalette::PlaceholderText, textMuted());
    pal.setColor(QPalette::Button, surfaceRaised());
    pal.setColor(QPalette::ButtonText, textPrimary());
    pal.setColor(QPalette::BrightText, neonCyan());
    pal.setColor(QPalette::Link, neonCyan());
    pal.setColor(QPalette::LinkVisited, neonMagenta());
    pal.setColor(QPalette::Highlight, QColor(0, 210, 220));
    pal.setColor(QPalette::HighlightedText, QColor(5, 8, 15));
    pal.setColor(QPalette::Light, QColor(34, 92, 112));
    pal.setColor(QPalette::Midlight, QColor(24, 58, 72));
    pal.setColor(QPalette::Mid, borderRest());
    pal.setColor(QPalette::Dark, QColor(5, 8, 14));
    pal.setColor(QPalette::Shadow, QColor(0, 0, 0));

    // Disabled group
    pal.setColor(QPalette::Disabled, QPalette::WindowText, textMuted());
    pal.setColor(QPalette::Disabled, QPalette::Text, textMuted());
    pal.setColor(QPalette::Disabled, QPalette::ButtonText, textMuted());
    pal.setColor(QPalette::Disabled, QPalette::Highlight, QColor(28, 54, 66));
    pal.setColor(QPalette::Disabled, QPalette::HighlightedText, textMuted());
    return pal;
}

// ============================================================================
// Procedural Sci-Fi Geometry Helpers
// ============================================================================

QPainterPath NeuroGridStyle::chamferedPath(const QRectF &r, qreal tl, qreal tr, qreal br, qreal bl)
{
    const qreal maxC = qMin(r.width(), r.height()) * 0.45;
    tl = qBound(0.0, tl, maxC);
    tr = qBound(0.0, tr, maxC);
    br = qBound(0.0, br, maxC);
    bl = qBound(0.0, bl, maxC);

    QPainterPath path;
    path.moveTo(r.left() + tl, r.top());
    path.lineTo(r.right() - tr, r.top());
    if (tr > 0.0) path.lineTo(r.right(), r.top() + tr);
    path.lineTo(r.right(), r.bottom() - br);
    if (br > 0.0) path.lineTo(r.right() - br, r.bottom());
    path.lineTo(r.left() + bl, r.bottom());
    if (bl > 0.0) path.lineTo(r.left(), r.bottom() - bl);
    path.lineTo(r.left(), r.top() + tl);
    path.closeSubpath();
    return path;
}

QPainterPath NeuroGridStyle::cyberButtonPath(const QRectF &r, qreal bevel)
{
    // Asymmetric cyberpunk chamfer: pronounced cut on top-left & bottom-right
    return chamferedPath(r, bevel, 2.0, bevel, 2.0);
}

QPainterPath NeuroGridStyle::hexPath(const QRectF &r)
{
    const QPointF c = r.center();
    const qreal rx = r.width() * 0.48;
    const qreal ry = r.height() * 0.48;
    QPainterPath path;
    for (int i = 0; i < 6; ++i) {
        const qreal angle = qDegreesToRadians(60.0 * i - 30.0);
        const QPointF pt(c.x() + rx * qCos(angle), c.y() + ry * qSin(angle));
        if (i == 0) path.moveTo(pt);
        else path.lineTo(pt);
    }
    path.closeSubpath();
    return path;
}

void NeuroGridStyle::drawNeonPath(QPainter *p,
                                  const QPainterPath &path,
                                  const QColor &color,
                                  qreal width,
                                  bool glow,
                                  int glowAlpha)
{
    p->save();
    p->setBrush(Qt::NoBrush);
    if (glow) {
        QColor outer = color;
        outer.setAlpha(glowAlpha);
        p->setPen(QPen(outer, width + 3.0, Qt::SolidLine, Qt::FlatCap, Qt::MiterJoin));
        p->drawPath(path);

        QColor mid = color;
        mid.setAlpha(qMin(255, glowAlpha + 48));
        p->setPen(QPen(mid, width + 1.2, Qt::SolidLine, Qt::FlatCap, Qt::MiterJoin));
        p->drawPath(path);
    }
    p->setPen(QPen(color, width, Qt::SolidLine, Qt::FlatCap, Qt::MiterJoin));
    p->drawPath(path);
    p->restore();
}

void NeuroGridStyle::drawCornerTicks(QPainter *p, const QRectF &r, const QColor &color, qreal len)
{
    p->save();
    p->setPen(QPen(color, 1.4, Qt::SolidLine, Qt::SquareCap, Qt::MiterJoin));
    // Top-right L tick
    p->drawLine(QPointF(r.right() - len, r.top()), QPointF(r.right(), r.top()));
    p->drawLine(QPointF(r.right(), r.top()), QPointF(r.right(), r.top() + len));
    // Bottom-left L tick
    p->drawLine(QPointF(r.left(), r.bottom() - len), QPointF(r.left(), r.bottom()));
    p->drawLine(QPointF(r.left(), r.bottom()), QPointF(r.left() + len, r.bottom()));
    p->restore();
}

void NeuroGridStyle::drawChevron(QPainter *p, const QRectF &r, bool up, const QColor &color)
{
    p->save();
    p->setRenderHint(QPainter::Antialiasing, true);
    p->setPen(QPen(color, 1.7, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    const QPointF c = r.center();
    const qreal w = qMin(r.width(), r.height()) * 0.28;
    const qreal h = w * 0.58;
    if (up) {
        p->drawLine(QPointF(c.x() - w, c.y() + h), QPointF(c.x(), c.y() - h));
        p->drawLine(QPointF(c.x(), c.y() - h), QPointF(c.x() + w, c.y() + h));
    } else {
        p->drawLine(QPointF(c.x() - w, c.y() - h), QPointF(c.x(), c.y() + h));
        p->drawLine(QPointF(c.x(), c.y() + h), QPointF(c.x() + w, c.y() - h));
    }
    p->restore();
}

// ============================================================================
// Metrics & Hints
// ============================================================================

int NeuroGridStyle::pixelMetric(PixelMetric metric,
                                const QStyleOption *option,
                                const QWidget *widget) const
{
    switch (metric) {
    case PM_ButtonMargin:
        return 7;
    case PM_ButtonShiftHorizontal:
    case PM_ButtonShiftVertical:
        return 1;
    case PM_DefaultFrameWidth:
        return 1;
    case PM_IndicatorWidth:
    case PM_IndicatorHeight:
        return 18;
    case PM_ExclusiveIndicatorWidth:
    case PM_ExclusiveIndicatorHeight:
        return 18;
    case PM_CheckBoxLabelSpacing:
    case PM_RadioButtonLabelSpacing:
        return 8;
    case PM_ScrollBarExtent:
        return 10;
    case PM_ScrollBarSliderMin:
        return 32;
    case PM_SliderThickness:
        return 22;
    case PM_SliderControlThickness:
        return 18;
    case PM_SliderLength:
        return 16;
    case PM_TabBarTabOverlap:
        return 2;
    case PM_TabBarTabHSpace:
        return 22;
    case PM_TabBarTabVSpace:
        return 10;
    case PM_MenuPanelWidth:
        return 2;
    case PM_MenuHMargin:
    case PM_MenuVMargin:
        return 4;
    case PM_SplitterWidth:
        return 4;
    default:
        return QProxyStyle::pixelMetric(metric, option, widget);
    }
}

int NeuroGridStyle::styleHint(StyleHint hint,
                              const QStyleOption *option,
                              const QWidget *widget,
                              QStyleHintReturn *returnData) const
{
    switch (hint) {
    case SH_EtchDisabledText:
        return 0;
    case SH_DitherDisabledText:
        return 0;
    case SH_Slider_AbsoluteSetButtons:
        return Qt::LeftButton | Qt::MiddleButton;
    case SH_ComboBox_PopupFrameStyle:
        return QFrame::StyledPanel;
    case SH_ItemView_ShowDecorationSelected:
        return 1;
    case SH_ToolTip_Mask:
    case SH_Menu_Mask:
        return 0;
    default:
        return QProxyStyle::styleHint(hint, option, widget, returnData);
    }
}

QSize NeuroGridStyle::sizeFromContents(ContentsType type,
                                       const QStyleOption *option,
                                       const QSize &size,
                                       const QWidget *widget) const
{
    QSize sz = QProxyStyle::sizeFromContents(type, option, size, widget);
    switch (type) {
    case CT_PushButton:
        sz.setWidth(qMax(sz.width() + 14, 72));
        sz.setHeight(qMax(sz.height() + 4, 30));
        return sz;
    case CT_LineEdit:
        sz.setHeight(qMax(sz.height() + 4, 28));
        return sz;
    case CT_ComboBox:
        sz.setHeight(qMax(sz.height() + 4, 30));
        return sz;
    case CT_SpinBox:
        sz.setHeight(qMax(sz.height() + 4, 28));
        return sz;
    case CT_MenuItem:
        sz.setHeight(qMax(sz.height() + 4, 26));
        return sz;
    case CT_ProgressBar:
        sz.setHeight(qMax(sz.height(), 18));
        return sz;
    default:
        return sz;
    }
}

// ============================================================================
// Primitive Elements
// ============================================================================

void NeuroGridStyle::drawPrimitive(PrimitiveElement element,
                                   const QStyleOption *option,
                                   QPainter *painter,
                                   const QWidget *widget) const
{
    if (!option || !painter) {
        return;
    }

    const bool enabled = option->state & State_Enabled;
    const bool hover   = enabled && (option->state & State_MouseOver);
    const bool focus   = enabled && (option->state & State_HasFocus);
    const bool sunken  = enabled && (option->state & (State_Sunken | State_On));

    switch (element) {
    case PE_FrameFocusRect:
        // Custom neon focus glow is painted directly by each widget
        return;

    case PE_FrameDefaultButton:
        return;

    case PE_PanelButtonCommand: {
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);

        const auto *btnOpt = qstyleoption_cast<const QStyleOptionButton *>(option);
        const bool isFlat    = btnOpt && (btnOpt->features & QStyleOptionButton::Flat);
        const bool isDefault = btnOpt && (btnOpt->features & QStyleOptionButton::DefaultButton);

        if (isFlat && !hover && !sunken && !focus) {
            painter->restore();
            return;
        }

        const QRectF r = QRectF(option->rect).adjusted(1.5, 1.5, -1.5, -1.5);
        const QPainterPath path = cyberButtonPath(r, 7.0);

        // Background gradient
        QLinearGradient bg(r.topLeft(), r.bottomLeft());
        if (!enabled) {
            bg.setColorAt(0.0, QColor(12, 17, 26));
            bg.setColorAt(1.0, QColor(9, 13, 20));
        } else if (sunken) {
            bg.setColorAt(0.0, QColor(18, 42, 60));
            bg.setColorAt(1.0, QColor(28, 16, 46));
        } else if (hover) {
            bg.setColorAt(0.0, QColor(22, 38, 60));
            bg.setColorAt(1.0, QColor(14, 24, 40));
        } else if (isDefault) {
            bg.setColorAt(0.0, QColor(14, 34, 48));
            bg.setColorAt(1.0, QColor(18, 16, 38));
        } else {
            bg.setColorAt(0.0, surfaceRaised());
            bg.setColorAt(1.0, surfaceBase());
        }
        painter->fillPath(path, bg);

        // Top cyber sheen hairline
        if (enabled && !sunken) {
            painter->save();
            painter->setClipPath(path);
            painter->setPen(QPen(QColor(0, 255, 255, hover ? 75 : 32), 1.0));
            painter->drawLine(QPointF(r.left() + 8, r.top() + 1), QPointF(r.right() - 4, r.top() + 1));
            painter->restore();
        }

        // Border & glow
        if (!enabled) {
            drawNeonPath(painter, path, QColor(26, 44, 56), 1.0, false);
        } else if (sunken) {
            drawNeonPath(painter, path, neonMagenta(), 1.5, true, 56);
        } else if (hover) {
            drawNeonPath(painter, path, neonCyan(), 1.4, true, 54);
            drawCornerTicks(painter, r, neonMagenta(), 5.0);
        } else if (focus) {
            drawNeonPath(painter, path, neonCyan(), 1.4, true, 44);
            drawCornerTicks(painter, r, neonCyan(), 4.5);
        } else if (isDefault) {
            QLinearGradient edgeGrad(r.topLeft(), r.bottomRight());
            edgeGrad.setColorAt(0.0, neonCyan());
            edgeGrad.setColorAt(1.0, neonMagenta());
            painter->setPen(QPen(QBrush(edgeGrad), 1.5, Qt::SolidLine, Qt::FlatCap, Qt::MiterJoin));
            painter->drawPath(path);
        } else {
            drawNeonPath(painter, path, borderRest(), 1.1, false);
            // Subtle left cyber status bar
            painter->setPen(QPen(QColor(0, 255, 255, 110), 1.6));
            painter->drawLine(QPointF(r.left() + 1.5, r.top() + 9.0),
                              QPointF(r.left() + 1.5, r.bottom() - 5.0));
        }

        painter->restore();
        return;
    }

    case PE_PanelButtonTool: {
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);
        const bool autoRaise = option->state & State_AutoRaise;
        if (autoRaise && !hover && !sunken && !focus) {
            painter->restore();
            return;
        }
        const QRectF r = QRectF(option->rect).adjusted(1.5, 1.5, -1.5, -1.5);
        const QPainterPath path = chamferedPath(r, 5.0, 2.0, 5.0, 2.0);
        if (sunken) {
            painter->fillPath(path, QColor(0, 255, 255, 36));
            drawNeonPath(painter, path, neonCyan(), 1.3, true, 42);
        } else if (hover) {
            painter->fillPath(path, QColor(0, 255, 255, 22));
            drawNeonPath(painter, path, QColor(0, 255, 255, 190), 1.1, false);
        } else if (!autoRaise) {
            painter->fillPath(path, surfaceRaised());
            drawNeonPath(painter, path, borderRest(), 1.0, false);
        }
        painter->restore();
        return;
    }

    case PE_IndicatorCheckBox: {
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);
        const QRectF r = QRectF(option->rect).adjusted(1.5, 1.5, -1.5, -1.5);
        const QPainterPath path = chamferedPath(r, 4.0, 1.5, 4.0, 1.5);

        const bool checked = option->state & State_On;
        const bool mixed   = option->state & State_NoChange;

        painter->fillPath(path, checked ? QColor(0, 255, 255, enabled ? 34 : 16) : surfaceDeep());

        QColor edge = borderRest();
        bool glow = false;
        if (!enabled) {
            edge = QColor(32, 50, 62);
        } else if (hover) {
            edge = neonMagenta();
            glow = true;
        } else if (checked || mixed || focus) {
            edge = neonCyan();
            glow = true;
        }
        drawNeonPath(painter, path, edge, 1.3, glow, 44);

        if (checked) {
            QColor checkCol = enabled ? neonCyan() : textMuted();
            painter->setPen(QPen(checkCol, 2.2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            const QPointF p1(r.left() + r.width() * 0.24, r.top() + r.height() * 0.54);
            const QPointF p2(r.left() + r.width() * 0.44, r.top() + r.height() * 0.74);
            const QPointF p3(r.left() + r.width() * 0.78, r.top() + r.height() * 0.28);
            painter->drawLine(p1, p2);
            painter->drawLine(p2, p3);
        } else if (mixed) {
            painter->setPen(QPen(enabled ? neonMagenta() : textMuted(), 2.2, Qt::SolidLine, Qt::RoundCap));
            painter->drawLine(QPointF(r.left() + 4.0, r.center().y()),
                              QPointF(r.right() - 4.0, r.center().y()));
        }
        painter->restore();
        return;
    }

    case PE_IndicatorRadioButton: {
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);
        const QRectF r = QRectF(option->rect).adjusted(1.5, 1.5, -1.5, -1.5);
        const QPainterPath hex = hexPath(r);
        const bool checked = option->state & State_On;

        painter->fillPath(hex, surfaceDeep());
        QColor edge = borderRest();
        bool glow = false;
        if (!enabled) {
            edge = QColor(32, 50, 62);
        } else if (hover) {
            edge = neonMagenta();
            glow = true;
        } else if (checked || focus) {
            edge = neonCyan();
            glow = true;
        }
        drawNeonPath(painter, hex, edge, 1.3, glow, 44);

        if (checked) {
            const QPainterPath innerHex = hexPath(r.adjusted(4.0, 4.0, -4.0, -4.0));
            painter->fillPath(innerHex, enabled ? neonCyan() : textMuted());
            if (enabled) {
                painter->setPen(Qt::NoPen);
                painter->setBrush(QColor(255, 255, 255, 220));
                painter->drawEllipse(r.center(), 1.6, 1.6);
            }
        }
        painter->restore();
        return;
    }

    case PE_PanelLineEdit: {
        // Avoid double border when QLineEdit is embedded inside QSpinBox or editable QComboBox
        if (widget && (qobject_cast<const QAbstractSpinBox *>(widget->parentWidget())
                       || qobject_cast<const QComboBox *>(widget->parentWidget()))) {
            return;
        }
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);
        const QRectF r = QRectF(option->rect).adjusted(0.8, 0.8, -0.8, -0.8);
        const QPainterPath path = chamferedPath(r, 4.5, 1.5, 4.5, 1.5);
        painter->fillPath(path, enabled ? surfaceDeep() : QColor(11, 15, 23));

        QColor edge = borderRest();
        if (!enabled) {
            edge = QColor(28, 42, 52);
        } else if (focus) {
            edge = neonCyan();
        } else if (hover) {
            edge = QColor(0, 210, 220);
        }
        drawNeonPath(painter, path, edge, focus ? 1.4 : 1.0, focus, 42);

        // Glowing bottom neon HUD rail on focus/hover
        if (enabled && (focus || hover)) {
            QLinearGradient rail(r.bottomLeft(), r.bottomRight());
            rail.setColorAt(0.0, focus ? neonCyan() : neonMagenta());
            rail.setColorAt(1.0, focus ? neonMagenta() : neonCyan());
            painter->setPen(QPen(QBrush(rail), 2.0));
            painter->drawLine(QPointF(r.left() + 3.0, r.bottom() - 0.5),
                              QPointF(r.right() - 6.0, r.bottom() - 0.5));
        }
        painter->restore();
        return;
    }

    case PE_FrameLineEdit:
        return;

    case PE_FrameTabWidget: {
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);
        const QRectF r = QRectF(option->rect).adjusted(0.8, 0.8, -0.8, -0.8);
        const QPainterPath path = chamferedPath(r, 0.0, 6.0, 6.0, 6.0);
        painter->fillPath(path, surfaceBase());
        drawNeonPath(painter, path, borderRest(), 1.1, false);
        painter->restore();
        return;
    }

    case PE_Frame:
    case PE_FrameGroupBox: {
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);
        const QRectF r = QRectF(option->rect).adjusted(0.8, 0.8, -0.8, -0.8);
        const QPainterPath path = chamferedPath(r, 6.0, 2.0, 6.0, 2.0);
        drawNeonPath(painter, path, borderRest(), 1.0, false);
        if (element == PE_FrameGroupBox) {
            drawCornerTicks(painter, r, QColor(0, 255, 255, 160), 6.0);
        }
        painter->restore();
        return;
    }

    case PE_PanelMenu:
    case PE_FrameMenu: {
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);
        const QRectF r = QRectF(option->rect).adjusted(0.8, 0.8, -0.8, -0.8);
        painter->fillRect(r, QColor(8, 12, 22, 248));
        painter->setPen(QPen(QColor(0, 255, 255, 150), 1.1));
        painter->drawRect(r);
        drawCornerTicks(painter, r.adjusted(1, 1, -1, -1), neonMagenta(), 5.0);
        painter->restore();
        return;
    }

    case PE_PanelTipLabel: {
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);
        const QRectF r = QRectF(option->rect).adjusted(0.8, 0.8, -0.8, -0.8);
        const QPainterPath path = chamferedPath(r, 5.0, 1.5, 5.0, 1.5);
        painter->fillPath(path, QColor(7, 11, 20, 245));
        drawNeonPath(painter, path, neonCyan(), 1.2, false);
        painter->restore();
        return;
    }

    case PE_PanelItemViewItem: {
        const auto *vopt = qstyleoption_cast<const QStyleOptionViewItem *>(option);
        const bool selected = option->state & State_Selected;
        if (selected || hover) {
            painter->save();
            painter->setRenderHint(QPainter::Antialiasing, true);
            const QRectF r = QRectF(option->rect).adjusted(1.0, 0.8, -1.0, -0.8);
            const QPainterPath path = chamferedPath(r, 4.0, 1.5, 4.0, 1.5);
            if (selected) {
                QLinearGradient sel(r.topLeft(), r.topRight());
                sel.setColorAt(0.0, QColor(0, 255, 255, 56));
                sel.setColorAt(1.0, QColor(124, 58, 237, 48));
                painter->fillPath(path, sel);
                painter->setPen(QPen(QColor(0, 255, 255, 180), 1.0));
                painter->drawPath(path);
                // Crisp left neon bar
                painter->fillRect(QRectF(r.left(), r.top() + 3.0, 2.5, r.height() - 6.0), neonCyan());
            } else if (hover) {
                painter->fillPath(path, QColor(0, 255, 255, 22));
                painter->setPen(QPen(QColor(0, 255, 255, 90), 1.0));
                painter->drawPath(path);
            }
            painter->restore();
            return;
        }
        QProxyStyle::drawPrimitive(element, vopt ? vopt : option, painter, widget);
        return;
    }

    default:
        QProxyStyle::drawPrimitive(element, option, painter, widget);
        return;
    }
}

// ============================================================================
// Control Elements
// ============================================================================

void NeuroGridStyle::drawControl(ControlElement element,
                                 const QStyleOption *option,
                                 QPainter *painter,
                                 const QWidget *widget) const
{
    if (!option || !painter) {
        return;
    }

    switch (element) {
    case CE_ProgressBarGroove: {
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);
        const QRectF r = QRectF(option->rect).adjusted(0.8, 0.8, -0.8, -0.8);
        const QPainterPath path = chamferedPath(r, 5.0, 2.0, 5.0, 2.0);
        painter->fillPath(path, surfaceDeep());

        // Subtle diagonal cyber grid lines inside empty trough
        painter->save();
        painter->setClipPath(path);
        painter->setPen(QPen(QColor(0, 255, 255, 18), 1.0));
        for (qreal x = r.left() - r.height(); x < r.right() + r.height(); x += 10.0) {
            painter->drawLine(QPointF(x, r.bottom()), QPointF(x + r.height(), r.top()));
        }
        painter->restore();

        drawNeonPath(painter, path, borderRest(), 1.1, false);
        painter->restore();
        return;
    }

    case CE_ProgressBarContents: {
        const auto *pb = qstyleoption_cast<const QStyleOptionProgressBar *>(option);
        if (!pb) {
            QProxyStyle::drawControl(element, option, painter, widget);
            return;
        }
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);

        const QRectF full = QRectF(pb->rect).adjusted(2.0, 2.0, -2.0, -2.0);
        const bool busy = (pb->minimum == 0 && pb->maximum == 0);
        qreal frac = 0.0;
        if (!busy && pb->maximum > pb->minimum) {
            frac = qBound(0.0,
                          static_cast<qreal>(pb->progress - pb->minimum)
                              / static_cast<qreal>(pb->maximum - pb->minimum),
                          1.0);
        } else if (busy) {
            frac = 0.35;
        }

        if (frac > 0.001) {
            QRectF fillR = full;
            fillR.setWidth(qMax(6.0, full.width() * frac));
            const QPainterPath path = chamferedPath(fillR, 4.0, 1.5, 4.0, 1.5);

            QLinearGradient grad(full.topLeft(), full.topRight());
            grad.setColorAt(0.0, neonCyan());
            grad.setColorAt(0.55, neonViolet());
            grad.setColorAt(1.0, neonMagenta());
            painter->fillPath(path, grad);

            // Leading bright plasma edge
            painter->setPen(QPen(QColor(255, 255, 255, 210), 1.8));
            painter->drawLine(QPointF(fillR.right() - 1.0, fillR.top() + 2.0),
                              QPointF(fillR.right() - 1.0, fillR.bottom() - 2.0));
        }
        painter->restore();
        return;
    }

    case CE_ProgressBarLabel: {
        const auto *pb = qstyleoption_cast<const QStyleOptionProgressBar *>(option);
        if (!pb || pb->text.isEmpty()) return;
        painter->save();
        QFont f = painter->font();
        f.setBold(true);
        painter->setFont(f);
        // Subtle dark text shadow for razor readability over cyan/magenta bar
        painter->setPen(QColor(4, 7, 14, 220));
        painter->drawText(pb->rect.translated(1, 1), Qt::AlignCenter, pb->text);
        painter->setPen(QColor(245, 255, 255));
        painter->drawText(pb->rect, Qt::AlignCenter, pb->text);
        painter->restore();
        return;
    }

    case CE_TabBarTabShape: {
        const auto *tab = qstyleoption_cast<const QStyleOptionTab *>(option);
        if (!tab) {
            QProxyStyle::drawControl(element, option, painter, widget);
            return;
        }
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);

        const bool selected = tab->state & State_Selected;
        const bool hover    = tab->state & State_MouseOver;
        QRectF r = QRectF(tab->rect).adjusted(1.0, selected ? 1.0 : 3.0, -1.0, selected ? 1.0 : 0.0);

        const QPainterPath path = chamferedPath(r, 8.0, 3.0, 0.0, 0.0);
        if (selected) {
            QLinearGradient bg(r.topLeft(), r.bottomLeft());
            bg.setColorAt(0.0, QColor(18, 34, 52));
            bg.setColorAt(1.0, surfaceBase());
            painter->fillPath(path, bg);
            drawNeonPath(painter, path, QColor(0, 255, 255, 210), 1.2, false);
            // Glowing neon cyan top indicator rail
            painter->setPen(QPen(neonCyan(), 2.4));
            painter->drawLine(QPointF(r.left() + 8.0, r.top() + 1.0),
                              QPointF(r.right() - 3.0, r.top() + 1.0));
        } else {
            painter->fillPath(path, hover ? QColor(16, 26, 42) : surfaceDeep());
            drawNeonPath(painter, path, hover ? QColor(255, 0, 255, 160) : borderRest(), 1.0, false);
            if (hover) {
                painter->setPen(QPen(neonMagenta(), 1.8));
                painter->drawLine(QPointF(r.left() + 8.0, r.top() + 1.0),
                                  QPointF(r.right() - 3.0, r.top() + 1.0));
            }
        }
        painter->restore();
        return;
    }

    case CE_TabBarTabLabel: {
        const auto *tab = qstyleoption_cast<const QStyleOptionTab *>(option);
        if (!tab) {
            QProxyStyle::drawControl(element, option, painter, widget);
            return;
        }
        QStyleOptionTab copy(*tab);
        const bool selected = tab->state & State_Selected;
        copy.palette.setColor(QPalette::WindowText, selected ? neonCyan() : textPrimary());
        copy.palette.setColor(QPalette::ButtonText, selected ? neonCyan() : textPrimary());
        QProxyStyle::drawControl(element, &copy, painter, widget);
        return;
    }

    case CE_MenuBarEmptyArea: {
        painter->save();
        painter->fillRect(option->rect, surfaceDeep());
        painter->setPen(QPen(QColor(0, 255, 255, 55), 1.0));
        painter->drawLine(option->rect.bottomLeft(), option->rect.bottomRight());
        painter->restore();
        return;
    }

    case CE_MenuBarItem: {
        const auto *mi = qstyleoption_cast<const QStyleOptionMenuItem *>(option);
        if (!mi) {
            QProxyStyle::drawControl(element, option, painter, widget);
            return;
        }
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);
        const bool active = (mi->state & State_Selected) && (mi->state & State_Enabled);
        const QRectF r = QRectF(mi->rect).adjusted(1.5, 2.0, -1.5, -2.0);
        if (active) {
            const QPainterPath path = chamferedPath(r, 4.0, 1.5, 4.0, 1.5);
            painter->fillPath(path, QColor(0, 255, 255, 36));
            drawNeonPath(painter, path, neonCyan(), 1.1, false);
        }
        painter->setPen(active ? neonCyan() : textPrimary());
        painter->drawText(mi->rect, Qt::AlignCenter | Qt::TextShowMnemonic, mi->text);
        painter->restore();
        return;
    }

    case CE_MenuItem: {
        const auto *mi = qstyleoption_cast<const QStyleOptionMenuItem *>(option);
        if (!mi) {
            QProxyStyle::drawControl(element, option, painter, widget);
            return;
        }
        if (mi->menuItemType == QStyleOptionMenuItem::Separator) {
            painter->save();
            const qreal y = mi->rect.center().y() + 0.5;
            QLinearGradient sep(mi->rect.left(), y, mi->rect.right(), y);
            sep.setColorAt(0.0, QColor(0, 255, 255, 0));
            sep.setColorAt(0.2, QColor(0, 255, 255, 110));
            sep.setColorAt(0.8, QColor(255, 0, 255, 110));
            sep.setColorAt(1.0, QColor(255, 0, 255, 0));
            painter->setPen(QPen(QBrush(sep), 1.0));
            painter->drawLine(QPointF(mi->rect.left() + 6, y), QPointF(mi->rect.right() - 6, y));
            painter->restore();
            return;
        }

        const bool selected = (mi->state & State_Selected) && (mi->state & State_Enabled);
        if (selected) {
            painter->save();
            painter->setRenderHint(QPainter::Antialiasing, true);
            const QRectF r = QRectF(mi->rect).adjusted(2.0, 1.0, -2.0, -1.0);
            const QPainterPath path = chamferedPath(r, 4.0, 1.5, 4.0, 1.5);
            QLinearGradient bg(r.topLeft(), r.topRight());
            bg.setColorAt(0.0, QColor(0, 255, 255, 58));
            bg.setColorAt(1.0, QColor(255, 0, 255, 36));
            painter->fillPath(path, bg);
            painter->setPen(QPen(QColor(0, 255, 255, 190), 1.0));
            painter->drawPath(path);
            painter->fillRect(QRectF(r.left(), r.top() + 3.0, 2.8, r.height() - 6.0), neonCyan());
            painter->restore();
        }

        // Delegate icon/shortcut/mnemonic layout to Fusion while keeping crisp bright text
        QStyleOptionMenuItem copy(*mi);
        copy.state &= ~State_Selected;
        copy.palette.setColor(QPalette::Text, selected ? neonCyan() : textPrimary());
        copy.palette.setColor(QPalette::ButtonText, selected ? neonCyan() : textPrimary());
        copy.palette.setColor(QPalette::WindowText, selected ? neonCyan() : textPrimary());
        QProxyStyle::drawControl(element, &copy, painter, widget);
        return;
    }

    case CE_HeaderSection: {
        const auto *hdr = qstyleoption_cast<const QStyleOptionHeader *>(option);
        painter->save();
        const bool hover = option->state & State_MouseOver;
        QLinearGradient bg(option->rect.topLeft(), option->rect.bottomLeft());
        bg.setColorAt(0.0, hover ? QColor(18, 34, 52) : QColor(12, 20, 32));
        bg.setColorAt(1.0, surfaceDeep());
        painter->fillRect(option->rect, bg);
        // Bottom cyan divider
        painter->setPen(QPen(hover ? neonCyan() : QColor(0, 255, 255, 95), 1.0));
        painter->drawLine(option->rect.bottomLeft(), option->rect.bottomRight());
        // Subtle right separator
        painter->setPen(QPen(borderRest(), 1.0));
        painter->drawLine(option->rect.topRight(), option->rect.bottomRight());
        painter->restore();
        Q_UNUSED(hdr);
        return;
    }

    case CE_Splitter: {
        painter->save();
        painter->fillRect(option->rect, surfaceDeep());
        const bool hover = option->state & State_MouseOver;
        painter->setPen(QPen(hover ? neonCyan() : QColor(28, 72, 88, 120), 1.0));
        if (option->state & State_Horizontal) {
            const int x = option->rect.center().x();
            painter->drawLine(x, option->rect.top() + 8, x, option->rect.bottom() - 8);
        } else {
            const int y = option->rect.center().y();
            painter->drawLine(option->rect.left() + 8, y, option->rect.right() - 8, y);
        }
        painter->restore();
        return;
    }

    default:
        QProxyStyle::drawControl(element, option, painter, widget);
        return;
    }
}

// ============================================================================
// Complex Controls (ComboBox, SpinBox, Slider, ScrollBar, GroupBox)
// ============================================================================

void NeuroGridStyle::drawComplexControl(ComplexControl control,
                                        const QStyleOptionComplex *option,
                                        QPainter *painter,
                                        const QWidget *widget) const
{
    if (!option || !painter) {
        return;
    }

    const bool enabled = option->state & State_Enabled;
    const bool hover   = enabled && (option->state & State_MouseOver);
    const bool focus   = enabled && (option->state & State_HasFocus);
    const bool sunken  = enabled && (option->state & State_Sunken);

    switch (control) {
    case CC_ComboBox: {
        const auto *cb = qstyleoption_cast<const QStyleOptionComboBox *>(option);
        if (!cb) {
            QProxyStyle::drawComplexControl(control, option, painter, widget);
            return;
        }
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);

        const QRectF r = QRectF(cb->rect).adjusted(1.0, 1.0, -1.0, -1.0);
        const QPainterPath path = cyberButtonPath(r, 6.0);
        painter->fillPath(path, cb->editable ? surfaceDeep() : (hover ? surfaceHover() : surfaceRaised()));

        QColor edge = borderRest();
        bool glow = false;
        if (!enabled) edge = QColor(26, 42, 52);
        else if (sunken) { edge = neonMagenta(); glow = true; }
        else if (focus || hover) { edge = neonCyan(); glow = true; }
        drawNeonPath(painter, path, edge, (focus || hover || sunken) ? 1.3 : 1.0, glow, 42);

        const QRect arrowR = subControlRect(CC_ComboBox, cb, SC_ComboBoxArrow, widget);
        // Subtle vertical divider before arrow
        painter->setPen(QPen(QColor(0, 255, 255, 65), 1.0));
        painter->drawLine(QPointF(arrowR.left(), r.top() + 5.0),
                          QPointF(arrowR.left(), r.bottom() - 5.0));

        drawChevron(painter, QRectF(arrowR), false,
                    enabled ? (hover || sunken ? neonMagenta() : neonCyan()) : textMuted());
        painter->restore();
        return;
    }

    case CC_SpinBox: {
        const auto *sb = qstyleoption_cast<const QStyleOptionSpinBox *>(option);
        if (!sb) {
            QProxyStyle::drawComplexControl(control, option, painter, widget);
            return;
        }
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);

        const QRectF r = QRectF(sb->rect).adjusted(1.0, 1.0, -1.0, -1.0);
        const QPainterPath path = chamferedPath(r, 5.0, 1.5, 5.0, 1.5);
        painter->fillPath(path, surfaceDeep());
        drawNeonPath(painter, path, focus ? neonCyan() : (hover ? QColor(0, 210, 220) : borderRest()),
                     focus ? 1.3 : 1.0, focus, 38);

        const QRect upR   = subControlRect(CC_SpinBox, sb, SC_SpinBoxUp, widget);
        const QRect downR = subControlRect(CC_SpinBox, sb, SC_SpinBoxDown, widget);
        const bool upHover   = hover && (sb->activeSubControls & SC_SpinBoxUp);
        const bool downHover = hover && (sb->activeSubControls & SC_SpinBoxDown);

        painter->setPen(QPen(QColor(0, 255, 255, 55), 1.0));
        painter->drawLine(QPointF(upR.left(), r.top() + 3.0), QPointF(upR.left(), r.bottom() - 3.0));

        drawChevron(painter, QRectF(upR), true,
                    enabled ? (upHover ? neonMagenta() : neonCyan()) : textMuted());
        drawChevron(painter, QRectF(downR), false,
                    enabled ? (downHover ? neonMagenta() : neonCyan()) : textMuted());
        painter->restore();
        return;
    }

    case CC_Slider: {
        const auto *sl = qstyleoption_cast<const QStyleOptionSlider *>(option);
        if (!sl) {
            QProxyStyle::drawComplexControl(control, option, painter, widget);
            return;
        }
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);

        const bool horiz = (sl->orientation == Qt::Horizontal);
        const QRect grooveR = subControlRect(CC_Slider, sl, SC_SliderGroove, widget);
        const QRect handleR = subControlRect(CC_Slider, sl, SC_SliderHandle, widget);

        // Slim cyber groove
        QRectF track;
        if (horiz) {
            track = QRectF(grooveR.left() + 4.0, grooveR.center().y() - 2.5, grooveR.width() - 8.0, 5.0);
        } else {
            track = QRectF(grooveR.center().x() - 2.5, grooveR.top() + 4.0, 5.0, grooveR.height() - 8.0);
        }
        const QPainterPath trackPath = chamferedPath(track, 2.0, 2.0, 2.0, 2.0);
        painter->fillPath(trackPath, surfaceDeep());
        painter->setPen(QPen(borderRest(), 1.0));
        painter->drawPath(trackPath);

        // Filled active portion (Cyan -> Violet -> Magenta)
        if (enabled) {
            QRectF fillR = track;
            if (horiz) {
                fillR.setRight(handleR.center().x());
            } else {
                fillR.setTop(handleR.center().y());
            }
            if (fillR.width() > 2.0 && fillR.height() > 2.0) {
                QLinearGradient grad = horiz
                    ? QLinearGradient(track.topLeft(), track.topRight())
                    : QLinearGradient(track.bottomLeft(), track.topLeft());
                grad.setColorAt(0.0, neonCyan());
                grad.setColorAt(0.6, neonViolet());
                grad.setColorAt(1.0, neonMagenta());
                painter->fillPath(chamferedPath(fillR, 2.0, 2.0, 2.0, 2.0), grad);
            }
        }

        // Cyber diamond/chamfered handle
        const QRectF hr = QRectF(handleR).adjusted(1.5, 1.5, -1.5, -1.5);
        const QPainterPath hPath = chamferedPath(hr, 4.5, 4.5, 4.5, 4.5);
        painter->fillPath(hPath, surfaceRaised());

        const bool handleActive = sunken || (hover && (sl->activeSubControls & SC_SliderHandle));
        const QColor hEdge = !enabled ? borderRest()
                             : (sunken ? neonMagenta() : (handleActive ? neonMagenta() : neonCyan()));
        drawNeonPath(painter, hPath, hEdge, 1.6, enabled && (handleActive || focus), 60);

        // Bright center plasma core
        painter->setPen(Qt::NoPen);
        painter->setBrush(enabled ? (handleActive ? neonMagenta() : neonCyan()) : textMuted());
        painter->drawEllipse(hr.center(), 2.3, 2.3);

        painter->restore();
        return;
    }

    case CC_ScrollBar: {
        const auto *sb = qstyleoption_cast<const QStyleOptionSlider *>(option);
        if (!sb) {
            QProxyStyle::drawComplexControl(control, option, painter, widget);
            return;
        }
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);

        // Minimalist invisible track
        painter->fillRect(sb->rect, surfaceDeep());

        const QRect sliderR = subControlRect(CC_ScrollBar, sb, SC_ScrollBarSlider, widget);
        if (sliderR.isValid()) {
            const bool horiz = (sb->orientation == Qt::Horizontal);
            QRectF r = horiz
                ? QRectF(sliderR).adjusted(2.0, 2.5, -2.0, -2.5)
                : QRectF(sliderR).adjusted(2.5, 2.0, -2.5, -2.0);
            const bool active = (sb->activeSubControls & SC_ScrollBarSlider) && (hover || sunken);
            QColor col = sunken ? neonMagenta()
                         : (active ? neonCyan() : QColor(0, 255, 255, 95));
            const QPainterPath p = chamferedPath(r, 2.5, 2.5, 2.5, 2.5);
            painter->fillPath(p, col);
        }
        painter->restore();
        return;
    }

    case CC_GroupBox: {
        const auto *gb = qstyleoption_cast<const QStyleOptionGroupBox *>(option);
        if (!gb) {
            QProxyStyle::drawComplexControl(control, option, painter, widget);
            return;
        }
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);

        const QRect textR  = subControlRect(CC_GroupBox, gb, SC_GroupBoxLabel, widget);
        const QRect frameR = subControlRect(CC_GroupBox, gb, SC_GroupBoxFrame, widget);

        const QRectF r = QRectF(frameR).adjusted(1.0, 1.0, -1.0, -1.0);
        const QPainterPath path = chamferedPath(r, 8.0, 2.0, 8.0, 2.0);
        painter->fillPath(path, QColor(10, 16, 26, 155));
        drawNeonPath(painter, path, borderRest(), 1.1, false);
        drawCornerTicks(painter, r, QColor(0, 255, 255, 190), 6.0);

        if (!gb->text.isEmpty()) {
            QFont f = painter->font();
            f.setBold(true);
            painter->setFont(f);
            painter->setPen(neonCyan());
            // Extend right bound so bold header text never clips prematurely
            QRect drawR = textR;
            drawR.setRight(qMax(textR.right(), gb->rect.right() - 12));
            const int flags = Qt::AlignVCenter | Qt::AlignLeft | Qt::TextHideMnemonic;
            painter->drawText(drawR, flags, gb->text);
        }

        if (gb->subControls & SC_GroupBoxCheckBox) {
            QStyleOptionButton cbOpt;
            cbOpt.QStyleOption::operator=(*gb);
            cbOpt.rect = subControlRect(CC_GroupBox, gb, SC_GroupBoxCheckBox, widget);
            drawPrimitive(PE_IndicatorCheckBox, &cbOpt, painter, widget);
        }

        painter->restore();
        return;
    }

    default:
        QProxyStyle::drawComplexControl(control, option, painter, widget);
        return;
    }
}
