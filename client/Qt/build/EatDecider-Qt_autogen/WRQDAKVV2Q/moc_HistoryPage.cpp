/****************************************************************************
** Meta object code from reading C++ file 'HistoryPage.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/presentation/pages/HistoryPage.h"
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'HistoryPage.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPEHistoryPageENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPEHistoryPageENDCLASS = QtMocHelpers::stringData(
    "eatdecider::presentation::HistoryPage",
    "onLoadHistory",
    "",
    "onHistoryListChanged",
    "onItemDoubleClicked",
    "QListWidgetItem*",
    "item"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPEHistoryPageENDCLASS_t {
    uint offsetsAndSizes[14];
    char stringdata0[38];
    char stringdata1[14];
    char stringdata2[1];
    char stringdata3[21];
    char stringdata4[20];
    char stringdata5[17];
    char stringdata6[5];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPEHistoryPageENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPEHistoryPageENDCLASS_t qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPEHistoryPageENDCLASS = {
    {
        QT_MOC_LITERAL(0, 37),  // "eatdecider::presentation::His..."
        QT_MOC_LITERAL(38, 13),  // "onLoadHistory"
        QT_MOC_LITERAL(52, 0),  // ""
        QT_MOC_LITERAL(53, 20),  // "onHistoryListChanged"
        QT_MOC_LITERAL(74, 19),  // "onItemDoubleClicked"
        QT_MOC_LITERAL(94, 16),  // "QListWidgetItem*"
        QT_MOC_LITERAL(111, 4)   // "item"
    },
    "eatdecider::presentation::HistoryPage",
    "onLoadHistory",
    "",
    "onHistoryListChanged",
    "onItemDoubleClicked",
    "QListWidgetItem*",
    "item"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSeatdeciderSCOPEpresentationSCOPEHistoryPageENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
       3,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   32,    2, 0x08,    1 /* Private */,
       3,    0,   33,    2, 0x08,    2 /* Private */,
       4,    1,   34,    2, 0x08,    3 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 5,    6,

       0        // eod
};

Q_CONSTINIT const QMetaObject eatdecider::presentation::HistoryPage::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPEHistoryPageENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSeatdeciderSCOPEpresentationSCOPEHistoryPageENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPEHistoryPageENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<HistoryPage, std::true_type>,
        // method 'onLoadHistory'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onHistoryListChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onItemDoubleClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<QListWidgetItem *, std::false_type>
    >,
    nullptr
} };

void eatdecider::presentation::HistoryPage::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<HistoryPage *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->onLoadHistory(); break;
        case 1: _t->onHistoryListChanged(); break;
        case 2: _t->onItemDoubleClicked((*reinterpret_cast< std::add_pointer_t<QListWidgetItem*>>(_a[1]))); break;
        default: ;
        }
    }
}

const QMetaObject *eatdecider::presentation::HistoryPage::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *eatdecider::presentation::HistoryPage::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSeatdeciderSCOPEpresentationSCOPEHistoryPageENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int eatdecider::presentation::HistoryPage::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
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
    }
    return _id;
}
QT_WARNING_POP
