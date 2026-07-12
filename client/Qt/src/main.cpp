#include <QApplication>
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
    window.show();
    
    return app.exec();
}