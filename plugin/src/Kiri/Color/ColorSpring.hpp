#pragma once

#include <QtQml/qqmlregistration.h>
#include <QtQuick/private/qquickanimation_p.h>
#include <QtQuick/private/qquickspringanimation_p.h>

#include <Kiri/Core/qt_macros.hpp>
#include <QColor>
#include <QHash>
#include <QQmlProperty>

class ColorSpring : public QQuickAbstractAnimation {
    Q_OBJECT
    QML_ELEMENT
    Q_CLASSINFO("DefaultProperty", "animation")

    BINDABLE_PROP_INIT_VAL_RW(ColorSpring, QQuickSpringAnimation *, TRIV, animation, TRIV, setAnimation, nullptr);

public:
    struct State {
        bool initialized = false;
        QColor lastColor;
        qreal lightness = 0.0;
        qreal chroma = 0.0;
        qreal hue = 0.0;
        qreal alpha = 1.0;
        qreal lightnessVelocity = 0.0;
        qreal chromaVelocity = 0.0;
        qreal hueVelocity = 0.0;
        qreal alphaVelocity = 0.0;
        qreal targetLightness = 0.0;
        qreal targetChroma = 0.0;
        qreal targetHue = 0.0;
        qreal targetAlpha = 1.0;
    };

    explicit ColorSpring(QObject *parent = nullptr);

    QAbstractAnimationJob *transition(QQuickStateActions &actions,
                                      QQmlProperties &modified,
                                      TransitionDirection direction,
                                      QObject *defaultTarget = nullptr) override;

private:
    QHash<QQmlProperty, State> m_states;
};
