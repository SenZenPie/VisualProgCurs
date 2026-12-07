#include "../headers/AppController.h"
#include <QDate>
#include <QUrl>
#include <algorithm>
#include <cmath>

AppController::AppController(QObject *parent)
    : QObject(parent),
      m_dataFilePath(StorageManager::defaultDataFilePath()) {
    // Настраиваем паттерн Observer
    m_statusObserver = std::make_unique<StudentStatusObserver>(
        &m_progressCalculator,
        [this](int studentId, const QString &newStatus, double newProgress, const QString &note) {
            if (User *u = findUserMutable(studentId)) {
                u->setStatusLabel(newStatus);
                u->setProgressPercent(newProgress);
                emit notification(QStringLiteral("Observer: статус ученика обновлён"),
                                  QStringLiteral("%1 — %2").arg(u->fullName(), note),
                                  false);
            }
        });

    m_attendanceSubject.attach(m_statusObserver.get());
    m_attendanceSubject.attach(&m_logObserver);

    // Загружаем локальное хранилище или создаём демо-данные
    QString err;
    if (!m_storageManager.loadAll(m_dataFilePath, m_users, m_trainers, m_groups, m_attendance, m_settings, err) ||
        m_users.isEmpty()) {
        m_storageManager.createDemoData(m_users, m_trainers, m_groups, m_attendance);
        m_settings.progressStrategyId = QStringLiteral("attendance_rate");
        recalculateAllStudentProgress();
        saveToDisk();
    } else {
        m_progressCalculator.setStrategyById(m_settings.progressStrategyId);
        recalculateAllStudentProgress();
    }

    // Привязываем источники данных к моделям QAbstractItemModel
    m_groupModel.setDataSource(&m_groups, &m_trainers);
    m_studentModel.setDataSource(&m_users, &m_trainers);
    m_trainerModel.setDataSource(&m_users, &m_trainers);
    m_attendanceModel.setDataSource(&m_attendance, &m_users, &m_groups);

    m_studentModel.setFilters(UserRole::Student, QStringLiteral("Все"), QString());
    m_trainerModel.setFilters(UserRole::Trainer, QStringLiteral("Все"), QString());
}

AppController::~AppController() {
    saveToDisk();
}

// ======================== Getters ========================

const User *AppController::findUser(int userId) const {
    for (const User &u : m_users) {
        if (u.id() == userId) return &u;
    }
    return nullptr;
}

User *AppController::findUserMutable(int userId) {
    for (User &u : m_users) {
        if (u.id() == userId) return &u;
    }
    return nullptr;
}

QString AppController::currentUserName() const {
    const User *u = findUser(m_currentUserId);
    return u ? u->fullName() : QString();
}

QString AppController::currentUserRole() const {
    const User *u = findUser(m_currentUserId);
    return u ? u->role() : QString();
}

QString AppController::currentUserRoleDisplay() const {
    const User *u = findUser(m_currentUserId);
    return u ? u->roleDisplay() : QString();
}

QString AppController::currentUserDirection() const {
    const User *u = findUser(m_currentUserId);
    return u ? u->direction() : QString();
}

QString AppController::currentUserStatus() const {
    const User *u = findUser(m_currentUserId);
    return u ? u->statusLabel() : QString();
}

double AppController::currentUserProgress() const {
    const User *u = findUser(m_currentUserId);
    return u ? u->progressPercent() : 0.0;
}

int AppController::currentTrainerId() const {
    if (m_currentUserId <= 0) return -1;
    for (const Trainer &t : m_trainers) {
        if (t.userId() == m_currentUserId) return t.id();
    }
    return -1;
}

QString AppController::progressStrategyId() const {
    return m_progressCalculator.currentStrategy()
               ? m_progressCalculator.currentStrategy()->id()
               : QStringLiteral("attendance_rate");
}

QString AppController::progressStrategyName() const {
    return m_progressCalculator.currentStrategy()
               ? m_progressCalculator.currentStrategy()->name()
               : QString();
}

QString AppController::progressStrategyDescription() const {
    return m_progressCalculator.currentStrategy()
               ? m_progressCalculator.currentStrategy()->description()
               : QString();
}

QVariantList AppController::strategyList() const {
    QVariantList list;
    for (const QString &sid : ProgressCalculator::availableStrategyIds()) {
        QVariantMap item;
        item[QStringLiteral("id")] = sid;
        item[QStringLiteral("name")] = ProgressCalculator::strategyName(sid);
        item[QStringLiteral("description")] = ProgressCalculator::strategyDescription(sid);
        list.append(item);
    }
    return list;
}

QStringList AppController::availableDirections() const {
    QStringList dirs = {
        QStringLiteral("Футбол"),
        QStringLiteral("Танцы"),
        QStringLiteral("Плавание"),
        QStringLiteral("Баскетбол"),
        QStringLiteral("Гимнастика")
    };
    for (const Group &g : m_groups) {
        if (!g.direction().isEmpty() && !dirs.contains(g.direction())) dirs.append(g.direction());
    }
    return dirs;
}

QVariantList AppController::trainerChoices() const {
    QVariantList list;
    for (const Trainer &t : m_trainers) {
        QVariantMap m;
        m[QStringLiteral("id")] = t.id();
        m[QStringLiteral("userId")] = t.userId();
        m[QStringLiteral("name")] = t.fullName();
        m[QStringLiteral("direction")] = t.direction();
        list.append(m);
    }
    return list;
}

QVariantList AppController::groupChoices() const {
    QVariantList list;
    const QString role = currentUserRole();
    const int tid = currentTrainerId();

    for (const Group &g : m_groups) {
        if (role == UserRole::Trainer && tid > 0 && g.trainerId() != tid) continue;
        if (role == UserRole::Student && !g.hasStudent(m_currentUserId)) continue;

        QVariantMap m;
        m[QStringLiteral("id")] = g.id();
        m[QStringLiteral("name")] = g.name();
        m[QStringLiteral("direction")] = g.direction();
        m[QStringLiteral("trainerId")] = g.trainerId();
        m[QStringLiteral("scheduleSummary")] = g.scheduleSummary();
        list.append(m);
    }
    return list;
}

QVariantList AppController::demoAccounts() const {
    QVariantList list;
    for (const User &u : m_users) {
        QVariantMap m;
        m[QStringLiteral("login")] = u.login();
        m[QStringLiteral("password")] = u.password();
        m[QStringLiteral("fullName")] = u.fullName();
        m[QStringLiteral("role")] = u.role();
        m[QStringLiteral("roleDisplay")] = u.roleDisplay();
        m[QStringLiteral("direction")] = u.direction();
        list.append(m);
    }
    return list;
}

QVariantMap AppController::overallSummary() const {
    return m_reportManager.buildOverallSummary(m_users, m_trainers, m_groups, m_attendance);
}

QVariantList AppController::directionReport() const {
    return m_reportManager.buildDirectionReport(m_groups, m_attendance);
}

QVariantList AppController::groupReport() const {
    int tid = (currentUserRole() == UserRole::Trainer) ? currentTrainerId() : -1;
    return m_reportManager.buildGroupReport(m_groups, m_trainers, m_attendance, tid);
}

QVariantList AppController::studentProgressReport() const {
    int tid = (currentUserRole() == UserRole::Trainer) ? currentTrainerId() : -1;
    return m_reportManager.buildStudentProgressReport(m_users, m_groups, m_attendance, m_progressCalculator, tid);
}

QVariantMap AppController::currentStudentStats() const {
    QVariantMap map;
    if (currentUserRole() != UserRole::Student) return map;

    QList<Attendance> recs = recordsForStudent(m_currentUserId);
    int present = 0, late = 0, absent = 0, excused = 0;
    double scoreSum = 0.0;
    int scoreCnt = 0;

    QList<Attendance> sorted = recs;
    std::sort(sorted.begin(), sorted.end(), [](const Attendance &a, const Attendance &b) {
        return a.date() < b.date();
    });

    int streak = 0;
    for (const Attendance &r : sorted) {
        if (r.status() == AttendanceStatus::Present) {
            ++present;
            ++streak;
            scoreSum += r.skillScore();
            ++scoreCnt;
        } else if (r.status() == AttendanceStatus::Late) {
            ++late;
            ++streak;
            scoreSum += r.skillScore();
            ++scoreCnt;
        } else if (r.status() == AttendanceStatus::Absent) {
            ++absent;
            streak = 0;
        } else if (r.status() == AttendanceStatus::Excused) {
            ++excused;
        }
    }

    AttendanceRateStrategy s1;
    WeightedScoreStrategy s2;
    StreakBonusStrategy s3;

    map[QStringLiteral("totalSessions")] = recs.size();
    map[QStringLiteral("presentCount")] = present;
    map[QStringLiteral("lateCount")] = late;
    map[QStringLiteral("absentCount")] = absent;
    map[QStringLiteral("excusedCount")] = excused;
    map[QStringLiteral("avgScore")] = scoreCnt > 0 ? std::round((scoreSum / scoreCnt) * 10.0) / 10.0 : 0.0;
    map[QStringLiteral("currentStreak")] = streak;
    map[QStringLiteral("myGroupsCount")] = m_scheduleManager.groupsForStudent(m_currentUserId, m_groups).size();
    map[QStringLiteral("rateProgress")] = s1.calculateProgress(recs);
    map[QStringLiteral("weightedProgress")] = s2.calculateProgress(recs);
    map[QStringLiteral("streakProgress")] = s3.calculateProgress(recs);
    return map;
}

// ======================== Auth ========================

bool AppController::login(const QString &login, const QString &password) {
    const QString cleanLogin = login.trimmed();
    for (const User &u : m_users) {
        if (u.login().compare(cleanLogin, Qt::CaseInsensitive) == 0 && u.password() == password) {
            m_currentUserId = u.id();
            m_settings.lastLogin = u.login();
            saveToDisk();

            // Сбрасываем пользовательские фильтры при входе
            m_groupDirFilter = QStringLiteral("Все");
            m_groupTrainerFilter = -1;
            m_groupSearch.clear();
            m_attQuery.clear();
            m_attGroupId = -1;
            m_attDate.clear();
            m_attDir = QStringLiteral("Все");
            m_attTrainerId = -1;

            applyRoleScopedFilters();
            emit authChanged();
            emit dataChanged();
            emit reportsChanged();
            emit notification(QStringLiteral("Вход выполнен"),
                              QStringLiteral("Добро пожаловать, %1 (%2)!").arg(u.fullName(), u.roleDisplay()),
                              false);
            return true;
        }
    }
    emit notification(QStringLiteral("Ошибка авторизации"),
                      QStringLiteral("Неверный логин или пароль. Проверьте введённые данные."),
                      true);
    return false;
}

void AppController::logout() {
    m_currentUserId = -1;
    emit authChanged();
}

QString AppController::todayDateString() const {
    return QDate::currentDate().toString(QStringLiteral("yyyy-MM-dd"));
}

// ======================== Admin: Groups ========================

QVariantMap AppController::saveGroup(int groupId,
                                     const QString &name,
                                     const QString &direction,
                                     int trainerId,
                                     const QStringList &days,
                                     const QString &timeStart,
                                     const QString &timeEnd,
                                     const QString &hall) {
    QVariantMap res;
    if (currentUserRole() != UserRole::Admin) {
        res[QStringLiteral("ok")] = false;
        res[QStringLiteral("message")] = QStringLiteral("Недостаточно прав: редактирование групп доступно только администратору.");
        return res;
    }

    const QString cleanName = name.trimmed();
    if (cleanName.isEmpty()) {
        res[QStringLiteral("ok")] = false;
        res[QStringLiteral("message")] = QStringLiteral("Укажите название группы.");
        return res;
    }

    QList<int> existingStudents;
    if (groupId > 0) {
        for (const Group &g : m_groups) {
            if (g.id() == groupId) {
                existingStudents = g.studentIds();
                break;
            }
        }
    }

    Group candidate(groupId > 0 ? groupId : nextGroupId(),
                    cleanName,
                    direction.trimmed().isEmpty() ? QStringLiteral("Футбол") : direction.trimmed(),
                    trainerId,
                    days,
                    timeStart.trimmed(),
                    timeEnd.trimmed(),
                    hall.trimmed(),
                    existingStudents);

    // Проверка конфликтов расписания через ScheduleManager
    ConflictCheckResult check = m_scheduleManager.checkConflict(candidate, m_groups, m_trainers, groupId);
    if (check.hasConflict) {
        res[QStringLiteral("ok")] = false;
        res[QStringLiteral("message")] = check.message;
        emit notification(QStringLiteral("Конфликт расписания"), check.message, true);
        return res;
    }

    if (groupId > 0) {
        for (Group &g : m_groups) {
            if (g.id() == groupId) {
                g = candidate;
                break;
            }
        }
    } else {
        m_groups.append(candidate);
    }

    saveToDisk();
    applyRoleScopedFilters();
    emit dataChanged();
    emit reportsChanged();
    emit notification(groupId > 0 ? QStringLiteral("Группа обновлена") : QStringLiteral("Группа создана"),
                      QStringLiteral("«%1» (%2) успешно сохранена без конфликтов.").arg(candidate.name(), candidate.scheduleSummary()),
                      false);

    res[QStringLiteral("ok")] = true;
    res[QStringLiteral("message")] = QStringLiteral("Сохранено");
    return res;
}

bool AppController::deleteGroup(int groupId) {
    if (currentUserRole() != UserRole::Admin) return false;
    for (int i = 0; i < m_groups.size(); ++i) {
        if (m_groups[i].id() == groupId) {
            const QString removedName = m_groups[i].name();
            m_groups.removeAt(i);
            m_attendance.removeIf([groupId](const Attendance &a) { return a.groupId() == groupId; });
            recalculateAllStudentProgress();
            saveToDisk();
            applyRoleScopedFilters();
            emit dataChanged();
            emit reportsChanged();
            emit notification(QStringLiteral("Группа удалена"),
                              QStringLiteral("Группа «%1» удалена из расписания.").arg(removedName),
                              false);
            return true;
        }
    }
    return false;
}

bool AppController::toggleStudentInGroup(int groupId, int studentId) {
    if (currentUserRole() != UserRole::Admin) return false;
    for (Group &g : m_groups) {
        if (g.id() == groupId) {
            if (g.hasStudent(studentId)) {
                g.removeStudentId(studentId);
            } else {
                g.addStudentId(studentId);
            }
            saveToDisk();
            applyRoleScopedFilters();
            emit dataChanged();
            emit reportsChanged();
            return true;
        }
    }
    return false;
}

bool AppController::isStudentInGroup(int groupId, int studentId) const {
    for (const Group &g : m_groups) {
        if (g.id() == groupId) return g.hasStudent(studentId);
    }
    return false;
}

// ======================== Admin: Trainers & Students ========================

QVariantMap AppController::addTrainer(const QString &login,
                                      const QString &password,
                                      const QString &fullName,
                                      const QString &direction,
                                      int experienceYears,
                                      const QString &qualification,
                                      const QString &phone) {
    QVariantMap res;
    if (currentUserRole() != UserRole::Admin) {
        res[QStringLiteral("ok")] = false;
        res[QStringLiteral("message")] = QStringLiteral("Доступно только администратору.");
        return res;
    }

    const QString cleanLogin = login.trimmed();
    const QString cleanName = fullName.trimmed();
    if (cleanLogin.isEmpty() || password.isEmpty() || cleanName.isEmpty()) {
        res[QStringLiteral("ok")] = false;
        res[QStringLiteral("message")] = QStringLiteral("Заполните ФИО, логин и пароль тренера.");
        return res;
    }
    for (const User &u : m_users) {
        if (u.login().compare(cleanLogin, Qt::CaseInsensitive) == 0) {
            res[QStringLiteral("ok")] = false;
            res[QStringLiteral("message")] = QStringLiteral("Пользователь с таким логином уже существует.");
            return res;
        }
    }

    int uid = nextUserId();
    int tid = nextTrainerId();
    QString dir = direction.trimmed().isEmpty() ? QStringLiteral("Футбол") : direction.trimmed();
    QString qual = qualification.trimmed().isEmpty() ? QStringLiteral("Тренер I категории") : qualification.trimmed();

    m_users.append(User(uid, cleanLogin, password, cleanName, UserRole::Trainer, dir, 25, phone.trimmed()));
    m_trainers.append(Trainer(tid, uid, cleanName, dir, std::max(0, experienceYears), qual));

    saveToDisk();
    m_trainerModel.refresh();
    emit dataChanged();
    emit reportsChanged();
    emit notification(QStringLiteral("Тренер добавлен"),
                      QStringLiteral("Тренер %1 (%2) добавлен в систему.").arg(cleanName, dir),
                      false);

    res[QStringLiteral("ok")] = true;
    res[QStringLiteral("message")] = QStringLiteral("Тренер добавлен");
    return res;
}

bool AppController::deleteTrainer(int userId) {
    if (currentUserRole() != UserRole::Admin) return false;

    int removedTrainerId = -1;
    for (int i = 0; i < m_trainers.size(); ++i) {
        if (m_trainers[i].userId() == userId) {
            removedTrainerId = m_trainers[i].id();
            m_trainers.removeAt(i);
            break;
        }
    }
    if (removedTrainerId > 0) {
        for (Group &g : m_groups) {
            if (g.trainerId() == removedTrainerId) g.setTrainerId(0);
        }
    }

    for (int i = 0; i < m_users.size(); ++i) {
        if (m_users[i].id() == userId && m_users[i].role() == UserRole::Trainer) {
            QString name = m_users[i].fullName();
            m_users.removeAt(i);
            saveToDisk();
            applyRoleScopedFilters();
            m_trainerModel.refresh();
            emit dataChanged();
            emit reportsChanged();
            emit notification(QStringLiteral("Тренер удалён"),
                              QStringLiteral("Профиль тренера %1 удалён.").arg(name),
                              false);
            return true;
        }
    }
    return false;
}

QVariantMap AppController::addStudent(const QString &login,
                                      const QString &password,
                                      const QString &fullName,
                                      const QString &direction,
                                      int age,
                                      const QString &phone) {
    QVariantMap res;
    if (currentUserRole() != UserRole::Admin) {
        res[QStringLiteral("ok")] = false;
        res[QStringLiteral("message")] = QStringLiteral("Доступно только администратору.");
        return res;
    }

    const QString cleanLogin = login.trimmed();
    const QString cleanName = fullName.trimmed();
    if (cleanLogin.isEmpty() || password.isEmpty() || cleanName.isEmpty()) {
        res[QStringLiteral("ok")] = false;
        res[QStringLiteral("message")] = QStringLiteral("Заполните ФИО, логин и пароль ученика.");
        return res;
    }
    for (const User &u : m_users) {
        if (u.login().compare(cleanLogin, Qt::CaseInsensitive) == 0) {
            res[QStringLiteral("ok")] = false;
            res[QStringLiteral("message")] = QStringLiteral("Пользователь с таким логином уже существует.");
            return res;
        }
    }

    int uid = nextUserId();
    QString dir = direction.trimmed().isEmpty() ? QStringLiteral("Футбол") : direction.trimmed();
    User s(uid, cleanLogin, password, cleanName, UserRole::Student, dir, std::clamp(age, 5, 60), phone.trimmed());
    s.setStatusLabel(QStringLiteral("Новый ученик"));
    s.setProgressPercent(0.0);
    m_users.append(s);

    saveToDisk();
    m_studentModel.refresh();
    emit dataChanged();
    emit reportsChanged();
    emit notification(QStringLiteral("Ученик добавлен"),
                      QStringLiteral("Ученик %1 (%2) зарегистрирован.").arg(cleanName, dir),
                      false);

    res[QStringLiteral("ok")] = true;
    res[QStringLiteral("message")] = QStringLiteral("Ученик добавлен");
    return res;
}

bool AppController::deleteStudent(int userId) {
    if (currentUserRole() != UserRole::Admin) return false;
    for (int i = 0; i < m_users.size(); ++i) {
        if (m_users[i].id() == userId && m_users[i].role() == UserRole::Student) {
            QString name = m_users[i].fullName();
            m_users.removeAt(i);
            for (Group &g : m_groups) g.removeStudentId(userId);
            m_attendance.removeIf([userId](const Attendance &a) { return a.studentId() == userId; });

            saveToDisk();
            applyRoleScopedFilters();
            m_studentModel.refresh();
            emit dataChanged();
            emit reportsChanged();
            emit notification(QStringLiteral("Ученик удалён"),
                              QStringLiteral("Ученик %1 удалён из системы и всех групп.").arg(name),
                              false);
            return true;
        }
    }
    return false;
}

// ======================== Trainer: Attendance & Observer ========================

QVariantList AppController::attendanceSheetForGroup(int groupId, const QString &date) const {
    QVariantList rows;
    const Group *targetGroup = nullptr;
    for (const Group &g : m_groups) {
        if (g.id() == groupId) {
            targetGroup = &g;
            break;
        }
    }
    if (!targetGroup) return rows;

    const QString cleanDate = date.trimmed();
    for (int sid : targetGroup->studentIds()) {
        const User *u = findUser(sid);
        if (!u) continue;

        QString status = AttendanceStatus::Present;
        int score = 4;
        QString note;
        bool alreadyMarked = false;

        for (const Attendance &a : m_attendance) {
            if (a.groupId() == groupId && a.studentId() == sid && a.date() == cleanDate) {
                status = a.status();
                score = a.skillScore();
                note = a.note();
                alreadyMarked = true;
                break;
            }
        }

        QVariantMap row;
        row[QStringLiteral("studentId")] = u->id();
        row[QStringLiteral("fullName")] = u->fullName();
        row[QStringLiteral("statusLabel")] = u->statusLabel();
        row[QStringLiteral("progressPercent")] = u->progressPercent();
        row[QStringLiteral("attendanceStatus")] = status;
        row[QStringLiteral("skillScore")] = score;
        row[QStringLiteral("note")] = note;
        row[QStringLiteral("alreadyMarked")] = alreadyMarked;
        rows.append(row);
    }
    return rows;
}

bool AppController::markAttendance(int groupId,
                                   int studentId,
                                   const QString &date,
                                   const QString &status,
                                   int skillScore,
                                   const QString &note) {
    if (currentUserRole() != UserRole::Trainer && currentUserRole() != UserRole::Admin) {
        return false;
    }
    const QString cleanDate = date.trimmed();
    if (groupId <= 0 || studentId <= 0 || cleanDate.isEmpty()) return false;

    int score = std::clamp(skillScore, 1, 5);
    Attendance savedRecord;
    bool updated = false;

    for (Attendance &a : m_attendance) {
        if (a.groupId() == groupId && a.studentId() == studentId && a.date() == cleanDate) {
            a.setStatus(status);
            a.setSkillScore(score);
            a.setNote(note.trimmed());
            savedRecord = a;
            updated = true;
            break;
        }
    }

    if (!updated) {
        savedRecord = Attendance(nextAttendanceId(), groupId, studentId, cleanDate, status, score, note.trimmed());
        m_attendance.append(savedRecord);
    }

    // Уведомляем всех наблюдателей (паттерн Observer) -> обновляется статус ученика и журнал событий!
    m_attendanceSubject.notify(studentId, savedRecord, recordsForStudent(studentId));

    saveToDisk();
    m_attendanceModel.refresh();
    m_studentModel.refresh();
    emit dataChanged();
    emit reportsChanged();
    return true;
}

// ======================== Filtering & Search ========================

void AppController::filterGroups(const QString &direction, int trainerId, const QString &searchText) {
    m_groupDirFilter = direction;
    m_groupTrainerFilter = trainerId;
    m_groupSearch = searchText;
    applyRoleScopedFilters();
}

void AppController::filterAttendance(const QString &studentQuery,
                                     int groupId,
                                     const QString &dateFilter,
                                     const QString &directionFilter,
                                     int trainerIdFilter) {
    m_attQuery = studentQuery;
    m_attGroupId = groupId;
    m_attDate = dateFilter;
    m_attDir = directionFilter;
    m_attTrainerId = trainerIdFilter;
    applyRoleScopedFilters();
}

void AppController::filterStudents(const QString &directionFilter, const QString &searchText) {
    m_studentModel.setFilters(UserRole::Student, directionFilter, searchText);
}

void AppController::filterTrainers(const QString &directionFilter, const QString &searchText) {
    m_trainerModel.setFilters(UserRole::Trainer, directionFilter, searchText);
}

void AppController::applyRoleScopedFilters() {
    const QString role = currentUserRole();
    int onlyStudent = (role == UserRole::Student) ? m_currentUserId : -1;
    int onlyTrainer = (role == UserRole::Trainer) ? currentTrainerId() : -1;

    m_groupModel.setFilters(m_groupDirFilter,
                            onlyTrainer > 0 ? onlyTrainer : m_groupTrainerFilter,
                            m_groupSearch,
                            onlyStudent,
                            onlyTrainer);

    m_attendanceModel.setFilters(m_attQuery,
                                 m_attGroupId,
                                 m_attDate,
                                 m_attDir,
                                 onlyTrainer > 0 ? onlyTrainer : m_attTrainerId,
                                 onlyStudent);
}

// ======================== Strategy ========================

void AppController::setProgressStrategy(const QString &strategyId) {
    m_progressCalculator.setStrategyById(strategyId);
    m_settings.progressStrategyId = progressStrategyId();
    recalculateAllStudentProgress();
    saveToDisk();

    m_studentModel.refresh();
    emit strategyChanged();
    emit dataChanged();
    emit reportsChanged();
    emit notification(QStringLiteral("Стратегия расчёта изменена"),
                      QStringLiteral("Применён алгоритм: «%1».").arg(progressStrategyName()),
                      false);
}

// ======================== Import / Export ========================

QString AppController::normalizeFilePath(const QString &urlOrPath) {
    QUrl url(urlOrPath);
    if (url.isLocalFile()) return url.toLocalFile();
    return urlOrPath;
}

bool AppController::exportData(const QString &fileUrlOrPath) {
    QString path = normalizeFilePath(fileUrlOrPath);
    if (path.isEmpty()) return false;
    if (!path.endsWith(QStringLiteral(".json"), Qt::CaseInsensitive)) {
        path += QStringLiteral(".json");
    }

    QString err;
    if (m_storageManager.exportScheduleAndAttendance(path, m_groups, m_trainers, m_users, m_attendance, err)) {
        emit notification(QStringLiteral("Экспорт выполнен"),
                          QStringLiteral("Расписание и посещаемость сохранены в:\n%1").arg(path),
                          false);
        return true;
    }
    emit notification(QStringLiteral("Ошибка экспорта"), err, true);
    return false;
}

bool AppController::importData(const QString &fileUrlOrPath) {
    QString path = normalizeFilePath(fileUrlOrPath);
    if (path.isEmpty()) return false;

    int gCnt = 0, aCnt = 0;
    QString err;
    if (m_storageManager.importScheduleAndAttendance(path, m_groups, m_attendance, gCnt, aCnt, err)) {
        recalculateAllStudentProgress();
        saveToDisk();
        applyRoleScopedFilters();
        m_studentModel.refresh();
        emit dataChanged();
        emit reportsChanged();
        emit notification(QStringLiteral("Импорт завершён"),
                          QStringLiteral("Загружено групп: %1, записей посещаемости: %2.").arg(gCnt).arg(aCnt),
                          false);
        return true;
    }
    emit notification(QStringLiteral("Ошибка импорта"), err, true);
    return false;
}

void AppController::resetDemoData() {
    m_storageManager.createDemoData(m_users, m_trainers, m_groups, m_attendance);
    m_logObserver.clear();
    recalculateAllStudentProgress();
    saveToDisk();
    applyRoleScopedFilters();
    m_studentModel.refresh();
    m_trainerModel.refresh();
    emit dataChanged();
    emit reportsChanged();
    emit notification(QStringLiteral("Демо-данные восстановлены"),
                      QStringLiteral("База данных сброшена к исходному демонстрационному набору."),
                      false);
}

// ======================== Helpers ========================

int AppController::nextUserId() const {
    int maxId = 0;
    for (const User &u : m_users) maxId = std::max(maxId, u.id());
    return maxId + 1;
}

int AppController::nextTrainerId() const {
    int maxId = 0;
    for (const Trainer &t : m_trainers) maxId = std::max(maxId, t.id());
    return maxId + 1;
}

int AppController::nextGroupId() const {
    int maxId = 0;
    for (const Group &g : m_groups) maxId = std::max(maxId, g.id());
    return maxId + 1;
}

int AppController::nextAttendanceId() const {
    int maxId = 0;
    for (const Attendance &a : m_attendance) maxId = std::max(maxId, a.id());
    return maxId + 1;
}

QList<Attendance> AppController::recordsForStudent(int studentId) const {
    QList<Attendance> list;
    for (const Attendance &a : m_attendance) {
        if (a.studentId() == studentId) list.append(a);
    }
    return list;
}

void AppController::recalculateAllStudentProgress() {
    for (User &u : m_users) {
        if (u.role() != UserRole::Student) continue;
        QList<Attendance> recs = recordsForStudent(u.id());
        double progress = m_progressCalculator.calculate(recs);
        QString status = StudentStatusObserver::deriveStatusLabel(progress, recs);
        u.setProgressPercent(progress);
        u.setStatusLabel(status);
    }
}

void AppController::saveToDisk() {
    QString err;
    m_storageManager.saveAll(m_dataFilePath, m_users, m_trainers, m_groups, m_attendance, m_settings, err);
}
