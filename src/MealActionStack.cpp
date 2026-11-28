#include "MealActionStack.h"
#include "MealLog.h"

using namespace std;

MealActionStack::MealActionStack() : topNode(nullptr), count(0) {}

MealActionStack::~MealActionStack() {
    clear();
}

void MealActionStack::clear() {
    while (topNode) {
        StackNode* temp = topNode;
        topNode = topNode->next;
        delete temp;
    }
    count = 0;
}

void MealActionStack::push(const MealAction& act) {
    StackNode* newNode = new StackNode(act, topNode);
    topNode = newNode;
    count++;
}

bool MealActionStack::pop(MealAction& poppedAct) {
    if (isEmpty()) return false;
    StackNode* temp = topNode;
    poppedAct = temp->action;
    topNode = topNode->next;
    delete temp;
    count--;
    return true;
}

bool MealActionStack::peek(MealAction& topAct) const {
    if (isEmpty()) return false;
    topAct = topNode->action;
    return true;
}

bool MealActionStack::undoLastAction(MealLog& log) {
    MealAction act;
    if (!pop(act)) {
        cout << "[!] No recent actions to undo.\n";
        return false;
    }

    if (act.type == ACTION_ADD) {
        bool res = log.deleteMeal(act.food.getName());
        if (res) {
            cout << "[+] Undone: Removed \"" << act.food.getName() << "\" from logged meals.\n";
            return true;
        } else {
            cout << "[!] Could not locate \"" << act.food.getName() << "\" to undo.\n";
            return false;
        }
    } else if (act.type == ACTION_DELETE) {
        log.addMeal(act.food, act.quantity, act.mealType, act.date);
        cout << "[+] Undone: Restored " << act.quantity << " serving(s) of \""
             << act.food.getName() << "\" (" << act.mealType << ").\n";
        return true;
    }
    return false;
}
