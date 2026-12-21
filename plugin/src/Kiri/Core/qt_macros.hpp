#pragma once

#include <algorithm>
#include <QProperty>
#include <type_traits>

template <typename T>
using SetterType = std::conditional_t<std::is_arithmetic_v<T> || std::is_enum_v<T>, T, const T &>;

#define NONE_GET(ClassName, Type, Name)

#define TRIV_GET(ClassName, Type, Name) \
public:                                 \
    Type Name() const { return m_##Name; };

#define NONTRIV_GET(ClassName, Type, Name) \
public:                                    \
    Type Name() const;

#define NONE_SET(ClassName, Type, Name, Setter)

#define TRIV_SET(ClassName, Type, Name, Setter) \
public:                                         \
    void Setter(SetterType<Type> value) { m_##Name = value; };

template <typename T>
constexpr T clampUnit(T value) {
    return std::clamp<T>(value, T(0), T(1));
}

#define ZERO_ONE_SET(ClassName, Type, Name, Setter) \
public:                                             \
    void Setter(SetterType<Type> value) { m_##Name = clampUnit(value); };

template <typename T>
constexpr T clampPositive(T value) {
    return std::max<T>(value, T(0));
}

#define GT_ZERO_SET(ClassName, Type, Name, Setter) \
public:                                            \
    void Setter(SetterType<Type> value) { m_##Name = clampPositive(value); };

#define NONTRIV_SET(ClassName, Type, Name, Setter) \
public:                                            \
    void Setter(SetterType<Type> value);

#define GETSET(GetKind, SetKind, ClassName, Type, Name, Setter) \
    GetKind##_GET(ClassName, Type, Name) SetKind##_SET(ClassName, Type, Name, Setter)

#define READWRITE_QPROP(Type, Name, Setter) \
    Q_PROPERTY(Type Name READ Name WRITE Setter NOTIFY Name##Changed FINAL)

#define READONLY_QPROP(Type, Name) \
    Q_PROPERTY(Type Name READ Name NOTIFY Name##Changed FINAL)

#define BINDABLE_PROP_BASE(ClassName, Type, GetKind, Name, SetKind, Setter) \
    GETSET(GetKind, SetKind, ClassName, Type, Name, Setter)                 \
public:                                                                     \
    QBindable<Type> bindable_##Name() { return &m_##Name; }                 \
Q_SIGNALS:                                                                  \
    void Name##Changed();

#define BINDABLE_PROP(ClassName, Type, GetKind, Name, SetKind, Setter)  \
    BINDABLE_PROP_BASE(ClassName, Type, GetKind, Name, SetKind, Setter) \
private:                                                                \
    Q_OBJECT_BINDABLE_PROPERTY(ClassName, Type, m_##Name, &ClassName::Name##Changed)

#define BINDABLE_PROP_INIT_VAL(ClassName, Type, GetKind, Name, SetKind, Setter, Value) \
    BINDABLE_PROP_BASE(ClassName, Type, GetKind, Name, SetKind, Setter)                \
private:                                                                               \
    Q_OBJECT_BINDABLE_PROPERTY_WITH_ARGS(ClassName, Type, m_##Name, Value, &ClassName::Name##Changed)

#define BINDABLE_PROP_RW(ClassName, Type, GetKind, Name, SetKind, Setter) \
    BINDABLE_PROP(ClassName, Type, GetKind, Name, SetKind, Setter)        \
    READWRITE_QPROP(Type, Name, Setter)

#define BINDABLE_PROP_INIT_VAL_RW(ClassName, Type, GetKind, Name, SetKind, Setter, Value) \
    BINDABLE_PROP_INIT_VAL(ClassName, Type, GetKind, Name, SetKind, Setter, Value)        \
    READWRITE_QPROP(Type, Name, Setter)

#define BINDABLE_PROP_RO(ClassName, Type, GetKind, Name)  \
    BINDABLE_PROP(ClassName, Type, GetKind, Name, NONE, ) \
    READONLY_QPROP(Type, Name)

#define BINDABLE_PROP_INIT_VAL_RO(ClassName, Type, GetKind, Name, Value)  \
    BINDABLE_PROP_INIT_VAL(ClassName, Type, GetKind, Name, NONE, , Value) \
    READONLY_QPROP(Type, Name)
