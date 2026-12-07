#include "../headers/Patterns.h"
#include <algorithm>
#include <cmath>

// ======================== Strategy implementations ========================

double AttendanceRateStrategy::calculateProgress(const QList<Attendance> &records) const {
    if (records.isEmpty()) return 0.0;

    double earned = 0.0;
    int counted = 0;
    for (const Attendance &r : records) {
        if (r.status() == AttendanceStatus::Excused) {
            continue;
        }
        ++counted;
        if (r.status() == AttendanceStatus::Present) {
            earned += 1.0;
        } else if (r.status() == AttendanceStatus::Late) {
            earned += 0.7;
        }
    }
    if (counted == 0) return 100.0;
    return std::round((earned / counted) * 1000.0) / 10.0;
}

double WeightedScoreStrategy::calculateProgress(const QList<Attendance> &records) const {
    if (records.isEmpty()) return 0.0;

    AttendanceRateStrategy rateStrategy;
    double attendancePart = rateStrategy.calculateProgress(records);

    double scoreSum = 0.0;
    int scoreCount = 0;
    for (const Attendance &r : records) {
        if (r.status() == AttendanceStatus::Present || r.status() == AttendanceStatus::Late) {
            scoreSum += std::clamp(r.skillScore(), 1, 5);
            ++scoreCount;
        }
    }
    double skillPart = (scoreCount > 0) ? ((scoreSum / scoreCount) / 5.0 * 100.0) : 0.0;
    double combined = 0.5 * attendancePart + 0.5 * skillPart;
    return std::round(combined * 10.0) / 10.0;
}

double StreakBonusStrategy::calculateProgress(const QList<Attendance> &records) const {
    if (records.isEmpty()) return 0.0;

    AttendanceRateStrategy rateStrategy;
    double base = rateStrategy.calculateProgress(records);

    // Сортируем копию по дате для подсчёта текущей серии посещений
    QList<Attendance> sorted = records;
    std::sort(sorted.begin(), sorted.end(), [](const Attendance &a, const Attendance &b) {
        return a.date() < b.date();
    });

    int currentStreak = 0;
    for (const Attendance &r : sorted) {
        if (r.status() == AttendanceStatus::Present || r.status() == AttendanceStatus::Late) {
            ++currentStreak;
        } else if (r.status() == AttendanceStatus::Absent) {
            currentStreak = 0;
        }
    }

    double bonus = std::min(15.0, currentStreak * 3.0);
    double total = std::min(100.0, base * 0.85 + bonus);
    return std::round(total * 10.0) / 10.0;
}

// ======================== ProgressCalculator ========================

ProgressCalculator::ProgressCalculator()
    : m_strategy(std::make_unique<AttendanceRateStrategy>()) {}

void ProgressCalculator::setStrategyById(const QString &strategyId) {
    if (strategyId == QStringLiteral("weighted_score")) {
        m_strategy = std::make_unique<WeightedScoreStrategy>();
    } else if (strategyId == QStringLiteral("streak_bonus")) {
        m_strategy = std::make_unique<StreakBonusStrategy>();
    } else {
        m_strategy = std::make_unique<AttendanceRateStrategy>();
    }
}

double ProgressCalculator::calculate(const QList<Attendance> &records) const {
    return m_strategy ? m_strategy->calculateProgress(records) : 0.0;
}

QStringList ProgressCalculator::availableStrategyIds() {
    return {
        QStringLiteral("attendance_rate"),
        QStringLiteral("weighted_score"),
        QStringLiteral("streak_bonus")
    };
}

QString ProgressCalculator::strategyName(const QString &strategyId) {
    if (strategyId == QStringLiteral("weighted_score")) return WeightedScoreStrategy().name();
    if (strategyId == QStringLiteral("streak_bonus"))   return StreakBonusStrategy().name();
    return AttendanceRateStrategy().name();
}

QString ProgressCalculator::strategyDescription(const QString &strategyId) {
    if (strategyId == QStringLiteral("weighted_score")) return WeightedScoreStrategy().description();
    if (strategyId == QStringLiteral("streak_bonus"))   return StreakBonusStrategy().description();
    return AttendanceRateStrategy().description();
}

// ======================== Observer implementations ========================

void AttendanceSubject::attach(IAttendanceObserver *observer) {
    if (observer && !m_observers.contains(observer)) {
        m_observers.append(observer);
    }
}

void AttendanceSubject::detach(IAttendanceObserver *observer) {
    m_observers.removeAll(observer);
}

void AttendanceSubject::notify(int studentId,
                               const Attendance &latestRecord,
                               const QList<Attendance> &studentRecords) {
    for (IAttendanceObserver *obs : m_observers) {
        if (obs) {
            obs->onAttendanceUpdated(studentId, latestRecord, studentRecords);
        }
    }
}

StudentStatusObserver::StudentStatusObserver(ProgressCalculator *calculator, StatusCallback callback)
    : m_calculator(calculator), m_callback(std::move(callback)) {}

QString StudentStatusObserver::deriveStatusLabel(double progressPercent, const QList<Attendance> &records) {
    if (records.isEmpty()) return QStringLiteral("Новый ученик");

    // Проверяем последние 2 занятия на пропуски подряд
    QList<Attendance> sorted = records;
    std::sort(sorted.begin(), sorted.end(), [](const Attendance &a, const Attendance &b) {
        return a.date() < b.date();
    });
    int trailingAbsences = 0;
    for (int i = sorted.size() - 1; i >= 0; --i) {
        if (sorted[i].status() == AttendanceStatus::Absent) {
            ++trailingAbsences;
        } else {
            break;
        }
    }

    if (trailingAbsences >= 2 || progressPercent < 50.0) {
        return QStringLiteral("Риск отчисления");
    }
    if (progressPercent >= 85.0) {
        return QStringLiteral("Лидер группы");
    }
    if (progressPercent >= 70.0) {
        return QStringLiteral("Стабильный прогресс");
    }
    return QStringLiteral("Требует внимания");
}

void StudentStatusObserver::onAttendanceUpdated(int studentId,
                                                const Attendance &latestRecord,
                                                const QList<Attendance> &studentRecords) {
    double progress = m_calculator ? m_calculator->calculate(studentRecords) : 0.0;
    QString status = deriveStatusLabel(progress, studentRecords);
    QString note = QStringLiteral("Статус обновлён (%1): %2 — %3%")
        .arg(AttendanceStatus::toDisplayString(latestRecord.status()), status)
        .arg(progress, 0, 'f', 1);

    if (m_callback) {
        m_callback(studentId, status, progress, note);
    }
}

void ActivityLogObserver::onAttendanceUpdated(int studentId,
                                              const Attendance &latestRecord,
                                              const QList<Attendance> &studentRecords) {
    QString entry = QStringLiteral("[%1] Ученик #%2: %3 (оценка: %4, всего записей: %5)")
        .arg(latestRecord.date())
        .arg(studentId)
        .arg(AttendanceStatus::toDisplayString(latestRecord.status()))
        .arg(latestRecord.skillScore())
        .arg(studentRecords.size());

    m_logs.prepend(entry);
    if (m_logs.size() > 30) {
        m_logs.removeLast();
    }
}
