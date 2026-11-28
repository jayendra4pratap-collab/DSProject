#ifndef MEAL_LOG_H
#define MEAL_LOG_H

#include "MealNode.h"
#include <string>
#include <iostream>

using namespace std;

struct NutrientTotals {
    float calories;
    float protein;
    float carbs;
    float fat;

    NutrientTotals(float c = 0.0f, float p = 0.0f, float cb = 0.0f, float f = 0.0f)
        : calories(c), protein(p), carbs(cb), fat(f) {}

    NutrientTotals operator+(const NutrientTotals& other) const {
        return NutrientTotals(calories + other.calories,
                              protein + other.protein,
                              carbs + other.carbs,
                              fat + other.fat);
    }

    NutrientTotals& operator+=(const NutrientTotals& other) {
        calories += other.calories;
        protein += other.protein;
        carbs += other.carbs;
        fat += other.fat;
        return *this;
    }
};

class MealLog {
private:
    MealNode* head;
    MealNode* tail;
    int count;

public:
    MealLog();
    ~MealLog();

    // Prevent inadvertent shallow copy
    MealLog(const MealLog& other);
    MealLog& operator=(const MealLog& other);

    // Dynamic Linked List Operations
    void addMeal(const FoodItem& f, float q, const string& m, const string& d = "2026-11-16");
    bool deleteMeal(const string& foodName);
    bool deleteMealByIndex(int index);
    MealNode* searchMeal(const string& foodName) const;
    MealNode* getMealByIndex(int index) const;

    // Reporting and Totals
    float totalCalories() const;
    NutrientTotals calculateTotals(const string& dateFilter = "") const;
    void display(const string& dateFilter = "") const;

    // Helpers
    int getCount() const { return count; }
    bool isEmpty() const { return head == nullptr; }
    void clear();
    MealNode* getHead() const { return head; }

    // File Persistence
    bool saveToFile(const string& filename) const;
    bool loadFromFile(const string& filename);
};

#endif // MEAL_LOG_H
