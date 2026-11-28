#include "MealLog.h"
#include <fstream>
#include <sstream>
#include <iomanip>

using namespace std;

MealLog::MealLog() : head(nullptr), tail(nullptr), count(0) {}

MealLog::~MealLog() {
    clear();
}

MealLog::MealLog(const MealLog& other) : head(nullptr), tail(nullptr), count(0) {
    MealNode* curr = other.head;
    while (curr) {
        addMeal(curr->food, curr->quantity, curr->mealType, curr->date);
        curr = curr->next;
    }
}

MealLog& MealLog::operator=(const MealLog& other) {
    if (this != &other) {
        clear();
        MealNode* curr = other.head;
        while (curr) {
            addMeal(curr->food, curr->quantity, curr->mealType, curr->date);
            curr = curr->next;
        }
    }
    return *this;
}

void MealLog::clear() {
    while (head) {
        MealNode* temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
    count = 0;
}

void MealLog::addMeal(const FoodItem& f, float q, const string& m, const string& d) {
    MealNode* node = new MealNode(f, q, m, d);
    if (!head) {
        head = tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
    count++;
}

bool MealLog::deleteMeal(const string& foodName) {
    MealNode* cur = head;
    MealNode* prev = nullptr;

    while (cur && cur->food.getName() != foodName) {
        prev = cur;
        cur = cur->next;
    }

    if (!cur) return false; // Not found

    if (!prev) {
        head = cur->next;
    } else {
        prev->next = cur->next;
    }

    if (cur == tail) {
        tail = prev;
    }

    delete cur;
    count--;
    return true;
}

bool MealLog::deleteMealByIndex(int index) {
    if (index < 1 || index > count || !head) return false;

    MealNode* cur = head;
    MealNode* prev = nullptr;

    for (int i = 1; i < index && cur; i++) {
        prev = cur;
        cur = cur->next;
    }

    if (!cur) return false;

    if (!prev) {
        head = cur->next;
    } else {
        prev->next = cur->next;
    }

    if (cur == tail) {
        tail = prev;
    }

    delete cur;
    count--;
    return true;
}

MealNode* MealLog::searchMeal(const string& foodName) const {
    MealNode* cur = head;
    while (cur) {
        if (cur->food.getName() == foodName) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

MealNode* MealLog::getMealByIndex(int index) const {
    if (index < 1 || index > count || !head) return nullptr;
    MealNode* cur = head;
    for (int i = 1; i < index && cur; i++) {
        cur = cur->next;
    }
    return cur;
}

float MealLog::totalCalories() const {
    float sum = 0.0f;
    for (MealNode* t = head; t; t = t->next) {
        sum += t->getCalories();
    }
    return sum;
}

NutrientTotals MealLog::calculateTotals(const string& dateFilter) const {
    NutrientTotals totals;
    for (MealNode* t = head; t; t = t->next) {
        if (dateFilter.empty() || t->date == dateFilter) {
            totals.calories += t->getCalories();
            totals.protein += t->getProtein();
            totals.carbs += t->getCarbs();
            totals.fat += t->getFat();
        }
    }
    return totals;
}

void MealLog::display(const string& dateFilter) const {
    if (!head) {
        cout << "\n[!] No meals logged yet.\n";
        return;
    }

    cout << "\n----------------------------------------------------------------------------------------------------\n";
    cout << left << setw(4) << "#"
         << setw(12) << "Date"
         << setw(12) << "Meal"
         << setw(22) << "Food Item"
         << right << setw(8) << "Servings"
         << setw(12) << "Calories"
         << setw(10) << "Protein"
         << setw(10) << "Carbs"
         << setw(10) << "Fat" << "\n";
    cout << "----------------------------------------------------------------------------------------------------\n";

    int idx = 1;
    int displayed = 0;
    for (MealNode* t = head; t; t = t->next, idx++) {
        if (!dateFilter.empty() && t->date != dateFilter) continue;

        cout << left << setw(4) << idx
             << setw(12) << t->date
             << setw(12) << t->mealType
             << setw(22) << t->food.getName()
             << right << setw(8) << fixed << setprecision(1) << t->quantity
             << setw(9) << fixed << setprecision(1) << t->getCalories() << " kcal"
             << setw(8) << fixed << setprecision(1) << t->getProtein() << "g"
             << setw(8) << fixed << setprecision(1) << t->getCarbs() << "g"
             << setw(8) << fixed << setprecision(1) << t->getFat() << "g\n";
        displayed++;
    }

    if (displayed == 0) {
        cout << "[!] No meals found for date: " << dateFilter << "\n";
    }
    cout << "----------------------------------------------------------------------------------------------------\n";
}

bool MealLog::saveToFile(const string& filename) const {
    ofstream out(filename.c_str());
    if (!out.is_open()) return false;

    for (MealNode* t = head; t; t = t->next) {
        // Format: Date|MealType|Quantity|FoodCategory|FoodName|Calories|Protein|Carbs|Fat|Extra
        out << t->date << "|"
            << t->mealType << "|"
            << t->quantity << "|"
            << t->food.getCategory() << "|"
            << t->food.getName() << "|"
            << t->food.getCalories() << "|"
            << t->food.getProtein() << "|"
            << t->food.getCarbs() << "|"
            << t->food.getFat() << "\n";
    }
    out.close();
    return true;
}

bool MealLog::loadFromFile(const string& filename) {
    ifstream in(filename.c_str());
    if (!in.is_open()) return false;

    clear();
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string date, mealType, qStr, cat, name, calStr, pStr, cbStr, fStr;

        if (getline(ss, date, '|') &&
            getline(ss, mealType, '|') &&
            getline(ss, qStr, '|') &&
            getline(ss, cat, '|') &&
            getline(ss, name, '|') &&
            getline(ss, calStr, '|') &&
            getline(ss, pStr, '|') &&
            getline(ss, cbStr, '|') &&
            getline(ss, fStr)) {

            float q = stof(qStr);
            float c = stof(calStr);
            float p = stof(pStr);
            float cb = stof(cbStr);
            float f = stof(fStr);

            FoodItem food(name, c, p, cb, f);
            addMeal(food, q, mealType, date);
        }
    }
    in.close();
    return true;
}
