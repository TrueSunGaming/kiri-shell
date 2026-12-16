#pragma once

#include <QtQml/qqmlregistration.h>

#include <QColor>
#include <QObject>
#include <QString>

#include "../ColorPalette.hpp"
#include "../qt_macros.hpp"

#define RO_COLOR(name) BINDABLE_PROP_RO(ControlTheme, QColor, TRIV, name)
#define RW_COLOR(name, setter) BINDABLE_PROP_RW(ControlTheme, QColor, TRIV, name, TRIV, setter)

class ControlTheme : public QObject {
    Q_OBJECT
    QML_ELEMENT

    BINDABLE_PROP_RW(ControlTheme, QString, TRIV, name, TRIV, setName);
    BINDABLE_PROP_RW(ControlTheme, ColorPalette *, TRIV, palette, TRIV, setPalette);

public:
    explicit ControlTheme(QObject *parent = nullptr);

    void registerSelf();
    void makeCurrent();
};

#undef RO_COLOR
#undef RW_COLOR
