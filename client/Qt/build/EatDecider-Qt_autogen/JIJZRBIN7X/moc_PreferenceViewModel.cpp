/****************************************************************************
** Meta object code from reading C++ file 'PreferenceViewModel.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/application/viewmodels/PreferenceViewModel.h"
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'PreferenceViewModel.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEPreferenceViewModelENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEPreferenceViewModelENDCLASS = QtMocHelpers::stringData(
    "eatdecider::application::PreferenceViewModel",
    "preferenceChanged",
    "",
    "isDirtyChanged",
    "errorOccurred",
    "message",
    "savedSuccessfully",
    "setFavoriteCategory",
    "category",
    "setPreferredBudget",
    "budget",
    "setMaxDistance",
    "distance",
    "setEnableNotification",
    "enabled",
    "setNotificationTime",
    "time",
    "save",
    "preference",
    "isDirty"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEPreferenceViewModelENDCLASS_t {
    uint offsetsAndSizes[40];
    char stringdata0[45];
    char stringdata1[18];
    char stringdata2[1];
    char stringdata3[15];
    char stringdata4[14];
    char stringdata5[8];
    char stringdata6[18];
    char stringdata7[20];
    char stringdata8[9];
    char stringdata9[19];
    char stringdata10[7];
    char stringdata11[15];
    char stringdata12[9];
    char stringdata13[22];
    char stringdata14[8];
    char stringdata15[20];
    char stringdata16[5];
    char stringdata17[5];
    char stringdata18[11];
    char stringdata19[8];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEPreferenceViewModelENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEPreferenceViewModelENDCLASS_t qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEPreferenceViewModelENDCLASS = {
    {
        QT_MOC_LITERAL(0, 44),  // "eatdecider::application::Pref..."
        QT_MOC_LITERAL(45, 17),  // "preferenceChanged"
        QT_MOC_LITERAL(63, 0),  // ""
        QT_MOC_LITERAL(64, 14),  // "isDirtyChanged"
        QT_MOC_LITERAL(79, 13),  // "errorOccurred"
        QT_MOC_LITERAL(93, 7),  // "message"
        QT_MOC_LITERAL(101, 17),  // "savedSuccessfully"
        QT_MOC_LITERAL(119, 19),  // "setFavoriteCategory"
        QT_MOC_LITERAL(139, 8),  // "category"
        QT_MOC_LITERAL(148, 18),  // "setPreferredBudget"
        QT_MOC_LITERAL(167, 6),  // "budget"
        QT_MOC_LITERAL(174, 14),  // "setMaxDistance"
        QT_MOC_LITERAL(189, 8),  // "distance"
        QT_MOC_LITERAL(198, 21),  // "setEnableNotification"
        QT_MOC_LITERAL(220, 7),  // "enabled"
        QT_MOC_LITERAL(228, 19),  // "setNotificationTime"
        QT_MOC_LITERAL(248, 4),  // "time"
        QT_MOC_LITERAL(253, 4),  // "save"
        QT_MOC_LITERAL(258, 10),  // "preference"
        QT_MOC_LITERAL(269, 7)   // "isDirty"
    },
    "eatdecider::application::PreferenceViewModel",
    "preferenceChanged",
    "",
    "isDirtyChanged",
    "errorOccurred",
    "message",
    "savedSuccessfully",
    "setFavoriteCategory",
    "category",
    "setPreferredBudget",
    "budget",
    "setMaxDistance",
    "distance",
    "setEnableNotification",
    "enabled",
    "setNotificationTime",
    "time",
    "save",
    "preference",
    "isDirty"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSeatdeciderSCOPEapplicationSCOPEPreferenceViewModelENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
      10,   14, // methods
       2,   96, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       4,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   74,    2, 0x06,    3 /* Public */,
       3,    0,   75,    2, 0x06,    4 /* Public */,
       4,    1,   76,    2, 0x06,    5 /* Public */,
       6,    0,   79,    2, 0x06,    7 /* Public */,

 // methods: name, argc, parameters, tag, flags, initial metatype offsets
       7,    1,   80,    2, 0x02,    8 /* Public */,
       9,    1,   83,    2, 0x02,   10 /* Public */,
      11,    1,   86,    2, 0x02,   12 /* Public */,
      13,    1,   89,    2, 0x02,   14 /* Public */,
      15,    1,   92,    2, 0x02,   16 /* Public */,
      17,    0,   95,    2, 0x02,   18 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    5,
    QMetaType::Void,

 // methods: parameters
    QMetaType::Void, QMetaType::QString,    8,
    QMetaType::Void, QMetaType::QString,   10,
    QMetaType::Void, QMetaType::Double,   12,
    QMetaType::Void, QMetaType::Bool,   14,
    QMetaType::Void, QMetaType::QString,   16,
    QMetaType::Bool,

 // properties: name, type, flags
      18, QMetaType::QVariant, 0x00015001, uint(0), 0,
      19, QMetaType::Bool, 0x00015001, uint(1), 0,

       0        // eod
};

Q_CONSTINIT const QMetaObject eatdecider::application::PreferenceViewModel::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEPreferenceViewModelENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSeatdeciderSCOPEapplicationSCOPEPreferenceViewModelENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEPreferenceViewModelENDCLASS_t,
        // property 'preference'
        QtPrivate::TypeAndForceComplete<QVariant, std::true_type>,
        // property 'isDirty'
        QtPrivate::TypeAndForceComplete<bool, std::true_type>,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<PreferenceViewModel, std::true_type>,
        // method 'preferenceChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'isDirtyChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'errorOccurred'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'savedSuccessfully'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'setFavoriteCategory'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'setPreferredBudget'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'setMaxDistance'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        // method 'setEnableNotification'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'setNotificationTime'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'save'
        QtPrivate::TypeAndForceComplete<bool, std::false_type>
    >,
    nullptr
} };

void eatdecider::application::PreferenceViewModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<PreferenceViewModel *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->preferenceChanged(); break;
        case 1: _t->isDirtyChanged(); break;
        case 2: _t->errorOccurred((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 3: _t->savedSuccessfully(); break;
        case 4: _t->setFavoriteCategory((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 5: _t->setPreferredBudget((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 6: _t->setMaxDistance((*reinterpret_cast< std::add_pointer_t<double>>(_a[1]))); break;
        case 7: _t->setEnableNotification((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 8: _t->setNotificationTime((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 9: { bool _r = _t->save();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (PreferenceViewModel::*)();
            if (_t _q_method = &PreferenceViewModel::preferenceChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (PreferenceViewModel::*)();
            if (_t _q_method = &PreferenceViewModel::isDirtyChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (PreferenceViewModel::*)(const QString & );
            if (_t _q_method = &PreferenceViewModel::errorOccurred; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (PreferenceViewModel::*)();
            if (_t _q_method = &PreferenceViewModel::savedSuccessfully; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 3;
                return;
            }
        }
    }else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<PreferenceViewModel *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QVariant*>(_v) = _t->preference(); break;
        case 1: *reinterpret_cast< bool*>(_v) = _t->isDirty(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    } else if (_c == QMetaObject::BindableProperty) {
    }
}

const QMetaObject *eatdecider::application::PreferenceViewModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *eatdecider::application::PreferenceViewModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSeatdeciderSCOPEapplicationSCOPEPreferenceViewModelENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int eatdecider::application::PreferenceViewModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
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
        _id -= 2;
    }
    return _id;
}

// SIGNAL 0
void eatdecider::application::PreferenceViewModel::preferenceChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void eatdecider::application::PreferenceViewModel::isDirtyChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void eatdecider::application::PreferenceViewModel::errorOccurred(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void eatdecider::application::PreferenceViewModel::savedSuccessfully()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}
QT_WARNING_POP
