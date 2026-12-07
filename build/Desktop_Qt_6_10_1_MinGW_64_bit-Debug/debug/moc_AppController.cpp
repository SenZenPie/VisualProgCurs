/****************************************************************************
** Meta object code from reading C++ file 'AppController.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.10.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../headers/AppController.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'AppController.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.10.1. It"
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
struct qt_meta_tag_ZN13AppControllerE_t {};
} // unnamed namespace

template <> constexpr inline auto AppController::qt_create_metaobjectdata<qt_meta_tag_ZN13AppControllerE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "AppController",
        "authChanged",
        "",
        "dataChanged",
        "strategyChanged",
        "reportsChanged",
        "notification",
        "title",
        "message",
        "isError",
        "login",
        "password",
        "logout",
        "todayDateString",
        "saveGroup",
        "QVariantMap",
        "groupId",
        "name",
        "direction",
        "trainerId",
        "days",
        "timeStart",
        "timeEnd",
        "hall",
        "deleteGroup",
        "toggleStudentInGroup",
        "studentId",
        "isStudentInGroup",
        "addTrainer",
        "fullName",
        "experienceYears",
        "qualification",
        "phone",
        "deleteTrainer",
        "userId",
        "addStudent",
        "age",
        "deleteStudent",
        "attendanceSheetForGroup",
        "QVariantList",
        "date",
        "markAttendance",
        "status",
        "skillScore",
        "note",
        "filterGroups",
        "searchText",
        "filterAttendance",
        "studentQuery",
        "dateFilter",
        "directionFilter",
        "trainerIdFilter",
        "filterStudents",
        "filterTrainers",
        "setProgressStrategy",
        "strategyId",
        "exportData",
        "fileUrlOrPath",
        "importData",
        "resetDemoData",
        "authenticated",
        "currentUserId",
        "currentUserName",
        "currentUserRole",
        "currentUserRoleDisplay",
        "currentUserDirection",
        "currentUserStatus",
        "currentUserProgress",
        "currentTrainerId",
        "progressStrategyId",
        "progressStrategyName",
        "progressStrategyDescription",
        "strategyList",
        "availableDirections",
        "trainerChoices",
        "groupChoices",
        "demoAccounts",
        "activityLog",
        "dataFilePath",
        "groupModel",
        "studentModel",
        "trainerModel",
        "attendanceModel",
        "overallSummary",
        "directionReport",
        "groupReport",
        "studentProgressReport",
        "currentStudentStats"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'authChanged'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'dataChanged'
        QtMocHelpers::SignalData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'strategyChanged'
        QtMocHelpers::SignalData<void()>(4, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'reportsChanged'
        QtMocHelpers::SignalData<void()>(5, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'notification'
        QtMocHelpers::SignalData<void(const QString &, const QString &, bool)>(6, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 7 }, { QMetaType::QString, 8 }, { QMetaType::Bool, 9 },
        }}),
        // Method 'login'
        QtMocHelpers::MethodData<bool(const QString &, const QString &)>(10, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 10 }, { QMetaType::QString, 11 },
        }}),
        // Method 'logout'
        QtMocHelpers::MethodData<void()>(12, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'todayDateString'
        QtMocHelpers::MethodData<QString() const>(13, 2, QMC::AccessPublic, QMetaType::QString),
        // Method 'saveGroup'
        QtMocHelpers::MethodData<QVariantMap(int, const QString &, const QString &, int, const QStringList &, const QString &, const QString &, const QString &)>(14, 2, QMC::AccessPublic, 0x80000000 | 15, {{
            { QMetaType::Int, 16 }, { QMetaType::QString, 17 }, { QMetaType::QString, 18 }, { QMetaType::Int, 19 },
            { QMetaType::QStringList, 20 }, { QMetaType::QString, 21 }, { QMetaType::QString, 22 }, { QMetaType::QString, 23 },
        }}),
        // Method 'deleteGroup'
        QtMocHelpers::MethodData<bool(int)>(24, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 16 },
        }}),
        // Method 'toggleStudentInGroup'
        QtMocHelpers::MethodData<bool(int, int)>(25, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 16 }, { QMetaType::Int, 26 },
        }}),
        // Method 'isStudentInGroup'
        QtMocHelpers::MethodData<bool(int, int) const>(27, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 16 }, { QMetaType::Int, 26 },
        }}),
        // Method 'addTrainer'
        QtMocHelpers::MethodData<QVariantMap(const QString &, const QString &, const QString &, const QString &, int, const QString &, const QString &)>(28, 2, QMC::AccessPublic, 0x80000000 | 15, {{
            { QMetaType::QString, 10 }, { QMetaType::QString, 11 }, { QMetaType::QString, 29 }, { QMetaType::QString, 18 },
            { QMetaType::Int, 30 }, { QMetaType::QString, 31 }, { QMetaType::QString, 32 },
        }}),
        // Method 'deleteTrainer'
        QtMocHelpers::MethodData<bool(int)>(33, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 34 },
        }}),
        // Method 'addStudent'
        QtMocHelpers::MethodData<QVariantMap(const QString &, const QString &, const QString &, const QString &, int, const QString &)>(35, 2, QMC::AccessPublic, 0x80000000 | 15, {{
            { QMetaType::QString, 10 }, { QMetaType::QString, 11 }, { QMetaType::QString, 29 }, { QMetaType::QString, 18 },
            { QMetaType::Int, 36 }, { QMetaType::QString, 32 },
        }}),
        // Method 'deleteStudent'
        QtMocHelpers::MethodData<bool(int)>(37, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 34 },
        }}),
        // Method 'attendanceSheetForGroup'
        QtMocHelpers::MethodData<QVariantList(int, const QString &) const>(38, 2, QMC::AccessPublic, 0x80000000 | 39, {{
            { QMetaType::Int, 16 }, { QMetaType::QString, 40 },
        }}),
        // Method 'markAttendance'
        QtMocHelpers::MethodData<bool(int, int, const QString &, const QString &, int, const QString &)>(41, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 16 }, { QMetaType::Int, 26 }, { QMetaType::QString, 40 }, { QMetaType::QString, 42 },
            { QMetaType::Int, 43 }, { QMetaType::QString, 44 },
        }}),
        // Method 'filterGroups'
        QtMocHelpers::MethodData<void(const QString &, int, const QString &)>(45, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 18 }, { QMetaType::Int, 19 }, { QMetaType::QString, 46 },
        }}),
        // Method 'filterAttendance'
        QtMocHelpers::MethodData<void(const QString &, int, const QString &, const QString &, int)>(47, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 48 }, { QMetaType::Int, 16 }, { QMetaType::QString, 49 }, { QMetaType::QString, 50 },
            { QMetaType::Int, 51 },
        }}),
        // Method 'filterStudents'
        QtMocHelpers::MethodData<void(const QString &, const QString &)>(52, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 50 }, { QMetaType::QString, 46 },
        }}),
        // Method 'filterTrainers'
        QtMocHelpers::MethodData<void(const QString &, const QString &)>(53, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 50 }, { QMetaType::QString, 46 },
        }}),
        // Method 'setProgressStrategy'
        QtMocHelpers::MethodData<void(const QString &)>(54, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 55 },
        }}),
        // Method 'exportData'
        QtMocHelpers::MethodData<bool(const QString &)>(56, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 57 },
        }}),
        // Method 'importData'
        QtMocHelpers::MethodData<bool(const QString &)>(58, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 57 },
        }}),
        // Method 'resetDemoData'
        QtMocHelpers::MethodData<void()>(59, 2, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'authenticated'
        QtMocHelpers::PropertyData<bool>(60, QMetaType::Bool, QMC::DefaultPropertyFlags, 0),
        // property 'currentUserId'
        QtMocHelpers::PropertyData<int>(61, QMetaType::Int, QMC::DefaultPropertyFlags, 0),
        // property 'currentUserName'
        QtMocHelpers::PropertyData<QString>(62, QMetaType::QString, QMC::DefaultPropertyFlags, 0),
        // property 'currentUserRole'
        QtMocHelpers::PropertyData<QString>(63, QMetaType::QString, QMC::DefaultPropertyFlags, 0),
        // property 'currentUserRoleDisplay'
        QtMocHelpers::PropertyData<QString>(64, QMetaType::QString, QMC::DefaultPropertyFlags, 0),
        // property 'currentUserDirection'
        QtMocHelpers::PropertyData<QString>(65, QMetaType::QString, QMC::DefaultPropertyFlags, 0),
        // property 'currentUserStatus'
        QtMocHelpers::PropertyData<QString>(66, QMetaType::QString, QMC::DefaultPropertyFlags, 1),
        // property 'currentUserProgress'
        QtMocHelpers::PropertyData<double>(67, QMetaType::Double, QMC::DefaultPropertyFlags, 1),
        // property 'currentTrainerId'
        QtMocHelpers::PropertyData<int>(68, QMetaType::Int, QMC::DefaultPropertyFlags, 0),
        // property 'progressStrategyId'
        QtMocHelpers::PropertyData<QString>(69, QMetaType::QString, QMC::DefaultPropertyFlags, 2),
        // property 'progressStrategyName'
        QtMocHelpers::PropertyData<QString>(70, QMetaType::QString, QMC::DefaultPropertyFlags, 2),
        // property 'progressStrategyDescription'
        QtMocHelpers::PropertyData<QString>(71, QMetaType::QString, QMC::DefaultPropertyFlags, 2),
        // property 'strategyList'
        QtMocHelpers::PropertyData<QVariantList>(72, 0x80000000 | 39, QMC::DefaultPropertyFlags | QMC::EnumOrFlag | QMC::Constant),
        // property 'availableDirections'
        QtMocHelpers::PropertyData<QStringList>(73, QMetaType::QStringList, QMC::DefaultPropertyFlags, 1),
        // property 'trainerChoices'
        QtMocHelpers::PropertyData<QVariantList>(74, 0x80000000 | 39, QMC::DefaultPropertyFlags | QMC::EnumOrFlag, 1),
        // property 'groupChoices'
        QtMocHelpers::PropertyData<QVariantList>(75, 0x80000000 | 39, QMC::DefaultPropertyFlags | QMC::EnumOrFlag, 1),
        // property 'demoAccounts'
        QtMocHelpers::PropertyData<QVariantList>(76, 0x80000000 | 39, QMC::DefaultPropertyFlags | QMC::EnumOrFlag, 1),
        // property 'activityLog'
        QtMocHelpers::PropertyData<QStringList>(77, QMetaType::QStringList, QMC::DefaultPropertyFlags, 1),
        // property 'dataFilePath'
        QtMocHelpers::PropertyData<QString>(78, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'groupModel'
        QtMocHelpers::PropertyData<QObject*>(79, QMetaType::QObjectStar, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'studentModel'
        QtMocHelpers::PropertyData<QObject*>(80, QMetaType::QObjectStar, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'trainerModel'
        QtMocHelpers::PropertyData<QObject*>(81, QMetaType::QObjectStar, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'attendanceModel'
        QtMocHelpers::PropertyData<QObject*>(82, QMetaType::QObjectStar, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'overallSummary'
        QtMocHelpers::PropertyData<QVariantMap>(83, 0x80000000 | 15, QMC::DefaultPropertyFlags | QMC::EnumOrFlag, 3),
        // property 'directionReport'
        QtMocHelpers::PropertyData<QVariantList>(84, 0x80000000 | 39, QMC::DefaultPropertyFlags | QMC::EnumOrFlag, 3),
        // property 'groupReport'
        QtMocHelpers::PropertyData<QVariantList>(85, 0x80000000 | 39, QMC::DefaultPropertyFlags | QMC::EnumOrFlag, 3),
        // property 'studentProgressReport'
        QtMocHelpers::PropertyData<QVariantList>(86, 0x80000000 | 39, QMC::DefaultPropertyFlags | QMC::EnumOrFlag, 3),
        // property 'currentStudentStats'
        QtMocHelpers::PropertyData<QVariantMap>(87, 0x80000000 | 15, QMC::DefaultPropertyFlags | QMC::EnumOrFlag, 3),
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<AppController, qt_meta_tag_ZN13AppControllerE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject AppController::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN13AppControllerE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN13AppControllerE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN13AppControllerE_t>.metaTypes,
    nullptr
} };

void AppController::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<AppController *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->authChanged(); break;
        case 1: _t->dataChanged(); break;
        case 2: _t->strategyChanged(); break;
        case 3: _t->reportsChanged(); break;
        case 4: _t->notification((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[3]))); break;
        case 5: { bool _r = _t->login((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 6: _t->logout(); break;
        case 7: { QString _r = _t->todayDateString();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 8: { QVariantMap _r = _t->saveGroup((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<QStringList>>(_a[5])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[6])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[7])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[8])));
            if (_a[0]) *reinterpret_cast<QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 9: { bool _r = _t->deleteGroup((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 10: { bool _r = _t->toggleStudentInGroup((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 11: { bool _r = _t->isStudentInGroup((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 12: { QVariantMap _r = _t->addTrainer((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[5])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[6])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[7])));
            if (_a[0]) *reinterpret_cast<QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 13: { bool _r = _t->deleteTrainer((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 14: { QVariantMap _r = _t->addStudent((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[5])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[6])));
            if (_a[0]) *reinterpret_cast<QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 15: { bool _r = _t->deleteStudent((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 16: { QVariantList _r = _t->attendanceSheetForGroup((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast<QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 17: { bool _r = _t->markAttendance((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[5])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[6])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 18: _t->filterGroups((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3]))); break;
        case 19: _t->filterAttendance((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[5]))); break;
        case 20: _t->filterStudents((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 21: _t->filterTrainers((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 22: _t->setProgressStrategy((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 23: { bool _r = _t->exportData((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 24: { bool _r = _t->importData((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 25: _t->resetDemoData(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (AppController::*)()>(_a, &AppController::authChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (AppController::*)()>(_a, &AppController::dataChanged, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (AppController::*)()>(_a, &AppController::strategyChanged, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (AppController::*)()>(_a, &AppController::reportsChanged, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (AppController::*)(const QString & , const QString & , bool )>(_a, &AppController::notification, 4))
            return;
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<bool*>(_v) = _t->authenticated(); break;
        case 1: *reinterpret_cast<int*>(_v) = _t->currentUserId(); break;
        case 2: *reinterpret_cast<QString*>(_v) = _t->currentUserName(); break;
        case 3: *reinterpret_cast<QString*>(_v) = _t->currentUserRole(); break;
        case 4: *reinterpret_cast<QString*>(_v) = _t->currentUserRoleDisplay(); break;
        case 5: *reinterpret_cast<QString*>(_v) = _t->currentUserDirection(); break;
        case 6: *reinterpret_cast<QString*>(_v) = _t->currentUserStatus(); break;
        case 7: *reinterpret_cast<double*>(_v) = _t->currentUserProgress(); break;
        case 8: *reinterpret_cast<int*>(_v) = _t->currentTrainerId(); break;
        case 9: *reinterpret_cast<QString*>(_v) = _t->progressStrategyId(); break;
        case 10: *reinterpret_cast<QString*>(_v) = _t->progressStrategyName(); break;
        case 11: *reinterpret_cast<QString*>(_v) = _t->progressStrategyDescription(); break;
        case 12: *reinterpret_cast<QVariantList*>(_v) = _t->strategyList(); break;
        case 13: *reinterpret_cast<QStringList*>(_v) = _t->availableDirections(); break;
        case 14: *reinterpret_cast<QVariantList*>(_v) = _t->trainerChoices(); break;
        case 15: *reinterpret_cast<QVariantList*>(_v) = _t->groupChoices(); break;
        case 16: *reinterpret_cast<QVariantList*>(_v) = _t->demoAccounts(); break;
        case 17: *reinterpret_cast<QStringList*>(_v) = _t->activityLog(); break;
        case 18: *reinterpret_cast<QString*>(_v) = _t->dataFilePath(); break;
        case 19: *reinterpret_cast<QObject**>(_v) = _t->groupModel(); break;
        case 20: *reinterpret_cast<QObject**>(_v) = _t->studentModel(); break;
        case 21: *reinterpret_cast<QObject**>(_v) = _t->trainerModel(); break;
        case 22: *reinterpret_cast<QObject**>(_v) = _t->attendanceModel(); break;
        case 23: *reinterpret_cast<QVariantMap*>(_v) = _t->overallSummary(); break;
        case 24: *reinterpret_cast<QVariantList*>(_v) = _t->directionReport(); break;
        case 25: *reinterpret_cast<QVariantList*>(_v) = _t->groupReport(); break;
        case 26: *reinterpret_cast<QVariantList*>(_v) = _t->studentProgressReport(); break;
        case 27: *reinterpret_cast<QVariantMap*>(_v) = _t->currentStudentStats(); break;
        default: break;
        }
    }
}

const QMetaObject *AppController::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AppController::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN13AppControllerE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int AppController::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 26)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 26;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 26)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 26;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 28;
    }
    return _id;
}

// SIGNAL 0
void AppController::authChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void AppController::dataChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void AppController::strategyChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void AppController::reportsChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void AppController::notification(const QString & _t1, const QString & _t2, bool _t3)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1, _t2, _t3);
}
QT_WARNING_POP
