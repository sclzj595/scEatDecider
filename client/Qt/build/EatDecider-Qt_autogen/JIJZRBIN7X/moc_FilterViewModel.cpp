/****************************************************************************
** Meta object code from reading C++ file 'FilterViewModel.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/application/viewmodels/FilterViewModel.h"
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'FilterViewModel.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEFilterViewModelENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEFilterViewModelENDCLASS = QtMocHelpers::stringData(
    "eatdecider::application::FilterViewModel",
    "distanceChanged",
    "",
    "budgetChanged",
    "categoryChanged",
    "distance",
    "budget",
    "category"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEFilterViewModelENDCLASS_t {
    uint offsetsAndSizes[16];
    char stringdata0[41];
    char stringdata1[16];
    char stringdata2[1];
    char stringdata3[14];
    char stringdata4[16];
    char stringdata5[9];
    char stringdata6[7];
    char stringdata7[9];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEFilterViewModelENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEFilterViewModelENDCLASS_t qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEFilterViewModelENDCLASS = {
    {
        QT_MOC_LITERAL(0, 40),  // "eatdecider::application::Filt..."
        QT_MOC_LITERAL(41, 15),  // "distanceChanged"
        QT_MOC_LITERAL(57, 0),  // ""
        QT_MOC_LITERAL(58, 13),  // "budgetChanged"
        QT_MOC_LITERAL(72, 15),  // "categoryChanged"
        QT_MOC_LITERAL(88, 8),  // "distance"
        QT_MOC_LITERAL(97, 6),  // "budget"
        QT_MOC_LITERAL(104, 8)   // "category"
    },
    "eatdecider::application::FilterViewModel",
    "distanceChanged",
    "",
    "budgetChanged",
    "categoryChanged",
    "distance",
    "budget",
    "category"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSeatdeciderSCOPEapplicationSCOPEFilterViewModelENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
       3,   14, // methods
       3,   35, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   32,    2, 0x06,    4 /* Public */,
       3,    0,   33,    2, 0x06,    5 /* Public */,
       4,    0,   34,    2, 0x06,    6 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // properties: name, type, flags
       5, QMetaType::Int, 0x00015103, uint(0), 0,
       6, QMetaType::Int, 0x00015103, uint(1), 0,
       7, QMetaType::QString, 0x00015103, uint(2), 0,

       0        // eod
};

Q_CONSTINIT const QMetaObject eatdecider::application::FilterViewModel::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEFilterViewModelENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSeatdeciderSCOPEapplicationSCOPEFilterViewModelENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEFilterViewModelENDCLASS_t,
        // property 'distance'
        QtPrivate::TypeAndForceComplete<int, std::true_type>,
        // property 'budget'
        QtPrivate::TypeAndForceComplete<int, std::true_type>,
        // property 'category'
        QtPrivate::TypeAndForceComplete<QString, std::true_type>,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<FilterViewModel, std::true_type>,
        // method 'distanceChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'budgetChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'categoryChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void eatdecider::application::FilterViewModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<FilterViewModel *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->distanceChanged(); break;
        case 1: _t->budgetChanged(); break;
        case 2: _t->categoryChanged(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (FilterViewModel::*)();
            if (_t _q_method = &FilterViewModel::distanceChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (FilterViewModel::*)();
            if (_t _q_method = &FilterViewModel::budgetChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (FilterViewModel::*)();
            if (_t _q_method = &FilterViewModel::categoryChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
    }else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<FilterViewModel *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< int*>(_v) = _t->distance(); break;
        case 1: *reinterpret_cast< int*>(_v) = _t->budget(); break;
        case 2: *reinterpret_cast< QString*>(_v) = _t->category(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
        auto *_t = static_cast<FilterViewModel *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: _t->setDistance(*reinterpret_cast< int*>(_v)); break;
        case 1: _t->setBudget(*reinterpret_cast< int*>(_v)); break;
        case 2: _t->setCategory(*reinterpret_cast< QString*>(_v)); break;
        default: break;
        }
    } else if (_c == QMetaObject::ResetProperty) {
    } else if (_c == QMetaObject::BindableProperty) {
    }
    (void)_a;
}

const QMetaObject *eatdecider::application::FilterViewModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *eatdecider::application::FilterViewModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEFilterViewModelENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int eatdecider::application::FilterViewModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 3)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 3;
    }else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    }
    return _id;
}

// SIGNAL 0
void eatdecider::application::FilterViewModel::distanceChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void eatdecider::application::FilterViewModel::budgetChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void eatdecider::application::FilterViewModel::categoryChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}
QT_WARNING_POP
