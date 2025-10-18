#pragma once

#include <QMainWindow>
#include <QNetworkAccessManager>
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Simulation Control
    void toggleSimulation(bool checked);
    void resetVehicle();

    // PID Slider Updates
    void updateKp(int value);
    void updateKi(int value);
    void updateKd(int value);
    void updateDesiredDistance(int value);

    // Periodic backend updates
    void updateValuesFromBackend();

private:
    Ui::MainWindow *ui;
    QNetworkAccessManager *manager;
    QTimer *timer;

    // Helper function to post PID parameters
    void postPID(const QJsonObject &obj);
};
