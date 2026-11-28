#include "FoodBST.h"
#include <cctype>

using namespace std;

string FoodBST::toLowerKey(const string& s) const {
    string res = s;
    for (size_t i = 0; i < res.length(); i++) {
        res[i] = tolower(static_cast<unsigned char>(res[i]));
    }
    return res;
}

FoodBST::FoodBST() : root(nullptr), nodeCount(0) {}

FoodBST::~FoodBST() {
    clear();
}

void FoodBST::clear() {
    destroyTree(root);
    root = nullptr;
    nodeCount = 0;
}

void FoodBST::destroyTree(BSTNode* node) {
    if (node) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

BSTNode* FoodBST::insertHelper(BSTNode* node, const FoodItem& item) {
    if (!node) {
        nodeCount++;
        return new BSTNode(item);
    }

    string key = toLowerKey(item.getName());
    string nodeKey = toLowerKey(node->food.getName());

    if (key < nodeKey) {
        node->left = insertHelper(node->left, item);
    } else if (key > nodeKey) {
        node->right = insertHelper(node->right, item);
    } else {
        node->food = item;
    }
    return node;
}

void FoodBST::insert(const FoodItem& item) {
    root = insertHelper(root, item);
}

BSTNode* FoodBST::searchHelper(BSTNode* node, const string& lowerKey) const {
    if (!node) return nullptr;

    string nodeKey = toLowerKey(node->food.getName());
    if (lowerKey == nodeKey) {
        return node;
    } else if (lowerKey < nodeKey) {
        return searchHelper(node->left, lowerKey);
    } else {
        return searchHelper(node->right, lowerKey);
    }
}

bool FoodBST::search(const string& name, FoodItem& result) const {
    BSTNode* res = searchHelper(root, toLowerKey(name));
    if (res) {
        result = res->food;
        return true;
    }
    return false;
}

BSTNode* FoodBST::findMinNode(BSTNode* node) const {
    while (node && node->left) {
        node = node->left;
    }
    return node;
}

BSTNode* FoodBST::deleteHelper(BSTNode* node, const string& lowerKey, bool& deleted) {
    if (!node) return nullptr;

    string nodeKey = toLowerKey(node->food.getName());
    if (lowerKey < nodeKey) {
        node->left = deleteHelper(node->left, lowerKey, deleted);
    } else if (lowerKey > nodeKey) {
        node->right = deleteHelper(node->right, lowerKey, deleted);
    } else {
        deleted = true;
        if (!node->left) {
            BSTNode* temp = node->right;
            delete node;
            nodeCount--;
            return temp;
        } else if (!node->right) {
            BSTNode* temp = node->left;
            delete node;
            nodeCount--;
            return temp;
        }

        BSTNode* temp = findMinNode(node->right);
        node->food = temp->food;
        node->right = deleteHelper(node->right, toLowerKey(temp->food.getName()), deleted);
    }
    return node;
}

bool FoodBST::deleteFood(const string& name) {
    bool deleted = false;
    root = deleteHelper(root, toLowerKey(name), deleted);
    return deleted;
}

void FoodBST::inOrderHelper(BSTNode* node, vector<FoodItem>& result) const {
    if (node) {
        inOrderHelper(node->left, result);
        result.push_back(node->food);
        inOrderHelper(node->right, result);
    }
}

vector<FoodItem> FoodBST::getInOrder() const {
    vector<FoodItem> result;
    inOrderHelper(root, result);
    return result;
}

void FoodBST::displayInOrder() const {
    vector<FoodItem> sorted = getInOrder();
    if (sorted.empty()) {
        cout << "\n[!] Food catalog is empty.\n";
        return;
    }

    cout << "\n========================================================================================\n";
    cout << "                             FOOD CATALOG (ALPHABETICAL)                                \n";
    cout << "========================================================================================\n";
    cout << left << setw(4) << "#"
         << setw(24) << "Food Name"
         << setw(14) << "Category"
         << right << setw(12) << "Calories"
         << setw(11) << "Protein"
         << setw(11) << "Carbs"
         << setw(10) << "Fat" << "\n";
    cout << "----------------------------------------------------------------------------------------\n";

    for (size_t i = 0; i < sorted.size(); i++) {
        const FoodItem& item = sorted[i];
        cout << left << setw(4) << (i + 1)
             << setw(24) << item.getName()
             << setw(14) << item.getCategory()
             << right << setw(8) << fixed << setprecision(1) << item.getCalories() << " kcal"
             << setw(9) << fixed << setprecision(1) << item.getProtein() << "g"
             << setw(9) << fixed << setprecision(1) << item.getCarbs() << "g"
             << setw(8) << fixed << setprecision(1) << item.getFat() << "g\n";
    }
    cout << "========================================================================================\n";
}
