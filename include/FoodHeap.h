#ifndef FOOD_HEAP_H
#define FOOD_HEAP_H

#include "FoodItem.h"
#include <vector>
#include <string>
#include <iostream>
#include <iomanip>

using namespace std;

// 1. Max-Heap for Highest Protein Recommendations
class MaxProteinHeap {
private:
    vector<FoodItem> heap;

    void heapifyUp(int index);
    void heapifyDown(int index);

public:
    MaxProteinHeap();

    void insert(const FoodItem& item);
    bool extractMax(FoodItem& maxItem);
    bool peekMax(FoodItem& maxItem) const;
    int size() const { return static_cast<int>(heap.size()); }
    bool isEmpty() const { return heap.empty(); }
    void clear() { heap.clear(); }

    // Generates Top-K Protein Recommendations
    vector<FoodItem> getTopK(int k) const;
    void displayTopK(int k = 5) const;
};

// 2. Min-Heap for Lowest Calorie Recommendations
class MinCalorieHeap {
private:
    vector<FoodItem> heap;

    void heapifyUp(int index);
    void heapifyDown(int index);

public:
    MinCalorieHeap();

    void insert(const FoodItem& item);
    bool extractMin(FoodItem& minItem);
    bool peekMin(FoodItem& minItem) const;
    int size() const { return static_cast<int>(heap.size()); }
    bool isEmpty() const { return heap.empty(); }
    void clear() { heap.clear(); }

    // Generates Top-K Lowest Calorie Recommendations
    vector<FoodItem> getTopK(int k) const;
    void displayTopK(int k = 5) const;
};

#endif // FOOD_HEAP_H
