#ifndef MANAGERS_H
#define MANAGERS_H

#include "Entities.h"
#include "Patterns.h"
#include <QList>
#include <QString>
#include <QVariantList>
#include <QVariantMap>

struct ConflictCheckResult {
    bool hasConflict = false;
    QString message;
};

struct AppSettings {
    QString progressStrategyId = QStringLiteral("attendance_rate");
    QString lastLogin;
};

// Менеджер расписания и проверки конфликтов (зал / тренер / время)
class ScheduleManager {
public:
    static int parseTimeToMinutes(const QString &hhmm);
    static bool intervalsOverlap(const QString &startA, const QString &endA,
                                 const QString &startB, const QString &endB);

    ConflictCheckResult checkConflict(const Group &candidate,
                                      const QList<Group> &existingGroups,
                                      const QList<Trainer> &trainers,
                                      int ignoreGroupId = -1) const;

    QList<Group> groupsForTrainer(int trainerId, const QList<Group> &allGroups) const;
    QList<Group> groupsForStudent(int studentId, const QList<Group> &allGroups) const;
};

// Менеджер отчётов по посещаемости и прогрессу учеников
class ReportManager {
public:
    QVariantMap buildOverallSummary(const QList<User> &users,
                                    const QList<Trainer> &trainers,
                                    const QList<Group> &groups,
                                    const QList<Attendance> &records) const;

    QVariantList buildDirectionReport(const QList<Group> &groups,
                                      const QList<Attendance> &records) const;

    QVariantList buildGroupReport(const QList<Group> &groups,
                                  const QList<Trainer> &trainers,
                                  const QList<Attendance> &records,
                                  int filterTrainerId = -1) const;

    QVariantList buildStudentProgressReport(const QList<User> &users,
                                            const QList<Group> &groups,
                                            const QList<Attendance> &records,
                                            const ProgressCalculator &calculator,
                                            int filterTrainerId = -1) const;
};

// Менеджер локального хранилища (JSON) и импорта/экспорта расписания и посещаемости
class StorageManager {
public:
    static QString defaultDataFilePath();

    bool loadAll(const QString &filePath,
                 QList<User> &users,
                 QList<Trainer> &trainers,
                 QList<Group> &groups,
                 QList<Attendance> &attendance,
                 AppSettings &settings,
                 QString &errorOut) const;

    bool saveAll(const QString &filePath,
                 const QList<User> &users,
                 const QList<Trainer> &trainers,
                 const QList<Group> &groups,
                 const QList<Attendance> &attendance,
                 const AppSettings &settings,
                 QString &errorOut) const;

    bool exportScheduleAndAttendance(const QString &filePath,
                                     const QList<Group> &groups,
                                     const QList<Trainer> &trainers,
                                     const QList<User> &users,
                                     const QList<Attendance> &attendance,
                                     QString &errorOut) const;

    bool importScheduleAndAttendance(const QString &filePath,
                                     QList<Group> &groups,
                                     QList<Attendance> &attendance,
                                     int &importedGroupsCount,
                                     int &importedAttendanceCount,
                                     QString &errorOut) const;

    void createDemoData(QList<User> &users,
                        QList<Trainer> &trainers,
                        QList<Group> &groups,
                        QList<Attendance> &attendance) const;
};

#endif // MANAGERS_H
