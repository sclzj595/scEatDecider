/****************************************************************************
** Meta object code from reading C++ file 'LotteryViewModel.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/application/viewmodels/LotteryViewModel.h"
#include <QtNetwork/QSslError>
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'LotteryViewModel.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPELotteryViewModelENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPELotteryViewModelENDCLASS = QtMocHelpers::stringData(
    "eatdecider::application::LotteryViewModel",
    "currentPoiChanged",
    "",
    "isSpinningChanged",
    "remainingCountChanged",
    "poolTotalChanged",
    "sessionIdChanged",
    "lotteryFinished",
    "startLottery",
    "location",
    "filter",
    "draw",
    "redraw",
    "finish",
    "currentPoi",
    "isSpinning",
    "remainingCount",
    "poolTotal",
    "sessionId"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPELotteryViewModelENDCLASS_t {
    uint offsetsAndSizes[38];
    char stringdata0[42];
    char stringdata1[18];
    char stringdata2[1];
    char stringdata3[18];
    char stringdata4[22];
    char stringdata5[17];
    char stringdata6[17];
    char stringdata7[16];
    char stringdata8[13];
    char stringdata9[9];
    char stringdata10[7];
    char stringdata11[5];
    char stringdata12[7];
    char stringdata13[7];
    char stringdata14[11];
    char stringdata15[11];
    char stringdata16[15];
    char stringdata17[10];
    char stringdata18[10];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPELotteryViewModelENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPELotteryViewModelENDCLASS_t qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPELotteryViewModelENDCLASS = {
    {
        QT_MOC_LITERAL(0, 41),  // "eatdecider::application::Lott..."
        QT_MOC_LITERAL(42, 17),  // "currentPoiChanged"
        QT_MOC_LITERAL(60, 0),  // ""
        QT_MOC_LITERAL(61, 17),  // "isSpinningChanged"
        QT_MOC_LITERAL(79, 21),  // "remainingCountChanged"
        QT_MOC_LITERAL(101, 16),  // "poolTotalChanged"
        QT_MOC_LITERAL(118, 16),  // "sessionIdChanged"
        QT_MOC_LITERAL(135, 15),  // "lotteryFinished"
        QT_MOC_LITERAL(151, 12),  // "startLottery"
        QT_MOC_LITERAL(164, 8),  // "location"
        QT_MOC_LITERAL(173, 6),  // "filter"
        QT_MOC_LITERAL(180, 4),  // "draw"
        QT_MOC_LITERAL(185, 6),  // "redraw"
        QT_MOC_LITERAL(192, 6),  // "finish"
        QT_MOC_LITERAL(199, 10),  // "currentPoi"
        QT_MOC_LITERAL(210, 10),  // "isSpinning"
        QT_MOC_LITERAL(221, 14),  // "remainingCount"
        QT_MOC_LITERAL(236, 9),  // "poolTotal"
        QT_MOC_LITERAL(246, 9)   // "sessionId"
    },
    "eatdecider::application::LotteryViewModel",
    "currentPoiChanged",
    "",
    "isSpinningChanged",
    "remainingCountChanged",
    "poolTotalChanged",
    "sessionIdChanged",
    "lotteryFinished",
    "startLottery",
    "location",
    "filter",
    "draw",
    "redraw",
    "finish",
    "currentPoi",
    "isSpinning",
    "remainingCount",
    "poolTotal",
    "sessionId"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSeatdeciderSCOPEapplicationSCOPELotteryViewModelENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
      10,   14, // methods
       5,   88, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       6,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   74,    2, 0x06,    6 /* Public */,
       3,    0,   75,    2, 0x06,    7 /* Public */,
       4,    0,   76,    2, 0x06,    8 /* Public */,
       5,    0,   77,    2, 0x06,    9 /* Public */,
       6,    0,   78,    2, 0x06,   10 /* Public */,
       7,    0,   79,    2, 0x06,   11 /* Public */,

 // methods: name, argc, parameters, tag, flags, initial metatype offsets
       8,    2,   80,    2, 0x02,   12 /* Public */,
      11,    0,   85,    2, 0x02,   15 /* Public */,
      12,    0,   86,    2, 0x02,   16 /* Public */,
      13,    0,   87,    2, 0x02,   17 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // methods: parameters
    QMetaType::Void, QMetaType::QVariant, QMetaType::QVariant,    9,   10,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // properties: name, type, flags
      14, QMetaType::QVariant, 0x00015001, uint(0), 0,
      15, QMetaType::Bool, 0x00015001, uint(1), 0,
      16, QMetaType::Int, 0x00015001, uint(2), 0,
      17, QMetaType::Int, 0x00015001, uint(3), 0,
      18, QMetaType::QString, 0x00015001, uint(4), 0,

       0        // eod
};

Q_CONSTINIT const QMetaObject eatdecider::application::LotteryViewModel::staticMetaObject = { {
    QMetaObject::SuperData::link<sc::BaseViewModel::staticMetaObject>(),
    qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPELotteryViewModelENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSeatdeciderSCOPEapplicationSCOPELotteryViewModelENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPELotteryViewModelENDCLASS_t,
        // property 'currentPoi'
        QtPrivate::TypeAndForceComplete<QVariant, std::true_type>,
        // property 'isSpinning'
        QtPrivate::TypeAndForceComplete<bool, std::true_type>,
        // property 'remainingCount'
        QtPrivate::TypeAndForceComplete<int, std::true_type>,
        // property 'poolTotal'
        QtPrivate::TypeAndForceComplete<int, std::true_type>,
        // property 'sessionId'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<LotteryViewModel, std::true_type>,
        // method 'currentPoiChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'isSpinningChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'remainingCountChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'poolTotalChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'sessionIdChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'lotteryFinished'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'startLottery'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QVariant &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QVariant &, std::false_type>,
        // method 'draw'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'redraw'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'finish'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void eatdecider::application::LotteryViewModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<LotteryViewModel *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->currentPoiChanged(); break;
        case 1: _t->isSpinningChanged(); break;
        case 2: _t->remainingCountChanged(); break;
        case 3: _t->poolTotalChanged(); break;
        case 4: _t->sessionIdChanged(); break;
        case 5: _t->lotteryFinished(); break;
        case 6: _t->startLottery((*reinterpret_cast< std::add_pointer_t<QVariant>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QVariant>>(_a[2]))); break;
        case 7: _t->draw(); break;
        case 8: _t->redraw(); break;
        case 9: _t->finish(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (LotteryViewModel::*)();
            if (_t _q_method = &LotteryViewModel::currentPoiChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (LotteryViewModel::*)();
            if (_t _q_method = &LotteryViewModel::isSpinningChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (LotteryViewModel::*)();
            if (_t _q_method = &LotteryViewModel::remainingCountChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (LotteryViewModel::*)();
            if (_t _q_method = &LotteryViewModel::poolTotalChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (LotteryViewModel::*)();
            if (_t _q_method = &LotteryViewModel::sessionIdChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (LotteryViewModel::*)();
            if (_t _q_method = &LotteryViewModel::lotteryFinished; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 5;
                return;
            }
        }
    }else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<LotteryViewModel *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QVariant*>(_v) = _t->currentPoi(); break;
        case 1: *reinterpret_cast< bool*>(_v) = _t->isSpinning(); break;
        case 2: *reinterpret_cast< int*>(_v) = _t->remainingCount(); break;
        case 3: *reinterpret_cast< int*>(_v) = _t->poolTotal(); break;
        case 4: *reinterpret_cast< QString*>(_v) = _t->sessionId(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    } else if (_c == QMetaObject::BindableProperty) {
    }
}

const QMetaObject *eatdecider::application::LotteryViewModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *eatdecider::application::LotteryViewModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPELotteryViewModelENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return sc::BaseViewModel::qt_metacast(_clname);
}

int eatdecider::application::LotteryViewModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = sc::BaseViewModel::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 10)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 10)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 10;
    }else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    }
    return _id;
}

// SIGNAL 0
void eatdecider::application::LotteryViewModel::currentPoiChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void eatdecider::application::LotteryViewModel::isSpinningChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void eatdecider::application::LotteryViewModel::remainingCountChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void eatdecider::application::LotteryViewModel::poolTotalChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void eatdecider::application::LotteryViewModel::sessionIdChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void eatdecider::application::LotteryViewModel::lotteryFinished()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}
QT_WARNING_POP
