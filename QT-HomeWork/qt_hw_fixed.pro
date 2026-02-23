QT += widgets
CONFIG += c++17

TARGET = QT_HW_Fixed
TEMPLATE = app

SOURCES += \
    AdminUI.cpp \
    AppUI.cpp \
    barChartWidget.cpp \
    CSVRepository.cpp \
    HTMLRepository.cpp \
    main.cpp \
    mainWindow.cpp \
    trench.cpp \
    trenchCoatController.cpp \
    trenchCoatRepository.cpp \
    TrenchCoatValidator.cpp \
    UI.cpp \
    UserUI.cpp \
    adminWindow.cpp \
    userWindow.cpp \
    AddCommand.cpp \
    RemoveCommand.cpp \
    UpdateCommand.cpp \
    UndoRedoManager.cpp \
    TrenchCoatTableModel.cpp \
    CartTableModel.cpp

HEADERS += \
    AdminUI.h \
    AppUI.h \
    barChartWidget.h \
    CSVRepository.h \
    FileException.h \
    FileRepository.h \
    HTMLRepository.h \
    trench.h \
    trenchCoatController.h \
    trenchCoatRepository.h \
    TrenchCoatValidator.h \
    UI.h \
    UserUI.h \
    adminWindow.h \
    userWindow.h \
    Utils.h \
    ValidationException.h \
    ICommand.h \
    AddCommand.h \
    RemoveCommand.h \
    UpdateCommand.h \
    UndoRedoManager.h \
    TrenchCoatTableModel.h \
    CartTableModel.h
