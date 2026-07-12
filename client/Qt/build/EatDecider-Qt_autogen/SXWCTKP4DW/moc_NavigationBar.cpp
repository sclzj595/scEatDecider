/****************************************************************************
** Meta object code from reading C++ file 'NavigationBar.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/presentation/widgets/NavigationBar.h"
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'NavigationBar.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.5.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {

#ifdef QT_MOC_HAS_STRINGDATA
struct qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPENavigationBarENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPENavigationBarENDCLASS = QtMocHelpers::stringData(
    "eatdecider::presentation::NavigationBar",
    "homeClicked",
    "",
    "historyClicked",
    "settingsClicked",
    "onHomeClicked",
    "onHistoryClicked",
    "onSettingsClicked"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPENavigationBarENDCLASS_t {
    uint offsetsAndSizes[16];
    char stringdata0[40];
    char stringdata1[12];
    char stringdata2[1];
    char stringdata3[15];
    char stringdata4[16];
    char stringdata5[14];
    char stringdata6[17];
    char stringdata7[18];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPENavigationBarENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPENavigationBarENDCLASS_t qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPENavigationBarENDCLASS = {
    {
        QT_MOC_LITERAL(0, 39),  // "eatdecider::presentation::Nav..."
        QT_MOC_LITERAL(40, 11),  // "homeClicked"
        QT_MOC_LITERAL(52, 0),  // ""
        QT_MOC_LITERAL(53, 14),  // "historyClicked"
        QT_MOC_LITERAL(68, 15),  // "settingsClicked"
        QT_MOC_LITERAL(84, 13),  // "onHomeClicked"
        QT_MOC_LITERAL(98, 16),  // "onHistoryClicked"
        QT_MOC_LITERAL(115, 17)   // "onSettingsClicked"
    },
    "eatdecider::presentation::NavigationBar",
    "homeClicked",
    "",
    "historyClicked",
    "settingsClicked",
    "onHomeClicked",
    "onHistoryClicked",
    "onSettingsClicked"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSeatdeciderSCOPEpresentationSCOPENavigationBarENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
       6,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   50,    2, 0x06,    1 /* Public */,
       3,    0,   51,    2, 0x06,    2 /* Public */,
       4,    0,   52,    2, 0x06,    3 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       5,    0,   53,    2, 0x08,    4 /* Private */,
       6,    0,   54,    2, 0x08,    5 /* Private */,
       7,    0,   55,    2, 0x08,    6 /* Private */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject eatdecider::presentation::NavigationBar::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPENavigationBarENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSeatdeciderSCOPEpresentationSCOPENavigationBarENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPENavigationBarENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<NavigationBar, std::true_type>,
        // method 'homeClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'historyClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'settingsClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onHomeClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onHistoryClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onSettingsClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void eatdecider::presentation::NavigationBar::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<NavigationBar *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->homeClicked(); break;
        case 1: _t->historyClicked(); break;
        case 2: _t->settingsClicked(); break;
        case 3: _t->onHomeClicked(); break;
        case 4: _t->onHistoryClicked(); break;
        case 5: _t->onSettingsClicked(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (NavigationBar::*)();
            if (_t _q_method = &NavigationBar::homeClicked; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (NavigationBar::*)();
            if (_t _q_method = &NavigationBar::historyClicked; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (NavigationBar::*)();
            if (_t _q_method = &NavigationBar::settingsClicked; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
    }
    (void)_a;
}

const QMetaObject *eatdecider::presentation::NavigationBar::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *eatdecider::presentation::NavigationBar::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPENavigationBarENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int eatdecider::presentation::NavigationBar::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 6)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 6)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 6;
    }
    return _id;
}

// SIGNAL 0
void eatdecider::presentation::NavigationBar::homeClicked()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void eatdecider::presentation::NavigationBar::historyClicked()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void eatdecider::presentation::NavigationBar::settingsClicked()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}
QT_WARNING_POP
