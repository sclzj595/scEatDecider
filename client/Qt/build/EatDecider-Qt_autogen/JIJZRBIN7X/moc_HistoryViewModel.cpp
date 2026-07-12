/****************************************************************************
** Meta object code from reading C++ file 'HistoryViewModel.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/application/viewmodels/HistoryViewModel.h"
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'HistoryViewModel.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEHistoryViewModelENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEHistoryViewModelENDCLASS = QtMocHelpers::stringData(
    "eatdecider::application::HistoryViewModel",
    "historyListChanged",
    "",
    "loadHistory",
    "submitFeedback",
    "recordId",
    "feedbackType",
    "deleteRecord",
    "historyList"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEHistoryViewModelENDCLASS_t {
    uint offsetsAndSizes[18];
    char stringdata0[42];
    char stringdata1[19];
    char stringdata2[1];
    char stringdata3[12];
    char stringdata4[15];
    char stringdata5[9];
    char stringdata6[13];
    char stringdata7[13];
    char stringdata8[12];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEHistoryViewModelENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEHistoryViewModelENDCLASS_t qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEHistoryViewModelENDCLASS = {
    {
        QT_MOC_LITERAL(0, 41),  // "eatdecider::application::Hist..."
        QT_MOC_LITERAL(42, 18),  // "historyListChanged"
        QT_MOC_LITERAL(61, 0),  // ""
        QT_MOC_LITERAL(62, 11),  // "loadHistory"
        QT_MOC_LITERAL(74, 14),  // "submitFeedback"
        QT_MOC_LITERAL(89, 8),  // "recordId"
        QT_MOC_LITERAL(98, 12),  // "feedbackType"
        QT_MOC_LITERAL(111, 12),  // "deleteRecord"
        QT_MOC_LITERAL(124, 11)   // "historyList"
    },
    "eatdecider::application::HistoryViewModel",
    "historyListChanged",
    "",
    "loadHistory",
    "submitFeedback",
    "recordId",
    "feedbackType",
    "deleteRecord",
    "historyList"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSeatdeciderSCOPEapplicationSCOPEHistoryViewModelENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
       4,   14, // methods
       1,   48, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   38,    2, 0x06,    2 /* Public */,

 // methods: name, argc, parameters, tag, flags, initial metatype offsets
       3,    0,   39,    2, 0x02,    3 /* Public */,
       4,    2,   40,    2, 0x02,    4 /* Public */,
       7,    1,   45,    2, 0x02,    7 /* Public */,

 // signals: parameters
    QMetaType::Void,

 // methods: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::Int,    5,    6,
    QMetaType::Void, QMetaType::QString,    5,

 // properties: name, type, flags
       8, QMetaType::QVariantList, 0x00015001, uint(0), 0,

       0        // eod
};

Q_CONSTINIT const QMetaObject eatdecider::application::HistoryViewModel::staticMetaObject = { {
    QMetaObject::SuperData::link<sc::BaseViewModel::staticMetaObject>(),
    qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEHistoryViewModelENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSeatdeciderSCOPEapplicationSCOPEHistoryViewModelENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEHistoryViewModelENDCLASS_t,
        // property 'historyList'
        QtPrivate::TypeAndForceComplete<QVariantList, std::true_type>,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<HistoryViewModel, std::true_type>,
        // method 'historyListChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'loadHistory'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'submitFeedback'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'deleteRecord'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>
    >,
    nullptr
} };

void eatdecider::application::HistoryViewModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<HistoryViewModel *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->historyListChanged(); break;
        case 1: _t->loadHistory(); break;
        case 2: _t->submitFeedback((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 3: _t->deleteRecord((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (HistoryViewModel::*)();
            if (_t _q_method = &HistoryViewModel::historyListChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
    }else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<HistoryViewModel *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QVariantList*>(_v) = _t->historyList(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    } else if (_c == QMetaObject::BindableProperty) {
    }
}

const QMetaObject *eatdecider::application::HistoryViewModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *eatdecider::application::HistoryViewModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEHistoryViewModelENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return sc::BaseViewModel::qt_metacast(_clname);
}

int eatdecider::application::HistoryViewModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = sc::BaseViewModel::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 4)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 4)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 4;
    }else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    }
    return _id;
}

// SIGNAL 0
void eatdecider::application::HistoryViewModel::historyListChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}
QT_WARNING_POP
