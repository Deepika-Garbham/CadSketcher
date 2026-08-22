#include "ui/MainWindow.h"
#include <QApplication>
#include <QPalette>
#include <QFont>

static void applyDarkTheme(QApplication& app) {
    QPalette p;
    p.setColor(QPalette::Window,          QColor(40, 40, 45));
    p.setColor(QPalette::WindowText,      QColor(210, 210, 215));
    p.setColor(QPalette::Base,            QColor(25, 25, 28));
    p.setColor(QPalette::AlternateBase,   QColor(35, 35, 40));
    p.setColor(QPalette::ToolTipBase,     QColor(50, 50, 55));
    p.setColor(QPalette::ToolTipText,     QColor(210, 210, 215));
    p.setColor(QPalette::Text,            QColor(210, 210, 215));
    p.setColor(QPalette::Button,          QColor(50, 52, 58));
    p.setColor(QPalette::ButtonText,      QColor(210, 210, 215));
    p.setColor(QPalette::BrightText,      Qt::red);
    p.setColor(QPalette::Highlight,       QColor(42, 96, 144));
    p.setColor(QPalette::HighlightedText, QColor(240, 240, 245));
    p.setColor(QPalette::Disabled, QPalette::Text,       QColor(100, 100, 105));
    p.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(100, 100, 105));
    app.setPalette(p);
    app.setStyle(QStringLiteral("Fusion"));
}

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("CAD Sketcher"));
    app.setApplicationVersion(QStringLiteral("1.0.0"));
    app.setOrganizationName(QStringLiteral("CADSketcher"));

    applyDarkTheme(app);

    QFont font = app.font();
    font.setPixelSize(13);
    app.setFont(font);

    cad::MainWindow window;
    window.show();

    return app.exec();
}
