#include "MealReminderQueue.h"

using namespace std;

MealReminderQueue::MealReminderQueue() : frontNode(nullptr), rearNode(nullptr), count(0) {}

MealReminderQueue::~MealReminderQueue() {
    clear();
}

void MealReminderQueue::clear() {
    while (frontNode) {
        QueueNode* temp = frontNode;
        frontNode = frontNode->next;
        delete temp;
    }
    rearNode = nullptr;
    count = 0;
}

void MealReminderQueue::enqueue(const MealReminder& reminder) {
    QueueNode* newNode = new QueueNode(reminder);
    if (!frontNode) {
        frontNode = rearNode = newNode;
    } else {
        rearNode->next = newNode;
        rearNode = newNode;
    }
    count++;
}

bool MealReminderQueue::dequeue(MealReminder& rem) {
    if (isEmpty()) return false;
    QueueNode* temp = frontNode;
    rem = temp->reminder;
    frontNode = frontNode->next;
    if (!frontNode) {
        rearNode = nullptr;
    }
    delete temp;
    count--;
    return true;
}

bool MealReminderQueue::peek(MealReminder& rem) const {
    if (isEmpty()) return false;
    rem = frontNode->reminder;
    return true;
}

void MealReminderQueue::loadDefaultReminders() {
    clear();
    enqueue(MealReminder("08:00 AM", "Breakfast", "Oatmeal with Whole Milk & 2 Boiled Eggs", "Kickstart metabolism; drink 500 ml water."));
    enqueue(MealReminder("11:30 AM", "Mid-Morning", "Apple or Banana with Green Tea", "Replenish energy and stay hydrated."));
    enqueue(MealReminder("01:30 PM", "Lunch", "Brown Rice, Dal Tadka & Paneer / Chicken", "Balanced complex carbs and protein."));
    enqueue(MealReminder("05:30 PM", "Evening Snack", "Masala Chai & Handful of Almonds", "Healthy fats and sustained energy."));
    enqueue(MealReminder("08:30 PM", "Dinner", "Roti (Whole Wheat) with Dal & Mixed Veggies", "Light evening meal for easy digestion."));
}

void MealReminderQueue::displayAll() const {
    if (isEmpty()) {
        cout << "\n[!] No upcoming meal reminders scheduled.\n";
        return;
    }

    cout << "\n========================================================================================\n";
    cout << "                              UPCOMING MEAL REMINDERS                                   \n";
    cout << "========================================================================================\n";
    cout << left << setw(4) << "#"
         << setw(12) << "Time"
         << setw(16) << "Meal Period"
         << setw(35) << "Recommended Diet"
         << setw(30) << "Wellness Tip" << "\n";
    cout << "----------------------------------------------------------------------------------------\n";

    int idx = 1;
    QueueNode* cur = frontNode;
    while (cur) {
        cout << left << setw(4) << idx
             << setw(12) << cur->reminder.time
             << setw(16) << cur->reminder.mealCategory
             << setw(35) << cur->reminder.suggestion
             << setw(30) << cur->reminder.tip << "\n";
        cur = cur->next;
        idx++;
    }
    cout << "========================================================================================\n";
}
