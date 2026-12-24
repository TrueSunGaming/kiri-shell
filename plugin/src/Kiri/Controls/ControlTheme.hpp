#pragma once

#include <QtQml/qqmlregistration.h>

#include <Kiri/Color/ColorPalette.hpp>
#include <Kiri/Core/qt_macros.hpp>
#include <QColor>
#include <QObject>
#include <QString>

#define RO_PROP(type, name) BINDABLE_PROP_RO(ControlTheme, type, TRIV, name)
#define RW_PROP(type, name, Name) BINDABLE_PROP_RW(ControlTheme, type, TRIV, name, TRIV, set##Name)

#define RO_REAL(name) RO_PROP(qreal, name)
#define RW_REAL(name, Name) RW_PROP(qreal, name, Name)

#define RO_COLOR(name) RO_PROP(QColor, name)
#define RW_COLOR(name, Name) RW_PROP(QColor, name, Name)

#define COLOR_VARIANTS(name, Name) \
    RO_COLOR(on##Name);            \
    RO_COLOR(secondaryOn##Name);   \
    RO_COLOR(disabledOn##Name);    \
    RO_COLOR(name##Hover);         \
    RO_COLOR(name##Active);        \
    RO_COLOR(name##Focus);         \
    RO_COLOR(secondary##Name);

class ControlTheme : public QObject {
    Q_OBJECT
    QML_ELEMENT

    RW_PROP(QString, name, Name);
    RW_PROP(ColorPalette *, palette, Palette);

    RW_REAL(fontSize, FontSize);
    BINDABLE_PROP_RW(ControlTheme, QString, TRIV, fontFamily, TRIV, setFontFamily);
    BINDABLE_PROP_RW(ControlTheme, int, TRIV, fontWeight, TRIV, setFontWeight);
    BINDABLE_PROP_RW(ControlTheme, int, TRIV, fontBoldWeight, TRIV, setFontBoldWeight);
    BINDABLE_PROP_INIT_VAL_RW(ControlTheme, qreal, TRIV, sizeRatio, TRIV, setSizeRatio, 1.618);

    RO_REAL(sizeMicro);
    RO_REAL(sizeXXS);
    RO_REAL(sizeXS);
    RO_REAL(sizeS);
    RO_REAL(sizeM);
    RO_REAL(sizeL);
    RO_REAL(sizeXL);
    RO_REAL(sizeXXL);

    RO_COLOR(accentBg);
    COLOR_VARIANTS(accentBg, AccentBg);

public:
    explicit ControlTheme(QObject *parent = nullptr);

    Q_INVOKABLE void registerSelf();
    Q_INVOKABLE void makeCurrent();

    Q_INVOKABLE qreal relativeSize(qreal base, qreal steps) const;

private:
    void setRelativeSizeBinding(QBindable<qreal> prop, qreal steps);
    void setRelativeSizeBindings();
};

#undef RO_PROP
#undef RW_PROP
#undef RO_REAL
#undef RW_REAL
#undef RO_COLOR
#undef RW_COLOR
#undef COLOR_VARIANTS
