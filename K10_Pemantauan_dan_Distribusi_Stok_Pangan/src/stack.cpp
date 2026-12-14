#include "stack.hpp"

void pushAction(UndoStack& st, const Action& a) {
    StackNode* n = new StackNode(a);
    n->next = st.top;
    st.top = n;
}

bool popAction(UndoStack& st, Action& out) {
    if (st.top == nullptr) return false;
    StackNode* tmp = st.top;
    out = tmp->data;
    st.top = tmp->next;
    delete tmp;
    return true;
}

bool peekAction(const UndoStack& st, Action& out) {
    if (st.top == nullptr) return false;
    out = st.top->data;
    return true;
}

bool isEmpty(const UndoStack& st) {
    return st.top == nullptr;
}

void clearStack(UndoStack& st) {
    Action dummy;
    while (popAction(st, dummy)) {
        // popped and deleted
    }
}

int stackSize(const UndoStack& st) {
    int n = 0;
    StackNode* cur = st.top;
    while (cur != nullptr) {
        ++n;
        cur = cur->next;
    }
    return n;
}
