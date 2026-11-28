#include <iostream>
#include <cassert>
#include <cmath>
#include <vector>
#include "FoodItem.h"
#include "User.h"
#include "MealNode.h"
#include "MealLog.h"
#include "FoodDatabase.h"
#include "MealActionStack.h"
#include "MealReminderQueue.h"
#include "FoodHashTable.h"
#include "FoodBST.h"
#include "FoodHeap.h"

using namespace std;

// Simple testing assertions with colored feedback
int testsPassed = 0;
int testsTotal = 0;

void assertTest(bool condition, const string& testName) {
    testsTotal++;
    if (condition) {
        testsPassed++;
        cout << " [PASS] " << testName << "\n";
    } else {
        cout << " [FAIL] " << testName << "\n";
    }
}

void testOOPAndInheritance() {
    cout << "\n=== Testing OOP, Inheritance & Polymorphism ===\n";
    FoodItem generic("Apple", 95.0f, 0.5f, 25.0f, 0.3f);
    Beverage bev("Green Tea", 2.0f, 0.2f, 0.5f, 0.0f, 250.0f);
    SolidFood solid("Chicken Breast", 165.0f, 31.0f, 0.0f, 3.6f, 100.0f);

    assertTest(generic.getCategory() == "General", "Base class getCategory() returns General");
    assertTest(bev.getCategory() == "Beverage", "Beverage getCategory() returns Beverage");
    assertTest(solid.getCategory() == "Solid Food", "SolidFood getCategory() returns Solid Food");

    // Polymorphism test via base pointer
    FoodItem* ptr1 = &bev;
    FoodItem* ptr2 = &solid;
    assertTest(ptr1->getCategory() == "Beverage", "Virtual function dispatch for Beverage via FoodItem*");
    assertTest(ptr2->getCategory() == "Solid Food", "Virtual function dispatch for SolidFood via FoodItem*");

    // Operator Overloading test
    FoodItem sum = generic + solid;
    assertTest(fabs(sum.getCalories() - 260.0f) < 0.001f, "operator+ sums calories accurately (95 + 165 = 260)");
    assertTest(fabs(sum.getProtein() - 31.5f) < 0.001f, "operator+ sums protein accurately (0.5 + 31 = 31.5)");
}

void testUserBMRAndTDEE() {
    cout << "\n=== Testing User BMR & TDEE Calculations ===\n";
    // Male: 70kg, 175cm, 20yo
    // BMR = 10*70 + 6.25*175 - 5*20 + 5 = 700 + 1093.75 - 100 + 5 = 1698.75
    User maleUser("Arush", 20, 'M', 175.0f, 70.0f, 1, 1);
    float maleBmr = maleUser.calculateBMR();
    assertTest(fabs(maleBmr - 1698.75f) < 0.01f, "Mifflin-St Jeor BMR for Male matches formula (1698.75 kcal)");

    // Female: 60kg, 165cm, 22yo
    // BMR = 10*60 + 6.25*165 - 5*22 - 161 = 600 + 1031.25 - 110 - 161 = 1360.25
    User femaleUser("Priya", 22, 'F', 165.0f, 60.0f, 2, 0);
    float femaleBmr = femaleUser.calculateBMR();
    assertTest(fabs(femaleBmr - 1360.25f) < 0.01f, "Mifflin-St Jeor BMR for Female matches formula (1360.25 kcal)");

    // TDEE: male with activityLevel 1 (factor 1.375) -> 1698.75 * 1.375 = 2335.78125
    float maleTdee = maleUser.calculateTDEE();
    assertTest(fabs(maleTdee - (1698.75f * 1.375f)) < 0.05f, "TDEE calculation with light activity factor 1.375");

    // Goal adjustment: fitnessGoal = 1 (-400 kcal)
    float target = maleUser.calculateDailyTargetCalories();
    assertTest(fabs(target - (maleTdee - 400.0f)) < 0.05f, "Daily target calories with deficit for fat loss");
}

void testLinkedListOperations() {
    cout << "\n=== Testing Singly Linked List (MealLog) ===\n";
    MealLog log;
    assertTest(log.isEmpty(), "Linked List is initially empty");
    assertTest(log.getCount() == 0, "Initial count is 0");

    FoodItem egg("Boiled Egg", 78.0f, 6.3f, 0.6f, 5.3f);
    FoodItem rice("Brown Rice", 216.0f, 5.0f, 45.0f, 1.8f);
    FoodItem dal("Dal Tadka", 150.0f, 8.5f, 20.0f, 4.0f);

    log.addMeal(egg, 2.0f, "Breakfast", "2026-11-16");
    assertTest(log.getCount() == 1, "Count is 1 after first insertion");
    assertTest(fabs(log.totalCalories() - 156.0f) < 0.01f, "Calories for 2 eggs = 156 kcal");

    log.addMeal(rice, 1.5f, "Lunch", "2026-11-16");
    log.addMeal(dal, 1.0f, "Lunch", "2026-11-16");
    assertTest(log.getCount() == 3, "Count is 3 after three insertions");

    // Search in linked list
    MealNode* found = log.searchMeal("Brown Rice");
    assertTest(found != nullptr && found->food.getName() == "Brown Rice", "Search finds existing meal in Linked List");
    MealNode* notFound = log.searchMeal("Pizza");
    assertTest(notFound == nullptr, "Search returns null for non-existent meal");

    // Total nutrients
    NutrientTotals totals = log.calculateTotals("2026-11-16");
    float expectedCal = (78.0f * 2.0f) + (216.0f * 1.5f) + (150.0f * 1.0f);
    assertTest(fabs(totals.calories - expectedCal) < 0.05f, "Totals calculation across linked list nodes");

    // Deletion: middle element
    bool delRes = log.deleteMeal("Brown Rice");
    assertTest(delRes, "Successfully deleted middle element from Linked List");
    assertTest(log.getCount() == 2, "Count decremented to 2 after deletion");
    assertTest(log.searchMeal("Brown Rice") == nullptr, "Deleted item no longer found");

    // Deletion: head element
    bool delHead = log.deleteMeal("Boiled Egg");
    assertTest(delHead, "Successfully deleted head element from Linked List");
    assertTest(log.getCount() == 1, "Count decremented to 1");

    // Deletion: non-existent element
    bool delMissing = log.deleteMeal("Burger");
    assertTest(!delMissing, "Deleting missing element safely returns false");

    // Clear list (tests destructor logic)
    log.clear();
    assertTest(log.isEmpty(), "Linked List is empty after clear()");
}

void testSearchingAlgorithms() {
    cout << "\n=== Testing Searching Algorithms ===\n";
    FoodItem arr[5] = {
        FoodItem("Apple", 95, 0.5, 25, 0.3),
        FoodItem("Banana", 105, 1.3, 27, 0.4),
        FoodItem("Chicken", 165, 31, 0, 3.6),
        FoodItem("Dal", 150, 8.5, 20, 4),
        FoodItem("Egg", 78, 6.3, 0.6, 5.3)
    };

    // Linear Search
    int linIdx = linearSearch(arr, 5, "Dal");
    assertTest(linIdx == 3, "Linear Search finds 'Dal' at index 3");
    int linMiss = linearSearch(arr, 5, "Pizza");
    assertTest(linMiss == -1, "Linear Search returns -1 for missing item");

    // Binary Search (array is sorted alphabetically by name: Apple, Banana, Chicken, Dal, Egg)
    int binIdx = binarySearch(arr, 5, "Banana");
    assertTest(binIdx == 1, "Binary Search finds 'Banana' at index 1");
    int binEgg = binarySearch(arr, 5, "Egg");
    assertTest(binEgg == 4, "Binary Search finds 'Egg' at index 4");
    int binMiss = binarySearch(arr, 5, "Milk");
    assertTest(binMiss == -1, "Binary Search returns -1 for missing item");
}

void testSortingAlgorithms() {
    cout << "\n=== Testing Sorting Algorithms ===\n";
    FoodItem arr[4] = {
        FoodItem("Apple", 95, 0.5, 25, 0.3),
        FoodItem("Egg", 78, 6.3, 0.6, 5.3),
        FoodItem("Chicken", 165, 31.0, 0, 3.6),
        FoodItem("Rice", 216, 5.0, 45, 1.8)
    };

    // 1. Bubble Sort descending by calories: Rice (216) -> Chicken (165) -> Apple (95) -> Egg (78)
    bubbleSortByCalories(arr, 4, true);
    assertTest(arr[0].getName() == "Rice" && arr[3].getName() == "Egg",
               "Bubble Sort correctly ranks foods by calories descending");

    // 2. Selection Sort descending by protein: Chicken (31) -> Egg (6.3) -> Rice (5.0) -> Apple (0.5)
    selectionSortByProtein(arr, 4, true);
    assertTest(arr[0].getName() == "Chicken" && arr[3].getName() == "Apple",
               "Selection Sort correctly ranks foods by protein descending");

    // 3. Insertion Sort descending by carbs: Rice (45) -> Apple (25) -> Egg (0.6) -> Chicken (0)
    insertionSortByCarbs(arr, 4, true);
    assertTest(arr[0].getName() == "Rice" && arr[3].getName() == "Chicken",
               "Insertion Sort correctly ranks foods by carbs descending");
}

void testStackUndo() {
    cout << "\n=== Testing Stack (Undo Operation) ===\n";
    MealActionStack actionStack;
    assertTest(actionStack.isEmpty(), "Stack is initially empty");

    MealLog log;
    FoodItem oats("Oatmeal", 150.0f, 5.0f, 27.0f, 2.5f);
    FoodItem milk("Whole Milk", 150.0f, 8.0f, 12.0f, 8.0f);

    // 1. Log a meal and push action to stack
    log.addMeal(oats, 1.0f, "Breakfast", "2026-11-16");
    actionStack.push(MealAction(ACTION_ADD, oats, 1.0f, "Breakfast", "2026-11-16"));
    assertTest(actionStack.size() == 1, "Stack size is 1 after pushing add action");
    assertTest(log.getCount() == 1, "MealLog has 1 entry");

    // 2. Undo addition
    bool undoRes = actionStack.undoLastAction(log);
    assertTest(undoRes, "undoLastAction returns true for ADD reversal");
    assertTest(log.getCount() == 0, "MealLog has 0 entries after undoing addition");
    assertTest(actionStack.isEmpty(), "Stack is empty after undo");

    // 3. Undo deletion
    log.addMeal(milk, 1.0f, "Breakfast", "2026-11-16");
    actionStack.push(MealAction(ACTION_DELETE, milk, 1.0f, "Breakfast", "2026-11-16"));
    log.deleteMeal("Whole Milk");
    assertTest(log.getCount() == 0, "MealLog count is 0 after deletion");
    bool undoDel = actionStack.undoLastAction(log);
    assertTest(undoDel, "undoLastAction returns true for DELETE reversal");
    assertTest(log.getCount() == 1, "MealLog restored to 1 entry after undoing deletion");
    assertTest(log.searchMeal("Whole Milk") != nullptr, "Whole Milk successfully re-inserted via Stack undo");
}

void testQueueReminders() {
    cout << "\n=== Testing Queue (Meal Reminders) ===\n";
    MealReminderQueue reminderQ;
    assertTest(reminderQ.isEmpty(), "Queue is initially empty");

    reminderQ.enqueue(MealReminder("08:00 AM", "Breakfast", "Oats & Eggs"));
    reminderQ.enqueue(MealReminder("01:00 PM", "Lunch", "Rice & Dal"));
    reminderQ.enqueue(MealReminder("08:00 PM", "Dinner", "Roti & Salad"));
    assertTest(reminderQ.size() == 3, "Queue size is 3 after 3 enqueues");

    // FIFO Verification
    MealReminder first;
    assertTest(reminderQ.peek(first) && first.mealCategory == "Breakfast", "Queue peek returns first enqueued item (Breakfast)");

    MealReminder d1, d2, d3;
    reminderQ.dequeue(d1);
    reminderQ.dequeue(d2);
    reminderQ.dequeue(d3);
    assertTest(d1.mealCategory == "Breakfast" && d2.mealCategory == "Lunch" && d3.mealCategory == "Dinner",
               "Queue dequeues in exact FIFO order (Breakfast -> Lunch -> Dinner)");
    assertTest(reminderQ.isEmpty(), "Queue is empty after 3 dequeues");

    // Pre-loaded default reminders
    reminderQ.loadDefaultReminders();
    assertTest(reminderQ.size() == 5, "Default reminders queue contains 5 daily eating intervals");
}

void testHashTable() {
    cout << "\n=== Testing Hash Table (Fast Food Search O(1)) ===\n";
    FoodHashTable hTable;
    assertTest(hTable.size() == 0, "Hash Table initially empty");

    FoodItem chicken("Chicken Breast", 165.0f, 31.0f, 0.0f, 3.6f);
    FoodItem paneer("Paneer Tikka", 260.0f, 18.0f, 6.0f, 19.0f);
    FoodItem tea("Green Tea", 2.0f, 0.2f, 0.5f, 0.0f);

    hTable.insert(chicken);
    hTable.insert(paneer);
    hTable.insert(tea);
    assertTest(hTable.size() == 3, "Hash Table size is 3 after insertions");

    // O(1) Search test
    FoodItem res;
    bool foundChicken = hTable.search("Chicken Breast", res);
    assertTest(foundChicken && fabs(res.getProtein() - 31.0f) < 0.01f, "Hash Table search retrieves Chicken Breast accurately");

    // Case-insensitive search test
    bool foundCase = hTable.search("green tea", res);
    assertTest(foundCase && fabs(res.getCalories() - 2.0f) < 0.01f, "Hash Table supports case-insensitive search");

    // Missing element test
    bool foundMissing = hTable.search("Pizza", res);
    assertTest(!foundMissing, "Hash Table safely returns false for missing item");

    // Removal test
    bool remRes = hTable.remove("Paneer Tikka");
    assertTest(remRes, "Hash Table remove returns true for existing key");
    assertTest(hTable.size() == 2, "Hash Table size decremented to 2");
    assertTest(!hTable.search("Paneer Tikka", res), "Removed key cannot be retrieved from Hash Table");
}

void testBinarySearchTree() {
    cout << "\n=== Testing Binary Search Tree (BST) ===\n";
    FoodBST bst;
    assertTest(bst.isEmpty(), "BST is initially empty");

    FoodItem dal("Dal Tadka", 150.0f, 8.5f, 20.0f, 4.0f);
    FoodItem apple("Apple", 95.0f, 0.5f, 25.0f, 0.3f);
    FoodItem egg("Boiled Egg", 78.0f, 6.3f, 0.6f, 5.3f);
    FoodItem rice("Brown Rice", 216.0f, 5.0f, 45.0f, 1.8f);

    bst.insert(dal);
    bst.insert(apple);
    bst.insert(egg);
    bst.insert(rice);
    assertTest(bst.size() == 4, "BST size is 4 after 4 insertions");

    // In-order traversal must yield alphabetically sorted order
    // Order: Apple -> Boiled Egg -> Brown Rice -> Dal Tadka
    vector<FoodItem> inOrder = bst.getInOrder();
    assertTest(inOrder.size() == 4, "In-order traversal returns 4 items");
    assertTest(inOrder[0].getName() == "Apple" && inOrder[1].getName() == "Boiled Egg" &&
               inOrder[2].getName() == "Brown Rice" && inOrder[3].getName() == "Dal Tadka",
               "BST In-order traversal yields strictly alphabetical sequence");

    // Search in BST
    FoodItem foundFood;
    assertTest(bst.search("Apple", foundFood) && fabs(foundFood.getCalories() - 95.0f) < 0.01f,
               "BST search locates 'Apple' successfully");
    assertTest(!bst.search("Pizza", foundFood), "BST search returns false for non-existent item");

    // BST Deletion (root / 2 children case)
    bool delDal = bst.deleteFood("Dal Tadka");
    assertTest(delDal, "BST successfully deletes node with children");
    assertTest(bst.size() == 3, "BST size decremented to 3");
    assertTest(!bst.search("Dal Tadka", foundFood), "Deleted food no longer present in BST");
}

void testPriorityQueueHeaps() {
    cout << "\n=== Testing Priority Queue / Heaps (Recommendations) ===\n";

    // 1. Max-Heap for High Protein
    MaxProteinHeap maxHeap;
    maxHeap.insert(FoodItem("Rice", 216.0f, 5.0f, 45.0f, 1.8f));
    maxHeap.insert(FoodItem("Chicken", 165.0f, 31.0f, 0.0f, 3.6f));
    maxHeap.insert(FoodItem("Egg", 78.0f, 6.3f, 0.6f, 5.3f));
    maxHeap.insert(FoodItem("Whey", 120.0f, 24.0f, 3.0f, 1.5f));

    FoodItem topProtein;
    assertTest(maxHeap.peekMax(topProtein) && topProtein.getName() == "Chicken",
               "Max-Heap peek returns highest protein food (Chicken, 31g)");

    FoodItem ext1, ext2;
    maxHeap.extractMax(ext1);
    maxHeap.extractMax(ext2);
    assertTest(ext1.getName() == "Chicken" && ext2.getName() == "Whey",
               "Max-Heap extracts in descending order of protein (Chicken 31g -> Whey 24g)");

    // 2. Min-Heap for Low Calorie
    MinCalorieHeap minHeap;
    minHeap.insert(FoodItem("Paneer", 260.0f, 18.0f, 6.0f, 19.0f));
    minHeap.insert(FoodItem("Green Tea", 2.0f, 0.2f, 0.5f, 0.0f));
    minHeap.insert(FoodItem("Egg", 78.0f, 6.3f, 0.6f, 5.3f));

    FoodItem lowestCal;
    assertTest(minHeap.peekMin(lowestCal) && lowestCal.getName() == "Green Tea",
               "Min-Heap peek returns lowest calorie food (Green Tea, 2 kcal)");

    FoodItem cal1, cal2;
    minHeap.extractMin(cal1);
    minHeap.extractMin(cal2);
    assertTest(cal1.getName() == "Green Tea" && cal2.getName() == "Egg",
               "Min-Heap extracts in ascending order of calories (Green Tea 2 kcal -> Egg 78 kcal)");
}

int main() {
    cout << "=======================================================\n";
    cout << "           DIET TRACKER - AUTOMATED TEST SUITE        \n";
    cout << "=======================================================\n";

    testOOPAndInheritance();
    testUserBMRAndTDEE();
    testLinkedListOperations();
    testSearchingAlgorithms();
    testSortingAlgorithms();
    testStackUndo();
    testQueueReminders();
    testHashTable();
    testBinarySearchTree();
    testPriorityQueueHeaps();

    cout << "\n=======================================================\n";
    cout << " TEST SUMMARY: " << testsPassed << " / " << testsTotal << " tests passed.\n";
    if (testsPassed == testsTotal) {
        cout << " ALL TESTS PASSED SUCCESSFULLY! [OK]\n";
    } else {
        cout << " SOME TESTS FAILED.\n";
    }
    cout << "=======================================================\n";

    return (testsPassed == testsTotal) ? 0 : 1;
}
