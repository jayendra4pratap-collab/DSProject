#ifndef FOOD_DATABASE_H
#define FOOD_DATABASE_H

#include "FoodItem.h"
#include <vector>
#include <string>

using namespace std;

// Searching and sorting algorithms for food records
int linearSearch(const FoodItem arr[], int n, const string& key);
int binarySearch(FoodItem arr[], int n, const string& key);
void bubbleSortByCalories(FoodItem arr[], int n, bool descending = true);
void selectionSortByProtein(FoodItem arr[], int n, bool descending = true);
void insertionSortByCarbs(FoodItem arr[], int n, bool descending = true);

class FoodDatabase {
private:
    vector<FoodItem> foods;

public:
    FoodDatabase();

    // Core Management
    void addFood(const FoodItem& item);
    bool removeFood(const string& name);
    int getCount() const { return static_cast<int>(foods.size()); }
    const FoodItem* getFood(int index) const;
    const vector<FoodItem>& getAllFoods() const { return foods; }

    // Search Algorithms
    int searchLinear(const string& key) const;
    int searchBinary(const string& key);

    // Sorting Algorithms
    vector<FoodItem> getSortedByCaloriesBubble(bool descending = true) const;
    vector<FoodItem> getSortedByProteinSelection(bool descending = true) const;
    vector<FoodItem> getSortedByCarbsInsertion(bool descending = true) const;

    // Display
    void displayTable(const vector<FoodItem>& list) const;
    void displayAll() const;

    // File Persistence
    bool loadFromFile(const string& filename);
    bool saveToFile(const string& filename) const;
};

#endif // FOOD_DATABASE_H
