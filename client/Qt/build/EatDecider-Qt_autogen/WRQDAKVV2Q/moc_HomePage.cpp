/****************************************************************************
** Meta object code from reading C++ file 'HomePage.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/presentation/pages/HomePage.h"
#include <QtNetwork/QSslError>
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'HomePage.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPEHomePageENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPEHomePageENDCLASS = QtMocHelpers::stringData(
    "eatdecider::presentation::HomePage",
    "onStartLottery",
    "",
    "onRedraw",
    "onNavigate",
    "onCurrentPoiChanged",
    "onIsSpinningChanged"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPEHomePageENDCLASS_t {
    uint offsetsAndSizes[14];
    char stringdata0[35];
    char stringdata1[15];
    char stringdata2[1];
    char stringdata3[9];
    char stringdata4[11];
    char stringdata5[20];
    char stringdata6[20];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPEHomePageENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPEHomePageENDCLASS_t qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPEHomePageENDCLASS = {
    {
        QT_MOC_LITERAL(0, 34),  // "eatdecider::presentation::Hom..."
        QT_MOC_LITERAL(35, 14),  // "onStartLottery"
        QT_MOC_LITERAL(50, 0),  // ""
        QT_MOC_LITERAL(51, 8),  // "onRedraw"
        QT_MOC_LITERAL(60, 10),  // "onNavigate"
        QT_MOC_LITERAL(71, 19),  // "onCurrentPoiChanged"
        QT_MOC_LITERAL(91, 19)   // "onIsSpinningChanged"
    },
    "eatdecider::presentation::HomePage",
    "onStartLottery",
    "",
    "onRedraw",
    "onNavigate",
    "onCurrentPoiChanged",
    "onIsSpinningChanged"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSeatdeciderSCOPEpresentationSCOPEHomePageENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
       5,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   44,    2, 0x08,    1 /* Private */,
       3,    0,   45,    2, 0x08,    2 /* Private */,
       4,    0,   46,    2, 0x08,    3 /* Private */,
       5,    0,   47,    2, 0x08,    4 /* Private */,
       6,    0,   48,    2, 0x08,    5 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject eatdecider::presentation::HomePage::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPEHomePageENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSeatdeciderSCOPEpresentationSCOPEHomePageENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPEHomePageENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<HomePage, std::true_type>,
        // method 'onStartLottery'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onRedraw'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onNavigate'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onCurrentPoiChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onIsSpinningChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void eatdecider::presentation::HomePage::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<HomePage *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->onStartLottery(); break;
        case 1: _t->onRedraw(); break;
        case 2: _t->onNavigate(); break;
        case 3: _t->onCurrentPoiChanged(); break;
        case 4: _t->onIsSpinningChanged(); break;
        default: ;
        }
    }
    (void)_a;
}

const QMetaObject *eatdecider::presentation::HomePage::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *eatdecider::presentation::HomePage::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPEHomePageENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int eatdecider::presentation::HomePage::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 5)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 5;
    }
    return _id;
}
QT_WARNING_POP
