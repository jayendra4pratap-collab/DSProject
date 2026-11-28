#ifndef MEAL_REMINDER_QUEUE_H
#define MEAL_REMINDER_QUEUE_H

#include <string>
#include <iostream>
#include <iomanip>

using namespace std;

struct MealReminder {
    string time;         // e.g. "08:30 AM"
    string mealCategory; // "Breakfast", "Lunch", "Snack", "Dinner"
    string suggestion;   // Nutritional suggestion
    string tip;          // Health tip

    MealReminder(const string& t = "08:00 AM", const string& cat = "Breakfast",
                 const string& sug = "Oatmeal & Milk", const string& tp = "Hydrate with water")
        : time(t), mealCategory(cat), suggestion(sug), tip(tp) {}
};

struct QueueNode {
    MealReminder reminder;
    QueueNode* next;

    QueueNode(const MealReminder& r, QueueNode* n = nullptr)
        : reminder(r), next(n) {}
};

class MealReminderQueue {
private:
    QueueNode* frontNode;
    QueueNode* rearNode;
    int count;

public:
    MealReminderQueue();
    ~MealReminderQueue();

    // Queue Operations
    void enqueue(const MealReminder& reminder);
    bool dequeue(MealReminder& rem);
    bool peek(MealReminder& rem) const;
    bool isEmpty() const { return frontNode == nullptr; }
    int size() const { return count; }
    void clear();

    // Utility
    void loadDefaultReminders();
    void displayAll() const;
};

#endif // MEAL_REMINDER_QUEUE_H
