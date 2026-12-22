#pragma once

#include <QtQml/qqmlregistration.h>

#include <Kiri/Core/qt_macros.hpp>
#include <QList>
#include <QObject>

enum class BarPosition {
    Left,
    Center,
    Right
};

class BarLayout : public QObject {
    Q_OBJECT
    QML_ELEMENT

    Q_ENUM(BarPosition);

    BINDABLE_PROP_RW(BarLayout, QList<QString>, TRIV, leftItems, TRIV, setLeftItems);
    BINDABLE_PROP_RW(BarLayout, QList<QString>, TRIV, centerItems, TRIV, setCenterItems);
    BINDABLE_PROP_RW(BarLayout, QList<QString>, TRIV, rightItems, TRIV, setRightItems);

public:
    explicit BarLayout(QObject *parent = nullptr);
};
