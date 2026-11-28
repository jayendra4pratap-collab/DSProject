#include "FoodDatabase.h"
#include <fstream>
#include <sstream>
#include <cctype>

using namespace std;

namespace {
    string toLowerStr(const string& s) {
        string res = s;
        for (size_t i = 0; i < res.length(); i++) {
            res[i] = tolower(static_cast<unsigned char>(res[i]));
        }
        return res;
    }
}

// ================= Algorithm Implementations =================

// 1. Linear Search
int linearSearch(const FoodItem arr[], int n, const string& key) {
    string lowerKey = toLowerStr(key);
    for (int i = 0; i < n; i++) {
        if (toLowerStr(arr[i].getName()) == lowerKey) {
            return i;
        }
    }
    return -1;
}

// 2. Binary Search (requires array sorted by name)
int binarySearch(FoodItem arr[], int n, const string& key) {
    string lowerKey = toLowerStr(key);
    int low = 0;
    int high = n - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        string midName = toLowerStr(arr[mid].getName());

        if (midName == lowerKey) {
            return mid;
        } else if (midName < lowerKey) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

// 3. Bubble Sort by Calories
void bubbleSortByCalories(FoodItem arr[], int n, bool descending) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            bool condition = descending ? (arr[j].getCalories() < arr[j + 1].getCalories())
                                        : (arr[j].getCalories() > arr[j + 1].getCalories());
            if (condition) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

// 4. Selection Sort by Protein
void selectionSortByProtein(FoodItem arr[], int n, bool descending) {
    for (int i = 0; i < n - 1; i++) {
        int targetIdx = i;
        for (int j = i + 1; j < n; j++) {
            bool condition = descending ? (arr[j].getProtein() > arr[targetIdx].getProtein())
                                        : (arr[j].getProtein() < arr[targetIdx].getProtein());
            if (condition) {
                targetIdx = j;
            }
        }
        if (targetIdx != i) {
            swap(arr[i], arr[targetIdx]);
        }
    }
}

// 5. Insertion Sort by Carbohydrates
void insertionSortByCarbs(FoodItem arr[], int n, bool descending) {
    for (int i = 1; i < n; i++) {
        FoodItem key = arr[i];
        int j = i - 1;

        if (descending) {
            while (j >= 0 && arr[j].getCarbs() < key.getCarbs()) {
                arr[j + 1] = arr[j];
                j--;
            }
        } else {
            while (j >= 0 && arr[j].getCarbs() > key.getCarbs()) {
                arr[j + 1] = arr[j];
                j--;
            }
        }
        arr[j + 1] = key;
    }
}

// ================= FoodDatabase Class =================

FoodDatabase::FoodDatabase() {}

void FoodDatabase::addFood(const FoodItem& item) {
    foods.push_back(item);
}

bool FoodDatabase::removeFood(const string& name) {
    int idx = searchLinear(name);
    if (idx != -1) {
        foods.erase(foods.begin() + idx);
        return true;
    }
    return false;
}

const FoodItem* FoodDatabase::getFood(int index) const {
    if (index >= 0 && index < static_cast<int>(foods.size())) {
        return &foods[index];
    }
    return nullptr;
}

int FoodDatabase::searchLinear(const string& key) const {
    if (foods.empty()) return -1;
    return linearSearch(foods.data(), static_cast<int>(foods.size()), key);
}

int FoodDatabase::searchBinary(const string& key) {
    if (foods.empty()) return -1;

    // Standard bubble sort by name alphabetically
    int n = static_cast<int>(foods.size());
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (toLowerStr(foods[j].getName()) > toLowerStr(foods[j + 1].getName())) {
                swap(foods[j], foods[j + 1]);
            }
        }
    }

    return binarySearch(foods.data(), n, key);
}

vector<FoodItem> FoodDatabase::getSortedByCaloriesBubble(bool descending) const {
    vector<FoodItem> copy = foods;
    if (!copy.empty()) {
        bubbleSortByCalories(copy.data(), static_cast<int>(copy.size()), descending);
    }
    return copy;
}

vector<FoodItem> FoodDatabase::getSortedByProteinSelection(bool descending) const {
    vector<FoodItem> copy = foods;
    if (!copy.empty()) {
        selectionSortByProtein(copy.data(), static_cast<int>(copy.size()), descending);
    }
    return copy;
}

vector<FoodItem> FoodDatabase::getSortedByCarbsInsertion(bool descending) const {
    vector<FoodItem> copy = foods;
    if (!copy.empty()) {
        insertionSortByCarbs(copy.data(), static_cast<int>(copy.size()), descending);
    }
    return copy;
}

void FoodDatabase::displayTable(const vector<FoodItem>& list) const {
    if (list.empty()) {
        cout << "\n[!] No food items to display.\n";
        return;
    }

    cout << "\n----------------------------------------------------------------------------------------------------\n";
    cout << left << setw(4) << "#"
         << setw(22) << "Food Name"
         << setw(14) << "Category"
         << right << setw(12) << "Calories"
         << setw(11) << "Protein"
         << setw(11) << "Carbs"
         << setw(10) << "Fat"
         << setw(14) << "Portion" << "\n";
    cout << "----------------------------------------------------------------------------------------------------\n";

    for (size_t i = 0; i < list.size(); i++) {
        const FoodItem& item = list[i];
        cout << left << setw(4) << (i + 1)
             << setw(22) << item.getName()
             << setw(14) << item.getCategory()
             << right << setw(8) << fixed << setprecision(1) << item.getCalories() << " kcal"
             << setw(9) << fixed << setprecision(1) << item.getProtein() << "g"
             << setw(9) << fixed << setprecision(1) << item.getCarbs() << "g"
             << setw(8) << fixed << setprecision(1) << item.getFat() << "g"
             << setw(14) << item.getPortion() << "\n";
    }
    cout << "----------------------------------------------------------------------------------------------------\n";
}

void FoodDatabase::displayAll() const {
    displayTable(foods);
}

bool FoodDatabase::saveToFile(const string& filename) const {
    ofstream out(filename.c_str());
    if (!out.is_open()) return false;

    for (size_t i = 0; i < foods.size(); i++) {
        out << foods[i].serialize() << "\n";
    }
    out.close();
    return true;
}

bool FoodDatabase::loadFromFile(const string& filename) {
    ifstream in(filename.c_str());
    if (!in.is_open()) return false;

    foods.clear();
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string cat, name, calStr, pStr, cbStr, fStr, extraStr;

        if (getline(ss, cat, '|') &&
            getline(ss, name, '|') &&
            getline(ss, calStr, '|') &&
            getline(ss, pStr, '|') &&
            getline(ss, cbStr, '|') &&
            getline(ss, fStr, '|') &&
            getline(ss, extraStr)) {

            float c = stof(calStr);
            float p = stof(pStr);
            float cb = stof(cbStr);
            float f = stof(fStr);
            float extra = stof(extraStr);

            if (cat == "Beverage") {
                foods.push_back(Beverage(name, c, p, cb, f, extra));
            } else if (cat == "Solid Food") {
                foods.push_back(SolidFood(name, c, p, cb, f, extra));
            } else {
                foods.push_back(FoodItem(name, c, p, cb, f));
            }
        }
    }
    in.close();
    return true;
}
