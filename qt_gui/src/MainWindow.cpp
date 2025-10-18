#include "MainWindow.h"
#include "ui_MainWindow.h"

#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>
#include <QUrl>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    manager = new QNetworkAccessManager(this);

    // Connect Buttons
    connect(ui->toggleBtn, &QPushButton::toggled, this, &MainWindow::toggleSimulation);
    connect(ui->resetBtn, &QPushButton::clicked, this, &MainWindow::resetVehicle);

    // Connect PID sliders
    connect(ui->kpSlider, &QSlider::valueChanged, this, &MainWindow::updateKp);
    connect(ui->kiSlider, &QSlider::valueChanged, this, &MainWindow::updateKi);
    connect(ui->kdSlider, &QSlider::valueChanged, this, &MainWindow::updateKd);
    connect(ui->distSlider, &QSlider::valueChanged, this, &MainWindow::updateDesiredDistance);

    // Setup Timer for periodic backend updates
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateValuesFromBackend);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// -----------------------------
// Simulation Controls
// -----------------------------
void MainWindow::toggleSimulation(bool checked)
{
    QUrl url(checked ? "http://localhost:7000/start" : "http://localhost:7000/stop");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QNetworkReply *reply = manager->post(request, QByteArray("{}"));
    connect(reply, &QNetworkReply::finished, this, [this, reply, checked]() {
        if (reply->error() == QNetworkReply::NoError) {
            if (checked) {
                qDebug() << "Simulation started.";
                timer->start(100);
                ui->toggleBtn->setText("Stop Simulation");
            } else {
                qDebug() << "Simulation stopped.";
                timer->stop();
                ui->toggleBtn->setText("Start Simulation");
            }
        } else {
            qDebug() << "Simulation request failed:" << reply->errorString();
            ui->toggleBtn->setChecked(!checked); // revert toggle
        }
        reply->deleteLater();
    });
}

void MainWindow::resetVehicle()
{
    QUrl url("http://localhost:5000/reset");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QNetworkReply *reply = manager->post(request, QByteArray("{}"));
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        if (reply->error() == QNetworkReply::NoError)
            qDebug() << "Vehicle reset successful!";
        else
            qDebug() << "Reset failed:" << reply->errorString();
        reply->deleteLater();
    });
}

// -----------------------------
// PID Slider Updates
// -----------------------------
void MainWindow::updateKp(int value)
{
    double kp = value / 100.0;
    ui->kpLabel->setText(QString("Kp: %1").arg(kp, 0, 'f', 2));
    QJsonObject obj; obj["Kp"] = kp;
    postPID(obj);
}

void MainWindow::updateKi(int value)
{
    double ki = value / 100.0;
    ui->kiLabel->setText(QString("Ki: %1").arg(ki, 0, 'f', 2));
    QJsonObject obj; obj["Ki"] = ki;
    postPID(obj);
}

void MainWindow::updateKd(int value)
{
    double kd = value / 100.0;
    ui->kdLabel->setText(QString("Kd: %1").arg(kd, 0, 'f', 2));
    QJsonObject obj; obj["Kd"] = kd;
    postPID(obj);
}

void MainWindow::updateDesiredDistance(int value)
{
    double dist = value / 1.0;
    ui->distLabel->setText(QString("Desired Distance: %1 m").arg(dist, 0, 'f', 1));
    QJsonObject obj; obj["desired_distance"] = dist;
    postPID(obj);
}

void MainWindow::postPID(const QJsonObject &obj)
{
    QUrl url("http://localhost:7000/set_params");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QJsonDocument doc(obj);
    manager->post(request, doc.toJson());
}

// -----------------------------
// Backend Updates
// -----------------------------
void MainWindow::updateValuesFromBackend()
{
    static int timestep = 0; // static inside function

    QNetworkRequest request(QUrl("http://localhost:5000/state"));
    QNetworkReply *reply = manager->get(request);

    connect(reply, &QNetworkReply::finished, this, [this, reply]() mutable {
        QByteArray data = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(data);

        if (doc.isObject()) {
            QJsonObject obj = doc.object();

            double velocity = obj["velocity"].toDouble();
            double position = obj["position"].toDouble();
            double acceleration = obj["acceleration"].toDouble();
            double throttle = obj["throttle"].toDouble();
            double brake = obj["brake"].toDouble();

            // Update labels
            ui->egoSpeedLabel->setText(QString("Ego Speed: %1 m/s").arg(velocity, 0, 'f', 2));
            ui->relDistLabel->setText(QString("Relative Distance: %1 m").arg(position, 0, 'f', 2));
            ui->accLabel->setText(QString("Acceleration: %1 m/s²").arg(acceleration, 0, 'f', 2));
            ui->throttleLabel->setText(QString("Throttle: %1 %").arg(throttle * 100, 0, 'f', 1));
            ui->brakeLabel->setText(QString("Brake: %1 %").arg(brake * 100, 0, 'f', 1));

            // Increment timestep
            timestep++;
        } else {
            qDebug() << "Invalid JSON received from backend.";
        }

        reply->deleteLater();
    });
}
