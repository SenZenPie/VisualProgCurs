#ifndef APPCONTROLLER_H
#define APPCONTROLLER_H

#include "Entities.h"
#include "Managers.h"
#include "Models.h"
#include "Patterns.h"

#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariantList>
#include <QVariantMap>
#include <memory>

class AppController : public QObject {
    Q_OBJECT

    Q_PROPERTY(bool authenticated READ authenticated NOTIFY authChanged)
    Q_PROPERTY(int currentUserId READ currentUserId NOTIFY authChanged)
    Q_PROPERTY(QString currentUserName READ currentUserName NOTIFY authChanged)
    Q_PROPERTY(QString currentUserRole READ currentUserRole NOTIFY authChanged)
    Q_PROPERTY(QString currentUserRoleDisplay READ currentUserRoleDisplay NOTIFY authChanged)
    Q_PROPERTY(QString currentUserDirection READ currentUserDirection NOTIFY authChanged)
    Q_PROPERTY(QString currentUserStatus READ currentUserStatus NOTIFY dataChanged)
    Q_PROPERTY(double currentUserProgress READ currentUserProgress NOTIFY dataChanged)
    Q_PROPERTY(int currentTrainerId READ currentTrainerId NOTIFY authChanged)

    Q_PROPERTY(QString progressStrategyId READ progressStrategyId NOTIFY strategyChanged)
    Q_PROPERTY(QString progressStrategyName READ progressStrategyName NOTIFY strategyChanged)
    Q_PROPERTY(QString progressStrategyDescription READ progressStrategyDescription NOTIFY strategyChanged)
    Q_PROPERTY(QVariantList strategyList READ strategyList CONSTANT)

    Q_PROPERTY(QStringList availableDirections READ availableDirections NOTIFY dataChanged)
    Q_PROPERTY(QVariantList trainerChoices READ trainerChoices NOTIFY dataChanged)
    Q_PROPERTY(QVariantList groupChoices READ groupChoices NOTIFY dataChanged)
    Q_PROPERTY(QVariantList demoAccounts READ demoAccounts NOTIFY dataChanged)
    Q_PROPERTY(QStringList activityLog READ activityLog NOTIFY dataChanged)
    Q_PROPERTY(QString dataFilePath READ dataFilePath CONSTANT)

    Q_PROPERTY(QObject *groupModel READ groupModel CONSTANT)
    Q_PROPERTY(QObject *studentModel READ studentModel CONSTANT)
    Q_PROPERTY(QObject *trainerModel READ trainerModel CONSTANT)
    Q_PROPERTY(QObject *attendanceModel READ attendanceModel CONSTANT)

    Q_PROPERTY(QVariantMap overallSummary READ overallSummary NOTIFY reportsChanged)
    Q_PROPERTY(QVariantList directionReport READ directionReport NOTIFY reportsChanged)
    Q_PROPERTY(QVariantList groupReport READ groupReport NOTIFY reportsChanged)
    Q_PROPERTY(QVariantList studentProgressReport READ studentProgressReport NOTIFY reportsChanged)
    Q_PROPERTY(QVariantMap currentStudentStats READ currentStudentStats NOTIFY reportsChanged)

public:
    explicit AppController(QObject *parent = nullptr);
    ~AppController() override;

    bool authenticated() const { return m_currentUserId > 0; }
    int currentUserId() const { return m_currentUserId; }
    QString currentUserName() const;
    QString currentUserRole() const;
    QString currentUserRoleDisplay() const;
    QString currentUserDirection() const;
    QString currentUserStatus() const;
    double currentUserProgress() const;
    int currentTrainerId() const;

    QString progressStrategyId() const;
    QString progressStrategyName() const;
    QString progressStrategyDescription() const;
    QVariantList strategyList() const;

    QStringList availableDirections() const;
    QVariantList trainerChoices() const;
    QVariantList groupChoices() const;
    QVariantList demoAccounts() const;
    QStringList activityLog() const { return m_logObserver.recentLogs(); }
    QString dataFilePath() const { return m_dataFilePath; }

    QObject *groupModel() { return &m_groupModel; }
    QObject *studentModel() { return &m_studentModel; }
    QObject *trainerModel() { return &m_trainerModel; }
    QObject *attendanceModel() { return &m_attendanceModel; }

    QVariantMap overallSummary() const;
    QVariantList directionReport() const;
    QVariantList groupReport() const;
    QVariantList studentProgressReport() const;
    QVariantMap currentStudentStats() const;

    // Авторизация и управление пользователями
    Q_INVOKABLE bool login(const QString &login, const QString &password);
    Q_INVOKABLE void logout();
    Q_INVOKABLE QString todayDateString() const;

    // Управление группами и расписанием (Администратор)
    Q_INVOKABLE QVariantMap saveGroup(int groupId,
                                      const QString &name,
                                      const QString &direction,
                                      int trainerId,
                                      const QStringList &days,
                                      const QString &timeStart,
                                      const QString &timeEnd,
                                      const QString &hall);
    Q_INVOKABLE bool deleteGroup(int groupId);
    Q_INVOKABLE bool toggleStudentInGroup(int groupId, int studentId);
    Q_INVOKABLE bool isStudentInGroup(int groupId, int studentId) const;

    // Управление тренерами и учениками (Администратор)
    Q_INVOKABLE QVariantMap addTrainer(const QString &login,
                                       const QString &password,
                                       const QString &fullName,
                                       const QString &direction,
                                       int experienceYears,
                                       const QString &qualification,
                                       const QString &phone);
    Q_INVOKABLE bool deleteTrainer(int userId);

    Q_INVOKABLE QVariantMap addStudent(const QString &login,
                                       const QString &password,
                                       const QString &fullName,
                                       const QString &direction,
                                       int age,
                                       const QString &phone);
    Q_INVOKABLE bool deleteStudent(int userId);

    // Посещаемость (Тренер)
    Q_INVOKABLE QVariantList attendanceSheetForGroup(int groupId, const QString &date) const;
    Q_INVOKABLE bool markAttendance(int groupId,
                                    int studentId,
                                    const QString &date,
                                    const QString &status,
                                    int skillScore,
                                    const QString &note);

    // Поиск и фильтрация
    Q_INVOKABLE void filterGroups(const QString &direction, int trainerId, const QString &searchText);
    Q_INVOKABLE void filterAttendance(const QString &studentQuery,
                                      int groupId,
                                      const QString &dateFilter,
                                      const QString &directionFilter,
                                      int trainerIdFilter);
    Q_INVOKABLE void filterStudents(const QString &directionFilter, const QString &searchText);
    Q_INVOKABLE void filterTrainers(const QString &directionFilter, const QString &searchText);

    // Паттерн Strategy: выбор способа расчёта прогресса
    Q_INVOKABLE void setProgressStrategy(const QString &strategyId);

    // Импорт / экспорт расписания и посещаемости
    Q_INVOKABLE bool exportData(const QString &fileUrlOrPath);
    Q_INVOKABLE bool importData(const QString &fileUrlOrPath);
    Q_INVOKABLE void resetDemoData();

signals:
    void authChanged();
    void dataChanged();
    void strategyChanged();
    void reportsChanged();
    void notification(const QString &title, const QString &message, bool isError);

private:
    const User *findUser(int userId) const;
    User *findUserMutable(int userId);
    int nextUserId() const;
    int nextTrainerId() const;
    int nextGroupId() const;
    int nextAttendanceId() const;

    QList<Attendance> recordsForStudent(int studentId) const;
    void recalculateAllStudentProgress();
    void applyRoleScopedFilters();
    void saveToDisk();
    static QString normalizeFilePath(const QString &urlOrPath);

    QString m_dataFilePath;
    QList<User> m_users;
    QList<Trainer> m_trainers;
    QList<Group> m_groups;
    QList<Attendance> m_attendance;
    AppSettings m_settings;

    int m_currentUserId = -1;

    ScheduleManager m_scheduleManager;
    ReportManager m_reportManager;
    StorageManager m_storageManager;

    ProgressCalculator m_progressCalculator;
    AttendanceSubject m_attendanceSubject;
    std::unique_ptr<StudentStatusObserver> m_statusObserver;
    ActivityLogObserver m_logObserver;

    GroupListModel m_groupModel;
    UserListModel m_studentModel;
    UserListModel m_trainerModel;
    AttendanceTableModel m_attendanceModel;

    // Текущие параметры фильтров
    QString m_groupDirFilter = QStringLiteral("Все");
    int m_groupTrainerFilter = -1;
    QString m_groupSearch;

    QString m_attQuery;
    int m_attGroupId = -1;
    QString m_attDate;
    QString m_attDir = QStringLiteral("Все");
    int m_attTrainerId = -1;
};

#endif // APPCONTROLLER_H
