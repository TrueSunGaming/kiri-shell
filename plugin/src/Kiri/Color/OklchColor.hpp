#pragma once

#include <QtQml/qqmlregistration.h>

#include <Kiri/Core/qt_macros.hpp>
#include <QColor>
#include <QObject>

struct Oklch {
    qreal lightness;
    qreal chroma;
    qreal hue;
    qreal alpha;
};

Oklch oklchFromColor(const QColor &color);
QColor oklchToColor(qreal lightness, qreal chroma, qreal hue, qreal alpha = 1.0);

class OklchColor : public QObject {
    Q_OBJECT
    QML_ELEMENT

    BINDABLE_PROP_RW(OklchColor, QColor, TRIV, color, NONTRIV, setColor);
    BINDABLE_PROP_RW(OklchColor, qreal, TRIV, lightness, ZERO_ONE, setLightness);
    BINDABLE_PROP_RW(OklchColor, qreal, TRIV, chroma, GT_ZERO, setChroma);
    BINDABLE_PROP_RW(OklchColor, qreal, TRIV, hue, NONTRIV, setHue);
    BINDABLE_PROP_INIT_VAL_RW(OklchColor, qreal, TRIV, alpha, ZERO_ONE, setAlpha, 1.0);

    BINDABLE_PROP_RO(OklchColor, QColor, TRIV, onColor);
    BINDABLE_PROP_RO(OklchColor, QColor, TRIV, secondaryOnColor);
    BINDABLE_PROP_RO(OklchColor, QColor, TRIV, disabledOnColor);

    BINDABLE_PROP_RO(OklchColor, QColor, TRIV, hoverColor);
    BINDABLE_PROP_RO(OklchColor, QColor, TRIV, activeColor);
    BINDABLE_PROP_RO(OklchColor, QColor, TRIV, focusColor);
    BINDABLE_PROP_RO(OklchColor, QColor, TRIV, secondaryColor);

public:
    explicit OklchColor(QObject *parent = nullptr);
    explicit OklchColor(const QColor &color, QObject *parent = nullptr);

    Q_INVOKABLE qreal contrastRatio(OklchColor *other) const;
    Q_INVOKABLE QColor lerpLightness(qreal goal, qreal amount) const;
    Q_INVOKABLE QColor lighten(qreal amount) const;
    Q_INVOKABLE QColor darken(qreal amount) const;
};
