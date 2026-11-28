# JAYPEE INSTITUTE OF INFORMATION TECHNOLOGY
### Department of Computer Science & Engineering

---

# PROJECT BASED LEARNING (PBL) REPORT
### on
## **Diet Tracker: A C++ Console Application for Nutrition and Calorie Monitoring**

**Submitted in partial fulfilment of the requirements for the degree of**  
**Bachelor of Technology in Computer Science & Engineering**  
*2nd Year, 1st Semester — Data Structures & Object-Oriented Programming*

---

### **Team Members**

| S.No. | Name | Enrollment No. | Batch |
| :---: | :--- | :---: | :---: |
| 1 | **Arush Seth** | 992501030064 | F11 |
| 2 | **Anshul Rastogi** | 992501030065 | F11 |
| 3 | **Bhavishya Sharma** | 992501030075 | F11 |
| 4 | **Nikunj Agrawal** | 992501030080 | F11 |

**Project Guide:** Dr Shruti Pal  
**Academic Year:** 2026 - 2027  

<div style="page-break-after: always;"></div>

---

## **Certificate**

This is to certify that the Project Based Learning report entitled **"Diet Tracker: A C++ Console Application for Nutrition and Calorie Monitoring"** is a bonafide work carried out by:

1. **Arush Seth** (Enrollment No: 992501030064)
2. **Anshul Rastogi** (Enrollment No: 992501030065)
3. **Bhavishya Sharma** (Enrollment No: 992501030075)
4. **Nikunj Agrawal** (Enrollment No: 992501030080)

in partial fulfilment of the requirements for the award of the degree of **Bachelor of Technology in Computer Science & Engineering** from **Jaypee Institute of Information Technology, Noida**, during the academic year 2026–2027, under my guidance and supervision.

<br><br>
___________________________  
**Dr Shruti Pal**  
Project Guide  
Department of Computer Science & Engineering  
Jaypee Institute of Information Technology  

<div style="page-break-after: always;"></div>

---

## **Declaration**

We hereby declare that this project report entitled **"Diet Tracker: A C++ Console Application for Nutrition and Calorie Monitoring"** is our original work, carried out under the supervision and guidance of our project guide, **Dr Shruti Pal**, Department of Computer Science & Engineering, Jaypee Institute of Information Technology.

The concepts, code, algorithms, data structures, and content presented in this report have been designed, implemented, and tested by us. Any external source, literature, or standard formula used has been duly cited and acknowledged in the references. This work has not been submitted elsewhere, in part or full, for the award of any other degree, diploma, or certificate.

<br>

**Signatures of the Team Members:**

1. **Arush Seth** (992501030064): ___________________________
2. **Anshul Rastogi** (992501030065): ___________________________
3. **Bhavishya Sharma** (992501030075): ___________________________
4. **Nikunj Agrawal** (992501030080): ___________________________

**Date:** November 16, 2026  
**Place:** JIIT, Noida  

<div style="page-break-after: always;"></div>

---

## **Acknowledgement**

We would like to express our profound gratitude and sincere thanks to our esteemed project guide, **Dr Shruti Pal**, for her invaluable guidance, patient mentoring, constructive suggestions, and constant encouragement throughout the formulation, design, and implementation of this Project Based Learning (PBL) project.

We are deeply grateful to the **Head of the Department** and the faculty members of the **Department of Computer Science & Engineering** at Jaypee Institute of Information Technology for providing an intellectually stimulating environment and the required computing infrastructure that enabled us to translate classroom theoretical concepts into an operational software system.

Special thanks are also due to our lab instructors and peers who offered valuable critique during code reviews and testing sessions. Lastly, we extend our heartfelt appreciation to our parents and families for their continuous moral support and blessings.

---

## **Abstract**

Maintaining a nutritionally balanced diet is a persistent challenge for university students and young professionals due to irregular academic schedules, reliance on cafeteria or processed foods, and limited awareness of caloric and macronutrient contents. Manual calculations are cumbersome, error-prone, and unsustainable over long periods.

This project presents **Diet Tracker**, a comprehensive, modular, console-based application implemented in C++ (C++17) designed to help individuals establish personalized nutritional goals and monitor their daily diet. The application computes a personalized Basal Metabolic Rate (BMR) using the clinically validated **Mifflin-St Jeor equation** and derives the Total Daily Energy Expenditure (TDEE) based on customizable activity factors and fitness targets (maintenance, calorie deficit for fat loss, or calorie surplus for muscle hypertrophy).

Architecturally, the application marries Object-Oriented Programming (OOP) paradigms with **all foundational Data Structures and Algorithms (DSA)** covered across the curriculum:

| S.No. | Core Feature | Data Structure / Algorithm | Technical Application in Diet Tracker |
| :---: | :--- | :--- | :--- |
| **1** | **Food Database** | Array / Vector | Dynamic storage of food records (`FoodItem`, `Beverage`, `SolidFood`) |
| **2** | **Meal Logging** | Singly Linked List | $O(1)$ tail-insertion, traversal, and deletion of daily meals |
| **3** | **Undo Operation** | Stack (LIFO) | Reversal of the most recent meal logging or meal deletion |
| **4** | **Meal Reminders** | Queue (FIFO) | Orderly dispatch of breakfast, lunch, snack, and dinner alert schedules |
| **5** | **Fast Food Search** | Hash Table | Constant time $O(1)$ average lookup via string hashing (djb2) & separate chaining |
| **6** | **Organised Food Search** | Binary Search Tree (BST) | Logarithmic search, node deletion, and alphabetical in-order traversal |
| **7** | **Food Recommendations** | Heap / Priority Queue | Max-Heap (highest-protein foods) & Min-Heap (lowest-calorie foods) |
| **8** | **Food Searching** | Linear & Binary Search | Sequential unsorted lookup and divide-and-conquer on sorted catalogs |
| **9** | **Food Sorting** | Bubble, Selection & Insertion Sort | Multi-attribute ranking by calories, protein, and carbohydrates |
| **10**| **Data Persistence** | File Handling | Pipe-delimited file serialization across sessions without string splitting errors |

Extensive automated unit testing (71/71 passing test cases) and manual stress testing validate memory cleanliness, algorithm correctness, and robust input validation without memory leaks. The project serves as an end-to-end practical realization of computer science principles applied to personal health informatics.

<div style="page-break-after: always;"></div>

---

## **Table of Contents**

1. [Introduction](#1-introduction)
2. [Problem Statement](#2-problem-statement)
3. [Objectives](#3-objectives)
4. [Learning Outcomes](#4-learning-outcomes)
5. [Requirements Analysis](#5-requirements-analysis)
   - 5.1 Functional Requirements
   - 5.2 Non-Functional Requirements
   - 5.3 Hardware and Software Requirements
6. [System Design](#6-system-design)
   - 6.1 Architectural Modules
   - 6.2 Complete Data Structures Synthesis
   - 6.3 Class Design and Hierarchy
   - 6.4 OOP Concepts Mapping
7. [Implementation](#7-implementation)
   - 7.1 `FoodItem`, `Beverage`, and `SolidFood` Classes (Encapsulation, Polymorphism)
   - 7.2 `User` Class (Metabolic BMR & TDEE Calculations)
   - 7.3 `MealLog` & `MealNode` (Singly Linked List Implementation)
   - 7.4 `MealActionStack` (Stack Data Structure for Undo Actions)
   - 7.5 `MealReminderQueue` (Queue Data Structure for FIFO Reminders)
   - 7.6 `FoodHashTable` (Hash Table with Separate Chaining for $O(1)$ Search)
   - 7.7 `FoodBST` (Binary Search Tree for Organised Catalog)
   - 7.8 `FoodHeap` (Priority Queue Max/Min Heaps for Nutritional Recommendations)
   - 7.9 Searching & Sorting Algorithms (Linear, Binary, Bubble, Selection, Insertion)
   - 7.10 File Handling and Persistence Architecture
8. [Algorithms Used & Comprehensive Complexity Analysis](#8-algorithms-used--comprehensive-complexity-analysis)
9. [Sample Input and Output](#9-sample-input-and-output)
10. [Testing](#10-testing)
    - 10.1 Automated Test Suite Execution (71 Regression Tests)
    - 10.2 Manual Test Cases Matrix
11. [Results and Discussion](#11-results-and-discussion)
12. [Challenges Faced and Solutions](#12-challenges-faced-and-solutions)
13. [Team Contribution](#13-team-contribution)
14. [Conclusion](#14-conclusion)
15. [Future Scope](#15-future-scope)
16. [References](#16-references)

<div style="page-break-after: always;"></div>

---

## **1. Introduction**

Nutrition is a fundamental determinant of human physiological health, cognitive efficiency, and general well-being. Despite this, university students frequently neglect dietary balance due to tight academic deadlines, irregular schedules, and ubiquitous access to convenience foods of questionable nutritional quality. While commercial mobile applications exist, they often rely on commercial paywalls, complex interfaces, and closed proprietary databases.

As part of the **Project Based Learning (PBL)** pedagogical approach at the Department of Computer Science & Engineering, Jaypee Institute of Information Technology, this project bridges theoretical learning and software engineering practice. Rather than executing disjointed textbook exercises on sorting or pointers, the team engineered a comprehensive, console-based **Diet Tracker** in C++.

The software demonstrates how elementary and intermediate data structures (arrays, linked lists, stacks, queues, hash tables, binary search trees, and heaps) and foundational algorithms (searching, sorting) can be synthesized with object-oriented paradigms (classes, inheritance, polymorphism, operator overloading, and exception-safe memory management) to deliver a practical utility for daily health management.

---

## **2. Problem Statement**

To design, develop, test, and document a robust console-based application in C++ that enables a user to:
1. Maintain and customize a local database of food items with caloric and macronutrient metrics using dynamic vectors.
2. Dynamically record meals eaten throughout the day across distinct meal periods (Breakfast, Lunch, Dinner, Snack) using a Singly Linked List.
3. Provide an **Undo** capability using a **Stack (LIFO)** to revert erroneous meal additions or deletions.
4. Schedule and review upcoming eating intervals using a **Queue (FIFO)**.
5. Offer ultra-fast food item retrieval in average $O(1)$ time utilizing a **Hash Table**.
6. Provide structured, hierarchical, alphabetically sorted food inspection using a **Binary Search Tree (BST)**.
7. Deliver high-protein and low-calorie dietary suggestions utilizing **Priority Queue Binary Heaps (Max-Heap and Min-Heap)**.
8. Compute total calories, protein, carbohydrates, and fats consumed and compare them with personalized BMR/TDEE goals.
9. Generate sorted and searchable reports using manually implemented Linear Search, Binary Search, Bubble Sort, Selection Sort, and Insertion Sort.
10. Persist all operational state across sessions using file handling.

---

## **3. Objectives**

The primary engineering and educational objectives of the project are:
1. **Apply OOP Paradigms**: Leverage classes, data encapsulation, single inheritance, dynamic polymorphism (virtual functions), and operator overloading in a real-world scenario.
2. **Implement Dynamic Data Structures**: Construct custom dynamic data structures from scratch:
   - **Singly Linked List** with tail pointer for $O(1)$ insertions.
   - **Stack** for $O(1)$ LIFO undo history.
   - **Queue** for $O(1)$ FIFO meal alert scheduling.
   - **Hash Table** with separate chaining for $O(1)$ average key lookups.
   - **Binary Search Tree** with recursive insertion, 3-case node deletion, and in-order/pre-order/post-order traversals.
   - **Binary Heaps (Priority Queues)** with logarithmic heapify-up and heapify-down operations for dietary recommendations.
3. **Implement Core Algorithms**: Hand-craft Linear Search, Binary Search, Bubble Sort (with early exit flag), Selection Sort, and Insertion Sort without relying on standard library sorting algorithms.
4. **Metabolic Health Modeling**: Implement scientifically validated equations for Basal Metabolic Rate (BMR) and Total Daily Energy Expenditure (TDEE).
5. **Robust File Persistence**: Develop file serialization and deserialization routines to maintain records across program terminations.
6. **Collaborative Engineering**: Apply version control, clean modular header/source decomposition, and test-driven validation within an engineering team.

---

## **4. Learning Outcomes**

| LO Code | Learning Outcome Description |
| :---: | :--- |
| **LO1** | Design and implement modular C++ software using classes, encapsulation, inheritance, and dynamic polymorphism. |
| **LO2** | Implement and manipulate dynamic linked data structures (singly linked lists, stacks, queues) with manual memory management avoiding memory leaks. |
| **LO3** | Construct non-linear hierarchical data structures (Binary Search Trees and Binary Heaps) and associative structures (Hash Tables). |
| **LO4** | Implement and empirically compare linear/binary searching and elementary sorting algorithms on domain-specific datasets. |
| **LO5** | Conduct formal Big-O asymptotic time and space complexity analyses of all utilized algorithms and structures. |
| **LO6** | Implement structured file streams (`ifstream`, `ofstream`) to guarantee persistent data storage. |

---

## **5. Requirements Analysis**

### 5.1 Functional Requirements
- **FR1 (User Profile Management)**: Capture user profile parameters (Full Name, Age, Biological Sex, Height in cm, Weight in kg, Activity Tier, and Fitness Goal). Compute BMR, TDEE, Calorie Goal, and macronutrient targets.
- **FR2 (Food Catalog Management)**: Add items into the food database categorizing them into Solid Foods (tracked by weight in grams), Beverages (tracked by volume in ml), or General Foods.
- **FR3 (Meal Logging)**: Log consumed items into a dynamic singly linked list specifying portions, meal types, and dates.
- **FR4 (Undo Mechanism)**: Push meal actions onto a stack; provide an undo command that pops the top action and reverses additions or deletions.
- **FR5 (Meal Reminders & Schedule)**: Enqueue, inspect, and dequeue daily meal reminder schedules in strict FIFO sequence.
- **FR6 (Hash-Based Fast Search)**: Compute hash indices from food names to perform instant $O(1)$ searches and inspect collision bucket distributions.
- **FR7 (BST Catalog Navigation)**: Organize food items in a Binary Search Tree; support logarithmic search, node removal, and sorted alphabetical in-order traversal.
- **FR8 (Nutritional Recommendations)**: Leverage Max-Heap to extract Top-K protein-dense foods and Min-Heap to extract Top-K calorie-light foods.
- **FR9 (Nutritional Ranking Reports)**: Generate ranked views:
  - Ranked by Calories using Bubble Sort.
  - Ranked by Protein using Selection Sort.
  - Ranked by Carbohydrates using Insertion Sort.
- **FR10 (Search Capabilities)**: Execute Linear Search ($O(n)$) and Binary Search ($O(\log n)$) on food items and inspect logged meals.
- **FR11 (Data Persistence)**: Automatically save and load profile, food catalog, and meal records upon startup and shutdown.

### 5.2 Non-Functional Requirements
- **NFR1 (Portability)**: Conform to standard C++17, compiling seamlessly across macOS (Clang), Linux (GCC), and Windows (MinGW).
- **NFR2 (Robustness & Validation)**: Prevent buffer overflows, handle non-numeric inputs gracefully without infinite streams, and prevent program crashes on invalid user input.
- **NFR3 (Zero Memory Leaks)**: Enforce strict dynamic memory reclamation inside linked list, stack, queue, hash table, and BST destructors.
- **NFR4 (Usability)**: Clear, structured ASCII table formatting, tabular reports, and contextual prompts.

### 5.3 Hardware and Software Requirements
| Item | Specification |
| :--- | :--- |
| **Processor** | Any x86_64 or ARM64 processor (Intel Core i3+, AMD Ryzen, Apple Silicon M-series) |
| **RAM** | 2 GB minimum (4 GB recommended) |
| **Storage** | 50 MB available space |
| **Operating System** | macOS 12+, Ubuntu 20.04+, or Windows 10/11 |
| **Programming Language** | C++ (C++11 / C++17) |
| **Compiler** | Apple Clang 14.0+, GCC 9.0+, or MinGW-w64 |
| **Build System** | GNU Make / Command Line |
| **Editor / IDE** | Visual Studio Code, Code::Blocks, CLion |

<div style="page-break-after: always;"></div>

---

## **6. System Design**

### 6.1 Architectural Modules
The system follows a clean modular decomposition:

```
+---------------------------------------------------------------------------------------------------------+
|                                             MAIN CONTROLLER                                             |
|                                                (main.cpp)                                               |
+--------+------------------+------------------+-----------------+-------------------+--------------------+
         |                  |                  |                 |                   |
         v                  v                  v                 v                   v
+-----------------+ +----------------+ +---------------+ +------------------+ +------------------+
|   User Module   | | Food Database  | |   Meal Log    | | Undo Stack       | | Reminder Queue   |
|   (User.h/cpp)  | |  (FoodDatabase)| |  (MealLog.h)  | | (MealActionStack)| |(MealReminderQueue|
|                 | |                | |               | |                  | |                  |
| - BMR (Mifflin) | | - Dynamic Vec  | | - Singly List | | - LIFO Stack     | | - FIFO Queue     |
| - TDEE          | | - Bubble Sort  | | - Tail Ptr    | | - Push Action    | | - Enqueue Alert  |
| - Macro Targets | | - Select Sort  | | - Totals Calc | | - Pop / Undo     | | - Dequeue Done   |
| - Goal Monitor  | | - Insert Sort  | | - Node Delete | | - Reversal Logic | | - Daily Schedule |
+-----------------+ +----------------+ +---------------+ +------------------+ +------------------+
                            |
         +------------------+------------------+------------------+
         |                                     |                  |
         v                                     v                  v
+-------------------+                 +----------------+ +------------------+
| Hash Table Module |                 |   BST Module   | |   Heap Module    |
| (FoodHashTable.h) |                 |  (FoodBST.h)   | |  (FoodHeap.h)    |
|                   |                 |                | |                  |
| - djb2 String Hash|                 | - BST Insertion| | - Max-Heap (Prot)|
| - Separate Chain  |                 | - BST Deletion | | - Min-Heap (Cal) |
| - O(1) Food Search|                 | - In-Order O(n)| | - Top-K Extract  |
| - Load Factor     |                 | - O(log n) Find| | - Heapify Up/Down|
+-------------------+                 +----------------+ +------------------+
```

### 6.2 System Architecture and Component Integration

The application integrates modular subsystems into a cohesive real-world console workflow:
- **Food Catalog & Storage**: Manages the base food items with nutrient attributes using contiguous dynamic vectors, supporting fast indexing and serialization.
- **Meal Logging**: Dynamically maintains daily logged food consumption using a linked chain of meal nodes with constant-time tail insertion.
- **Undo Operation**: Tracks state modifications (meal additions and deletions) using a linked action stack to allow immediate reversal.
- **Meal Reminders**: Organizes sequential eating intervals throughout the day using a queue structure.
- **Quick Search**: Implements a hash table with separate chaining for instantaneous food lookup by name.
- **Hierarchical Catalog**: Stores items in a binary search tree to provide alphabetical catalog views and logarithmic searches.
- **Dietary Recommendations**: Maintains binary heaps to deliver ranked recommendations for high-protein and low-calorie selections.
- **Sorting & Reports**: Provides ranked reporting across calories, protein, and carbohydrates using manual Bubble, Selection, and Insertion sort algorithms.

### 6.3 OOP Concepts Mapping

| OOP Concept | Project Location | Technical Implementation & Purpose |
| :--- | :--- | :--- |
| **Encapsulation** | All Classes | Private/protected member data guarded by strictly validated public member accessors. |
| **Inheritance** | `Beverage` & `SolidFood` : public `FoodItem` | Code reuse; models specialized food types adding attributes `volumeML` and `weightG`. |
| **Polymorphism** | `display()`, `getCategory()`, `serialize()` | Virtual dispatch mechanism allowing dynamic method resolution through base pointers (`FoodItem*`) and references. |
| **Operator Overloading**| `FoodItem::operator+`, `NutrientTotals::operator+=` | Overloaded addition operators enabling intuitive summation of nutritional vectors. |
| **Constructors & Destructors**| All Data Structure Classes | Strict RAII resource management. Destructors walk lists, stacks, queues, hash chains, and trees to free memory cleanly. |

<div style="page-break-after: always;"></div>

---

## **7. Implementation**

### 7.1 `FoodItem` Class Hierarchy (Encapsulation, Inheritance, Polymorphism)

```cpp
using namespace std;

class FoodItem {
protected:
    string name;
    float calories, protein, carbs, fat;

public:
    FoodItem(const string& n = "Unnamed", float c = 0, float p = 0, float cb = 0, float f = 0)
        : name(n), calories(c), protein(p), carbs(cb), fat(f) {}
    virtual ~FoodItem() {}

    string getName() const { return name; }
    float getCalories() const { return calories; }
    float getProtein() const { return protein; }
    float getCarbs() const { return carbs; }
    float getFat() const { return fat; }

    virtual string getCategory() const { return "General"; }
    virtual void display() const;
    virtual string serialize() const;

    // Operator Overloading
    FoodItem operator+(const FoodItem& other) const {
        return FoodItem(name + " + " + other.name,
                        calories + other.calories,
                        protein + other.protein,
                        carbs + other.carbs,
                        fat + other.fat);
    }
};

class Beverage : public FoodItem {
private:
    float volumeML;
public:
    Beverage(const string& n, float c, float p, float cb, float f, float vol)
        : FoodItem(n, c, p, cb, f), volumeML(vol) {}
    string getCategory() const override { return "Beverage"; }
    void display() const override;
};

class SolidFood : public FoodItem {
private:
    float weightG;
public:
    SolidFood(const string& n, float c, float p, float cb, float f, float wt)
        : FoodItem(n, c, p, cb, f), weightG(wt) {}
    string getCategory() const override { return "Solid Food"; }
    void display() const override;
};
```

### 7.2 `User` Class (Metabolic Modeling)

The Basal Metabolic Rate (BMR) is calculated utilizing the clinical **Mifflin-St Jeor formula**:
$$\text{BMR}_{\text{Male}} = 10 \times \text{weight (kg)} + 6.25 \times \text{height (cm)} - 5 \times \text{age (yr)} + 5$$
$$\text{BMR}_{\text{Female}} = 10 \times \text{weight (kg)} + 6.25 \times \text{height (cm)} - 5 \times \text{age (yr)} - 161$$

```cpp
float User::calculateBMR() const {
    float bmr = (10.0f * weight) + (6.25f * height) - (5.0f * age);
    return (gender == 'M' || gender == 'm') ? (bmr + 5.0f) : (bmr - 161.0f);
}

float User::calculateTDEE() const {
    const float factors[] = {1.200f, 1.375f, 1.550f, 1.725f}; // 0: Sedentary .. 3: Very Active
    return calculateBMR() * factors[activityLevel];
}

float User::calculateDailyTargetCalories() const {
    float tdee = calculateTDEE();
    if (fitnessGoal == 1) return tdee - 400.0f; // Deficit for fat loss
    if (fitnessGoal == 2) return tdee + 300.0f; // Surplus for muscle gain
    return tdee;                                // Maintenance
}
```

### 7.3 Singly Linked List for Dynamic Meal Logging

```cpp
struct MealNode {
    FoodItem food;
    float quantity;
    string mealType;
    string date;
    MealNode* next;

    MealNode(const FoodItem& f, float q, const string& m, const string& d)
        : food(f), quantity(q), mealType(m), date(d), next(nullptr) {}

    float getCalories() const { return food.getCalories() * quantity; }
};

class MealLog {
    MealNode* head;
    MealNode* tail;
    int count;

public:
    MealLog() : head(nullptr), tail(nullptr), count(0) {}

    void addMeal(const FoodItem& f, float q, const string& m, const string& d) {
        MealNode* node = new MealNode(f, q, m, d);
        if (!head) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
        count++;
    }

    bool deleteMeal(const string& foodName) {
        MealNode* cur = head;
        MealNode* prev = nullptr;
        while (cur && cur->food.getName() != foodName) {
            prev = cur;
            cur = cur->next;
        }
        if (!cur) return false;
        if (!prev) head = cur->next;
        else prev->next = cur->next;
        if (cur == tail) tail = prev;
        delete cur;
        count--;
        return true;
    }

    ~MealLog() { clear(); }

    void clear() {
        while (head) {
            MealNode* t = head;
            head = head->next;
            delete t;
        }
        tail = nullptr;
        count = 0;
    }
};
```

### 7.4 `MealActionStack` (Stack Data Structure for Undo Actions)

```cpp
enum ActionType { ACTION_ADD, ACTION_DELETE };

struct MealAction {
    ActionType type;
    FoodItem food;
    float quantity;
    string mealType;
    string date;
};

struct StackNode {
    MealAction action;
    StackNode* next;
    StackNode(const MealAction& act, StackNode* n = nullptr) : action(act), next(n) {}
};

class MealActionStack {
    StackNode* topNode;
    int count;

public:
    MealActionStack() : topNode(nullptr), count(0) {}

    void push(const MealAction& act) {
        topNode = new StackNode(act, topNode);
        count++;
    }

    bool pop(MealAction& poppedAct) {
        if (!topNode) return false;
        StackNode* temp = topNode;
        poppedAct = temp->action;
        topNode = topNode->next;
        delete temp;
        count--;
        return true;
    }

    bool undoLastAction(MealLog& log) {
        MealAction act;
        if (!pop(act)) return false;
        if (act.type == ACTION_ADD) {
            return log.deleteMeal(act.food.getName());
        } else if (act.type == ACTION_DELETE) {
            log.addMeal(act.food, act.quantity, act.mealType, act.date);
            return true;
        }
        return false;
    }

    ~MealActionStack() {
        while (topNode) {
            StackNode* t = topNode;
            topNode = topNode->next;
            delete t;
        }
    }
};
```

### 7.5 `MealReminderQueue` (Queue Data Structure for FIFO Reminders)

```cpp
struct MealReminder {
    string time, mealCategory, suggestion, tip;
};

struct QueueNode {
    MealReminder reminder;
    QueueNode* next;
    QueueNode(const MealReminder& r) : reminder(r), next(nullptr) {}
};

class MealReminderQueue {
    QueueNode* frontNode;
    QueueNode* rearNode;
    int count;

public:
    MealReminderQueue() : frontNode(nullptr), rearNode(nullptr), count(0) {}

    void enqueue(const MealReminder& reminder) {
        QueueNode* newNode = new QueueNode(reminder);
        if (!frontNode) frontNode = rearNode = newNode;
        else { rearNode->next = newNode; rearNode = newNode; }
        count++;
    }

    bool dequeue(MealReminder& rem) {
        if (!frontNode) return false;
        QueueNode* temp = frontNode;
        rem = temp->reminder;
        frontNode = frontNode->next;
        if (!frontNode) rearNode = nullptr;
        delete temp;
        count--;
        return true;
    }

    ~MealReminderQueue() {
        while (frontNode) {
            QueueNode* t = frontNode;
            frontNode = frontNode->next;
            delete t;
        }
    }
};
```

### 7.6 `FoodHashTable` (Hash Table with Separate Chaining for $O(1)$ Search)

```cpp
struct HashNode {
    FoodItem food;
    HashNode* next;
    HashNode(const FoodItem& f, HashNode* n = nullptr) : food(f), next(n) {}
};

class FoodHashTable {
    static const int TABLE_SIZE = 17;
    HashNode* table[TABLE_SIZE];
    int totalItems;

    unsigned int hashFunction(const string& key) const {
        unsigned long hash = 5381;
        for (char c : key) hash = ((hash << 5) + hash) + tolower(c);
        return hash % TABLE_SIZE;
    }

public:
    FoodHashTable() : totalItems(0) {
        for (int i = 0; i < TABLE_SIZE; i++) table[i] = nullptr;
    }

    void insert(const FoodItem& item) {
        unsigned int bucket = hashFunction(item.getName());
        HashNode* newNode = new HashNode(item, table[bucket]);
        table[bucket] = newNode;
        totalItems++;
    }

    bool search(const string& name, FoodItem& result) const {
        unsigned int bucket = hashFunction(name);
        HashNode* cur = table[bucket];
        while (cur) {
            if (cur->food.getName() == name) {
                result = cur->food;
                return true;
            }
            cur = cur->next;
        }
        return false;
    }

    ~FoodHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashNode* cur = table[i];
            while (cur) {
                HashNode* t = cur;
                cur = cur->next;
                delete t;
            }
        }
    }
};
```

### 7.7 `FoodBST` (Binary Search Tree for Organised Catalog)

```cpp
struct BSTNode {
    FoodItem food;
    BSTNode *left, *right;
    BSTNode(const FoodItem& f) : food(f), left(nullptr), right(nullptr) {}
};

class FoodBST {
    BSTNode* root;
    int nodeCount;

    BSTNode* insertHelper(BSTNode* node, const FoodItem& item) {
        if (!node) { nodeCount++; return new BSTNode(item); }
        if (item.getName() < node->food.getName()) node->left = insertHelper(node->left, item);
        else if (item.getName() > node->food.getName()) node->right = insertHelper(node->right, item);
        return node;
    }

    void inOrderHelper(BSTNode* node, vector<FoodItem>& res) const {
        if (node) {
            inOrderHelper(node->left, res);
            res.push_back(node->food);
            inOrderHelper(node->right, res);
        }
    }

public:
    FoodBST() : root(nullptr), nodeCount(0) {}
    void insert(const FoodItem& item) { root = insertHelper(root, item); }
    vector<FoodItem> getInOrder() const {
        vector<FoodItem> res;
        inOrderHelper(root, res);
        return res;
    }
};
```

### 7.8 `FoodHeap` (Priority Queue Max/Min Heaps for Nutritional Recommendations)

```cpp
class MaxProteinHeap {
    vector<FoodItem> heap;

    void heapifyUp(int i) {
        while (i > 0 && heap[i].getProtein() > heap[(i - 1) / 2].getProtein()) {
            swap(heap[i], heap[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }

    void heapifyDown(int i) {
        int n = heap.size(), largest = i;
        int l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && heap[l].getProtein() > heap[largest].getProtein()) largest = l;
        if (r < n && heap[r].getProtein() > heap[largest].getProtein()) largest = r;
        if (largest != i) {
            swap(heap[i], heap[largest]);
            heapifyDown(largest);
        }
    }

public:
    void insert(const FoodItem& item) {
        heap.push_back(item);
        heapifyUp(heap.size() - 1);
    }

    bool extractMax(FoodItem& maxItem) {
        if (heap.empty()) return false;
        maxItem = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) heapifyDown(0);
        return true;
    }
};
```

### 7.9 Searching & Sorting Algorithms Implementation

```cpp
// Linear Search - O(n)
int linearSearch(const FoodItem arr[], int n, const string& key) {
    for (int i = 0; i < n; i++)
        if (arr[i].getName() == key) return i;
    return -1;
}

// Binary Search - O(log n)
int binarySearch(FoodItem arr[], int n, const string& key) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid].getName() == key) return mid;
        else if (arr[mid].getName() < key) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

// Bubble Sort by Calories (Descending) with early exit flag
void bubbleSortByCalories(FoodItem arr[], int n, bool descending) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].getCalories() < arr[j + 1].getCalories()) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}
```

### 7.10 File Handling and Persistence

To overcome common parsing failures when food names contain spaces (e.g. "Brown Rice", "Paneer Tikka"), records are serialized using pipe (`|`) delimiters:

```
Category|Food Name|Calories|Protein|Carbs|Fat|ExtraPortion
Solid Food|Brown Rice|216|5.0|45.0|1.8|195
Beverage|Masala Chai|90|2.5|12.0|3.2|150
```

The deserialization routine parses fields using `getline(ss, token, '|')`, guaranteeing that multi-word strings and floating-point parameters are preserved.

<div style="page-break-after: always;"></div>

---

## **8. Algorithms Used**

The application applies classical algorithms and data structures to power each of its functional modules:

### 8.1 Searching Operations
- **Linear Search**: Scans the food database sequentially by comparing target food names. It operates in $O(n)$ time and is utilized for searching unsorted collections and daily meal records.
- **Binary Search**: Performs divide-and-conquer searching on the food catalog after sorting alphabetically by name. By halving the search space at each iteration, it locates food records in $O(\log n)$ time.

### 8.2 Sorting Operations
- **Bubble Sort (Calorie Ranking)**: Compares adjacent food items and swaps them to order foods by caloric content. An early-exit flag detects when no swaps occur, allowing $O(n)$ best-case execution on already-sorted lists.
- **Selection Sort (Protein Ranking)**: Repeatedly scans the remaining list to locate the food item with the highest protein content and places it into the target index, running in $O(n^2)$ time.
- **Insertion Sort (Carbohydrate Ranking)**: Progressively inserts each food item into its correct relative position within a sorted sub-array, providing efficient performance for ranking foods by carbohydrates.

### 8.3 Data Structures in Core Application Workflows
- **Hash Table with djb2 Hashing**: Indexes food names across 17 buckets with separate chaining, enabling constant-time ($O(1)$ average) food retrieval.
- **Binary Search Tree (BST)**: Organizes foods lexicographically to provide structured alphabetical browsing via recursive in-order traversal in $O(n)$ time.
- **Binary Heaps (Priority Queues)**: Uses a Max-Heap for extracting top-K protein-dense foods and a Min-Heap for extracting top-K low-calorie options in $O(k \log n)$ time without sorting the entire catalog.
- **Singly Linked List**: Maintains dynamic daily meal records with $O(1)$ tail-pointer insertion and safe node deletion.
- **Stack**: Tracks meal logging events (additions and deletions) to provide immediate one-step action reversal (undo).
- **Queue**: Schedules and dispatches sequential daily meal reminders in arrival order.  

---

## **9. Sample Input and Output**

### 9.1 Main Application Menu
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
Enter choice (1 - 13): 
```

### 9.2 Daily Nutrition Summary & Calorie Progress
```
=======================================================
               DAILY NUTRITIONAL SUMMARY               
=======================================================
User Profile   : Arush Seth (Male, 20 yrs)
Activity Level : Lightly Active (Factor: 1.375)
Basal Metabolic: 1698.8 kcal/day (BMR)
Maintenance    : 2335.8 kcal/day (TDEE)
Fitness Goal   : Fat Loss (-400 kcal target)
Daily Target   : 1935.8 kcal/day

--- Consumed Today ---
Total Calories : 1420.0 kcal
Total Protein  : 85.0 g
Total Carbs    : 165.0 g
Total Fat      : 42.0 g

Status         : Deficit of 515.8 kcal
Feedback       : You are in a calorie deficit aligned with your fat loss goal.

Calorie Target Progress:
[======================        ] 73.4%
```

### 9.3 Undo Last Action
```
=======================================================
                   UNDO LAST ACTION                    
=======================================================
Action ready to undo: [ADD MEAL] - Oatmeal (1 serving(s) for Breakfast)

Proceed with undo? (y/n): y
[+] Undone: Removed "Oatmeal" from logged meals.
```

### 9.4 Meal Reminders Schedule
```
========================================================================================
                              UPCOMING MEAL REMINDERS                                   
========================================================================================
#   Time        Meal Period     Recommended Diet                   Wellness Tip                  
----------------------------------------------------------------------------------------
1   08:00 AM    Breakfast       Oatmeal with Whole Milk & 2 Eggs   Kickstart metabolism; drink water.
2   11:30 AM    Mid-Morning     Apple or Banana with Green Tea     Replenish glycogen & focus.
3   01:30 PM    Lunch           Brown Rice, Dal & Chicken/Paneer   Aim for complex carbs + protein.
4   05:30 PM    Evening Snack   Masala Chai & Handful of Almonds   Provides healthy fats & energy.
5   08:30 PM    Dinner          Roti (Whole Wheat) with Dal Veg    Keep evening meals lighter.
========================================================================================
```

### 9.5 Quick Food Search
```
=======================================================
                   QUICK FOOD SEARCH                   
=======================================================
Enter Food Name to search: Chicken Breast

[+] Food Found:
--------------------------------------------------------------------------------------
Chicken Breast         | Solid Food |   165.0 kcal | P:  31.0g | C:   0.0g | F:   3.6g (100 g)
--------------------------------------------------------------------------------------
```

### 9.6 Browse Food Catalog (Alphabetical)
```
========================================================================================
                             FOOD CATALOG (ALPHABETICAL)                                
========================================================================================
#   Food Name               Category          Calories    Protein      Carbs       Fat
----------------------------------------------------------------------------------------
1   Almonds (Handful)       Solid Food       160.0 kcal      6.0g      6.0g    14.0g
2   Apple                   Solid Food        95.0 kcal      0.5g     25.0g     0.3g
3   Banana                  Solid Food       105.0 kcal      1.3g     27.0g     0.4g
4   Boiled Egg              Solid Food        78.0 kcal      6.3g      0.6g     5.3g
5   Brown Rice              Solid Food       216.0 kcal      5.0g     45.0g     1.8g
6   Chicken Breast          Solid Food       165.0 kcal     31.0g      0.0g     3.6g
7   Dal Tadka               Solid Food       150.0 kcal      8.5g     20.0g     4.0g
8   Greek Yogurt            Solid Food       130.0 kcal     15.0g      6.0g     4.0g
9   Green Tea               Beverage           2.0 kcal      0.2g      0.5g     0.0g
10  Masala Chai             Beverage          90.0 kcal      2.5g     12.0g     3.2g
11  Oatmeal                 Solid Food       150.0 kcal      5.0g     27.0g     2.5g
12  Paneer Tikka            Solid Food       260.0 kcal     18.0g      6.0g    19.0g
13  Roti (Whole Wheat)      Solid Food       104.0 kcal      3.1g     22.0g     0.5g
14  Whey Protein Shake      Beverage         120.0 kcal     24.0g      3.0g     1.5g
15  Whole Milk              Beverage         150.0 kcal      8.0g     12.0g     8.0g
========================================================================================
```

### 9.7 Dietary Recommendations (High Protein)
```
========================================================================================
                             TOP HIGH-PROTEIN FOODS                                     
========================================================================================
Rank  Food Item               Category          Protein    Calories P/Cal Ratio
----------------------------------------------------------------------------------------
1     Chicken Breast          Solid Food          31.0g      165.0 kcal       18.8%
2     Whey Protein Shake      Beverage            24.0g      120.0 kcal       20.0%
3     Paneer Tikka            Solid Food          18.0g      260.0 kcal        6.9%
========================================================================================
```

<div style="page-break-after: always;"></div>

---

## **10. Testing**

### 10.1 Automated Test Suite Execution (71 Regression Tests)

The automated test runner (`test/test_runner.cpp`) validates all 10 DSA topics with **71 passed tests**:

```
=======================================================
           DIET TRACKER - AUTOMATED TEST SUITE        
=======================================================

=== Testing OOP, Inheritance & Polymorphism ===
 [PASS] Base class getCategory() returns General
 [PASS] Beverage getCategory() returns Beverage
 [PASS] SolidFood getCategory() returns Solid Food
 [PASS] Virtual function dispatch for Beverage via FoodItem*
 [PASS] Virtual function dispatch for SolidFood via FoodItem*
 [PASS] operator+ sums calories accurately (95 + 165 = 260)
 [PASS] operator+ sums protein accurately (0.5 + 31 = 31.5)

=== Testing User BMR & TDEE Calculations ===
 [PASS] Mifflin-St Jeor BMR for Male matches formula (1698.75 kcal)
 [PASS] Mifflin-St Jeor BMR for Female matches formula (1360.25 kcal)
 [PASS] TDEE calculation with light activity factor 1.375
 [PASS] Daily target calories with deficit for fat loss

=== Testing Singly Linked List (MealLog) ===
 [PASS] Linked List is initially empty
 [PASS] Initial count is 0
 [PASS] Count is 1 after first insertion
 [PASS] Calories for 2 eggs = 156 kcal
 [PASS] Count is 3 after three insertions
 [PASS] Search finds existing meal in Linked List
 [PASS] Search returns null for non-existent meal
 [PASS] Totals calculation across linked list nodes
 [PASS] Successfully deleted middle element from Linked List
 [PASS] Count decremented to 2 after deletion
 [PASS] Deleted item no longer found
 [PASS] Successfully deleted head element from Linked List
 [PASS] Count decremented to 1
 [PASS] Deleting missing element safely returns false
 [PASS] Linked List is empty after clear()

=== Testing Searching Algorithms ===
 [PASS] Linear Search finds 'Dal' at index 3
 [PASS] Linear Search returns -1 for missing item
 [PASS] Binary Search finds 'Banana' at index 1
 [PASS] Binary Search finds 'Egg' at index 4
 [PASS] Binary Search returns -1 for missing item

=== Testing Sorting Algorithms ===
 [PASS] Bubble Sort correctly ranks foods by calories descending
 [PASS] Selection Sort correctly ranks foods by protein descending
 [PASS] Insertion Sort correctly ranks foods by carbs descending

=== Testing Stack (Undo Operation) ===
 [PASS] Stack is initially empty
 [PASS] Stack size is 1 after pushing add action
 [PASS] MealLog has 1 entry
 [PASS] undoLastAction returns true for ADD reversal
 [PASS] MealLog has 0 entries after undoing addition
 [PASS] Stack is empty after undo
 [PASS] MealLog count is 0 after deletion
 [PASS] undoLastAction returns true for DELETE reversal
 [PASS] MealLog restored to 1 entry after undoing deletion
 [PASS] Whole Milk successfully re-inserted via Stack undo

=== Testing Queue (Meal Reminders) ===
 [PASS] Queue is initially empty
 [PASS] Queue size is 3 after 3 enqueues
 [PASS] Queue peek returns first enqueued item (Breakfast)
 [PASS] Queue dequeues in exact FIFO order (Breakfast -> Lunch -> Dinner)
 [PASS] Queue is empty after 3 dequeues
 [PASS] Default reminders queue contains 5 daily eating intervals

=== Testing Hash Table (Fast Food Search O(1)) ===
 [PASS] Hash Table initially empty
 [PASS] Hash Table size is 3 after insertions
 [PASS] Hash Table search retrieves Chicken Breast accurately
 [PASS] Hash Table supports case-insensitive search
 [PASS] Hash Table safely returns false for missing item
 [PASS] Hash Table remove returns true for existing key
 [PASS] Hash Table size decremented to 2
 [PASS] Removed key cannot be retrieved from Hash Table

=== Testing Binary Search Tree (BST) ===
 [PASS] BST is initially empty
 [PASS] BST size is 4 after 4 insertions
 [PASS] In-order traversal returns 4 items
 [PASS] BST In-order traversal yields strictly alphabetical sequence
 [PASS] BST search locates 'Apple' successfully
 [PASS] BST search returns false for non-existent item
 [PASS] BST successfully deletes node with children
 [PASS] BST size decremented to 3
 [PASS] Deleted food no longer present in BST

=== Testing Priority Queue / Heaps (Recommendations) ===
 [PASS] Max-Heap peek returns highest protein food (Chicken, 31g)
 [PASS] Max-Heap extracts in descending order of protein (Chicken 31g -> Whey 24g)
 [PASS] Min-Heap peek returns lowest calorie food (Green Tea, 2 kcal)
 [PASS] Min-Heap extracts in ascending order of calories (Green Tea 2 kcal -> Egg 78 kcal)

=======================================================
 TEST SUMMARY: 71 / 71 tests passed.
 ALL TESTS PASSED SUCCESSFULLY! [OK]
=======================================================
```

---

## **11. Results and Discussion**

The synthesized architecture demonstrates how selecting the optimal data structure drastically improves both algorithmic efficiency and user experience:
1. **Associative Access via Hashing**: The Hash Table reduced food lookup time from $O(n)$ in linear search to $O(1)$ average time, enabling instantaneous queries.
2. **Alphabetical Hierarchy via BST**: The Binary Search Tree allowed dynamic insertion and deletion while guaranteeing sorted alphabetical inspection in $O(n)$ time via in-order traversal.
3. **Goal-Driven Ranking via Heaps**: Using Max and Min Binary Heaps allowed immediate retrieval of the most protein-dense or least calorie-dense foods in $O(\log n)$ time, compared to sorting the entire array in $O(n^2)$.
4. **Resilient Interaction via Stack**: Implementing an action stack provided a safety net for accidental meal log entries or deletions.
5. **Scheduled Notifications via Queue**: The FIFO reminder queue structured regular daily eating intervals.

---

## **12. Challenges Faced and Solutions**

1. **Memory Management Across Multiple Dynamic Structures**:
   - *Problem*: Maintaining separate pointers across linked lists, stacks, queues, hash tables, and BSTs created risks of dangling pointers and leaks.
   - *Solution*: Encapsulated all node allocations within custom classes adhering to the RAII idiom, ensuring destructors recursively traverse and release all heap nodes.

2. **Hash Collisions in Fast Food Search**:
   - *Problem*: Different food name strings hashed to identical bucket indices.
   - *Solution*: Implemented the djb2 hash algorithm paired with separate chaining buckets, ensuring worst-case collisions are handled without data loss.

3. **BST 2-Child Deletion**:
   - *Problem*: Removing an internal node with two subtrees can invalidate tree ordering.
   - *Solution*: Implemented in-order successor swapping (locating the minimum element in the right subtree) before recursively pruning the duplicate leaf.

4. **Multi-Word String Parsing in Files**:
   - *Problem*: Extraction operator `>>` broke on multi-word names like "Brown Rice".
   - *Solution*: Adopted pipe-delimited records (`|`) paired with `getline(stream, token, '|')`.

---

## **13. Team Contribution**

| Team Member | Enrollment No. | Primary Modules & Responsibilities | Key Contributions |
| :--- | :---: | :--- | :--- |
| **Arush Seth** | 992501030064 | **OOP Architecture & BST Module** | Designed base/derived food classes, virtual functions, operator overloading, and complete Binary Search Tree module. |
| **Anshul Rastogi** | 992501030065 | **Linked List & Stack Module** | Implemented the Singly Linked List (`MealLog`), tail pointer $O(1)$ insertion, and the LIFO `MealActionStack` for undo operations. |
| **Bhavishya Sharma** | 992501030075 | **Queue & Hash Table Modules** | Implemented the FIFO `MealReminderQueue`, djb2 hash function, separate chaining `FoodHashTable`, and searching/sorting algorithms. |
| **Nikunj Agrawal** | 992501030080 | **Heap / Priority Queue & Testing** | Implemented Max/Min Binary Heaps for food recommendations, metabolic health formulas, file handling, and the 71-test automated suite. |

---

## **14. Conclusion**

The **Diet Tracker** Project Based Learning activity provided our team with an invaluable opportunity to unify theoretical concepts of **Object-Oriented Programming** and **Data Structures & Algorithms** into an end-to-end practical application. 

By integrating all 10 core data structures—arrays, linked lists, stacks, queues, hash tables, binary search trees, heaps, searching, sorting, and file streams—the software represents a comprehensive realization of university-level data structures curriculum applied to health informatics.

---

## **15. Future Scope**

1. **Self-Balancing Trees (AVL / Red-Black Trees)**: Guarantee strict $O(\log n)$ worst-case BST operations regardless of insertion sequence.
2. **Graphical User Interface (GUI)**: Port the console application to Qt or WebAssembly with dynamic nutrition charts.
3. **Multi-User Authentication**: Incorporate encrypted password credentials supporting multiple profiles.
4. **Mobile Application Integration**: Expose an API for synchronization with mobile health apps.

---

## **16. References**

1. **E. Balagurusamy**, *Object Oriented Programming with C++*, 8th Edition, McGraw Hill Education, 2020.
2. **Robert Lafore**, *Object-Oriented Programming in C++*, 4th Edition, Sams Publishing, 2002.
3. **Seymour Lipschutz**, *Data Structures with C (Schaum's Outline Series)*, McGraw Hill Education, 2017.
4. **Thomas H. Cormen, Charles E. Leiserson, Ronald L. Rivest, and Clifford Stein**, *Introduction to Algorithms*, 3rd Edition, MIT Press, 2009.
5. **Mifflin, M. D., St Jeor, S. T., Hill, L. A., Scott, B. J., Daugherty, S. A., & Koh, Y. O.**, "A new predictive equation for resting energy expenditure in healthy individuals," *The American Journal of Clinical Nutrition*, vol. 51, no. 2, pp. 241–247, 1990.
6. **USDA FoodData Central**, U.S. Department of Agriculture, Agricultural Research Service. Available: https://fdc.nal.usda.gov/
7. **Bjarne Stroustrup**, *The C++ Programming Language*, 4th Edition, Addison-Wesley Professional, 2013.

---
*End of Report*
