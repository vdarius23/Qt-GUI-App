/********************************************************************************
** Form generated from reading UI file 'QtWidgets.ui'
**
** Created by: Qt User Interface Compiler version 6.9.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_QTWIDGETS_H
#define UI_QTWIDGETS_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_QtWidgetsClass
{
public:
    QWidget *centralWidget;
    QPushButton *pushButton;
    QPushButton *pushButton_2;
    QPushButton *pushButton_3;
    QMenuBar *menuBar;
    QToolBar *mainToolBar;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *QtWidgetsClass)
    {
        if (QtWidgetsClass->objectName().isEmpty())
            QtWidgetsClass->setObjectName("QtWidgetsClass");
        QtWidgetsClass->resize(600, 400);
        centralWidget = new QWidget(QtWidgetsClass);
        centralWidget->setObjectName("centralWidget");
        pushButton = new QPushButton(centralWidget);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(250, 250, 80, 24));
        pushButton_2 = new QPushButton(centralWidget);
        pushButton_2->setObjectName("pushButton_2");
        pushButton_2->setGeometry(QRect(150, 250, 80, 24));
        pushButton_3 = new QPushButton(centralWidget);
        pushButton_3->setObjectName("pushButton_3");
        pushButton_3->setGeometry(QRect(350, 250, 80, 24));
        QtWidgetsClass->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(QtWidgetsClass);
        menuBar->setObjectName("menuBar");
        menuBar->setGeometry(QRect(0, 0, 600, 21));
        QtWidgetsClass->setMenuBar(menuBar);
        mainToolBar = new QToolBar(QtWidgetsClass);
        mainToolBar->setObjectName("mainToolBar");
        QtWidgetsClass->addToolBar(Qt::ToolBarArea::TopToolBarArea, mainToolBar);
        statusBar = new QStatusBar(QtWidgetsClass);
        statusBar->setObjectName("statusBar");
        QtWidgetsClass->setStatusBar(statusBar);

        retranslateUi(QtWidgetsClass);

        QMetaObject::connectSlotsByName(QtWidgetsClass);
    } // setupUi

    void retranslateUi(QMainWindow *QtWidgetsClass)
    {
        QtWidgetsClass->setWindowTitle(QCoreApplication::translate("QtWidgetsClass", "QtWidgets", nullptr));
        pushButton->setText(QCoreApplication::translate("QtWidgetsClass", "PushButton", nullptr));
        pushButton_2->setText(QCoreApplication::translate("QtWidgetsClass", "PushButton", nullptr));
        pushButton_3->setText(QCoreApplication::translate("QtWidgetsClass", "PushButton", nullptr));
    } // retranslateUi

};

namespace Ui {
    class QtWidgetsClass: public Ui_QtWidgetsClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_QTWIDGETS_H
