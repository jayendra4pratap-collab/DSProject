#include "FoodHeap.h"
#include <algorithm>

using namespace std;

// ================= MaxProteinHeap =================

MaxProteinHeap::MaxProteinHeap() {}

void MaxProteinHeap::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap[index].getProtein() > heap[parent].getProtein()) {
            swap(heap[index], heap[parent]);
            index = parent;
        } else {
            break;
        }
    }
}

void MaxProteinHeap::heapifyDown(int index) {
    int n = static_cast<int>(heap.size());
    while (true) {
        int largest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < n && heap[left].getProtein() > heap[largest].getProtein()) {
            largest = left;
        }
        if (right < n && heap[right].getProtein() > heap[largest].getProtein()) {
            largest = right;
        }

        if (largest != index) {
            swap(heap[index], heap[largest]);
            index = largest;
        } else {
            break;
        }
    }
}

void MaxProteinHeap::insert(const FoodItem& item) {
    heap.push_back(item);
    heapifyUp(static_cast<int>(heap.size()) - 1);
}

bool MaxProteinHeap::extractMax(FoodItem& maxItem) {
    if (heap.empty()) return false;
    maxItem = heap[0];
    heap[0] = heap.back();
    heap.pop_back();
    if (!heap.empty()) {
        heapifyDown(0);
    }
    return true;
}

bool MaxProteinHeap::peekMax(FoodItem& maxItem) const {
    if (heap.empty()) return false;
    maxItem = heap[0];
    return true;
}

vector<FoodItem> MaxProteinHeap::getTopK(int k) const {
    vector<FoodItem> result;
    MaxProteinHeap temp = *this;
    FoodItem item;
    while (k > 0 && temp.extractMax(item)) {
        result.push_back(item);
        k--;
    }
    return result;
}

void MaxProteinHeap::displayTopK(int k) const {
    vector<FoodItem> topList = getTopK(k);
    if (topList.empty()) {
        cout << "\n[!] No foods available for recommendation.\n";
        return;
    }

    cout << "\n========================================================================================\n";
    cout << "                             TOP HIGH-PROTEIN FOODS                                     \n";
    cout << "========================================================================================\n";
    cout << left << setw(6) << "Rank"
         << setw(24) << "Food Item"
         << setw(14) << "Category"
         << right << setw(11) << "Protein"
         << setw(12) << "Calories"
         << setw(12) << "P/Cal Ratio" << "\n";
    cout << "----------------------------------------------------------------------------------------\n";

    for (size_t i = 0; i < topList.size(); i++) {
        const FoodItem& item = topList[i];
        float ratio = (item.getCalories() > 0) ? (item.getProtein() / item.getCalories()) * 100.0f : 0.0f;
        cout << left << setw(6) << (i + 1)
             << setw(24) << item.getName()
             << setw(14) << item.getCategory()
             << right << setw(10) << fixed << setprecision(1) << item.getProtein() << "g"
             << setw(11) << item.getCalories() << " kcal"
             << setw(11) << fixed << setprecision(1) << ratio << "%\n";
    }
    cout << "========================================================================================\n";
}

// ================= MinCalorieHeap =================

MinCalorieHeap::MinCalorieHeap() {}

void MinCalorieHeap::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap[index].getCalories() < heap[parent].getCalories()) {
            swap(heap[index], heap[parent]);
            index = parent;
        } else {
            break;
        }
    }
}

void MinCalorieHeap::heapifyDown(int index) {
    int n = static_cast<int>(heap.size());
    while (true) {
        int smallest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < n && heap[left].getCalories() < heap[smallest].getCalories()) {
            smallest = left;
        }
        if (right < n && heap[right].getCalories() < heap[smallest].getCalories()) {
            smallest = right;
        }

        if (smallest != index) {
            swap(heap[index], heap[smallest]);
            index = smallest;
        } else {
            break;
        }
    }
}

void MinCalorieHeap::insert(const FoodItem& item) {
    heap.push_back(item);
    heapifyUp(static_cast<int>(heap.size()) - 1);
}

bool MinCalorieHeap::extractMin(FoodItem& minItem) {
    if (heap.empty()) return false;
    minItem = heap[0];
    heap[0] = heap.back();
    heap.pop_back();
    if (!heap.empty()) {
        heapifyDown(0);
    }
    return true;
}

bool MinCalorieHeap::peekMin(FoodItem& minItem) const {
    if (heap.empty()) return false;
    minItem = heap[0];
    return true;
}

vector<FoodItem> MinCalorieHeap::getTopK(int k) const {
    vector<FoodItem> result;
    MinCalorieHeap temp = *this;
    FoodItem item;
    while (k > 0 && temp.extractMin(item)) {
        result.push_back(item);
        k--;
    }
    return result;
}

void MinCalorieHeap::displayTopK(int k) const {
    vector<FoodItem> topList = getTopK(k);
    if (topList.empty()) {
        cout << "\n[!] No foods available for recommendation.\n";
        return;
    }

    cout << "\n========================================================================================\n";
    cout << "                              TOP LOW-CALORIE FOODS                                     \n";
    cout << "========================================================================================\n";
    cout << left << setw(6) << "Rank"
         << setw(24) << "Food Item"
         << setw(14) << "Category"
         << right << setw(12) << "Calories"
         << setw(11) << "Carbs"
         << setw(11) << "Fat" << "\n";
    cout << "----------------------------------------------------------------------------------------\n";

    for (size_t i = 0; i < topList.size(); i++) {
        const FoodItem& item = topList[i];
        cout << left << setw(6) << (i + 1)
             << setw(24) << item.getName()
             << setw(14) << item.getCategory()
             << right << setw(11) << fixed << setprecision(1) << item.getCalories() << " kcal"
             << setw(10) << item.getCarbs() << "g"
             << setw(10) << item.getFat() << "g\n";
    }
    cout << "========================================================================================\n";
}
