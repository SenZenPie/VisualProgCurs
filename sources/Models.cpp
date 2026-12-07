#include "../headers/Models.h"
#include <algorithm>

// ======================== GroupListModel ========================

GroupListModel::GroupListModel(QObject *parent)
    : QAbstractListModel(parent) {}

int GroupListModel::rowCount(const QModelIndex &parent) const {
    if (parent.isValid()) return 0;
    return m_filtered.size();
}

QVariant GroupListModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || index.row() < 0 || index.row() >= m_filtered.size())
        return {};

    const Group &g = m_filtered.at(index.row());
    switch (role) {
    case IdRole:              return g.id();
    case NameRole:            return g.name();
    case DirectionRole:       return g.direction();
    case TrainerIdRole:       return g.trainerId();
    case TrainerNameRole:     return trainerNameFor(g.trainerId());
    case DaysRole:            return g.days();
    case DaysTextRole:        return g.days().join(QStringLiteral(", "));
    case TimeStartRole:       return g.timeStart();
    case TimeEndRole:         return g.timeEnd();
    case HallRole:            return g.hall();
    case ScheduleSummaryRole: return g.scheduleSummary();
    case StudentCountRole:    return g.studentIds().size();
    case StudentIdsRole: {
        QVariantList list;
        for (int sid : g.studentIds()) list.append(sid);
        return list;
    }
    default: return {};
    }
}

QHash<int, QByteArray> GroupListModel::roleNames() const {
    return {
        { IdRole,              "groupId" },
        { NameRole,            "name" },
        { DirectionRole,       "direction" },
        { TrainerIdRole,       "trainerId" },
        { TrainerNameRole,     "trainerName" },
        { DaysRole,            "days" },
        { DaysTextRole,        "daysText" },
        { TimeStartRole,       "timeStart" },
        { TimeEndRole,         "timeEnd" },
        { HallRole,            "hall" },
        { ScheduleSummaryRole, "scheduleSummary" },
        { StudentCountRole,    "studentCount" },
        { StudentIdsRole,      "studentIds" }
    };
}

void GroupListModel::setDataSource(const QList<Group> *groups, const QList<Trainer> *trainers) {
    m_allGroups = groups;
    m_allTrainers = trainers;
    refresh();
}

void GroupListModel::setFilters(const QString &direction,
                                int trainerId,
                                const QString &searchText,
                                int onlyForStudentId,
                                int onlyForTrainerId) {
    m_filterDirection = direction.trimmed();
    m_filterTrainerId = trainerId;
    m_searchText = searchText.trimmed();
    m_onlyForStudentId = onlyForStudentId;
    m_onlyForTrainerId = onlyForTrainerId;
    refresh();
}

void GroupListModel::refresh() {
    beginResetModel();
    m_filtered.clear();
    if (m_allGroups) {
        for (const Group &g : *m_allGroups) {
            if (m_onlyForStudentId > 0 && !g.hasStudent(m_onlyForStudentId))
                continue;
            if (m_onlyForTrainerId > 0 && g.trainerId() != m_onlyForTrainerId)
                continue;
            if (!m_filterDirection.isEmpty() && m_filterDirection != QStringLiteral("Все") &&
                g.direction().compare(m_filterDirection, Qt::CaseInsensitive) != 0)
                continue;
            if (m_filterTrainerId > 0 && g.trainerId() != m_filterTrainerId)
                continue;
            if (!m_searchText.isEmpty()) {
                const QString hay = g.name() + QLatin1Char(' ') + g.direction() + QLatin1Char(' ') +
                                    g.hall() + QLatin1Char(' ') + trainerNameFor(g.trainerId()) +
                                    QLatin1Char(' ') + g.days().join(QLatin1Char(' '));
                if (!hay.contains(m_searchText, Qt::CaseInsensitive))
                    continue;
            }
            m_filtered.append(g);
        }
    }
    endResetModel();
}

QString GroupListModel::trainerNameFor(int trainerId) const {
    if (!m_allTrainers) return QStringLiteral("Не назначен");
    for (const Trainer &t : *m_allTrainers) {
        if (t.id() == trainerId) return t.fullName();
    }
    return QStringLiteral("Не назначен");
}

// ======================== UserListModel ========================

UserListModel::UserListModel(QObject *parent)
    : QAbstractListModel(parent) {}

int UserListModel::rowCount(const QModelIndex &parent) const {
    if (parent.isValid()) return 0;
    return m_filtered.size();
}

QVariant UserListModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || index.row() < 0 || index.row() >= m_filtered.size())
        return {};

    const User &u = m_filtered.at(index.row());
    switch (role) {
    case IdRole:              return u.id();
    case LoginRole:           return u.login();
    case FullNameRole:        return u.fullName();
    case RoleCodeRole:        return u.role();
    case RoleDisplayRole:     return u.roleDisplay();
    case DirectionRole:       return u.direction();
    case AgeRole:             return u.age();
    case PhoneRole:           return u.phone();
    case StatusLabelRole:     return u.statusLabel();
    case ProgressPercentRole: return u.progressPercent();
    case ExtraInfoRole:       return extraInfoFor(u);
    default: return {};
    }
}

QHash<int, QByteArray> UserListModel::roleNames() const {
    return {
        { IdRole,              "userId" },
        { LoginRole,           "login" },
        { FullNameRole,        "fullName" },
        { RoleCodeRole,        "roleCode" },
        { RoleDisplayRole,     "roleDisplay" },
        { DirectionRole,       "direction" },
        { AgeRole,             "age" },
        { PhoneRole,           "phone" },
        { StatusLabelRole,     "statusLabel" },
        { ProgressPercentRole, "progressPercent" },
        { ExtraInfoRole,       "extraInfo" }
    };
}

void UserListModel::setDataSource(const QList<User> *users, const QList<Trainer> *trainers) {
    m_allUsers = users;
    m_allTrainers = trainers;
    refresh();
}

void UserListModel::setFilters(const QString &roleFilter,
                               const QString &directionFilter,
                               const QString &searchText,
                               const QList<int> &onlyIds) {
    m_roleFilter = roleFilter.trimmed();
    m_directionFilter = directionFilter.trimmed();
    m_searchText = searchText.trimmed();
    m_onlyIds = onlyIds;
    refresh();
}

void UserListModel::refresh() {
    beginResetModel();
    m_filtered.clear();
    if (m_allUsers) {
        for (const User &u : *m_allUsers) {
            if (!m_roleFilter.isEmpty() && u.role() != m_roleFilter) continue;
            if (!m_onlyIds.isEmpty() && !m_onlyIds.contains(u.id())) continue;
            if (!m_directionFilter.isEmpty() && m_directionFilter != QStringLiteral("Все") &&
                u.direction().compare(m_directionFilter, Qt::CaseInsensitive) != 0)
                continue;
            if (!m_searchText.isEmpty()) {
                const QString hay = u.fullName() + QLatin1Char(' ') + u.login() + QLatin1Char(' ') +
                                    u.direction() + QLatin1Char(' ') + u.statusLabel();
                if (!hay.contains(m_searchText, Qt::CaseInsensitive))
                    continue;
            }
            m_filtered.append(u);
        }
    }
    endResetModel();
}

QString UserListModel::extraInfoFor(const User &u) const {
    if (u.role() == UserRole::Trainer && m_allTrainers) {
        for (const Trainer &t : *m_allTrainers) {
            if (t.userId() == u.id()) {
                return QStringLiteral("%1 • стаж %2 лет").arg(t.qualification()).arg(t.experienceYears());
            }
        }
    }
    if (u.role() == UserRole::Student) {
        return QStringLiteral("%1 лет • %2").arg(u.age()).arg(u.statusLabel());
    }
    return u.roleDisplay();
}

// ======================== AttendanceTableModel ========================

AttendanceTableModel::AttendanceTableModel(QObject *parent)
    : QAbstractTableModel(parent) {}

int AttendanceTableModel::rowCount(const QModelIndex &parent) const {
    if (parent.isValid()) return 0;
    return m_filtered.size();
}

int AttendanceTableModel::columnCount(const QModelIndex &parent) const {
    if (parent.isValid()) return 0;
    return 6; // Дата, Ученик, Группа, Направление, Статус, Оценка/Комментарий
}

QVariant AttendanceTableModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || index.row() < 0 || index.row() >= m_filtered.size())
        return {};

    const Attendance &a = m_filtered.at(index.row());
    const Group *g = groupFor(a.groupId());
    const QString gName = g ? g->name() : QStringLiteral("Группа #%1").arg(a.groupId());
    const QString gDir = g ? g->direction() : QStringLiteral("-");

    if (role == Qt::DisplayRole) {
        switch (index.column()) {
        case 0: return a.date();
        case 1: return studentNameFor(a.studentId());
        case 2: return gName;
        case 3: return gDir;
        case 4: return AttendanceStatus::toDisplayString(a.status());
        case 5: return QStringLiteral("%1/5 %2").arg(a.skillScore()).arg(a.note());
        default: return {};
        }
    }

    switch (role) {
    case IdRole:            return a.id();
    case DateRole:          return a.date();
    case StudentIdRole:     return a.studentId();
    case StudentNameRole:   return studentNameFor(a.studentId());
    case GroupIdRole:       return a.groupId();
    case GroupNameRole:     return gName;
    case DirectionRole:     return gDir;
    case StatusCodeRole:    return a.status();
    case StatusDisplayRole: return AttendanceStatus::toDisplayString(a.status());
    case SkillScoreRole:    return a.skillScore();
    case NoteRole:          return a.note();
    default: return {};
    }
}

QVariant AttendanceTableModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole) {
        switch (section) {
        case 0: return QStringLiteral("Дата");
        case 1: return QStringLiteral("Ученик");
        case 2: return QStringLiteral("Группа");
        case 3: return QStringLiteral("Направление");
        case 4: return QStringLiteral("Статус");
        case 5: return QStringLiteral("Оценка / Примечание");
        default: return {};
        }
    }
    return {};
}

QHash<int, QByteArray> AttendanceTableModel::roleNames() const {
    return {
        { Qt::DisplayRole,   "display" },
        { IdRole,            "recordId" },
        { DateRole,          "date" },
        { StudentIdRole,     "studentId" },
        { StudentNameRole,   "studentName" },
        { GroupIdRole,       "groupId" },
        { GroupNameRole,     "groupName" },
        { DirectionRole,     "direction" },
        { StatusCodeRole,    "statusCode" },
        { StatusDisplayRole, "statusDisplay" },
        { SkillScoreRole,    "skillScore" },
        { NoteRole,          "note" }
    };
}

void AttendanceTableModel::setDataSource(const QList<Attendance> *records,
                                         const QList<User> *users,
                                         const QList<Group> *groups) {
    m_allRecords = records;
    m_allUsers = users;
    m_allGroups = groups;
    refresh();
}

void AttendanceTableModel::setFilters(const QString &studentQuery,
                                      int groupId,
                                      const QString &dateFilter,
                                      const QString &directionFilter,
                                      int trainerIdFilter,
                                      int onlyStudentId) {
    m_studentQuery = studentQuery.trimmed();
    m_groupId = groupId;
    m_dateFilter = dateFilter.trimmed();
    m_directionFilter = directionFilter.trimmed();
    m_trainerIdFilter = trainerIdFilter;
    m_onlyStudentId = onlyStudentId;
    refresh();
}

void AttendanceTableModel::refresh() {
    beginResetModel();
    m_filtered.clear();
    if (m_allRecords) {
        for (const Attendance &a : *m_allRecords) {
            if (m_onlyStudentId > 0 && a.studentId() != m_onlyStudentId) continue;
            if (m_groupId > 0 && a.groupId() != m_groupId) continue;
            if (!m_dateFilter.isEmpty() && !a.date().contains(m_dateFilter, Qt::CaseInsensitive))
                continue;

            const Group *g = groupFor(a.groupId());
            if (m_trainerIdFilter > 0 && (!g || g->trainerId() != m_trainerIdFilter))
                continue;
            if (!m_directionFilter.isEmpty() && m_directionFilter != QStringLiteral("Все")) {
                if (!g || g->direction().compare(m_directionFilter, Qt::CaseInsensitive) != 0)
                    continue;
            }
            if (!m_studentQuery.isEmpty()) {
                const QString hay = studentNameFor(a.studentId()) + QLatin1Char(' ') +
                                    (g ? g->name() : QString()) + QLatin1Char(' ') +
                                    a.date() + QLatin1Char(' ') + a.note();
                if (!hay.contains(m_studentQuery, Qt::CaseInsensitive))
                    continue;
            }
            m_filtered.append(a);
        }

        // Новые записи сверху
        std::sort(m_filtered.begin(), m_filtered.end(), [](const Attendance &x, const Attendance &y) {
            if (x.date() != y.date()) return x.date() > y.date();
            return x.id() > y.id();
        });
    }
    endResetModel();
}

QString AttendanceTableModel::studentNameFor(int studentId) const {
    if (!m_allUsers) return QStringLiteral("Ученик #%1").arg(studentId);
    for (const User &u : *m_allUsers) {
        if (u.id() == studentId) return u.fullName();
    }
    return QStringLiteral("Ученик #%1").arg(studentId);
}

const Group *AttendanceTableModel::groupFor(int groupId) const {
    if (!m_allGroups) return nullptr;
    for (const Group &g : *m_allGroups) {
        if (g.id() == groupId) return &g;
    }
    return nullptr;
}
