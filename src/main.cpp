#include "MainWindow.h"
#include "DroneTelemetry.h"
#include "Logger.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    // QApplication object
    QApplication app(argc, argv);
    
    Logger::getInstance().log("Application Initializing...");

    // Drone data model
    DroneModel droneModel;

    // QT main window made with model
    MainWindow window(droneModel);
    
    // Connecting model back to window
    droneModel.addObserver(&window);
    
    window.show();
    
    return app.exec();
}