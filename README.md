# Diet Tracker: A C++ Console Application for Nutrition and Calorie Monitoring

**Jaypee Institute of Information Technology (JIIT), Noida**  
**Department of Computer Science & Engineering**  
**Project Based Learning (PBL) Report & Software Project**  
*B.Tech 2nd Year, 1st Semester — Data Structures & Object-Oriented Programming (2026–2027)*

---

## 👥 Team Members

| S.No. | Name | Enrollment No. | Batch |
| :---: | :--- | :---: | :---: |
| 1 | **Arush Seth** | 992501030064 | F11 |
| 2 | **Anshul Rastogi** | 992501030065 | F11 |
| 3 | **Bhavishya Sharma** | 992501030075 | F11 |
| 4 | **Nikunj Agrawal** | 992501030080 | F11 |

**Project Guide:** Dr Shruti Pal  

---

## 🌟 Comprehensive 10-Topic DSA Coverage

| S.No. | Feature | Data Structure / Algorithm | Application in Diet Tracker |
| :---: | :--- | :--- | :--- |
| **1** | **Food Database** | Array / Vector | Stores and indexes all food items (`FoodItem`, `Beverage`, `SolidFood`) |
| **2** | **Meal Logging** | Singly Linked List | Dynamic $O(1)$ tail insertion, traversal, and deletion of daily meals |
| **3** | **Undo Operation** | Stack (LIFO) | Reversal of the most recent meal addition or meal deletion |
| **4** | **Meal Reminders** | Queue (FIFO) | Sequential management and alert dispatch of daily eating intervals |
| **5** | **Fast Food Search** | Hash Table | Constant time $O(1)$ average search via djb2 string hashing & separate chaining |
| **6** | **Organised Food Search** | Binary Search Tree (BST) | Logarithmic search, node deletion, and alphabetical in-order traversal |
| **7** | **Food Recommendations** | Heap / Priority Queue | Max-Heap (highest-protein foods) & Min-Heap (lowest-calorie foods) |
| **8** | **Food Searching** | Linear & Binary Search | Sequential unsorted search and divide-and-conquer on sorted catalogs |
| **9** | **Food Sorting** | Bubble, Selection & Insertion Sort | Multi-attribute ranking by calories, protein, and carbohydrates |
| **10**| **Data Persistence** | File Handling | Pipe-delimited file serialization across sessions without string splitting errors |

---

## 🧠 Core Object-Oriented Programming (OOP) Concepts

- **Classes & Encapsulation**: Guarded data members with validated getters/setters (`FoodItem`, `User`, `MealLog`, etc.).
- **Inheritance**: Base class `FoodItem` derived into `Beverage` (tracked by volume in ml) and `SolidFood` (tracked by weight in grams).
- **Dynamic Polymorphism**: Virtual functions `display()` and `getCategory()` with dynamic dispatch via base pointers (`FoodItem*`) and references.
- **Operator Overloading**: `operator+` and `operator+=` to sum nutritional contents across food items and cumulative meals.
- **Constructors & Destructors (RAII)**: Dynamic memory allocation and clean RAII lifecycle management avoiding memory leaks across all lists, stacks, queues, hash tables, and trees.

---

## 📁 Directory Structure

```
DSProject/
├── Makefile                # Build automation (all, run, test, clean)
├── README.md               # User guide, architecture overview & documentation
├── REPORT.md               # Full JIIT PBL Academic Project Report (16 sections)
├── bin/                    # Compiled executable binaries
│   ├── diet_tracker        # Main interactive console application
│   └── test_runner         # Automated test runner binary (71 tests)
├── data/                   # Persistent data storage files
│   ├── foods.txt           # Pre-loaded database of 15 nutritious foods
│   ├── meals.txt           # Sample logged meals records
│   └── profile.txt         # User profile and metabolic settings
├── include/                # Modular C++ header files
│   ├── FoodBST.h           # Binary Search Tree (BST) for organised food catalog
│   ├── FoodDatabase.h      # Food catalog & sorting/searching algorithms
│   ├── FoodHashTable.h     # Hash table with separate chaining for O(1) search
│   ├── FoodHeap.h          # Priority Queue (Max/Min Heaps for recommendations)
│   ├── FoodItem.h          # Base & derived food classes with virtual methods
│   ├── MealActionStack.h   # Stack data structure for undoing meal operations
│   ├── MealLog.h           # Dynamic singly linked list manager
│   ├── MealNode.h          # Linked list node definition
│   ├── MealReminderQueue.h # Queue data structure for FIFO meal reminders
│   ├── User.h              # User profile & Mifflin-St Jeor BMR/TDEE math
│   └── Utils.h             # Input sanitization, date, and formatting utilities
├── obj/                    # Compiled object files (*.o)
├── src/                    # Implementation source files (*.cpp)
│   ├── FoodBST.cpp
│   ├── FoodDatabase.cpp
│   ├── FoodHashTable.cpp
│   ├── FoodHeap.cpp
│   ├── FoodItem.cpp
│   ├── MealActionStack.cpp
│   ├── MealLog.cpp
│   ├── MealReminderQueue.cpp
│   ├── User.cpp
│   ├── Utils.cpp
│   └── main.cpp            # 13-option interactive console menu
└── test/                   # Automated unit testing suite
    └── test_runner.cpp     # 71 regression tests across all modules
```

---

## 🛠️ Build and Execution Instructions

### Prerequisites
- Operating System: macOS, Linux, or Windows (WSL / MinGW).
- C++ Compiler: Clang++ or G++ supporting C++17.
- Make utility (`make`).

### 1. Build the Main Application
```bash
make all
```
Executable binary is generated at `bin/diet_tracker`.

### 2. Run the Main Application
```bash
make run
# or run directly:
./bin/diet_tracker
```

### 3. Run the Automated Test Suite (71 Tests)
```bash
make test
```
Executes all 71 regression unit tests and validates calculations, pointer manipulations, and algorithm correctness.

### 4. Clean Build Artifacts
```bash
make clean
```

---

## 🖥️ Menu Walkthrough

```
=======================================================
                    DIET TRACKER                       
=======================================================
 1.  View / Update Profile
 2.  Add Food to Database
 3.  Log a Meal
 4.  View / Delete Logged Meals
 5.  Undo Last Action
 6.  Daily Nutrition Summary
 7.  Meal Reminders
 8.  Quick Food Search
 9.  Browse Food Catalog
 10. Dietary Recommendations
 11. Nutritional Reports
 12. Search Foods & Meal Log
 13. Save & Exit
=======================================================
```

- **Option 1 (View / Update Profile)**: Inspect and update profile parameters (age, gender, height, weight, activity level, fitness goal). Automatically re-calculates BMR, TDEE, and optimal daily targets.
- **Option 2 (Add Food to Database)**: Add foods to the database categorized as `Solid Food` (in grams) or `Beverage` (in ml).
- **Option 3 (Log a Meal)**: Log a meal into the daily log by picking from the catalog, specifying servings, meal type, and date.
- **Option 4 (View / Delete Logged Meals)**: View all logged meals in a clean table, filter by date, or delete entries by meal index.
- **Option 5 (Undo Last Action)**: Revert the most recent meal addition or meal deletion with one-click undo.
- **Option 6 (Daily Nutrition Summary)**: View daily nutrient totals, visual calorie progress bar, and metabolic surplus/deficit feedback.
- **Option 7 (Meal Reminders)**: Review and acknowledge upcoming meal notifications according to daily eating intervals.
- **Option 8 (Quick Food Search)**: Instant food retrieval by name using hash-based indexing.
- **Option 9 (Browse Food Catalog)**: View the entire food catalog organized in alphabetical sequence.
- **Option 10 (Dietary Recommendations)**: View top high-protein or top lowest-calorie food recommendations.
- **Option 11 (Nutritional Reports)**: View foods ranked by Calories, Protein, or Carbohydrates.
- **Option 12 (Search Foods & Meal Log)**: Search food items in the database or locate meals within your daily meal log.
- **Option 13 (Save & Exit)**: Save all database, user profile, and meal records to file and exit cleanly.
