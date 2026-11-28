#ifndef FOOD_BST_H
#define FOOD_BST_H

#include "FoodItem.h"
#include <string>
#include <iostream>
#include <iomanip>
#include <vector>

using namespace std;

struct BSTNode {
    FoodItem food;
    BSTNode* left;
    BSTNode* right;

    BSTNode(const FoodItem& f, BSTNode* l = nullptr, BSTNode* r = nullptr)
        : food(f), left(l), right(r) {}
};

class FoodBST {
private:
    BSTNode* root;
    int nodeCount;

    BSTNode* insertHelper(BSTNode* node, const FoodItem& item);
    BSTNode* searchHelper(BSTNode* node, const string& lowerKey) const;
    BSTNode* deleteHelper(BSTNode* node, const string& lowerKey, bool& deleted);
    BSTNode* findMinNode(BSTNode* node) const;
    void inOrderHelper(BSTNode* node, vector<FoodItem>& result) const;
    void destroyTree(BSTNode* node);
    string toLowerKey(const string& s) const;

public:
    FoodBST();
    ~FoodBST();

    void insert(const FoodItem& item);
    bool search(const string& name, FoodItem& result) const;
    bool deleteFood(const string& name);

    vector<FoodItem> getInOrder() const;
    void displayInOrder() const;

    int size() const { return nodeCount; }
    bool isEmpty() const { return root == nullptr; }
    void clear();
};

#endif // FOOD_BST_H
