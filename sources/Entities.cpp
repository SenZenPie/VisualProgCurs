#include "../headers/Entities.h"

namespace AttendanceStatus {
QString toDisplayString(const QString &status) {
    if (status == Present) return QStringLiteral("Присутствовал");
    if (status == Late)    return QStringLiteral("Опоздал");
    if (status == Absent)  return QStringLiteral("Отсутствовал");
    if (status == Excused) return QStringLiteral("Уваж. причина");
    return status;
}
}

// ======================== User ========================

User::User(int id,
           const QString &login,
           const QString &password,
           const QString &fullName,
           const QString &role,
           const QString &direction,
           int age,
           const QString &phone)
    : m_id(id),
      m_login(login),
      m_password(password),
      m_fullName(fullName),
      m_role(role),
      m_direction(direction),
      m_age(age),
      m_phone(phone) {}

QString User::roleDisplay() const {
    if (m_role == UserRole::Admin)   return QStringLiteral("Администратор");
    if (m_role == UserRole::Trainer) return QStringLiteral("Тренер");
    if (m_role == UserRole::Student) return QStringLiteral("Ученик");
    return m_role;
}

QJsonObject User::toJson() const {
    QJsonObject obj;
    obj[QStringLiteral("id")] = m_id;
    obj[QStringLiteral("login")] = m_login;
    obj[QStringLiteral("password")] = m_password;
    obj[QStringLiteral("fullName")] = m_fullName;
    obj[QStringLiteral("role")] = m_role;
    obj[QStringLiteral("direction")] = m_direction;
    obj[QStringLiteral("age")] = m_age;
    obj[QStringLiteral("phone")] = m_phone;
    obj[QStringLiteral("statusLabel")] = m_statusLabel;
    obj[QStringLiteral("progressPercent")] = m_progressPercent;
    return obj;
}

User User::fromJson(const QJsonObject &obj) {
    User u;
    u.m_id = obj[QStringLiteral("id")].toInt();
    u.m_login = obj[QStringLiteral("login")].toString();
    u.m_password = obj[QStringLiteral("password")].toString();
    u.m_fullName = obj[QStringLiteral("fullName")].toString();
    u.m_role = obj[QStringLiteral("role")].toString();
    u.m_direction = obj[QStringLiteral("direction")].toString();
    u.m_age = obj[QStringLiteral("age")].toInt();
    u.m_phone = obj[QStringLiteral("phone")].toString();
    u.m_statusLabel = obj[QStringLiteral("statusLabel")].toString(QStringLiteral("Новый ученик"));
    u.m_progressPercent = obj[QStringLiteral("progressPercent")].toDouble(0.0);
    return u;
}

// ======================== Trainer ========================

Trainer::Trainer(int id,
                 int userId,
                 const QString &fullName,
                 const QString &direction,
                 int experienceYears,
                 const QString &qualification)
    : m_id(id),
      m_userId(userId),
      m_fullName(fullName),
      m_direction(direction),
      m_experienceYears(experienceYears),
      m_qualification(qualification) {}

QJsonObject Trainer::toJson() const {
    QJsonObject obj;
    obj[QStringLiteral("id")] = m_id;
    obj[QStringLiteral("userId")] = m_userId;
    obj[QStringLiteral("fullName")] = m_fullName;
    obj[QStringLiteral("direction")] = m_direction;
    obj[QStringLiteral("experienceYears")] = m_experienceYears;
    obj[QStringLiteral("qualification")] = m_qualification;
    return obj;
}

Trainer Trainer::fromJson(const QJsonObject &obj) {
    Trainer t;
    t.m_id = obj[QStringLiteral("id")].toInt();
    t.m_userId = obj[QStringLiteral("userId")].toInt();
    t.m_fullName = obj[QStringLiteral("fullName")].toString();
    t.m_direction = obj[QStringLiteral("direction")].toString();
    t.m_experienceYears = obj[QStringLiteral("experienceYears")].toInt(1);
    t.m_qualification = obj[QStringLiteral("qualification")].toString();
    return t;
}

// ======================== Group ========================

Group::Group(int id,
             const QString &name,
             const QString &direction,
             int trainerId,
             const QStringList &days,
             const QString &timeStart,
             const QString &timeEnd,
             const QString &hall,
             const QList<int> &studentIds)
    : m_id(id),
      m_name(name),
      m_direction(direction),
      m_trainerId(trainerId),
      m_days(days),
      m_timeStart(timeStart),
      m_timeEnd(timeEnd),
      m_hall(hall),
      m_studentIds(studentIds) {}

void Group::addStudentId(int studentId) {
    if (!m_studentIds.contains(studentId)) {
        m_studentIds.append(studentId);
    }
}

void Group::removeStudentId(int studentId) {
    m_studentIds.removeAll(studentId);
}

QString Group::scheduleSummary() const {
    return QStringLiteral("%1 | %2–%3 | %4")
        .arg(m_days.join(QStringLiteral(", ")), m_timeStart, m_timeEnd, m_hall);
}

QJsonObject Group::toJson() const {
    QJsonObject obj;
    obj[QStringLiteral("id")] = m_id;
    obj[QStringLiteral("name")] = m_name;
    obj[QStringLiteral("direction")] = m_direction;
    obj[QStringLiteral("trainerId")] = m_trainerId;

    QJsonArray daysArr;
    for (const QString &d : m_days) daysArr.append(d);
    obj[QStringLiteral("days")] = daysArr;

    obj[QStringLiteral("timeStart")] = m_timeStart;
    obj[QStringLiteral("timeEnd")] = m_timeEnd;
    obj[QStringLiteral("hall")] = m_hall;

    QJsonArray studsArr;
    for (int sid : m_studentIds) studsArr.append(sid);
    obj[QStringLiteral("studentIds")] = studsArr;

    return obj;
}

Group Group::fromJson(const QJsonObject &obj) {
    Group g;
    g.m_id = obj[QStringLiteral("id")].toInt();
    g.m_name = obj[QStringLiteral("name")].toString();
    g.m_direction = obj[QStringLiteral("direction")].toString();
    g.m_trainerId = obj[QStringLiteral("trainerId")].toInt();

    const QJsonArray daysArr = obj[QStringLiteral("days")].toArray();
    for (const QJsonValue &v : daysArr) g.m_days.append(v.toString());

    g.m_timeStart = obj[QStringLiteral("timeStart")].toString();
    g.m_timeEnd = obj[QStringLiteral("timeEnd")].toString();
    g.m_hall = obj[QStringLiteral("hall")].toString();

    const QJsonArray studsArr = obj[QStringLiteral("studentIds")].toArray();
    for (const QJsonValue &v : studsArr) g.m_studentIds.append(v.toInt());

    return g;
}

// ======================== Attendance ========================

Attendance::Attendance(int id,
                       int groupId,
                       int studentId,
                       const QString &date,
                       const QString &status,
                       int skillScore,
                       const QString &note)
    : m_id(id),
      m_groupId(groupId),
      m_studentId(studentId),
      m_date(date),
      m_status(status),
      m_skillScore(skillScore),
      m_note(note) {}

QJsonObject Attendance::toJson() const {
    QJsonObject obj;
    obj[QStringLiteral("id")] = m_id;
    obj[QStringLiteral("groupId")] = m_groupId;
    obj[QStringLiteral("studentId")] = m_studentId;
    obj[QStringLiteral("date")] = m_date;
    obj[QStringLiteral("status")] = m_status;
    obj[QStringLiteral("skillScore")] = m_skillScore;
    obj[QStringLiteral("note")] = m_note;
    return obj;
}

Attendance Attendance::fromJson(const QJsonObject &obj) {
    Attendance a;
    a.m_id = obj[QStringLiteral("id")].toInt();
    a.m_groupId = obj[QStringLiteral("groupId")].toInt();
    a.m_studentId = obj[QStringLiteral("studentId")].toInt();
    a.m_date = obj[QStringLiteral("date")].toString();
    a.m_status = obj[QStringLiteral("status")].toString();
    a.m_skillScore = obj[QStringLiteral("skillScore")].toInt(4);
    a.m_note = obj[QStringLiteral("note")].toString();
    return a;
}
