#include "../headers/Managers.h"
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSet>
#include <QStandardPaths>
#include <algorithm>
#include <cmath>

// ======================== ScheduleManager ========================

int ScheduleManager::parseTimeToMinutes(const QString &hhmm) {
    const QStringList parts = hhmm.trimmed().split(QLatin1Char(':'));
    if (parts.size() != 2) return -1;
    bool okH = false, okM = false;
    int h = parts[0].toInt(&okH);
    int m = parts[1].toInt(&okM);
    if (!okH || !okM || h < 0 || h > 23 || m < 0 || m > 59) return -1;
    return h * 60 + m;
}

bool ScheduleManager::intervalsOverlap(const QString &startA, const QString &endA,
                                       const QString &startB, const QString &endB) {
    int sA = parseTimeToMinutes(startA);
    int eA = parseTimeToMinutes(endA);
    int sB = parseTimeToMinutes(startB);
    int eB = parseTimeToMinutes(endB);
    if (sA < 0 || eA < 0 || sB < 0 || eB < 0) return false;
    return (sA < eB) && (sB < eA);
}

ConflictCheckResult ScheduleManager::checkConflict(const Group &candidate,
                                                   const QList<Group> &existingGroups,
                                                   const QList<Trainer> &trainers,
                                                   int ignoreGroupId) const {
    int s = parseTimeToMinutes(candidate.timeStart());
    int e = parseTimeToMinutes(candidate.timeEnd());
    if (s < 0 || e < 0) {
        return { true, QStringLiteral("Неверный формат времени. Используйте ЧЧ:ММ (например, 16:00).") };
    }
    if (e <= s) {
        return { true, QStringLiteral("Время окончания должно быть позже времени начала.") };
    }
    if (candidate.days().isEmpty()) {
        return { true, QStringLiteral("Выберите хотя бы один день недели.") };
    }
    if (candidate.hall().trimmed().isEmpty()) {
        return { true, QStringLiteral("Укажите зал или площадку проведения занятий.") };
    }

    auto trainerNameById = [&trainers](int tid) -> QString {
        for (const Trainer &t : trainers) {
            if (t.id() == tid) return t.fullName();
        }
        return QStringLiteral("Тренер #%1").arg(tid);
    };

    for (const Group &other : existingGroups) {
        if (other.id() == ignoreGroupId) continue;

        QStringList commonDays;
        for (const QString &d : candidate.days()) {
            if (other.days().contains(d)) {
                commonDays.append(d);
            }
        }
        if (commonDays.isEmpty()) continue;

        if (!intervalsOverlap(candidate.timeStart(), candidate.timeEnd(),
                              other.timeStart(), other.timeEnd())) {
            continue;
        }

        // Конфликт по залу
        if (candidate.hall().trimmed().compare(other.hall().trimmed(), Qt::CaseInsensitive) == 0) {
            return {
                true,
                QStringLiteral("Конфликт зала «%1»: в %2 (%3–%4) уже занимается группа «%5».")
                    .arg(other.hall(), commonDays.join(QStringLiteral(", ")),
                         other.timeStart(), other.timeEnd(), other.name())
            };
        }

        // Конфликт по тренеру
        if (candidate.trainerId() > 0 && candidate.trainerId() == other.trainerId()) {
            return {
                true,
                QStringLiteral("Конфликт расписания тренера %1: в %2 (%3–%4) уже назначена группа «%5».")
                    .arg(trainerNameById(other.trainerId()), commonDays.join(QStringLiteral(", ")),
                         other.timeStart(), other.timeEnd(), other.name())
            };
        }
    }

    return { false, QString() };
}

QList<Group> ScheduleManager::groupsForTrainer(int trainerId, const QList<Group> &allGroups) const {
    QList<Group> result;
    for (const Group &g : allGroups) {
        if (g.trainerId() == trainerId) result.append(g);
    }
    return result;
}

QList<Group> ScheduleManager::groupsForStudent(int studentId, const QList<Group> &allGroups) const {
    QList<Group> result;
    for (const Group &g : allGroups) {
        if (g.hasStudent(studentId)) result.append(g);
    }
    return result;
}

// ======================== ReportManager ========================

QVariantMap ReportManager::buildOverallSummary(const QList<User> &users,
                                               const QList<Trainer> &trainers,
                                               const QList<Group> &groups,
                                               const QList<Attendance> &records) const {
    int studentsCount = 0;
    double progressSum = 0.0;
    for (const User &u : users) {
        if (u.role() == UserRole::Student) {
            ++studentsCount;
            progressSum += u.progressPercent();
        }
    }

    int present = 0, late = 0, absent = 0, excused = 0;
    for (const Attendance &r : records) {
        if (r.status() == AttendanceStatus::Present) ++present;
        else if (r.status() == AttendanceStatus::Late) ++late;
        else if (r.status() == AttendanceStatus::Absent) ++absent;
        else if (r.status() == AttendanceStatus::Excused) ++excused;
    }

    int counted = present + late + absent;
    double avgAttendance = counted > 0 ? std::round(((present + late * 0.7) / counted) * 1000.0) / 10.0 : 0.0;
    double avgProgress = studentsCount > 0 ? std::round((progressSum / studentsCount) * 10.0) / 10.0 : 0.0;

    QVariantMap summary;
    summary[QStringLiteral("studentsCount")] = studentsCount;
    summary[QStringLiteral("trainersCount")] = trainers.size();
    summary[QStringLiteral("groupsCount")] = groups.size();
    summary[QStringLiteral("recordsCount")] = records.size();
    summary[QStringLiteral("presentCount")] = present;
    summary[QStringLiteral("lateCount")] = late;
    summary[QStringLiteral("absentCount")] = absent;
    summary[QStringLiteral("excusedCount")] = excused;
    summary[QStringLiteral("avgAttendance")] = avgAttendance;
    summary[QStringLiteral("avgProgress")] = avgProgress;
    return summary;
}

QVariantList ReportManager::buildDirectionReport(const QList<Group> &groups,
                                                 const QList<Attendance> &records) const {
    QStringList directions;
    for (const Group &g : groups) {
        if (!directions.contains(g.direction())) directions.append(g.direction());
    }

    QVariantList result;
    for (const QString &dir : directions) {
        QSet<int> groupIds;
        int studentsTotal = 0;
        for (const Group &g : groups) {
            if (g.direction() == dir) {
                groupIds.insert(g.id());
                studentsTotal += g.studentIds().size();
            }
        }

        int present = 0, late = 0, absent = 0, total = 0;
        for (const Attendance &r : records) {
            if (!groupIds.contains(r.groupId())) continue;
            ++total;
            if (r.status() == AttendanceStatus::Present) ++present;
            else if (r.status() == AttendanceStatus::Late) ++late;
            else if (r.status() == AttendanceStatus::Absent) ++absent;
        }
        int counted = present + late + absent;
        double rate = counted > 0 ? std::round(((present + late * 0.7) / counted) * 1000.0) / 10.0 : 0.0;

        QVariantMap item;
        item[QStringLiteral("direction")] = dir;
        item[QStringLiteral("groupsCount")] = groupIds.size();
        item[QStringLiteral("studentsCount")] = studentsTotal;
        item[QStringLiteral("recordsCount")] = total;
        item[QStringLiteral("attendanceRate")] = rate;
        result.append(item);
    }
    return result;
}

QVariantList ReportManager::buildGroupReport(const QList<Group> &groups,
                                             const QList<Trainer> &trainers,
                                             const QList<Attendance> &records,
                                             int filterTrainerId) const {
    auto trainerName = [&trainers](int tid) -> QString {
        for (const Trainer &t : trainers) {
            if (t.id() == tid) return t.fullName();
        }
        return QStringLiteral("Не назначен");
    };

    QVariantList result;
    for (const Group &g : groups) {
        if (filterTrainerId > 0 && g.trainerId() != filterTrainerId) continue;

        int present = 0, late = 0, absent = 0, excused = 0, total = 0;
        for (const Attendance &r : records) {
            if (r.groupId() != g.id()) continue;
            ++total;
            if (r.status() == AttendanceStatus::Present) ++present;
            else if (r.status() == AttendanceStatus::Late) ++late;
            else if (r.status() == AttendanceStatus::Absent) ++absent;
            else if (r.status() == AttendanceStatus::Excused) ++excused;
        }
        int counted = present + late + absent;
        double rate = counted > 0 ? std::round(((present + late * 0.7) / counted) * 1000.0) / 10.0 : 0.0;

        QVariantMap row;
        row[QStringLiteral("groupId")] = g.id();
        row[QStringLiteral("groupName")] = g.name();
        row[QStringLiteral("direction")] = g.direction();
        row[QStringLiteral("trainerName")] = trainerName(g.trainerId());
        row[QStringLiteral("studentsCount")] = g.studentIds().size();
        row[QStringLiteral("totalRecords")] = total;
        row[QStringLiteral("presentCount")] = present;
        row[QStringLiteral("lateCount")] = late;
        row[QStringLiteral("absentCount")] = absent;
        row[QStringLiteral("excusedCount")] = excused;
        row[QStringLiteral("attendanceRate")] = rate;
        result.append(row);
    }
    return result;
}

QVariantList ReportManager::buildStudentProgressReport(const QList<User> &users,
                                                       const QList<Group> &groups,
                                                       const QList<Attendance> &records,
                                                       const ProgressCalculator &calculator,
                                                       int filterTrainerId) const {
    QSet<int> allowedStudents;
    if (filterTrainerId > 0) {
        for (const Group &g : groups) {
            if (g.trainerId() == filterTrainerId) {
                for (int sid : g.studentIds()) allowedStudents.insert(sid);
            }
        }
    }

    QVariantList result;
    for (const User &u : users) {
        if (u.role() != UserRole::Student) continue;
        if (filterTrainerId > 0 && !allowedStudents.contains(u.id())) continue;

        QList<Attendance> studentRecs;
        int present = 0, absent = 0;
        for (const Attendance &r : records) {
            if (r.studentId() == u.id()) {
                studentRecs.append(r);
                if (r.status() == AttendanceStatus::Present || r.status() == AttendanceStatus::Late) ++present;
                else if (r.status() == AttendanceStatus::Absent) ++absent;
            }
        }

        double progress = calculator.calculate(studentRecs);
        QString status = StudentStatusObserver::deriveStatusLabel(progress, studentRecs);

        QVariantMap row;
        row[QStringLiteral("studentId")] = u.id();
        row[QStringLiteral("fullName")] = u.fullName();
        row[QStringLiteral("direction")] = u.direction();
        row[QStringLiteral("statusLabel")] = status;
        row[QStringLiteral("progressPercent")] = progress;
        row[QStringLiteral("totalSessions")] = studentRecs.size();
        row[QStringLiteral("presentCount")] = present;
        row[QStringLiteral("absentCount")] = absent;
        result.append(row);
    }

    std::sort(result.begin(), result.end(), [](const QVariant &a, const QVariant &b) {
        return a.toMap()[QStringLiteral("progressPercent")].toDouble() >
               b.toMap()[QStringLiteral("progressPercent")].toDouble();
    });
    return result;
}

// ======================== StorageManager ========================

QString StorageManager::defaultDataFilePath() {
    QString baseDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (baseDir.isEmpty()) baseDir = QDir::currentPath();
    QDir dir(baseDir);
    if (!dir.exists()) dir.mkpath(QStringLiteral("."));
    return dir.filePath(QStringLiteral("sportschool_data.json"));
}

bool StorageManager::loadAll(const QString &filePath,
                             QList<User> &users,
                             QList<Trainer> &trainers,
                             QList<Group> &groups,
                             QList<Attendance> &attendance,
                             AppSettings &settings,
                             QString &errorOut) const {
    QFile f(filePath);
    if (!f.exists()) {
        errorOut = QStringLiteral("Файл данных не найден.");
        return false;
    }
    if (!f.open(QIODevice::ReadOnly)) {
        errorOut = QStringLiteral("Не удалось открыть файл для чтения: ") + f.errorString();
        return false;
    }
    QJsonParseError parseErr;
    QJsonDocument doc = QJsonDocument::fromJson(f.readAll(), &parseErr);
    f.close();

    if (parseErr.error != QJsonParseError::NoError || !doc.isObject()) {
        errorOut = QStringLiteral("Ошибка формата JSON: ") + parseErr.errorString();
        return false;
    }

    const QJsonObject root = doc.object();
    users.clear();
    for (const QJsonValue &v : root[QStringLiteral("users")].toArray()) {
        users.append(User::fromJson(v.toObject()));
    }
    trainers.clear();
    for (const QJsonValue &v : root[QStringLiteral("trainers")].toArray()) {
        trainers.append(Trainer::fromJson(v.toObject()));
    }
    groups.clear();
    for (const QJsonValue &v : root[QStringLiteral("groups")].toArray()) {
        groups.append(Group::fromJson(v.toObject()));
    }
    attendance.clear();
    for (const QJsonValue &v : root[QStringLiteral("attendance")].toArray()) {
        attendance.append(Attendance::fromJson(v.toObject()));
    }

    const QJsonObject setObj = root[QStringLiteral("settings")].toObject();
    settings.progressStrategyId = setObj[QStringLiteral("progressStrategyId")].toString(QStringLiteral("attendance_rate"));
    settings.lastLogin = setObj[QStringLiteral("lastLogin")].toString();
    return true;
}

bool StorageManager::saveAll(const QString &filePath,
                             const QList<User> &users,
                             const QList<Trainer> &trainers,
                             const QList<Group> &groups,
                             const QList<Attendance> &attendance,
                             const AppSettings &settings,
                             QString &errorOut) const {
    QJsonObject root;
    root[QStringLiteral("schemaVersion")] = 1;

    QJsonArray usersArr;
    for (const User &u : users) usersArr.append(u.toJson());
    root[QStringLiteral("users")] = usersArr;

    QJsonArray trainersArr;
    for (const Trainer &t : trainers) trainersArr.append(t.toJson());
    root[QStringLiteral("trainers")] = trainersArr;

    QJsonArray groupsArr;
    for (const Group &g : groups) groupsArr.append(g.toJson());
    root[QStringLiteral("groups")] = groupsArr;

    QJsonArray attArr;
    for (const Attendance &a : attendance) attArr.append(a.toJson());
    root[QStringLiteral("attendance")] = attArr;

    QJsonObject setObj;
    setObj[QStringLiteral("progressStrategyId")] = settings.progressStrategyId;
    setObj[QStringLiteral("lastLogin")] = settings.lastLogin;
    root[QStringLiteral("settings")] = setObj;

    QFile f(filePath);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        errorOut = QStringLiteral("Не удалось сохранить файл: ") + f.errorString();
        return false;
    }
    f.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
    f.close();
    return true;
}

bool StorageManager::exportScheduleAndAttendance(const QString &filePath,
                                                 const QList<Group> &groups,
                                                 const QList<Trainer> &trainers,
                                                 const QList<User> &users,
                                                 const QList<Attendance> &attendance,
                                                 QString &errorOut) const {
    QJsonObject root;
    root[QStringLiteral("exportType")] = QStringLiteral("SportSchool_ScheduleAndAttendance");
    root[QStringLiteral("version")] = 1;

    QJsonArray groupsArr;
    for (const Group &g : groups) {
        QJsonObject go = g.toJson();
        for (const Trainer &t : trainers) {
            if (t.id() == g.trainerId()) {
                go[QStringLiteral("trainerName")] = t.fullName();
                break;
            }
        }
        groupsArr.append(go);
    }
    root[QStringLiteral("schedule")] = groupsArr;

    QJsonArray attArr;
    for (const Attendance &a : attendance) {
        QJsonObject ao = a.toJson();
        for (const User &u : users) {
            if (u.id() == a.studentId()) {
                ao[QStringLiteral("studentName")] = u.fullName();
                break;
            }
        }
        attArr.append(ao);
    }
    root[QStringLiteral("attendance")] = attArr;

    QFile f(filePath);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        errorOut = QStringLiteral("Ошибка записи экспорта: ") + f.errorString();
        return false;
    }
    f.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
    f.close();
    return true;
}

bool StorageManager::importScheduleAndAttendance(const QString &filePath,
                                                 QList<Group> &groups,
                                                 QList<Attendance> &attendance,
                                                 int &importedGroupsCount,
                                                 int &importedAttendanceCount,
                                                 QString &errorOut) const {
    importedGroupsCount = 0;
    importedAttendanceCount = 0;

    QFile f(filePath);
    if (!f.open(QIODevice::ReadOnly)) {
        errorOut = QStringLiteral("Не удалось открыть файл импорта: ") + f.errorString();
        return false;
    }
    QJsonParseError err;
    QJsonDocument doc = QJsonDocument::fromJson(f.readAll(), &err);
    f.close();

    if (err.error != QJsonParseError::NoError || !doc.isObject()) {
        errorOut = QStringLiteral("Некорректный JSON-файл импорта: ") + err.errorString();
        return false;
    }

    const QJsonObject root = doc.object();
    QJsonArray schedArr = root.contains(QStringLiteral("schedule"))
                              ? root[QStringLiteral("schedule")].toArray()
                              : root[QStringLiteral("groups")].toArray();
    QJsonArray attArr = root[QStringLiteral("attendance")].toArray();

    if (schedArr.isEmpty() && attArr.isEmpty()) {
        errorOut = QStringLiteral("В файле не найдены разделы расписания (schedule/groups) или посещаемости (attendance).");
        return false;
    }

    int maxGroupId = 0;
    for (const Group &g : groups) maxGroupId = std::max(maxGroupId, g.id());

    for (const QJsonValue &v : schedArr) {
        Group imp = Group::fromJson(v.toObject());
        if (imp.name().trimmed().isEmpty()) continue;

        bool updated = false;
        for (Group &existing : groups) {
            if (existing.id() == imp.id() && imp.id() > 0) {
                existing = imp;
                updated = true;
                break;
            }
        }
        if (!updated) {
            if (imp.id() <= 0) imp.setId(++maxGroupId);
            else maxGroupId = std::max(maxGroupId, imp.id());
            groups.append(imp);
        }
        ++importedGroupsCount;
    }

    int maxAttId = 0;
    for (const Attendance &a : attendance) maxAttId = std::max(maxAttId, a.id());

    for (const QJsonValue &v : attArr) {
        Attendance imp = Attendance::fromJson(v.toObject());
        if (imp.date().trimmed().isEmpty() || imp.studentId() <= 0) continue;

        bool updated = false;
        for (Attendance &existing : attendance) {
            if (existing.groupId() == imp.groupId() &&
                existing.studentId() == imp.studentId() &&
                existing.date() == imp.date()) {
                existing.setStatus(imp.status());
                existing.setSkillScore(imp.skillScore());
                existing.setNote(imp.note());
                updated = true;
                break;
            }
        }
        if (!updated) {
            imp.setId(++maxAttId);
            attendance.append(imp);
        }
        ++importedAttendanceCount;
    }

    return true;
}

void StorageManager::createDemoData(QList<User> &users,
                                    QList<Trainer> &trainers,
                                    QList<Group> &groups,
                                    QList<Attendance> &attendance) const {
    users.clear();
    trainers.clear();
    groups.clear();
    attendance.clear();

    // Администратор
    users.append(User(1, QStringLiteral("admin"), QStringLiteral("admin"),
                      QStringLiteral("Сулейманов Сеймур"), UserRole::Admin,
                      QStringLiteral("Управление школой"), 21, QStringLiteral("+7 (913) 555-01-01")));

    // Тренеры (пользователи + сущности Trainer)
    users.append(User(2, QStringLiteral("trainer1"), QStringLiteral("1234"),
                      QStringLiteral("Владимирцев Вадим"), UserRole::Trainer,
                      QStringLiteral("Футбол"), 26, QStringLiteral("+7 (913) 555-02-10")));
    users.append(User(3, QStringLiteral("trainer2"), QStringLiteral("1234"),
                      QStringLiteral("Соколова Анна"), UserRole::Trainer,
                      QStringLiteral("Танцы"), 28, QStringLiteral("+7 (913) 555-02-20")));
    users.append(User(4, QStringLiteral("trainer3"), QStringLiteral("1234"),
                      QStringLiteral("Морозов Алексей"), UserRole::Trainer,
                      QStringLiteral("Плавание"), 32, QStringLiteral("+7 (913) 555-02-30")));

    trainers.append(Trainer(1, 2, QStringLiteral("Владимирцев Вадим"), QStringLiteral("Футбол"), 6, QStringLiteral("Тренер высшей категории")));
    trainers.append(Trainer(2, 3, QStringLiteral("Соколова Анна"), QStringLiteral("Танцы"), 8, QStringLiteral("Мастер спорта, хореограф")));
    trainers.append(Trainer(3, 4, QStringLiteral("Морозов Алексей"), QStringLiteral("Плавание"), 10, QStringLiteral("КМС по плаванию")));

    // Ученики (несколько пользователей одной роли с раздельными данными)
    users.append(User(5, QStringLiteral("student1"), QStringLiteral("1234"),
                      QStringLiteral("Федосеев Павел"), UserRole::Student,
                      QStringLiteral("Футбол"), 15, QStringLiteral("+7 (913) 555-03-01")));
    users.append(User(6, QStringLiteral("student2"), QStringLiteral("1234"),
                      QStringLiteral("Иванов Артём"), UserRole::Student,
                      QStringLiteral("Футбол"), 14, QStringLiteral("+7 (913) 555-03-02")));
    users.append(User(7, QStringLiteral("student3"), QStringLiteral("1234"),
                      QStringLiteral("Петрова Мария"), UserRole::Student,
                      QStringLiteral("Танцы"), 13, QStringLiteral("+7 (913) 555-03-03")));
    users.append(User(8, QStringLiteral("student4"), QStringLiteral("1234"),
                      QStringLiteral("Кузнецова Дарья"), UserRole::Student,
                      QStringLiteral("Танцы"), 12, QStringLiteral("+7 (913) 555-03-04")));
    users.append(User(9, QStringLiteral("student5"), QStringLiteral("1234"),
                      QStringLiteral("Смирнов Егор"), UserRole::Student,
                      QStringLiteral("Плавание"), 15, QStringLiteral("+7 (913) 555-03-05")));
    users.append(User(10, QStringLiteral("student6"), QStringLiteral("1234"),
                      QStringLiteral("Новикова Полина"), UserRole::Student,
                      QStringLiteral("Плавание"), 14, QStringLiteral("+7 (913) 555-03-06")));

    // Группы
    groups.append(Group(1, QStringLiteral("Футбол Юниор-1"), QStringLiteral("Футбол"), 1,
                        { QStringLiteral("Пн"), QStringLiteral("Ср"), QStringLiteral("Пт") },
                        QStringLiteral("16:00"), QStringLiteral("17:30"),
                        QStringLiteral("Манеж №1"), { 5, 6 }));
    groups.append(Group(2, QStringLiteral("Современные танцы А"), QStringLiteral("Танцы"), 2,
                        { QStringLiteral("Вт"), QStringLiteral("Чт"), QStringLiteral("Сб") },
                        QStringLiteral("15:00"), QStringLiteral("16:30"),
                        QStringLiteral("Зал хореографии"), { 7, 8, 5 }));
    groups.append(Group(3, QStringLiteral("Плавание Профи"), QStringLiteral("Плавание"), 3,
                        { QStringLiteral("Пн"), QStringLiteral("Ср"), QStringLiteral("Пт") },
                        QStringLiteral("18:00"), QStringLiteral("19:30"),
                        QStringLiteral("Бассейн 25м"), { 9, 10 }));
    groups.append(Group(4, QStringLiteral("Футбол Старт"), QStringLiteral("Футбол"), 1,
                        { QStringLiteral("Вт"), QStringLiteral("Чт") },
                        QStringLiteral("17:30"), QStringLiteral("19:00"),
                        QStringLiteral("Манеж №2"), { 6, 9 }));

    // Записи посещаемости (демо-история за несколько дат)
    int aid = 1;
    // Группа 1 (Футбол Юниор-1): ученики 5 и 6
    attendance.append(Attendance(aid++, 1, 5, QStringLiteral("2026-11-16"), AttendanceStatus::Present, 5, QStringLiteral("Отличная работа на передачах")));
    attendance.append(Attendance(aid++, 1, 5, QStringLiteral("2026-11-18"), AttendanceStatus::Present, 5, QStringLiteral("Высокий темп")));
    attendance.append(Attendance(aid++, 1, 5, QStringLiteral("2026-11-20"), AttendanceStatus::Present, 4, QStringLiteral("Хорошая техника")));
    attendance.append(Attendance(aid++, 1, 5, QStringLiteral("2026-11-23"), AttendanceStatus::Late,    4, QStringLiteral("Опоздал на 10 мин")));
    attendance.append(Attendance(aid++, 1, 5, QStringLiteral("2026-11-25"), AttendanceStatus::Present, 5, QStringLiteral("Лидер спарринга")));

    attendance.append(Attendance(aid++, 1, 6, QStringLiteral("2026-11-16"), AttendanceStatus::Present, 4, QStringLiteral("Старается")));
    attendance.append(Attendance(aid++, 1, 6, QStringLiteral("2026-11-18"), AttendanceStatus::Absent,  1, QStringLiteral("Без предупреждения")));
    attendance.append(Attendance(aid++, 1, 6, QStringLiteral("2026-11-20"), AttendanceStatus::Late,    3, QStringLiteral("Пропустил разминку")));
    attendance.append(Attendance(aid++, 1, 6, QStringLiteral("2026-11-23"), AttendanceStatus::Absent,  1, QStringLiteral("Пропуск")));
    attendance.append(Attendance(aid++, 1, 6, QStringLiteral("2026-11-25"), AttendanceStatus::Absent,  1, QStringLiteral("Второй пропуск подряд")));

    // Группа 2 (Современные танцы А): ученики 7, 8, 5
    attendance.append(Attendance(aid++, 2, 7, QStringLiteral("2026-11-17"), AttendanceStatus::Present, 5, QStringLiteral("Точный ритм")));
    attendance.append(Attendance(aid++, 2, 7, QStringLiteral("2026-11-19"), AttendanceStatus::Present, 5, QStringLiteral("Выучила связку")));
    attendance.append(Attendance(aid++, 2, 7, QStringLiteral("2026-11-21"), AttendanceStatus::Present, 5, QStringLiteral("Отличная растяжка")));
    attendance.append(Attendance(aid++, 2, 7, QStringLiteral("2026-11-24"), AttendanceStatus::Present, 5, QStringLiteral("Лучшая на занятии")));

    attendance.append(Attendance(aid++, 2, 8, QStringLiteral("2026-11-17"), AttendanceStatus::Present, 4, QStringLiteral("Хорошо")));
    attendance.append(Attendance(aid++, 2, 8, QStringLiteral("2026-11-19"), AttendanceStatus::Excused, 4, QStringLiteral("Справка от врача")));
    attendance.append(Attendance(aid++, 2, 8, QStringLiteral("2026-11-21"), AttendanceStatus::Present, 4, QStringLiteral("Догнала группу")));
    attendance.append(Attendance(aid++, 2, 8, QStringLiteral("2026-11-24"), AttendanceStatus::Late,    4, QStringLiteral("Опоздала на 5 мин")));

    attendance.append(Attendance(aid++, 2, 5, QStringLiteral("2026-11-19"), AttendanceStatus::Present, 4, QStringLiteral("ОФП и координация")));

    // Группа 3 (Плавание Профи): ученики 9, 10
    attendance.append(Attendance(aid++, 3, 9, QStringLiteral("2026-11-16"), AttendanceStatus::Present, 4, QStringLiteral("Кроль 400м")));
    attendance.append(Attendance(aid++, 3, 9, QStringLiteral("2026-11-18"), AttendanceStatus::Present, 5, QStringLiteral("Улучшил время")));
    attendance.append(Attendance(aid++, 3, 9, QStringLiteral("2026-11-20"), AttendanceStatus::Absent,  1, QStringLiteral("Пропуск")));
    attendance.append(Attendance(aid++, 3, 9, QStringLiteral("2026-11-23"), AttendanceStatus::Present, 4, QStringLiteral("Брасс 200м")));

    attendance.append(Attendance(aid++, 3, 10, QStringLiteral("2026-11-16"), AttendanceStatus::Present, 5, QStringLiteral("Отличный старт")));
    attendance.append(Attendance(aid++, 3, 10, QStringLiteral("2026-11-18"), AttendanceStatus::Present, 5, QStringLiteral("Стабильный темп")));
    attendance.append(Attendance(aid++, 3, 10, QStringLiteral("2026-11-20"), AttendanceStatus::Present, 4, QStringLiteral("Отработка поворотов")));
    attendance.append(Attendance(aid++, 3, 10, QStringLiteral("2026-11-23"), AttendanceStatus::Present, 5, QStringLiteral("Норматив выполнен")));
}
