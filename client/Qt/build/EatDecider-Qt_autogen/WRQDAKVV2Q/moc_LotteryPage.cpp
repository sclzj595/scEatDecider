/****************************************************************************
** Meta object code from reading C++ file 'LotteryPage.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/presentation/pages/LotteryPage.h"
#include <QtGui/qtextcursor.h>
#include <QtNetwork/QSslError>
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'LotteryPage.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPELotteryPageENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPELotteryPageENDCLASS = QtMocHelpers::stringData(
    "eatdecider::presentation::LotteryPage",
    "onCurrentPoiChanged",
    "",
    "onIsSpinningChanged",
    "onRemainingCountChanged",
    "onPoolTotalChanged",
    "onRedraw",
    "onNavigate",
    "onFinish"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPELotteryPageENDCLASS_t {
    uint offsetsAndSizes[18];
    char stringdata0[38];
    char stringdata1[20];
    char stringdata2[1];
    char stringdata3[20];
    char stringdata4[24];
    char stringdata5[19];
    char stringdata6[9];
    char stringdata7[11];
    char stringdata8[9];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPELotteryPageENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPELotteryPageENDCLASS_t qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPELotteryPageENDCLASS = {
    {
        QT_MOC_LITERAL(0, 37),  // "eatdecider::presentation::Lot..."
        QT_MOC_LITERAL(38, 19),  // "onCurrentPoiChanged"
        QT_MOC_LITERAL(58, 0),  // ""
        QT_MOC_LITERAL(59, 19),  // "onIsSpinningChanged"
        QT_MOC_LITERAL(79, 23),  // "onRemainingCountChanged"
        QT_MOC_LITERAL(103, 18),  // "onPoolTotalChanged"
        QT_MOC_LITERAL(122, 8),  // "onRedraw"
        QT_MOC_LITERAL(131, 10),  // "onNavigate"
        QT_MOC_LITERAL(142, 8)   // "onFinish"
    },
    "eatdecider::presentation::LotteryPage",
    "onCurrentPoiChanged",
    "",
    "onIsSpinningChanged",
    "onRemainingCountChanged",
    "onPoolTotalChanged",
    "onRedraw",
    "onNavigate",
    "onFinish"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSeatdeciderSCOPEpresentationSCOPELotteryPageENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
       7,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   56,    2, 0x08,    1 /* Private */,
       3,    0,   57,    2, 0x08,    2 /* Private */,
       4,    0,   58,    2, 0x08,    3 /* Private */,
       5,    0,   59,    2, 0x08,    4 /* Private */,
       6,    0,   60,    2, 0x08,    5 /* Private */,
       7,    0,   61,    2, 0x08,    6 /* Private */,
       8,    0,   62,    2, 0x08,    7 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject eatdecider::presentation::LotteryPage::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPELotteryPageENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSeatdeciderSCOPEpresentationSCOPELotteryPageENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPELotteryPageENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<LotteryPage, std::true_type>,
        // method 'onCurrentPoiChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onIsSpinningChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onRemainingCountChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onPoolTotalChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onRedraw'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onNavigate'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onFinish'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void eatdecider::presentation::LotteryPage::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<LotteryPage *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->onCurrentPoiChanged(); break;
        case 1: _t->onIsSpinningChanged(); break;
        case 2: _t->onRemainingCountChanged(); break;
        case 3: _t->onPoolTotalChanged(); break;
        case 4: _t->onRedraw(); break;
        case 5: _t->onNavigate(); break;
        case 6: _t->onFinish(); break;
        default: ;
        }
    }
    (void)_a;
}

const QMetaObject *eatdecider::presentation::LotteryPage::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *eatdecider::presentation::LotteryPage::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPELotteryPageENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int eatdecider::presentation::LotteryPage::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 7)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 7)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 7;
    }
    return _id;
}
QT_WARNING_POP
