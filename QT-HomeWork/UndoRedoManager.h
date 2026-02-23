#pragma once
#include <stack>
#include <memory>
#include "ICommand.h"

class UndoRedoManager {
private:
    std::stack<std::unique_ptr<ICommand>> undoStack;
    std::stack<std::unique_ptr<ICommand>> redoStack;
public:
    void executeCmd(std::unique_ptr<ICommand> cmd);
    void undo();
    void redo();
    bool canUndo() const;
    bool canRedo() const;
};
