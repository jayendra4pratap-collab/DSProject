#include <iostream>
#include <iomanip>
#include <string>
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
#include "Utils.h"

using namespace std;

// File paths
const string FOODS_FILE   = "data/foods.txt";
const string PROFILE_FILE = "data/profile.txt";
const string MEALS_FILE   = "data/meals.txt";

void displayMainMenu() {
    cout << "\n=======================================================\n";
    cout << "                    DIET TRACKER                       \n";
    cout << "=======================================================\n";
    cout << " 1.  View / Update Profile\n";
    cout << " 2.  Add Food to Database\n";
    cout << " 3.  Log a Meal\n";
    cout << " 4.  View / Delete Logged Meals\n";
    cout << " 5.  Undo Last Action\n";
    cout << " 6.  Daily Nutrition Summary\n";
    cout << " 7.  Meal Reminders\n";
    cout << " 8.  Quick Food Search\n";
    cout << " 9.  Browse Food Catalog\n";
    cout << " 10. Dietary Recommendations\n";
    cout << " 11. Nutritional Reports\n";
    cout << " 12. Search Foods & Meal Log\n";
    cout << " 13. Save & Exit\n";
    cout << "=======================================================\n";
}

void syncDataStructures(const FoodDatabase& db, FoodHashTable& hTable,
                        FoodBST& bst, MaxProteinHeap& maxH, MinCalorieHeap& minH) {
    hTable.clear();
    bst.clear();
    maxH.clear();
    minH.clear();

    const vector<FoodItem>& all = db.getAllFoods();
    for (size_t i = 0; i < all.size(); i++) {
        hTable.insert(all[i]);
        bst.insert(all[i]);
        maxH.insert(all[i]);
        minH.insert(all[i]);
    }
}

void handleProfile(User& user) {
    Utils::printHeader("USER PROFILE & NUTRITIONAL TARGETS");
    user.displayProfile();

    cout << "\nDo you want to edit your profile? (y/n): ";
    char choice = Utils::getValidChar("", "ynYN");
    if (choice == 'y' || choice == 'Y') {
        string name = Utils::getValidString("Enter Full Name: ");
        int age = Utils::getValidInt("Enter Age (10 - 100): ", 10, 100);
        char gender = Utils::getValidChar("Enter Gender (M/F): ", "mfMF");
        float height = Utils::getValidFloat("Enter Height in cm (100 - 250): ", 100.0f, 250.0f);
        float weight = Utils::getValidFloat("Enter Weight in kg (30 - 250): ", 30.0f, 250.0f);

        cout << "\nSelect Activity Level:\n";
        cout << " 0. Sedentary (little to no exercise)\n";
        cout << " 1. Lightly Active (light exercise 1-3 days/week)\n";
        cout << " 2. Moderately Active (moderate exercise 3-5 days/week)\n";
        cout << " 3. Very Active (hard exercise 6-7 days/week)\n";
        int activity = Utils::getValidInt("Choice (0 - 3): ", 0, 3);

        cout << "\nSelect Fitness Goal:\n";
        cout << " 0. Weight Maintenance (TDEE)\n";
        cout << " 1. Fat Loss (-400 kcal deficit)\n";
        cout << " 2. Muscle Gain (+300 kcal surplus)\n";
        int goal = Utils::getValidInt("Choice (0 - 2): ", 0, 2);

        user.setName(name);
        user.setAge(age);
        user.setGender(toupper(gender));
        user.setHeight(height);
        user.setWeight(weight);
        user.setActivityLevel(activity);
        user.setFitnessGoal(goal);

        cout << "\n[+] Profile updated successfully!\n";
        user.displayProfile();
    }
    Utils::pausePrompt();
}

void handleAddFood(FoodDatabase& db, FoodHashTable& hTable, FoodBST& bst,
                   MaxProteinHeap& maxH, MinCalorieHeap& minH) {
    Utils::printHeader("ADD NEW FOOD ITEM");
    cout << "Select Category:\n";
    cout << " 1. Solid Food (tracked by weight in grams)\n";
    cout << " 2. Beverage (tracked by volume in ml)\n";
    cout << " 3. General Food Item\n";
    int catChoice = Utils::getValidInt("Choice (1 - 3): ", 1, 3);

    string name = Utils::getValidString("Enter Food Name: ");
    float cal = Utils::getValidFloat("Enter Calories per serving (kcal): ", 0.0f, 5000.0f);
    float pro = Utils::getValidFloat("Enter Protein per serving (g): ", 0.0f, 500.0f);
    float carb = Utils::getValidFloat("Enter Carbohydrates per serving (g): ", 0.0f, 500.0f);
    float fat = Utils::getValidFloat("Enter Fat per serving (g): ", 0.0f, 500.0f);

    FoodItem newItem;
    if (catChoice == 1) {
        float wt = Utils::getValidFloat("Enter Serving Weight in grams: ", 1.0f, 5000.0f);
        SolidFood sFood(name, cal, pro, carb, fat, wt);
        db.addFood(sFood);
        newItem = sFood;
    } else if (catChoice == 2) {
        float vol = Utils::getValidFloat("Enter Serving Volume in ml: ", 1.0f, 5000.0f);
        Beverage bFood(name, cal, pro, carb, fat, vol);
        db.addFood(bFood);
        newItem = bFood;
    } else {
        FoodItem gFood(name, cal, pro, carb, fat);
        db.addFood(gFood);
        newItem = gFood;
    }

    hTable.insert(newItem);
    bst.insert(newItem);
    maxH.insert(newItem);
    minH.insert(newItem);

    cout << "\n[+] \"" << name << "\" added to database successfully!\n";
    Utils::pausePrompt();
}

void handleLogMeal(MealLog& log, const FoodDatabase& db, MealActionStack& stack) {
    Utils::printHeader("LOG A MEAL");
    if (db.getCount() == 0) {
        cout << "[!] Food database is empty. Please add foods first!\n";
        Utils::pausePrompt();
        return;
    }

    cout << "Available Foods in Database:\n";
    db.displayAll();

    int foodIdx = Utils::getValidInt("\nSelect Food # to log (or 0 to cancel): ", 0, db.getCount());
    if (foodIdx == 0) return;

    const FoodItem* selectedFood = db.getFood(foodIdx - 1);
    if (!selectedFood) return;

    cout << "\nSelected: " << selectedFood->getName()
         << " (" << selectedFood->getCalories() << " kcal/serving)\n";

    float servings = Utils::getValidFloat("Enter number of servings (e.g. 1.0, 1.5, 2.0): ", 0.1f, 20.0f);

    cout << "\nSelect Meal Type:\n";
    cout << " 1. Breakfast\n";
    cout << " 2. Lunch\n";
    cout << " 3. Dinner\n";
    cout << " 4. Snack\n";
    int mChoice = Utils::getValidInt("Choice (1 - 4): ", 1, 4);

    string mealType;
    switch (mChoice) {
        case 1: mealType = "Breakfast"; break;
        case 2: mealType = "Lunch"; break;
        case 3: mealType = "Dinner"; break;
        case 4: mealType = "Snack"; break;
    }

    string today = Utils::getCurrentDate();
    cout << "Log for today (" << today << ")? (y/n): ";
    char dChoice = Utils::getValidChar("", "ynYN");
    string mealDate = today;
    if (dChoice == 'n' || dChoice == 'N') {
        mealDate = Utils::getValidString("Enter Date (YYYY-MM-DD): ");
    }

    log.addMeal(*selectedFood, servings, mealType, mealDate);
    stack.push(MealAction(ACTION_ADD, *selectedFood, servings, mealType, mealDate));

    cout << "\n[+] Meal logged successfully!\n";
    cout << "    Entry: " << servings << " serving(s) of " << selectedFood->getName()
         << " (" << (selectedFood->getCalories() * servings) << " kcal) for "
         << mealType << " on " << mealDate << ".\n";

    Utils::pausePrompt();
}

void handleViewDeleteMeals(MealLog& log, MealActionStack& stack) {
    while (true) {
        Utils::printHeader("VIEW / DELETE LOGGED MEALS");
        cout << " 1. View All Logged Meals\n";
        cout << " 2. View Meals for Today (" << Utils::getCurrentDate() << ")\n";
        cout << " 3. View Meals for a Specific Date\n";
        cout << " 4. Delete Meal by Index #\n";
        cout << " 5. Delete Meal by Food Name\n";
        cout << " 6. Return to Main Menu\n";
        cout << "=======================================================\n";
        int choice = Utils::getValidInt("Enter choice (1 - 6): ", 1, 6);

        if (choice == 1) {
            log.display("");
            Utils::pausePrompt();
        } else if (choice == 2) {
            log.display(Utils::getCurrentDate());
            Utils::pausePrompt();
        } else if (choice == 3) {
            string d = Utils::getValidString("Enter Date (YYYY-MM-DD): ");
            log.display(d);
            Utils::pausePrompt();
        } else if (choice == 4) {
            log.display("");
            if (!log.isEmpty()) {
                int idx = Utils::getValidInt("Enter Meal # to delete: ", 1, log.getCount());
                MealNode* target = log.getMealByIndex(idx);
                if (target) {
                    stack.push(MealAction(ACTION_DELETE, target->food, target->quantity, target->mealType, target->date));
                    if (log.deleteMealByIndex(idx)) {
                        cout << "[+] Meal #" << idx << " deleted successfully.\n";
                    } else {
                        cout << "[!] Could not delete meal.\n";
                    }
                }
                Utils::pausePrompt();
            }
        } else if (choice == 5) {
            string name = Utils::getValidString("Enter exact food name to delete: ");
            MealNode* target = log.searchMeal(name);
            if (target) {
                stack.push(MealAction(ACTION_DELETE, target->food, target->quantity, target->mealType, target->date));
                if (log.deleteMeal(name)) {
                    cout << "[+] Meal with food \"" << name << "\" removed successfully.\n";
                } else {
                    cout << "[!] Could not delete meal.\n";
                }
            } else {
                cout << "[!] Food \"" << name << "\" not found in meal log.\n";
            }
            Utils::pausePrompt();
        } else {
            break;
        }
    }
}

void handleUndo(MealActionStack& stack, MealLog& log) {
    Utils::printHeader("UNDO LAST ACTION");
    MealAction topAct;
    if (stack.peek(topAct)) {
        cout << "Last action: "
             << (topAct.type == ACTION_ADD ? "Added meal" : "Deleted meal")
             << " - " << topAct.food.getName()
             << " (" << topAct.quantity << " serving(s) for " << topAct.mealType << ")\n";

        cout << "Undo this action? (y/n): ";
        char confirm = Utils::getValidChar("", "ynYN");
        if (confirm == 'y' || confirm == 'Y') {
            stack.undoLastAction(log);
        } else {
            cout << "Undo cancelled.\n";
        }
    } else {
        cout << "[!] No recent actions available to undo.\n";
    }
    Utils::pausePrompt();
}

void handleDailySummary(const MealLog& log, const User& user) {
    Utils::printHeader("DAILY NUTRITION SUMMARY");
    string today = Utils::getCurrentDate();
    cout << "View summary for today (" << today << ")? (y/n): ";
    char ch = Utils::getValidChar("", "ynYN");
    string targetDate = today;
    if (ch == 'n' || ch == 'N') {
        targetDate = Utils::getValidString("Enter Date (YYYY-MM-DD): ");
    }

    NutrientTotals totals = log.calculateTotals(targetDate);
    float targetCal = user.calculateDailyTargetCalories();
    float diff = totals.calories - targetCal;

    cout << "\n----- SUMMARY (" << targetDate << ") -----\n";
    cout << "Total Calories : " << fixed << setprecision(1) << totals.calories << " kcal\n";
    cout << "Protein        : " << fixed << setprecision(1) << totals.protein << " g  (Target: "
         << user.getTargetProtein() << " g)\n";
    cout << "Carbohydrates  : " << fixed << setprecision(1) << totals.carbs << " g  (Target: "
         << user.getTargetCarbs() << " g)\n";
    cout << "Fat            : " << fixed << setprecision(1) << totals.fat << " g  (Target: "
         << user.getTargetFat() << " g)\n";
    cout << "Daily Target   : " << fixed << setprecision(1) << targetCal << " kcal\n";

    if (diff < 0) {
        cout << "Status         : Deficit of " << fixed << setprecision(1) << (-diff) << " kcal\n";
        if (user.getFitnessGoal() == 1) {
            cout << "Feedback       : You are in a calorie deficit aligned with your fat loss goal.\n";
        } else if (user.getFitnessGoal() == 2) {
            cout << "Feedback       : Below target. Consider adding protein & healthy carbs to support muscle growth.\n";
        } else {
            cout << "Feedback       : Slightly below maintenance target.\n";
        }
    } else if (diff > 0) {
        cout << "Status         : Surplus of " << fixed << setprecision(1) << diff << " kcal\n";
        if (user.getFitnessGoal() == 2) {
            cout << "Feedback       : You are in a caloric surplus supporting muscle recovery and growth.\n";
        } else if (user.getFitnessGoal() == 1) {
            cout << "Feedback       : Notice: Exceeded fat loss calorie target for today.\n";
        } else {
            cout << "Feedback       : Calorie surplus compared to maintenance level.\n";
        }
    } else {
        cout << "Status         : Exactly on Target!\n";
    }

    // Graphical Bar Representation
    cout << "\nCalorie Target Progress:\n[";
    int barWidth = 30;
    int filled = (targetCal > 0) ? static_cast<int>((totals.calories / targetCal) * barWidth) : 0;
    if (filled > barWidth) filled = barWidth;
    for (int i = 0; i < filled; i++) cout << "=";
    for (int i = filled; i < barWidth; i++) cout << " ";
    float pct = (targetCal > 0) ? (totals.calories / targetCal) * 100.0f : 0.0f;
    cout << "] " << fixed << setprecision(1) << pct << "%\n";

    Utils::pausePrompt();
}

void handleMealReminders(MealReminderQueue& queue) {
    while (true) {
        Utils::printHeader("MEAL REMINDERS");
        cout << " 1. View Upcoming Reminders\n";
        cout << " 2. Mark Next Reminder as Complete\n";
        cout << " 3. Add Custom Meal Reminder\n";
        cout << " 4. Reset to Standard Daily Schedule\n";
        cout << " 5. Return to Main Menu\n";
        cout << "=======================================================\n";
        int choice = Utils::getValidInt("Enter choice (1 - 5): ", 1, 5);

        if (choice == 1) {
            queue.displayAll();
            Utils::pausePrompt();
        } else if (choice == 2) {
            MealReminder rem;
            if (queue.dequeue(rem)) {
                cout << "\n[+] Completed Reminder: " << rem.mealCategory << " (" << rem.time << ")\n";
                cout << "    Suggested: " << rem.suggestion << "\n";
            } else {
                cout << "\n[!] No pending reminders.\n";
            }
            Utils::pausePrompt();
        } else if (choice == 3) {
            string t = Utils::getValidString("Enter Time (e.g. 04:00 PM): ");
            string cat = Utils::getValidString("Enter Meal Period (e.g. Pre-Workout Snack): ");
            string sug = Utils::getValidString("Enter Recommended Food: ");
            string tip = Utils::getValidString("Enter Wellness Tip / Note: ");
            queue.enqueue(MealReminder(t, cat, sug, tip));
            cout << "\n[+] Reminder added successfully!\n";
            Utils::pausePrompt();
        } else if (choice == 4) {
            queue.loadDefaultReminders();
            cout << "\n[+] Reset to standard 5-interval daily schedule.\n";
            Utils::pausePrompt();
        } else {
            break;
        }
    }
}

void handleFastHashSearch(const FoodHashTable& hashTable) {
    Utils::printHeader("QUICK FOOD SEARCH");
    string name = Utils::getValidString("Enter Food Name to search: ");
    FoodItem result;
    if (hashTable.search(name, result)) {
        cout << "\n[+] Food Found:\n";
        cout << "--------------------------------------------------------------------------------------\n";
        result.display();
        cout << "\n--------------------------------------------------------------------------------------\n";
    } else {
        cout << "\n[-] \"" << name << "\" not found in the database.\n";
    }
    Utils::pausePrompt();
}

void handleOrganisedBST(FoodBST& bst) {
    while (true) {
        Utils::printHeader("BROWSE FOOD CATALOG");
        cout << " 1. View All Foods Alphabetically\n";
        cout << " 2. Search Food Item\n";
        cout << " 3. Remove Food from Catalog\n";
        cout << " 4. Return to Main Menu\n";
        cout << "=======================================================\n";
        int choice = Utils::getValidInt("Enter choice (1 - 4): ", 1, 4);

        if (choice == 1) {
            bst.displayInOrder();
            Utils::pausePrompt();
        } else if (choice == 2) {
            string name = Utils::getValidString("Enter Food Name to search: ");
            FoodItem result;
            if (bst.search(name, result)) {
                cout << "\n[+] Found in Catalog:\n";
                cout << "--------------------------------------------------------------------------------------\n";
                result.display();
                cout << "\n--------------------------------------------------------------------------------------\n";
            } else {
                cout << "\n[-] \"" << name << "\" was not found in the catalog.\n";
            }
            Utils::pausePrompt();
        } else if (choice == 3) {
            string name = Utils::getValidString("Enter Food Name to remove: ");
            if (bst.deleteFood(name)) {
                cout << "\n[+] \"" << name << "\" removed from catalog.\n";
            } else {
                cout << "\n[-] \"" << name << "\" not found in catalog.\n";
            }
            Utils::pausePrompt();
        } else {
            break;
        }
    }
}

void handleRecommendations(const MaxProteinHeap& maxHeap, const MinCalorieHeap& minHeap) {
    while (true) {
        Utils::printHeader("DIETARY RECOMMENDATIONS");
        cout << " 1. Highest Protein Foods\n";
        cout << " 2. Lowest Calorie Foods\n";
        cout << " 3. Return to Main Menu\n";
        cout << "=======================================================\n";
        int choice = Utils::getValidInt("Enter choice (1 - 3): ", 1, 3);

        if (choice == 1) {
            int k = Utils::getValidInt("How many top-protein items to view? (1 - 15): ", 1, 15);
            maxHeap.displayTopK(k);
            Utils::pausePrompt();
        } else if (choice == 2) {
            int k = Utils::getValidInt("How many lowest-calorie items to view? (1 - 15): ", 1, 15);
            minHeap.displayTopK(k);
            Utils::pausePrompt();
        } else {
            break;
        }
    }
}

void handleSortedReports(const FoodDatabase& db) {
    while (true) {
        Utils::printHeader("NUTRITIONAL REPORTS");
        cout << " 1. Rank Foods by Calories (High to Low)\n";
        cout << " 2. Rank Foods by Protein (High to Low)\n";
        cout << " 3. Rank Foods by Carbohydrates (High to Low)\n";
        cout << " 4. Return to Main Menu\n";
        cout << "=======================================================\n";
        int choice = Utils::getValidInt("Enter choice (1 - 4): ", 1, 4);

        if (choice == 1) {
            cout << "\n=== FOODS RANKED BY CALORIES ===\n";
            vector<FoodItem> sorted = db.getSortedByCaloriesBubble(true);
            db.displayTable(sorted);
            Utils::pausePrompt();
        } else if (choice == 2) {
            cout << "\n=== FOODS RANKED BY PROTEIN ===\n";
            vector<FoodItem> sorted = db.getSortedByProteinSelection(true);
            db.displayTable(sorted);
            Utils::pausePrompt();
        } else if (choice == 3) {
            cout << "\n=== FOODS RANKED BY CARBOHYDRATES ===\n";
            vector<FoodItem> sorted = db.getSortedByCarbsInsertion(true);
            db.displayTable(sorted);
            Utils::pausePrompt();
        } else {
            break;
        }
    }
}

void handleSearchFood(FoodDatabase& db, const MealLog& log) {
    while (true) {
        Utils::printHeader("SEARCH FOOD ITEMS");
        cout << " 1. Search Food Database (Exact Match)\n";
        cout << " 2. Search Food Database (Fast Binary Lookup)\n";
        cout << " 3. Search in Logged Meals\n";
        cout << " 4. Return to Main Menu\n";
        cout << "=======================================================\n";
        int choice = Utils::getValidInt("Enter choice (1 - 4): ", 1, 4);

        if (choice == 1) {
            string key = Utils::getValidString("Enter Food Name to search: ");
            int idx = db.searchLinear(key);
            if (idx != -1) {
                const FoodItem* item = db.getFood(idx);
                cout << "\n[+] Food Found at index [" << idx << "]:\n";
                db.displayTable({ *item });
            } else {
                cout << "\n[-] \"" << key << "\" not found in the food database.\n";
            }
            Utils::pausePrompt();
        } else if (choice == 2) {
            string key = Utils::getValidString("Enter Food Name to search: ");
            int idx = db.searchBinary(key);
            if (idx != -1) {
                const FoodItem* item = db.getFood(idx);
                cout << "\n[+] Food Found at index [" << idx << "]:\n";
                db.displayTable({ *item });
            } else {
                cout << "\n[-] \"" << key << "\" not found in database.\n";
            }
            Utils::pausePrompt();
        } else if (choice == 3) {
            string key = Utils::getValidString("Enter Food Name to search in Daily Meals: ");
            MealNode* node = log.searchMeal(key);
            if (node) {
                cout << "\n[+] Meal Found in Log:\n";
                cout << "    Date      : " << node->date << "\n";
                cout << "    Meal Type : " << node->mealType << "\n";
                cout << "    Food Name : " << node->food.getName() << "\n";
                cout << "    Servings  : " << node->quantity << "\n";
                cout << "    Calories  : " << node->getCalories() << " kcal\n";
                cout << "    Protein   : " << node->getProtein() << " g\n";
                cout << "    Carbs     : " << node->getCarbs() << " g\n";
                cout << "    Fat       : " << node->getFat() << " g\n";
            } else {
                cout << "\n[-] \"" << key << "\" has not been logged in meals.\n";
            }
            Utils::pausePrompt();
        } else {
            break;
        }
    }
}

int main() {
    User user("Arush Seth", 20, 'M', 175.0f, 70.0f, 1, 1);
    FoodDatabase foodDb;
    MealLog mealLog;
    MealActionStack actionStack;
    MealReminderQueue reminderQueue;
    FoodHashTable foodHashTable;
    FoodBST foodBST;
    MaxProteinHeap maxProteinHeap;
    MinCalorieHeap minCalorieHeap;

    cout << "Loading system data...\n";
    if (user.loadFromFile(PROFILE_FILE)) {
        cout << "[-] User profile loaded from " << PROFILE_FILE << "\n";
    }

    if (foodDb.loadFromFile(FOODS_FILE)) {
        cout << "[-] Loaded " << foodDb.getCount() << " foods from " << FOODS_FILE << "\n";
    }

    if (mealLog.loadFromFile(MEALS_FILE)) {
        cout << "[-] Loaded " << mealLog.getCount() << " logged meals from " << MEALS_FILE << "\n";
    }

    syncDataStructures(foodDb, foodHashTable, foodBST, maxProteinHeap, minCalorieHeap);
    reminderQueue.loadDefaultReminders();

    int choice = 0;
    while (choice != 13) {
        displayMainMenu();
        choice = Utils::getValidInt("Enter choice (1 - 13): ", 1, 13);

        switch (choice) {
            case 1:  handleProfile(user); break;
            case 2:  handleAddFood(foodDb, foodHashTable, foodBST, maxProteinHeap, minCalorieHeap); break;
            case 3:  handleLogMeal(mealLog, foodDb, actionStack); break;
            case 4:  handleViewDeleteMeals(mealLog, actionStack); break;
            case 5:  handleUndo(actionStack, mealLog); break;
            case 6:  handleDailySummary(mealLog, user); break;
            case 7:  handleMealReminders(reminderQueue); break;
            case 8:  handleFastHashSearch(foodHashTable); break;
            case 9:  handleOrganisedBST(foodBST); break;
            case 10: handleRecommendations(maxProteinHeap, minCalorieHeap); break;
            case 11: handleSortedReports(foodDb); break;
            case 12: handleSearchFood(foodDb, mealLog); break;
            case 13:
                cout << "\nSaving data to files...\n";
                if (user.saveToFile(PROFILE_FILE)) {
                    cout << "[+] Profile saved to " << PROFILE_FILE << "\n";
                }
                if (foodDb.saveToFile(FOODS_FILE)) {
                    cout << "[+] Food database saved to " << FOODS_FILE << "\n";
                }
                if (mealLog.saveToFile(MEALS_FILE)) {
                    cout << "[+] Meal log saved to " << MEALS_FILE << "\n";
                }
                cout << "\nThank you for using Diet Tracker! Stay healthy!\n";
                break;
        }
    }

    return 0;
}
