#ifndef STACK_HPP
#define STACK_HPP

#include "model.hpp"

struct UndoStack {
    StackNode* top;
    UndoStack() : top(nullptr) {}
};

void pushAction(UndoStack& st, const Action& a);
bool popAction(UndoStack& st, Action& out);
bool peekAction(const UndoStack& st, Action& out);
bool isEmpty(const UndoStack& st);
void clearStack(UndoStack& st);
int stackSize(const UndoStack& st);

#endif
