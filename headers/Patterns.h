#ifndef PATTERNS_H
#define PATTERNS_H

#include "Entities.h"
#include <QList>
#include <QString>
#include <functional>
#include <memory>

// ============================================================================
// ПАТТЕРН STRATEGY: выбор способа расчёта прогресса ученика
// ============================================================================

class IProgressStrategy {
public:
    virtual ~IProgressStrategy() = default;
    virtual QString id() const = 0;
    virtual QString name() const = 0;
    virtual QString description() const = 0;
    virtual double calculateProgress(const QList<Attendance> &records) const = 0;
};

// Стратегия 1: классический расчёт по доле посещённых занятий
class AttendanceRateStrategy : public IProgressStrategy {
public:
    QString id() const override { return QStringLiteral("attendance_rate"); }
    QString name() const override { return QStringLiteral("По доле посещений"); }
    QString description() const override {
        return QStringLiteral("Присутствие = 100%, опоздание = 70%, пропуск = 0%, уваж. причина не штрафуется.");
    }
    double calculateProgress(const QList<Attendance> &records) const override;
};

// Стратегия 2: комплексный расчёт (посещаемость + оценки навыков за занятия)
class WeightedScoreStrategy : public IProgressStrategy {
public:
    QString id() const override { return QStringLiteral("weighted_score"); }
    QString name() const override { return QStringLiteral("Комплексный (посещения + оценки)"); }
    QString description() const override {
        return QStringLiteral("50% веса — регулярность посещений, 50% — средняя оценка навыков тренером (1–5).");
    }
    double calculateProgress(const QList<Attendance> &records) const override;
};

// Стратегия 3: расчёт с бонусом за непрерывную серию (стрик) посещений
class StreakBonusStrategy : public IProgressStrategy {
public:
    QString id() const override { return QStringLiteral("streak_bonus"); }
    QString name() const override { return QStringLiteral("С бонусом за серию занятий"); }
    QString description() const override {
        return QStringLiteral("Базовая посещаемость + до 15% бонуса за непрерывную серию посещений без пропусков.");
    }
    double calculateProgress(const QList<Attendance> &records) const override;
};

// Контекст паттерна Strategy
class ProgressCalculator {
public:
    ProgressCalculator();
    void setStrategyById(const QString &strategyId);
    const IProgressStrategy *currentStrategy() const { return m_strategy.get(); }
    double calculate(const QList<Attendance> &records) const;

    static QStringList availableStrategyIds();
    static QString strategyName(const QString &strategyId);
    static QString strategyDescription(const QString &strategyId);

private:
    std::unique_ptr<IProgressStrategy> m_strategy;
};

// ============================================================================
// ПАТТЕРН OBSERVER: автоматическое обновление статуса ученика при отметке посещения
// ============================================================================

class IAttendanceObserver {
public:
    virtual ~IAttendanceObserver() = default;
    virtual void onAttendanceUpdated(int studentId,
                                     const Attendance &latestRecord,
                                     const QList<Attendance> &studentRecords) = 0;
};

// Субъект наблюдения (источник событий об отметке посещаемости)
class AttendanceSubject {
public:
    void attach(IAttendanceObserver *observer);
    void detach(IAttendanceObserver *observer);
    void notify(int studentId,
                const Attendance &latestRecord,
                const QList<Attendance> &studentRecords);

private:
    QList<IAttendanceObserver *> m_observers;
};

// Конкретный наблюдатель 1: обновляет статус и процент прогресса ученика
class StudentStatusObserver : public IAttendanceObserver {
public:
    using StatusCallback = std::function<void(int studentId,
                                              const QString &newStatus,
                                              double newProgress,
                                              const QString &notificationText)>;

    StudentStatusObserver(ProgressCalculator *calculator, StatusCallback callback);

    void onAttendanceUpdated(int studentId,
                             const Attendance &latestRecord,
                             const QList<Attendance> &studentRecords) override;

    static QString deriveStatusLabel(double progressPercent, const QList<Attendance> &records);

private:
    ProgressCalculator *m_calculator = nullptr;
    StatusCallback m_callback;
};

// Конкретный наблюдатель 2: ведёт журнал последних событий посещаемости
class ActivityLogObserver : public IAttendanceObserver {
public:
    void onAttendanceUpdated(int studentId,
                             const Attendance &latestRecord,
                             const QList<Attendance> &studentRecords) override;

    QStringList recentLogs() const { return m_logs; }
    void clear() { m_logs.clear(); }

private:
    QStringList m_logs;
};

#endif // PATTERNS_H
