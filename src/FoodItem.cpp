#include "FoodItem.h"

using namespace std;

FoodItem::FoodItem(string n, float c, float p, float cb, float f, string cat, string port)
    : name(n), calories(c), protein(p), carbs(cb), fat(f), category(cat), portion(port) {}

FoodItem::~FoodItem() {}

void FoodItem::display() const {
    cout << left << setw(22) << name
         << " | " << setw(12) << getCategory()
         << " | " << right << setw(7) << fixed << setprecision(1) << calories << " kcal"
         << " | P: " << setw(5) << protein << "g"
         << " | C: " << setw(5) << carbs << "g"
         << " | F: " << setw(5) << fat << "g"
         << " | Portion: " << portion;
}

string FoodItem::serialize() const {
    ostringstream oss;
    oss << getCategory() << "|" << name << "|" << calories << "|"
        << protein << "|" << carbs << "|" << fat << "|0";
    return oss.str();
}

FoodItem FoodItem::operator+(const FoodItem& other) const {
    return FoodItem(name + " + " + other.name,
                    calories + other.calories,
                    protein + other.protein,
                    carbs + other.carbs,
                    fat + other.fat);
}

FoodItem& FoodItem::operator+=(const FoodItem& other) {
    calories += other.calories;
    protein += other.protein;
    carbs += other.carbs;
    fat += other.fat;
    return *this;
}

bool FoodItem::operator==(const FoodItem& other) const {
    return name == other.name;
}

bool FoodItem::operator<(const FoodItem& other) const {
    return name < other.name;
}

// ================= Beverage =================
Beverage::Beverage(string n, float c, float p, float cb, float f, float vol)
    : FoodItem(n, c, p, cb, f, "Beverage", to_string(static_cast<int>(vol)) + " ml"), volumeML(vol) {}

void Beverage::setVolumeML(float vol) {
    volumeML = vol;
    portion = to_string(static_cast<int>(vol)) + " ml";
}

void Beverage::display() const {
    FoodItem::display();
}

string Beverage::serialize() const {
    ostringstream oss;
    oss << getCategory() << "|" << name << "|" << calories << "|"
        << protein << "|" << carbs << "|" << fat << "|" << volumeML;
    return oss.str();
}

// ================= SolidFood =================
SolidFood::SolidFood(string n, float c, float p, float cb, float f, float wt)
    : FoodItem(n, c, p, cb, f, "Solid Food", to_string(static_cast<int>(wt)) + " g"), weightG(wt) {}

void SolidFood::setWeightG(float wt) {
    weightG = wt;
    portion = to_string(static_cast<int>(wt)) + " g";
}

void SolidFood::display() const {
    FoodItem::display();
}

string SolidFood::serialize() const {
    ostringstream oss;
    oss << getCategory() << "|" << name << "|" << calories << "|"
        << protein << "|" << carbs << "|" << fat << "|" << weightG;
    return oss.str();
}
