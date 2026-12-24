#pragma once

#include <QtQml/qqmlregistration.h>

#include <QColor>
#include <QJSEngine>
#include <QObject>
#include <QQmlEngine>
#include <QVariantMap>

class OklchUtil : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    static OklchUtil *create(QQmlEngine *qmlEngine, QJSEngine *jsEngine);
    static OklchUtil *instance();

    Q_INVOKABLE static QColor toColor(qreal lightness, qreal chroma, qreal hue, qreal alpha = 1.0);
    Q_INVOKABLE static QVariantMap fromColor(const QColor &color);

    Q_INVOKABLE static QColor onColor(const QColor &background);
    Q_INVOKABLE static QColor onColor(const QColor &background, const QColor &behind);
    Q_INVOKABLE static QColor secondaryOnColor(const QColor &background);
    Q_INVOKABLE static QColor secondaryOnColor(const QColor &background, const QColor &behind);
    Q_INVOKABLE static QColor disabledOnColor(const QColor &background);
    Q_INVOKABLE static QColor disabledOnColor(const QColor &background, const QColor &behind);

    Q_INVOKABLE static qreal contrastRatio(const QColor &first, const QColor &second);

    Q_INVOKABLE static QColor lerpLightness(const QColor &color, qreal goal, qreal amount);
    Q_INVOKABLE static QColor lighten(const QColor &color, qreal amount);
    Q_INVOKABLE static QColor darken(const QColor &color, qreal amount);

    Q_INVOKABLE static QColor lerpChroma(const QColor &color, qreal goal, qreal amount);
    Q_INVOKABLE static QColor saturate(const QColor &color, qreal amount);
    Q_INVOKABLE static QColor desaturate(const QColor &color, qreal amount);

    Q_INVOKABLE static QColor hoverColor(const QColor &color);
    Q_INVOKABLE static QColor activeColor(const QColor &color);
    Q_INVOKABLE static QColor focusColor(const QColor &color);

    Q_INVOKABLE static QColor secondaryColor(const QColor &color);

private:
    explicit OklchUtil(QObject *parent = nullptr);

    static inline OklchUtil *s_instance = nullptr;
};
