/********************************************************************************
** Form generated from reading UI file 'QTHomeWork.ui'
**
** Created by: Qt User Interface Compiler version 6.9.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_QTHOMEWORK_H
#define UI_QTHOMEWORK_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QListView>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_QTHomeWorkClass
{
public:
    QWidget *centralWidget;
    QWidget *verticalLayoutWidget;
    QVBoxLayout *verticalLayout;
    QListView *listView;
    QPushButton *pushButton;
    QMenuBar *menuBar;
    QToolBar *mainToolBar;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *QTHomeWorkClass)
    {
        if (QTHomeWorkClass->objectName().isEmpty())
            QTHomeWorkClass->setObjectName("QTHomeWorkClass");
        QTHomeWorkClass->resize(600, 400);
        centralWidget = new QWidget(QTHomeWorkClass);
        centralWidget->setObjectName("centralWidget");
        verticalLayoutWidget = new QWidget(centralWidget);
        verticalLayoutWidget->setObjectName("verticalLayoutWidget");
        verticalLayoutWidget->setGeometry(QRect(190, 70, 160, 80));
        verticalLayout = new QVBoxLayout(verticalLayoutWidget);
        verticalLayout->setSpacing(6);
        verticalLayout->setContentsMargins(11, 11, 11, 11);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        listView = new QListView(centralWidget);
        listView->setObjectName("listView");
        listView->setGeometry(QRect(160, 170, 256, 192));
        pushButton = new QPushButton(centralWidget);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(430, 70, 80, 24));
        QTHomeWorkClass->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(QTHomeWorkClass);
        menuBar->setObjectName("menuBar");
        menuBar->setGeometry(QRect(0, 0, 600, 21));
        QTHomeWorkClass->setMenuBar(menuBar);
        mainToolBar = new QToolBar(QTHomeWorkClass);
        mainToolBar->setObjectName("mainToolBar");
        QTHomeWorkClass->addToolBar(Qt::ToolBarArea::TopToolBarArea, mainToolBar);
        statusBar = new QStatusBar(QTHomeWorkClass);
        statusBar->setObjectName("statusBar");
        QTHomeWorkClass->setStatusBar(statusBar);

        retranslateUi(QTHomeWorkClass);

        QMetaObject::connectSlotsByName(QTHomeWorkClass);
    } // setupUi

    void retranslateUi(QMainWindow *QTHomeWorkClass)
    {
        QTHomeWorkClass->setWindowTitle(QCoreApplication::translate("QTHomeWorkClass", "QTHomeWork", nullptr));
        pushButton->setText(QCoreApplication::translate("QTHomeWorkClass", "PushButton", nullptr));
    } // retranslateUi

};

namespace Ui {
    class QTHomeWorkClass: public Ui_QTHomeWorkClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_QTHOMEWORK_H
