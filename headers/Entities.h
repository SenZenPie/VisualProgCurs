#ifndef ENTITIES_H
#define ENTITIES_H

#include <QString>
#include <QStringList>
#include <QList>
#include <QJsonObject>
#include <QJsonArray>

// Роли пользователей системы
namespace UserRole {
    inline const QString Admin   = QStringLiteral("admin");
    inline const QString Trainer = QStringLiteral("trainer");
    inline const QString Student = QStringLiteral("student");
}

// Статусы посещаемости
namespace AttendanceStatus {
    inline const QString Present = QStringLiteral("present");
    inline const QString Late    = QStringLiteral("late");
    inline const QString Absent  = QStringLiteral("absent");
    inline const QString Excused = QStringLiteral("excused");

    QString toDisplayString(const QString &status);
}

// Сущность пользователя системы (администратор / тренер / ученик)
class User {
public:
    User() = default;
    User(int id,
         const QString &login,
         const QString &password,
         const QString &fullName,
         const QString &role,
         const QString &direction = QString(),
         int age = 0,
         const QString &phone = QString());

    int id() const { return m_id; }
    void setId(int id) { m_id = id; }

    QString login() const { return m_login; }
    void setLogin(const QString &login) { m_login = login; }

    QString password() const { return m_password; }
    void setPassword(const QString &password) { m_password = password; }

    QString fullName() const { return m_fullName; }
    void setFullName(const QString &fullName) { m_fullName = fullName; }

    QString role() const { return m_role; }
    void setRole(const QString &role) { m_role = role; }

    QString direction() const { return m_direction; }
    void setDirection(const QString &direction) { m_direction = direction; }

    int age() const { return m_age; }
    void setAge(int age) { m_age = age; }

    QString phone() const { return m_phone; }
    void setPhone(const QString &phone) { m_phone = phone; }

    // Поля статуса и прогресса ученика (обновляются паттернами Observer и Strategy)
    QString statusLabel() const { return m_statusLabel; }
    void setStatusLabel(const QString &label) { m_statusLabel = label; }

    double progressPercent() const { return m_progressPercent; }
    void setProgressPercent(double percent) { m_progressPercent = percent; }

    QString roleDisplay() const;

    QJsonObject toJson() const;
    static User fromJson(const QJsonObject &obj);

private:
    int m_id = 0;
    QString m_login;
    QString m_password;
    QString m_fullName;
    QString m_role;
    QString m_direction;
    int m_age = 0;
    QString m_phone;
    QString m_statusLabel = QStringLiteral("Новый ученик");
    double m_progressPercent = 0.0;
};

// Сущность тренера (ФИО, направление, опыт, квалификация)
class Trainer {
public:
    Trainer() = default;
    Trainer(int id,
            int userId,
            const QString &fullName,
            const QString &direction,
            int experienceYears = 1,
            const QString &qualification = QStringLiteral("Тренер I категории"));

    int id() const { return m_id; }
    void setId(int id) { m_id = id; }

    int userId() const { return m_userId; }
    void setUserId(int userId) { m_userId = userId; }

    QString fullName() const { return m_fullName; }
    void setFullName(const QString &fullName) { m_fullName = fullName; }

    QString direction() const { return m_direction; }
    void setDirection(const QString &direction) { m_direction = direction; }

    int experienceYears() const { return m_experienceYears; }
    void setExperienceYears(int years) { m_experienceYears = years; }

    QString qualification() const { return m_qualification; }
    void setQualification(const QString &qualification) { m_qualification = qualification; }

    QJsonObject toJson() const;
    static Trainer fromJson(const QJsonObject &obj);

private:
    int m_id = 0;
    int m_userId = 0;
    QString m_fullName;
    QString m_direction;
    int m_experienceYears = 1;
    QString m_qualification;
};

// Сущность учебной группы (направление, тренер, расписание: дни, время, зал)
class Group {
public:
    Group() = default;
    Group(int id,
          const QString &name,
          const QString &direction,
          int trainerId,
          const QStringList &days,
          const QString &timeStart,
          const QString &timeEnd,
          const QString &hall,
          const QList<int> &studentIds = {});

    int id() const { return m_id; }
    void setId(int id) { m_id = id; }

    QString name() const { return m_name; }
    void setName(const QString &name) { m_name = name; }

    QString direction() const { return m_direction; }
    void setDirection(const QString &direction) { m_direction = direction; }

    int trainerId() const { return m_trainerId; }
    void setTrainerId(int trainerId) { m_trainerId = trainerId; }

    QStringList days() const { return m_days; }
    void setDays(const QStringList &days) { m_days = days; }

    QString timeStart() const { return m_timeStart; }
    void setTimeStart(const QString &timeStart) { m_timeStart = timeStart; }

    QString timeEnd() const { return m_timeEnd; }
    void setTimeEnd(const QString &timeEnd) { m_timeEnd = timeEnd; }

    QString hall() const { return m_hall; }
    void setHall(const QString &hall) { m_hall = hall; }

    QList<int> studentIds() const { return m_studentIds; }
    void setStudentIds(const QList<int> &ids) { m_studentIds = ids; }
    void addStudentId(int studentId);
    void removeStudentId(int studentId);
    bool hasStudent(int studentId) const { return m_studentIds.contains(studentId); }

    QString scheduleSummary() const;

    QJsonObject toJson() const;
    static Group fromJson(const QJsonObject &obj);

private:
    int m_id = 0;
    QString m_name;
    QString m_direction;
    int m_trainerId = 0;
    QStringList m_days;
    QString m_timeStart;
    QString m_timeEnd;
    QString m_hall;
    QList<int> m_studentIds;
};

// Сущность посещаемости (ученик, группа, дата, статус, оценка занятия)
class Attendance {
public:
    Attendance() = default;
    Attendance(int id,
               int groupId,
               int studentId,
               const QString &date,
               const QString &status,
               int skillScore = 4,
               const QString &note = QString());

    int id() const { return m_id; }
    void setId(int id) { m_id = id; }

    int groupId() const { return m_groupId; }
    void setGroupId(int groupId) { m_groupId = groupId; }

    int studentId() const { return m_studentId; }
    void setStudentId(int studentId) { m_studentId = studentId; }

    QString date() const { return m_date; }
    void setDate(const QString &date) { m_date = date; }

    QString status() const { return m_status; }
    void setStatus(const QString &status) { m_status = status; }

    int skillScore() const { return m_skillScore; }
    void setSkillScore(int score) { m_skillScore = score; }

    QString note() const { return m_note; }
    void setNote(const QString &note) { m_note = note; }

    QJsonObject toJson() const;
    static Attendance fromJson(const QJsonObject &obj);

private:
    int m_id = 0;
    int m_groupId = 0;
    int m_studentId = 0;
    QString m_date;
    QString m_status;
    int m_skillScore = 4;
    QString m_note;
};

#endif // ENTITIES_H
