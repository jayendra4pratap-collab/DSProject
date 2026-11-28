#ifndef MEAL_NODE_H
#define MEAL_NODE_H

#include "FoodItem.h"
#include <string>

using namespace std;

struct MealNode {
    FoodItem food;
    float quantity;       // number of servings
    string mealType;      // "Breakfast", "Lunch", "Dinner", "Snack"
    string date;          // "YYYY-MM-DD"
    MealNode* next;

    MealNode(const FoodItem& f, float q, const string& m, const string& d = "2026-11-16")
        : food(f), quantity(q), mealType(m), date(d), next(nullptr) {}

    float getCalories() const { return food.getCalories() * quantity; }
    float getProtein() const { return food.getProtein() * quantity; }
    float getCarbs() const { return food.getCarbs() * quantity; }
    float getFat() const { return food.getFat() * quantity; }
};

#endif // MEAL_NODE_H
