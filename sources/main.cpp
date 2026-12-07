#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>
#include <QPalette>
#include <QColor>
#include <QStyleHints>

#include "../headers/AppController.h"

static void applyLightPalette(QGuiApplication &app) {
    app.styleHints()->setColorScheme(Qt::ColorScheme::Light);

    QPalette p;
    p.setColor(QPalette::Window, QColor("#F1F5F9"));
    p.setColor(QPalette::WindowText, QColor("#0F172A"));
    p.setColor(QPalette::Base, QColor("#FFFFFF"));
    p.setColor(QPalette::AlternateBase, QColor("#F8FAFC"));
    p.setColor(QPalette::Text, QColor("#0F172A"));
    p.setColor(QPalette::PlaceholderText, QColor("#94A3B8"));
    p.setColor(QPalette::Button, QColor("#FFFFFF"));
    p.setColor(QPalette::ButtonText, QColor("#0F172A"));
    p.setColor(QPalette::Highlight, QColor("#1D4ED8"));
    p.setColor(QPalette::HighlightedText, QColor("#FFFFFF"));
    p.setColor(QPalette::Mid, QColor("#CBD5E1"));
    p.setColor(QPalette::Dark, QColor("#94A3B8"));
    p.setColor(QPalette::Light, QColor("#FFFFFF"));
    app.setPalette(p);
}

int main(int argc, char *argv[]) {
    QGuiApplication app(argc, argv);
    app.setOrganizationName(QStringLiteral("SibSUTI_IP415"));
    app.setApplicationName(QStringLiteral("SportSchool"));

    QQuickStyle::setStyle(QStringLiteral("Fusion"));
    applyLightPalette(app);

    AppController controller;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("appController"), &controller);

    const QUrl url(QStringLiteral("qrc:/qml/main.qml"));
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreated,
        &app,
        [url](QObject *obj, const QUrl &objUrl) {
            if (!obj && url == objUrl) {
                QCoreApplication::exit(-1);
            }
        },
        Qt::QueuedConnection);

    engine.load(url);
    return app.exec();
}
