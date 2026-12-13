#pragma once

#include <QtQml/qqmlregistration.h>

#include <QColor>
#include <QObject>

class OklchColor : public QObject {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY colorChanged FINAL)
    Q_PROPERTY(qreal lightness READ lightness WRITE setLightness NOTIFY lightnessChanged FINAL)
    Q_PROPERTY(qreal chroma READ chroma WRITE setChroma NOTIFY chromaChanged FINAL)
    Q_PROPERTY(qreal hue READ hue WRITE setHue NOTIFY hueChanged FINAL)
    Q_PROPERTY(qreal alpha READ alpha WRITE setAlpha NOTIFY alphaChanged FINAL)

public:
    explicit OklchColor(QObject *parent = nullptr);
    explicit OklchColor(const QColor &color, QObject *parent = nullptr);

    QColor color() const;
    void setColor(const QColor &color);

    qreal lightness() const;
    void setLightness(qreal lightness);

    qreal chroma() const;
    void setChroma(qreal chroma);

    qreal hue() const;
    void setHue(qreal hue);

    qreal alpha() const;
    void setAlpha(qreal alpha);

signals:
    void colorChanged();
    void lightnessChanged();
    void chromaChanged();
    void hueChanged();
    void alphaChanged();

private:
    void assign(qreal lightness, qreal chroma, qreal hue, qreal alpha);

    qreal m_lightness = 0.0;
    qreal m_chroma = 0.0;
    qreal m_hue = 0.0;
    qreal m_alpha = 1.0;
};
