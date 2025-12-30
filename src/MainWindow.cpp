#include "MainWindow.h"
#include "SimulatorFactory.h"
#include "MovementStrategy.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QWidget>
#include <QGroupBox>
#include <QMessageBox>

MainWindow::MainWindow(DroneModel& model, QWidget *parent) 
    : QMainWindow(parent), model(model) {
    
    simulator = SimulatorFactory::createSimulator(model, BehaviorType::RANDOM_WALK);
    simulator->start();

    setupUi();
}

MainWindow::~MainWindow() {
    // stop the simulator thread
    if(simulator) simulator->stop();
}

void MainWindow::changeStrategy(int index) {
    if (!simulator) return;

    if (index == 0) {
        simulator->setStrategy(std::make_unique<RandomWalkStrategy>());
    } else {
        simulator->setStrategy(std::make_unique<HoverStrategy>());
    }
}

void MainWindow::resetSimulation() {    
    // Stop and destroy the old simulator
    simulator->stop();
    simulator.reset(); 

    // make dummy drone data
    DroneTelemetry cleanData;
    cleanData.id = "DRONE-001";
    cleanData.latitude = 37.7749;
    cleanData.longitude = -122.4194;
    cleanData.altitude = 10.0;
    cleanData.battery = 100.0;
    cleanData.gpsStatus = "3D Fix";
    model.updateTelemetry(cleanData);

   // create strategy using combobox input
    BehaviorType type = (comboStrategy->currentIndex() == 0) ? 
                        BehaviorType::RANDOM_WALK : BehaviorType::HOVER;

    // create new simulator from factory
    simulator = SimulatorFactory::createSimulator(model, type);

    // start the simulation
    simulator->start();
    
    // resetting failure button
    if (btnFailure->isChecked()) {
        btnFailure->click();
    }
}

void MainWindow::toggleFailure() {
    if (btnFailure->isChecked()) {
        simulator->setFailureMode(true);
        btnFailure->setText("Stop Failure Simulation");
        btnFailure->setStyleSheet("background-color: #ffcccc; color: red; font-weight: bold; border: 1px solid red; padding: 5px;");
    } else {
        simulator->setFailureMode(false);
        btnFailure->setText("Simulate Failure");
        btnFailure->setStyleSheet("padding: 5px;");
    }
}

void MainWindow::onDataUpdated(const DroneTelemetry& data) {
    QMetaObject::invokeMethod(this, [this, data]() {
        lblDroneId->setText(QString::fromStdString(data.id));
        lblLatitude->setText(QString::number(data.latitude, 'f', 6));
        lblLongitude->setText(QString::number(data.longitude, 'f', 6));
        lblAltitude->setText(QString::number(data.altitude, 'f', 2) + " m");
        lblHeading->setText(QString::number(data.heading, 'f', 1) + "°");
        lblSpeed->setText(QString::number(data.speed, 'f', 1) + " m/s");
        
        QString batteryStyle = data.battery > 20 ? "color: green; font-weight: bold" : "color: red; font-weight: bold";
        lblBattery->setStyleSheet(batteryStyle);
        lblBattery->setText(QString::number(data.battery, 'f', 1) + "%");
        
        lblGpsStatus->setText(QString::fromStdString(data.gpsStatus));
    }, Qt::QueuedConnection);
}

void MainWindow::setupUi() {
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(); 
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    // Telemetry Group
    QGroupBox *telemetryGroup = new QGroupBox("Real-Time Telemetry");
    telemetryGroup->setStyleSheet("QGroupBox { font-weight: bold; border: 1px solid #AAA; border-radius: 5px; margin-top: 20px; } QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px; }");

    QFormLayout *formLayout = new QFormLayout();
    formLayout->setVerticalSpacing(12);
    formLayout->setHorizontalSpacing(20);

    auto createValueLabel = [](QString text) -> QLabel* {
        QLabel *l = new QLabel(text);
        l->setStyleSheet("font-weight: normal; font-size: 13px;");
        return l;
    };
    
    lblDroneId = createValueLabel("DRONE-001");
    lblLatitude = createValueLabel("0.000000");
    lblLongitude = createValueLabel("0.000000");
    lblAltitude = createValueLabel("0.00 m");
    lblHeading = createValueLabel("0°");
    lblSpeed = createValueLabel("0.0 m/s");
    lblBattery = createValueLabel("100%");
    lblGpsStatus = createValueLabel("Waiting...");

    formLayout->addRow("Drone ID:", lblDroneId);
    formLayout->addRow("Latitude:", lblLatitude);
    formLayout->addRow("Longitude:", lblLongitude);
    formLayout->addRow("Altitude:", lblAltitude);
    formLayout->addRow("Heading:", lblHeading);
    formLayout->addRow("Speed:", lblSpeed);
    formLayout->addRow("Battery:", lblBattery);
    formLayout->addRow("GPS Status:", lblGpsStatus);
    telemetryGroup->setLayout(formLayout);

    mainLayout->addWidget(telemetryGroup);
    
    // Strategy Selector (ComboBox)
    QLabel *lblStrategy = new QLabel("Movement Strategy:", this);
    comboStrategy = new QComboBox(this);
    comboStrategy->addItem("Random Walk (Fly)");
    comboStrategy->addItem("Hover (Stationary)");
    // Connect ComboBox
    connect(comboStrategy, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::changeStrategy);

    // Layout for controls
    QHBoxLayout *controlsLayout = new QHBoxLayout();
    controlsLayout->addWidget(lblStrategy);
    controlsLayout->addWidget(comboStrategy);
    mainLayout->addLayout(controlsLayout);

    // Failure Button
    btnFailure = new QPushButton("Simulate Failure");
    btnFailure->setCheckable(true);
    btnFailure->setMinimumHeight(40);
    btnFailure->setCursor(Qt::PointingHandCursor);
    connect(btnFailure, &QPushButton::clicked, this, &MainWindow::toggleFailure);
    mainLayout->addWidget(btnFailure);

    // Reset Button
    btnReset = new QPushButton("Reset");
    btnReset->setMinimumHeight(40);
    btnReset->setCursor(Qt::PointingHandCursor);
    
    // Styling for reset button
    btnReset->setStyleSheet(
        "QPushButton { "
        "  margin-top: 10px; "
        "  color: cyan; "
        "  border: 1px solid #555; "
        "  border-radius: 5px; "
        "  padding: 5px; "
        "}"
        "QPushButton:hover { "
        "  background-color: #444; "
        "}"
    );
    
    connect(btnReset, &QPushButton::clicked, this, &MainWindow::resetSimulation);
    mainLayout->addWidget(btnReset);

    // Apply Layout
    centralWidget->setLayout(mainLayout);
    setWindowTitle("Drone Telemetry Simulator");
    resize(340, 550);
}