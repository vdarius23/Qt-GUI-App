#pragma once
#include "ICommand.h"
#include "trenchCoatController.h"
#include "trench.h"

class UpdateCommand : public ICommand {
private:
    TrenchCoatController& controller;
    TrenchCoat oldCoat;
    TrenchCoat newCoat;
    int index;
public:
    UpdateCommand(TrenchCoatController& ctrl, int index, const TrenchCoat& newCoat);
    void execute() override;
    void undo() override;
};
