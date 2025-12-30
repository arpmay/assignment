#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <memory>   
#include "Observer.h"
#include "DroneTelemetry.h"
#include "Simulator.h"

// MainWindow is a QMainWindow which is also an Observer
class MainWindow : public QMainWindow, public Observer {
    Q_OBJECT

public:
    explicit MainWindow(DroneModel& model, QWidget *parent = nullptr); 
    ~MainWindow();

    void onDataUpdated(const DroneTelemetry& data) override;

// qt stuff
private slots:
    void toggleFailure();
    void changeStrategy(int index); // handle Dropdown
    void resetSimulation();         // handle Factory Reset

private:
    // ui initialization
    void setupUi();
    
    DroneModel& model;                    // reference to the shared data
    std::unique_ptr<Simulator> simulator; // We own the simulator instance

    // UI Elements
    QLabel *lblDroneId;
    QLabel *lblLatitude;
    QLabel *lblLongitude;
    QLabel *lblAltitude;
    QLabel *lblHeading;
    QLabel *lblSpeed;
    QLabel *lblBattery;
    QLabel *lblGpsStatus;
    
    QPushButton *btnFailure;
    QPushButton *btnReset;   
    QComboBox *comboStrategy;
};

#endif