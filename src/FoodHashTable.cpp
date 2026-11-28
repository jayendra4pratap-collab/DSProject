#include "FoodHashTable.h"
#include <cctype>

using namespace std;

string FoodHashTable::toLowerKey(const string& s) const {
    string res = s;
    for (size_t i = 0; i < res.length(); i++) {
        res[i] = tolower(static_cast<unsigned char>(res[i]));
    }
    return res;
}

unsigned int FoodHashTable::hashFunction(const string& key) const {
    string lower = toLowerKey(key);
    unsigned long hash = 5381;
    for (size_t i = 0; i < lower.length(); i++) {
        hash = ((hash << 5) + hash) + static_cast<unsigned char>(lower[i]); // hash * 33 + c
    }
    return static_cast<unsigned int>(hash % TABLE_SIZE);
}

FoodHashTable::FoodHashTable() : totalItems(0) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i] = nullptr;
    }
}

FoodHashTable::~FoodHashTable() {
    clear();
}

void FoodHashTable::clear() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* cur = table[i];
        while (cur) {
            HashNode* temp = cur;
            cur = cur->next;
            delete temp;
        }
        table[i] = nullptr;
    }
    totalItems = 0;
}

void FoodHashTable::insert(const FoodItem& item) {
    unsigned int bucket = hashFunction(item.getName());
    string lowerName = toLowerKey(item.getName());

    HashNode* cur = table[bucket];
    while (cur) {
        if (toLowerKey(cur->food.getName()) == lowerName) {
            cur->food = item;
            return;
        }
        cur = cur->next;
    }

    HashNode* newNode = new HashNode(item, table[bucket]);
    table[bucket] = newNode;
    totalItems++;
}

bool FoodHashTable::search(const string& name, FoodItem& result) const {
    unsigned int bucket = hashFunction(name);
    string lowerName = toLowerKey(name);

    HashNode* cur = table[bucket];
    while (cur) {
        if (toLowerKey(cur->food.getName()) == lowerName) {
            result = cur->food;
            return true;
        }
        cur = cur->next;
    }
    return false;
}

bool FoodHashTable::remove(const string& name) {
    unsigned int bucket = hashFunction(name);
    string lowerName = toLowerKey(name);

    HashNode* cur = table[bucket];
    HashNode* prev = nullptr;

    while (cur) {
        if (toLowerKey(cur->food.getName()) == lowerName) {
            if (!prev) {
                table[bucket] = cur->next;
            } else {
                prev->next = cur->next;
            }
            delete cur;
            totalItems--;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}
