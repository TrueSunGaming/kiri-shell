#pragma once

#include <QtQml/qqmlregistration.h>

#include <QColor>
#include <QObject>
#include <QString>

#include "../Color/ColorPalette.hpp"
#include "../qt_macros.hpp"

#define RO_COLOR(name) BINDABLE_PROP_RO(ControlTheme, QColor, TRIV, name)
#define RW_COLOR(name, setter) BINDABLE_PROP_RW(ControlTheme, QColor, TRIV, name, TRIV, setter)

#define COLOR_VARIANTS(name, Name) \
    RO_COLOR(on##Name);            \
    RO_COLOR(secondaryOn##Name);   \
    RO_COLOR(disabledOn##Name);    \
    RO_COLOR(name##Hover);         \
    RO_COLOR(name##Active);        \
    RO_COLOR(name##Focus);

class ControlTheme : public QObject {
    Q_OBJECT
    QML_ELEMENT

    BINDABLE_PROP_RW(ControlTheme, QString, TRIV, name, TRIV, setName);
    BINDABLE_PROP_RW(ControlTheme, ColorPalette *, TRIV, palette, TRIV, setPalette);

    RO_COLOR(accentBg);
    COLOR_VARIANTS(accentBg, AccentBg);

public:
    explicit ControlTheme(QObject *parent = nullptr);

    Q_INVOKABLE void registerSelf();
    Q_INVOKABLE void makeCurrent();
};

#undef RO_COLOR
#undef RW_COLOR
#undef COLOR_VARIANTS
