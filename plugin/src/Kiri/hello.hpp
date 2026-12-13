#pragma once

#include <QtQml/qqmlregistration.h>

#include <iostream>
#include <QObject>
#include <QString>

class Hello : public QObject {
    Q_OBJECT
    QML_ELEMENT

public:
    explicit Hello(QObject *parent = nullptr) : QObject(parent) {
        std::cout << "Hello, world!" << std::endl;
    }

    Q_INVOKABLE QString getValue();
};
