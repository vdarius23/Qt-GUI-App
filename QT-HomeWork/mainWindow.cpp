#include "mainwindow.h"
#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>

MainWindow::MainWindow(TrenchCoatController& controller, QWidget* parent)
    : QMainWindow(parent), controller(controller)
{
    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    stack = new QStackedWidget(this);

    // Main Menu UI
    QWidget* mainMenu = new QWidget();
    QVBoxLayout* mainLayout = new QVBoxLayout(mainMenu);
    QPushButton* adminButton = new QPushButton("Admin Mode");
    QPushButton* userButton = new QPushButton("User Mode");
    QPushButton* exitButton = new QPushButton("Exit");

    mainLayout->addWidget(adminButton);
    mainLayout->addWidget(userButton);
    mainLayout->addWidget(exitButton);

    // Admin and User interfaces
    adminWindow = new AdminWindow(controller);
    userWindow = new UserWindow(controller);

    stack->addWidget(mainMenu);     // Index 0
    stack->addWidget(adminWindow);  // Index 1
    stack->addWidget(userWindow);   // Index 2

    QVBoxLayout* mainWindowLayout = new QVBoxLayout(central);
    mainWindowLayout->addWidget(stack);

    // Navigation
    connect(adminButton, &QPushButton::clicked, [=]() {
        stack->setCurrentIndex(1);
        });

    connect(userButton, &QPushButton::clicked, [=]() {
        stack->setCurrentIndex(2);
        });

    connect(exitButton, &QPushButton::clicked, this, &MainWindow::close);

    connect(adminWindow, &AdminWindow::backToMain, [=]() {
        stack->setCurrentIndex(0);
        });

    connect(userWindow, &UserWindow::backToMain, [=]() {
        stack->setCurrentIndex(0);
        });
}
