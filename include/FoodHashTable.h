#ifndef FOOD_HASH_TABLE_H
#define FOOD_HASH_TABLE_H

#include "FoodItem.h"
#include <string>
#include <iostream>

using namespace std;

struct HashNode {
    FoodItem food;
    HashNode* next;

    HashNode(const FoodItem& f, HashNode* n = nullptr)
        : food(f), next(n) {}
};

class FoodHashTable {
private:
    static const int TABLE_SIZE = 17;
    HashNode* table[TABLE_SIZE];
    int totalItems;

    unsigned int hashFunction(const string& key) const;
    string toLowerKey(const string& s) const;

public:
    FoodHashTable();
    ~FoodHashTable();

    void insert(const FoodItem& item);
    bool search(const string& name, FoodItem& result) const;
    bool remove(const string& name);

    int size() const { return totalItems; }
    void clear();
};

#endif // FOOD_HASH_TABLE_H
