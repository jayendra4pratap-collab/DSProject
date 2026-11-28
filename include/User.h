#ifndef USER_H
#define USER_H

#include <string>
#include <iostream>
#include <iomanip>

using namespace std;

class User {
private:
    string name;
    int age;
    char gender;       // 'M' or 'F'
    float height;      // cm
    float weight;      // kg
    int activityLevel; // 0: Sedentary, 1: Light, 2: Moderate, 3: Active
    int fitnessGoal;   // 0: Maintain, 1: Weight Loss (-400 kcal), 2: Muscle Gain (+300 kcal)

public:
    User(const string& n = "Guest", int a = 20, char g = 'M',
         float h = 175.0f, float w = 70.0f, int act = 1, int goal = 0);

    // Getters
    string getName() const { return name; }
    int getAge() const { return age; }
    char getGender() const { return gender; }
    float getHeight() const { return height; }
    float getWeight() const { return weight; }
    int getActivityLevel() const { return activityLevel; }
    int getFitnessGoal() const { return fitnessGoal; }

    // Setters
    void setName(const string& n) { name = n; }
    void setAge(int a) { age = a; }
    void setGender(char g) { gender = g; }
    void setHeight(float h) { height = h; }
    void setWeight(float w) { weight = w; }
    void setActivityLevel(int act) { activityLevel = act; }
    void setFitnessGoal(int goal) { fitnessGoal = goal; }

    // Metabolic Calculations
    float calculateBMR() const;
    float calculateTDEE() const;
    float calculateDailyTargetCalories() const;

    // Macro Targets
    float getTargetProtein() const; // grams
    float getTargetCarbs() const;   // grams
    float getTargetFat() const;     // grams

    // Activity and Goal string descriptions
    string getActivityLevelStr() const;
    string getFitnessGoalStr() const;

    // Display & Persistence
    void displayProfile() const;
    bool saveToFile(const string& filename) const;
    bool loadFromFile(const string& filename);
};

#endif // USER_H
