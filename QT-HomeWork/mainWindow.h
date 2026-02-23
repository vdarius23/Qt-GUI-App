#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>
#include "adminwindow.h"
#include "userwindow.h"
#include "trenchCoatController.h"
#include <QLineEdit>
#include <QLabel>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QMessageBox>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(TrenchCoatController& controller, QWidget* parent = nullptr);

private:
    TrenchCoatController& controller;
    QStackedWidget* stack;
    AdminWindow* adminWindow;
    UserWindow* userWindow;
};

#endif // MAINWINDOW_H
