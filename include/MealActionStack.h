#ifndef MEAL_ACTION_STACK_H
#define MEAL_ACTION_STACK_H

#include "FoodItem.h"
#include <string>
#include <iostream>

using namespace std;

// Forward declaration
class MealLog;

enum ActionType {
    ACTION_ADD,
    ACTION_DELETE
};

struct MealAction {
    ActionType type;
    FoodItem food;
    float quantity;
    string mealType;
    string date;

    MealAction(ActionType t = ACTION_ADD, const FoodItem& f = FoodItem(),
               float q = 1.0f, const string& m = "Lunch", const string& d = "2026-11-16")
        : type(t), food(f), quantity(q), mealType(m), date(d) {}
};

struct StackNode {
    MealAction action;
    StackNode* next;

    StackNode(const MealAction& act, StackNode* n = nullptr)
        : action(act), next(n) {}
};

class MealActionStack {
private:
    StackNode* topNode;
    int count;

public:
    MealActionStack();
    ~MealActionStack();

    void push(const MealAction& act);
    bool pop(MealAction& poppedAct);
    bool peek(MealAction& topAct) const;
    bool isEmpty() const { return topNode == nullptr; }
    int size() const { return count; }
    void clear();

    // Reverses the most recent action on MealLog
    bool undoLastAction(MealLog& log);
};

#endif // MEAL_ACTION_STACK_H
