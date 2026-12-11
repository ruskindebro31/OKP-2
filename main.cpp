#include <QApplication>
#include <QColor>
#include <QDebug>
#include <QPalette>
#include <QStyleFactory>
#include <QStringList>
#include <QTimer>

#include "mainwindow.h"

namespace {

QPalette lightPalette()
{
    QPalette palette;
    palette.setColor(QPalette::Window, QColor(245, 245, 245));
    palette.setColor(QPalette::WindowText, Qt::black);
    palette.setColor(QPalette::Base, Qt::white);
    palette.setColor(QPalette::AlternateBase, QColor(245, 245, 245));
    palette.setColor(QPalette::Text, Qt::black);
    palette.setColor(QPalette::Button, QColor(240, 240, 240));
    palette.setColor(QPalette::ButtonText, Qt::black);
    palette.setColor(QPalette::Highlight, QColor(0, 120, 215));
    palette.setColor(QPalette::HighlightedText, Qt::white);
    palette.setColor(QPalette::ToolTipBase, Qt::white);
    palette.setColor(QPalette::ToolTipText, Qt::black);
    return palette;
}

// Автоматический прогон демонстраций для проверки и записи консольной сессии.
void scheduleAutoDemo(MainWindow& window)
{
    QTimer::singleShot(0, &window, [&window]() {
        window.addDynamicLabel();
        window.moveMovableWidget();
        window.addDynamicLabel();
        window.moveMovableWidget();
        window.deletePanel();

        QTimer::singleShot(100, &window, [&window]() {
            window.restorePanel();
            window.demoDetaching();

            QTimer::singleShot(100, &window, [&window]() {
                window.demoDanglingPointer();
                window.dumpTree();

                QTimer::singleShot(100, &window, []() {
                    QCoreApplication::quit();
                });
            });
        });
    });
}

}

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("ObjectTreeDemo"));
    QApplication::setStyle(QStyleFactory::create(QStringLiteral("Fusion")));
    QApplication::setPalette(lightPalette());

    MainWindow window;
    window.show();

    const QStringList args = QCoreApplication::arguments();

    if (args.contains(QStringLiteral("--auto-demo")))
        scheduleAutoDemo(window);

    // Режим для получения скриншотов: --screenshot <файл> [--state initial|moved|deleted].
    const int screenshotIndex = args.indexOf(QStringLiteral("--screenshot"));
    if (screenshotIndex != -1 && screenshotIndex + 1 < args.size()) {
        const QString path = args.at(screenshotIndex + 1);

        QString state = QStringLiteral("initial");
        const int stateIndex = args.indexOf(QStringLiteral("--state"));
        if (stateIndex != -1 && stateIndex + 1 < args.size())
            state = args.at(stateIndex + 1);

        QTimer::singleShot(300, &window, [&window, path, state]() {
            if (state == QStringLiteral("moved"))
                window.moveMovableWidget();
            else if (state == QStringLiteral("deleted"))
                window.deletePanel();

            QTimer::singleShot(200, &window, [&window, path]() {
                const bool saved = window.grab().save(path);
                qInfo() << "Screenshot" << path << (saved ? "saved" : "failed");
                QCoreApplication::quit();
            });
        });
    }

    return app.exec();
}
