#ifndef MODELS_H
#define MODELS_H

#include "Entities.h"
#include <QAbstractListModel>
#include <QAbstractTableModel>
#include <QHash>
#include <QList>

// ============================================================================
// Модель списка групп (на основе QAbstractListModel) с фильтрацией и поиском
// ============================================================================
class GroupListModel : public QAbstractListModel {
    Q_OBJECT
public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        NameRole,
        DirectionRole,
        TrainerIdRole,
        TrainerNameRole,
        DaysRole,
        DaysTextRole,
        TimeStartRole,
        TimeEndRole,
        HallRole,
        ScheduleSummaryRole,
        StudentCountRole,
        StudentIdsRole
    };

    explicit GroupListModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    void setDataSource(const QList<Group> *groups, const QList<Trainer> *trainers);
    void setFilters(const QString &direction,
                    int trainerId,
                    const QString &searchText,
                    int onlyForStudentId = -1,
                    int onlyForTrainerId = -1);
    void refresh();

private:
    QString trainerNameFor(int trainerId) const;

    const QList<Group> *m_allGroups = nullptr;
    const QList<Trainer> *m_allTrainers = nullptr;
    QList<Group> m_filtered;

    QString m_filterDirection;
    int m_filterTrainerId = -1;
    QString m_searchText;
    int m_onlyForStudentId = -1;
    int m_onlyForTrainerId = -1;
};

// ============================================================================
// Модель списка пользователей / учеников / тренеров (QAbstractListModel)
// ============================================================================
class UserListModel : public QAbstractListModel {
    Q_OBJECT
public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        LoginRole,
        FullNameRole,
        RoleCodeRole,
        RoleDisplayRole,
        DirectionRole,
        AgeRole,
        PhoneRole,
        StatusLabelRole,
        ProgressPercentRole,
        ExtraInfoRole
    };

    explicit UserListModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    void setDataSource(const QList<User> *users, const QList<Trainer> *trainers);
    void setFilters(const QString &roleFilter,
                    const QString &directionFilter,
                    const QString &searchText,
                    const QList<int> &onlyIds = {});
    void refresh();

private:
    QString extraInfoFor(const User &u) const;

    const QList<User> *m_allUsers = nullptr;
    const QList<Trainer> *m_allTrainers = nullptr;
    QList<User> m_filtered;

    QString m_roleFilter;
    QString m_directionFilter;
    QString m_searchText;
    QList<int> m_onlyIds;
};

// ============================================================================
// Табличная модель журнала посещаемости (на основе QAbstractTableModel)
// ============================================================================
class AttendanceTableModel : public QAbstractTableModel {
    Q_OBJECT
public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        DateRole,
        StudentIdRole,
        StudentNameRole,
        GroupIdRole,
        GroupNameRole,
        DirectionRole,
        StatusCodeRole,
        StatusDisplayRole,
        SkillScoreRole,
        NoteRole
    };

    explicit AttendanceTableModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    void setDataSource(const QList<Attendance> *records,
                       const QList<User> *users,
                       const QList<Group> *groups);

    void setFilters(const QString &studentQuery,
                    int groupId,
                    const QString &dateFilter,
                    const QString &directionFilter,
                    int trainerIdFilter,
                    int onlyStudentId = -1);
    void refresh();

private:
    QString studentNameFor(int studentId) const;
    const Group *groupFor(int groupId) const;

    const QList<Attendance> *m_allRecords = nullptr;
    const QList<User> *m_allUsers = nullptr;
    const QList<Group> *m_allGroups = nullptr;
    QList<Attendance> m_filtered;

    QString m_studentQuery;
    int m_groupId = -1;
    QString m_dateFilter;
    QString m_directionFilter;
    int m_trainerIdFilter = -1;
    int m_onlyStudentId = -1;
};

#endif // MODELS_H
