#pragma once
#ifndef ADMINWINDOW_H
#define ADMINWINDOW_H

#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QTableView>
#include <QLineEdit>
#include <QLabel>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QMessageBox>
#include "trenchCoatController.h"
#include "TrenchCoatTableModel.h"
#include "UndoRedoManager.h"
#include "AddCommand.h"
#include "RemoveCommand.h"
#include "UpdateCommand.h"

class AdminWindow : public QWidget {
    Q_OBJECT
signals:
    void backToMain();
public:
    AdminWindow(TrenchCoatController& controller, QWidget* parent = nullptr);

signals:
    void backToMain();

private:
    TrenchCoatController& controller;
    UndoRedoManager undoRedoManager;
    TrenchCoatTableModel* model;
    QTableView* trenchView;
    QPushButton* undoButton;
    QPushButton* redoButton;
    void addElem();
    void deleteElem();
    void updateElem();
    void refreshView();
};

#endif // ADMINWINDOW_H