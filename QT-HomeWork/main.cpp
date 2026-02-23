#include <QApplication>
#include "mainWindow.h"
#include "trenchCoatRepository.h"
#include "trenchCoatController.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    TrenchCoatRepository repo;
    TrenchCoatController controller(repo);
    controller.addInitialData();  

    MainWindow window(controller);  
    window.resize(600, 400);
    window.show();

    return app.exec();
}
