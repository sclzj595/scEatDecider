#include <QApplication>
#include <QScreen>
#include "MainWindow.h"
#include "soul/logging/logger.h"
#include "soul/ui/theme.h"

int main(int argc, char* argv[]) {
    sc::Logger::instance().init();
    sc::Logger::instance().setLogLevel(sc::LogLevel::Info);
    sc::Logger::instance().info("EatDecider application started");
    
    QApplication app(argc, argv);
    
    sc::Theme::instance().init();
    sc::Theme::instance().setMode(sc::ThemeMode::Dark);
    sc::Theme::instance().applyToApp();
    
    eatdecider::MainWindow window;
    
    QRect screenRect = QGuiApplication::primaryScreen()->geometry();
    int x = (screenRect.width() - window.width()) / 2;
    int y = (screenRect.height() - window.height()) / 2;
    window.move(x, y);
    
    window.setWindowState(Qt::WindowNoState);
    window.show();
    window.raise();
    window.activateWindow();
    
    sc::Logger::instance().info("MainWindow shown");
    
    return app.exec();
}