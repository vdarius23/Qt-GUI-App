#pragma once
#include "ICommand.h"
#include "trenchCoatController.h"

class AddCommand : public ICommand {
private:
    TrenchCoatController& controller;
    std::string size, colour, photoLink;
    double price;
    int quantity;
public:
    AddCommand(TrenchCoatController& ctrl, const std::string& size, const std::string& colour, double price, int quantity, const std::string& photoLink);
    void execute() override;
    void undo() override;
};
