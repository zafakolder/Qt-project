/****************************************************************************
** Meta object code from reading C++ file 'boardwindow.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../boardwindow.h"
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'boardwindow.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASSBoardWindowENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSBoardWindowENDCLASS = QtMocHelpers::stringData(
    "BoardWindow",
    "onAddColumnClicked",
    "",
    "onColumnDeleteRequested",
    "ColumnWidget*",
    "column",
    "onSearchChanged",
    "text",
    "onSortRequested",
    "exportToJson",
    "importFromJson",
    "showAbout",
    "onSendBoard",
    "onStartServer"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSBoardWindowENDCLASS_t {
    uint offsetsAndSizes[28];
    char stringdata0[12];
    char stringdata1[19];
    char stringdata2[1];
    char stringdata3[24];
    char stringdata4[14];
    char stringdata5[7];
    char stringdata6[16];
    char stringdata7[5];
    char stringdata8[16];
    char stringdata9[13];
    char stringdata10[15];
    char stringdata11[10];
    char stringdata12[12];
    char stringdata13[14];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSBoardWindowENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSBoardWindowENDCLASS_t qt_meta_stringdata_CLASSBoardWindowENDCLASS = {
    {
        QT_MOC_LITERAL(0, 11),  // "BoardWindow"
        QT_MOC_LITERAL(12, 18),  // "onAddColumnClicked"
        QT_MOC_LITERAL(31, 0),  // ""
        QT_MOC_LITERAL(32, 23),  // "onColumnDeleteRequested"
        QT_MOC_LITERAL(56, 13),  // "ColumnWidget*"
        QT_MOC_LITERAL(70, 6),  // "column"
        QT_MOC_LITERAL(77, 15),  // "onSearchChanged"
        QT_MOC_LITERAL(93, 4),  // "text"
        QT_MOC_LITERAL(98, 15),  // "onSortRequested"
        QT_MOC_LITERAL(114, 12),  // "exportToJson"
        QT_MOC_LITERAL(127, 14),  // "importFromJson"
        QT_MOC_LITERAL(142, 9),  // "showAbout"
        QT_MOC_LITERAL(152, 11),  // "onSendBoard"
        QT_MOC_LITERAL(164, 13)   // "onStartServer"
    },
    "BoardWindow",
    "onAddColumnClicked",
    "",
    "onColumnDeleteRequested",
    "ColumnWidget*",
    "column",
    "onSearchChanged",
    "text",
    "onSortRequested",
    "exportToJson",
    "importFromJson",
    "showAbout",
    "onSendBoard",
    "onStartServer"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSBoardWindowENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
       9,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   68,    2, 0x08,    1 /* Private */,
       3,    1,   69,    2, 0x08,    2 /* Private */,
       6,    1,   72,    2, 0x08,    4 /* Private */,
       8,    1,   75,    2, 0x08,    6 /* Private */,
       9,    0,   78,    2, 0x08,    8 /* Private */,
      10,    0,   79,    2, 0x08,    9 /* Private */,
      11,    0,   80,    2, 0x08,   10 /* Private */,
      12,    0,   81,    2, 0x08,   11 /* Private */,
      13,    0,   82,    2, 0x08,   12 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 4,    5,
    QMetaType::Void, QMetaType::QString,    7,
    QMetaType::Void, QMetaType::Int,    5,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject BoardWindow::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_meta_stringdata_CLASSBoardWindowENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSBoardWindowENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSBoardWindowENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<BoardWindow, std::true_type>,
        // method 'onAddColumnClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onColumnDeleteRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<ColumnWidget *, std::false_type>,
        // method 'onSearchChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'onSortRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'exportToJson'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'importFromJson'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'showAbout'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onSendBoard'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onStartServer'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void BoardWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<BoardWindow *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->onAddColumnClicked(); break;
        case 1: _t->onColumnDeleteRequested((*reinterpret_cast< std::add_pointer_t<ColumnWidget*>>(_a[1]))); break;
        case 2: _t->onSearchChanged((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 3: _t->onSortRequested((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 4: _t->exportToJson(); break;
        case 5: _t->importFromJson(); break;
        case 6: _t->showAbout(); break;
        case 7: _t->onSendBoard(); break;
        case 8: _t->onStartServer(); break;
        default: ;
        }
    }
}

const QMetaObject *BoardWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *BoardWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSBoardWindowENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int BoardWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 9)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 9)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 9;
    }
    return _id;
}
QT_WARNING_POP
