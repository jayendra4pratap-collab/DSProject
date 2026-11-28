#include "User.h"
#include <fstream>
#include <sstream>

using namespace std;

User::User(const string& n, int a, char g, float h, float w, int act, int goal)
    : name(n), age(a), gender(g), height(h), weight(w), activityLevel(act), fitnessGoal(goal) {}

float User::calculateBMR() const {
    // Mifflin-St Jeor Equation
    float bmr = (10.0f * weight) + (6.25f * height) - (5.0f * age);
    if (gender == 'M' || gender == 'm') {
        return bmr + 5.0f;
    } else {
        return bmr - 161.0f;
    }
}

float User::calculateTDEE() const {
    const float factors[] = {1.200f, 1.375f, 1.550f, 1.725f};
    int idx = activityLevel;
    if (idx < 0) idx = 0;
    if (idx > 3) idx = 3;
    return calculateBMR() * factors[idx];
}

float User::calculateDailyTargetCalories() const {
    float tdee = calculateTDEE();
    if (fitnessGoal == 1) {
        return tdee - 400.0f; // Calorie deficit for fat loss
    } else if (fitnessGoal == 2) {
        return tdee + 300.0f; // Calorie surplus for muscle gain
    }
    return tdee; // Weight maintenance
}

float User::getTargetProtein() const {
    // 25% of calories from protein (4 kcal/g)
    return (calculateDailyTargetCalories() * 0.25f) / 4.0f;
}

float User::getTargetCarbs() const {
    // 50% of calories from carbohydrates (4 kcal/g)
    return (calculateDailyTargetCalories() * 0.50f) / 4.0f;
}

float User::getTargetFat() const {
    // 25% of calories from healthy fats (9 kcal/g)
    return (calculateDailyTargetCalories() * 0.25f) / 9.0f;
}

string User::getActivityLevelStr() const {
    switch (activityLevel) {
        case 0: return "Sedentary (desk job, minimal exercise)";
        case 1: return "Lightly Active (exercise 1-3 days/week)";
        case 2: return "Moderately Active (exercise 3-5 days/week)";
        case 3: return "Very Active (intense exercise 6-7 days/week)";
        default: return "Moderate";
    }
}

string User::getFitnessGoalStr() const {
    switch (fitnessGoal) {
        case 0: return "Weight Maintenance";
        case 1: return "Fat Loss (Deficit -400 kcal)";
        case 2: return "Muscle Gain (Surplus +300 kcal)";
        default: return "Weight Maintenance";
    }
}

void User::displayProfile() const {
    cout << "\n=======================================================\n";
    cout << "                   USER PROFILE                       \n";
    cout << "=======================================================\n";
    cout << " Name           : " << name << "\n";
    cout << " Age            : " << age << " years\n";
    cout << " Gender         : " << (gender == 'M' || gender == 'm' ? "Male" : "Female") << "\n";
    cout << " Height         : " << fixed << setprecision(1) << height << " cm\n";
    cout << " Weight         : " << fixed << setprecision(1) << weight << " kg\n";
    cout << " Activity Level : " << getActivityLevelStr() << "\n";
    cout << " Fitness Goal   : " << getFitnessGoalStr() << "\n";
    cout << "-------------------------------------------------------\n";
    cout << " Basal Metabolic Rate (BMR)  : " << fixed << setprecision(1) << calculateBMR() << " kcal/day\n";
    cout << " Total Daily Expenditure(TDEE): " << fixed << setprecision(1) << calculateTDEE() << " kcal/day\n";
    cout << " Recommended Daily Calorie Target: " << fixed << setprecision(1) << calculateDailyTargetCalories() << " kcal/day\n";
    cout << " Macro Targets  : Protein: " << fixed << setprecision(1) << getTargetProtein() << "g | "
         << "Carbs: " << getTargetCarbs() << "g | "
         << "Fat: " << getTargetFat() << "g\n";
    cout << "=======================================================\n";
}

bool User::saveToFile(const string& filename) const {
    ofstream out(filename.c_str());
    if (!out.is_open()) return false;
    out << name << "\n";
    out << age << "\n";
    out << gender << "\n";
    out << height << "\n";
    out << weight << "\n";
    out << activityLevel << "\n";
    out << fitnessGoal << "\n";
    out.close();
    return true;
}

bool User::loadFromFile(const string& filename) {
    ifstream in(filename.c_str());
    if (!in.is_open()) return false;
    string line;
    if (getline(in, line)) name = line;
    if (getline(in, line)) age = stoi(line);
    if (getline(in, line) && !line.empty()) gender = line[0];
    if (getline(in, line)) height = stof(line);
    if (getline(in, line)) weight = stof(line);
    if (getline(in, line)) activityLevel = stoi(line);
    if (getline(in, line)) fitnessGoal = stoi(line);
    in.close();
    return true;
}
