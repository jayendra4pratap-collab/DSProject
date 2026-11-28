#ifndef FOOD_ITEM_H
#define FOOD_ITEM_H

#include <string>
#include <iostream>
#include <iomanip>
#include <sstream>

using namespace std;

class FoodItem {
protected:
    string name;
    float calories;
    float protein;
    float carbs;
    float fat;
    string category;
    string portion;

public:
    FoodItem(string n = "Unnamed", float c = 0.0f, float p = 0.0f, float cb = 0.0f, float f = 0.0f,
             string cat = "General", string port = "-");
    virtual ~FoodItem();

    string getName() const { return name; }
    float getCalories() const { return calories; }
    float getProtein() const { return protein; }
    float getCarbs() const { return carbs; }
    float getFat() const { return fat; }
    virtual string getCategory() const { return category; }
    string getPortion() const { return portion; }

    void setName(string n) { name = n; }
    void setCalories(float c) { calories = c; }
    void setProtein(float p) { protein = p; }
    void setCarbs(float cb) { carbs = cb; }
    void setFat(float f) { fat = f; }
    void setCategory(string cat) { category = cat; }
    void setPortion(string port) { portion = port; }

    virtual void display() const;
    virtual string serialize() const;

    FoodItem operator+(const FoodItem& other) const;
    FoodItem& operator+=(const FoodItem& other);
    bool operator==(const FoodItem& other) const;
    bool operator<(const FoodItem& other) const;
};

class Beverage : public FoodItem {
private:
    float volumeML;

public:
    Beverage(string n = "Unnamed Beverage", float c = 0.0f, float p = 0.0f,
             float cb = 0.0f, float f = 0.0f, float vol = 250.0f);

    float getVolumeML() const { return volumeML; }
    void setVolumeML(float vol);

    string getCategory() const override { return "Beverage"; }
    void display() const override;
    string serialize() const override;
};

class SolidFood : public FoodItem {
private:
    float weightG;

public:
    SolidFood(string n = "Unnamed Food", float c = 0.0f, float p = 0.0f,
              float cb = 0.0f, float f = 0.0f, float wt = 100.0f);

    float getWeightG() const { return weightG; }
    void setWeightG(float wt);

    string getCategory() const override { return "Solid Food"; }
    void display() const override;
    string serialize() const override;
};

#endif // FOOD_ITEM_H
