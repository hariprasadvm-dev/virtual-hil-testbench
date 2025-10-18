/********************************************************************************
** Form generated from reading UI file 'MainWindow.ui'
**
** Created by: Qt User Interface Compiler version 6.9.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QPushButton *toggleBtn;
    QPushButton *resetBtn;
    QLabel *egoSpeedLabel;
    QLabel *relDistLabel;
    QLabel *accLabel;
    QLabel *throttleLabel;
    QLabel *brakeLabel;
    QSlider *kpSlider;
    QLabel *kpLabel;
    QSlider *kiSlider;
    QLabel *kiLabel;
    QSlider *kdSlider;
    QLabel *kdLabel;
    QSlider *distSlider;
    QLabel *distLabel;
    QWidget *plotWidget;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(600, 500);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        toggleBtn = new QPushButton(centralwidget);
        toggleBtn->setObjectName("toggleBtn");
        toggleBtn->setGeometry(QRect(20, 20, 120, 35));
        toggleBtn->setCheckable(true);
        resetBtn = new QPushButton(centralwidget);
        resetBtn->setObjectName("resetBtn");
        resetBtn->setGeometry(QRect(160, 20, 120, 35));
        egoSpeedLabel = new QLabel(centralwidget);
        egoSpeedLabel->setObjectName("egoSpeedLabel");
        egoSpeedLabel->setGeometry(QRect(20, 70, 200, 20));
        relDistLabel = new QLabel(centralwidget);
        relDistLabel->setObjectName("relDistLabel");
        relDistLabel->setGeometry(QRect(20, 100, 200, 20));
        accLabel = new QLabel(centralwidget);
        accLabel->setObjectName("accLabel");
        accLabel->setGeometry(QRect(20, 130, 200, 20));
        throttleLabel = new QLabel(centralwidget);
        throttleLabel->setObjectName("throttleLabel");
        throttleLabel->setGeometry(QRect(20, 160, 200, 20));
        brakeLabel = new QLabel(centralwidget);
        brakeLabel->setObjectName("brakeLabel");
        brakeLabel->setGeometry(QRect(20, 190, 200, 20));
        kpSlider = new QSlider(centralwidget);
        kpSlider->setObjectName("kpSlider");
        kpSlider->setGeometry(QRect(300, 20, 250, 20));
        kpSlider->setOrientation(Qt::Horizontal);
        kpLabel = new QLabel(centralwidget);
        kpLabel->setObjectName("kpLabel");
        kpLabel->setGeometry(QRect(300, 0, 250, 20));
        kiSlider = new QSlider(centralwidget);
        kiSlider->setObjectName("kiSlider");
        kiSlider->setGeometry(QRect(300, 60, 250, 20));
        kiSlider->setOrientation(Qt::Horizontal);
        kiLabel = new QLabel(centralwidget);
        kiLabel->setObjectName("kiLabel");
        kiLabel->setGeometry(QRect(300, 40, 250, 20));
        kdSlider = new QSlider(centralwidget);
        kdSlider->setObjectName("kdSlider");
        kdSlider->setGeometry(QRect(300, 100, 250, 20));
        kdSlider->setOrientation(Qt::Horizontal);
        kdLabel = new QLabel(centralwidget);
        kdLabel->setObjectName("kdLabel");
        kdLabel->setGeometry(QRect(300, 80, 250, 20));
        distSlider = new QSlider(centralwidget);
        distSlider->setObjectName("distSlider");
        distSlider->setGeometry(QRect(300, 140, 250, 20));
        distSlider->setOrientation(Qt::Horizontal);
        distLabel = new QLabel(centralwidget);
        distLabel->setObjectName("distLabel");
        distLabel->setGeometry(QRect(300, 120, 250, 20));
        plotWidget = new QWidget(centralwidget);
        plotWidget->setObjectName("plotWidget");
        plotWidget->setGeometry(QRect(20, 240, 550, 240));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Virtual HIL Testbench", nullptr));
        toggleBtn->setText(QCoreApplication::translate("MainWindow", "Start Simulation", nullptr));
        resetBtn->setText(QCoreApplication::translate("MainWindow", "Reset Vehicle", nullptr));
        egoSpeedLabel->setText(QCoreApplication::translate("MainWindow", "Ego Speed: 0.00 m/s", nullptr));
        relDistLabel->setText(QCoreApplication::translate("MainWindow", "Relative Distance: 0.00 m", nullptr));
        accLabel->setText(QCoreApplication::translate("MainWindow", "Acceleration: 0.00 m/s\302\262", nullptr));
        throttleLabel->setText(QCoreApplication::translate("MainWindow", "Throttle: 0 %", nullptr));
        brakeLabel->setText(QCoreApplication::translate("MainWindow", "Brake: 0 %", nullptr));
        kpLabel->setText(QCoreApplication::translate("MainWindow", "Kp: 0.50", nullptr));
        kiLabel->setText(QCoreApplication::translate("MainWindow", "Ki: 0.05", nullptr));
        kdLabel->setText(QCoreApplication::translate("MainWindow", "Kd: 0.10", nullptr));
        distLabel->setText(QCoreApplication::translate("MainWindow", "Desired Distance: 30.0 m", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
