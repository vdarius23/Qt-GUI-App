#pragma once
#include "ICommand.h"
#include "trenchCoatController.h"
#include "trench.h"

class RemoveCommand : public ICommand {
private:
    TrenchCoatController& controller;
    TrenchCoat removedCoat;
    int index;
public:
    RemoveCommand(TrenchCoatController& ctrl, int index);
    void execute() override;
    void undo() override;
};
