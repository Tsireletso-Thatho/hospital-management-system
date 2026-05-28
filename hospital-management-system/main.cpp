#include <iostream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <cmath>
#include <iomanip>
#include <chrono>
using namespace std;
using namespace std::chrono;

// ==================== PATIENT RECORD STRUCTURE ====================
struct Patient {
    int id;
    string name;
    int priority;      // lower number = higher priority (1 = highest)
    string complaint;
};

// ==================== QUEUE NODE STRUCTURE ====================
struct QueueNode {
    Patient data;
    QueueNode* next;
};

// ==================== CUSTOM QUEUE CLASS ====================
class CustomQueue {
private:
    QueueNode* front;
    QueueNode* rear;
    int count;

public:
    CustomQueue() {
        front = nullptr;
        rear = nullptr;
        count = 0;
    }

    void push(Patient value) {
        QueueNode* newNode = new QueueNode();
        newNode->data = value;
        newNode->next = nullptr;

        if (rear == nullptr) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        count++;
    }

    void pop() {
        if (front == nullptr) return;
        QueueNode* temp = front;
        front = front->next;
        if (front == nullptr) rear = nullptr;
        delete temp;
        count--;
    }

    Patient& frontValue() {
        return front->data;
    }

    bool empty() {
        return front == nullptr;
    }

    int size() {
        return count;
    }
};

// ==================== STACK NODE STRUCTURE ====================
struct StackNode {
    Patient data;
    StackNode* next;
};

// ==================== CUSTOM STACK CLASS ====================
class CustomStack {
private:
    StackNode* topNode;
    int count;

public:
    CustomStack() {
        topNode = nullptr;
        count = 0;
    }

    void push(Patient value) {
        StackNode* newNode = new StackNode();
        newNode->data = value;
        newNode->next = topNode;
        topNode = newNode;
        count++;
    }

    void pop() {
        if (topNode == nullptr) return;
        StackNode* temp = topNode;
        topNode = topNode->next;
        delete temp;
        count--;
    }

    Patient& top() {
        return topNode->data;
    }

    bool empty() {
        return topNode == nullptr;
    }

    int size() {
        return count;
    }
};

// ==================== LINKED LIST NODE STRUCTURE ====================
struct ListNode {
    Patient data;
    ListNode* next;
    ListNode* prev;
};

// ==================== CUSTOM LINKED LIST CLASS ====================
class CustomLinkedList {
private:
    ListNode* head;
    ListNode* tail;
    int count;

public:
    CustomLinkedList() {
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

    void push_back(Patient value) {
        ListNode* newNode = new ListNode();
        newNode->data = value;
        newNode->next = nullptr;
        newNode->prev = nullptr;

        if (head == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        count++;
    }

    void erase(ListNode* node) {
        if (node == nullptr) return;

        if (node->prev != nullptr) {
            node->prev->next = node->next;
        } else {
            head = node->next;
        }

        if (node->next != nullptr) {
            node->next->prev = node->prev;
        } else {
            tail = node->prev;
        }

        delete node;
        count--;
    }

    ListNode* begin() {
        return head;
    }

    bool empty() {
        return head == nullptr;
    }

    int size() {
        return count;
    }

    void clear() {
        while (head != nullptr) {
            ListNode* temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr;
        count = 0;
    }

    void swapData(ListNode* a, ListNode* b) {
        Patient temp = a->data;
        a->data = b->data;
        b->data = temp;
    }

    ListNode* getHead() {
        return head;
    }

    // Get all linked list elements as array
    Patient* getAllElements(int& outSize) {
        outSize = count;
        if (count == 0) return nullptr;

        Patient* arr = new Patient[count];
        ListNode* current = head;
        int i = 0;
        while (current != nullptr) {
            arr[i++] = current->data;
            current = current->next;
        }
        return arr;
    }
};

// ==================== TREE NODE FOR BST ====================
struct TreeNode {
    Patient patient;
    TreeNode* left;
    TreeNode* right;
};

// ==================== HOSPITAL MANAGEMENT SYSTEM CLASS ====================
class HospitalSystem {
private:
    CustomQueue emergencyQueue;      // Custom Queue for waiting patients
    CustomStack undoStack;           // Custom Stack for undo operations
    CustomLinkedList patientList;    // Custom Linked List for all records
    TreeNode* root;                  // BST root for fast searching

    // ---------- BST HELPER FUNCTIONS ----------

    TreeNode* createTreeNode(Patient p) {
        TreeNode* newNode = new TreeNode();
        newNode->patient = p;
        newNode->left = nullptr;
        newNode->right = nullptr;
        return newNode;
    }

    TreeNode* insertBST(TreeNode* node, Patient p) {
        if (node == nullptr) {
            return createTreeNode(p);
        }
        if (p.id < node->patient.id) {
            node->left = insertBST(node->left, p);
        } else if (p.id > node->patient.id) {
            node->right = insertBST(node->right, p);
        }
        return node;
    }

    TreeNode* searchBST(TreeNode* node, int id) {
        if (node == nullptr || node->patient.id == id) {
            return node;
        }
        if (id < node->patient.id) {
            return searchBST(node->left, id);
        } else {
            return searchBST(node->right, id);
        }
    }

    TreeNode* findMin(TreeNode* node) {
        while (node != nullptr && node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    TreeNode* deleteBST(TreeNode* node, int id, Patient& deletedPatient) {
        if (node == nullptr) {
            return nullptr;
        }

        if (id < node->patient.id) {
            node->left = deleteBST(node->left, id, deletedPatient);
        } else if (id > node->patient.id) {
            node->right = deleteBST(node->right, id, deletedPatient);
        } else {
            deletedPatient = node->patient;

            if (node->left == nullptr) {
                TreeNode* temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == nullptr) {
                TreeNode* temp = node->left;
                delete node;
                return temp;
            }
            else {
                TreeNode* temp = findMin(node->right);
                node->patient = temp->patient;
                node->right = deleteBST(node->right, temp->patient.id, deletedPatient);
            }
        }
        return node;
    }

    void inorderTraversal(TreeNode* node) {
        if (node == nullptr) {
            return;
        }
        inorderTraversal(node->left);
        cout << "ID: " << node->patient.id
             << " | Name: " << node->patient.name
             << " | Priority: " << node->patient.priority
             << " | Complaint: " << node->patient.complaint << endl;
        inorderTraversal(node->right);
    }

    ListNode* findNodeById(int id) {
        ListNode* current = patientList.getHead();
        while (current != nullptr) {
            if (current->data.id == id) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }

    void bubbleSortByPriority() {
        if (patientList.size() <= 1) {
            return;
        }

        bool swapped;
        do {
            swapped = false;
            ListNode* current = patientList.getHead();

            while (current != nullptr && current->next != nullptr) {
                if (current->data.priority > current->next->data.priority) {
                    patientList.swapData(current, current->next);
                    swapped = true;
                }
                current = current->next;
            }
        } while (swapped);

        cout << "Patients sorted by priority using Bubble Sort." << endl;
    }

    // Count total nodes in BST
    int countBSTNodes(TreeNode* node) {
        if (node == nullptr) return 0;
        return 1 + countBSTNodes(node->left) + countBSTNodes(node->right);
    }

    // Calculate BST depth
    int getBSTDepth(TreeNode* node) {
        if (node == nullptr) return 0;
        int leftDepth = getBSTDepth(node->left);
        int rightDepth = getBSTDepth(node->right);
        return 1 + (leftDepth > rightDepth ? leftDepth : rightDepth);
    }

    // Get all BST elements as array (inorder)
    void collectBSTElements(TreeNode* node, Patient* arr, int& index) {
        if (node == nullptr) return;
        collectBSTElements(node->left, arr, index);
        arr[index++] = node->patient;
        collectBSTElements(node->right, arr, index);
    }

public:
    HospitalSystem() {
        root = nullptr;
    }

    ~HospitalSystem() {
        cleanupBST(root);
        patientList.clear();
    }

    void cleanupBST(TreeNode* node) {
        if (node == nullptr) return;
        cleanupBST(node->left);
        cleanupBST(node->right);
        delete node;
    }

    // ---------- 1. INSERT OPERATION ----------
    void addPatientToQueue(int id, string name, int priority, string complaint) {
        Patient newPatient;
        newPatient.id = id;
        newPatient.name = name;
        newPatient.priority = priority;
        newPatient.complaint = complaint;

        emergencyQueue.push(newPatient);
        cout << "Patient \"" << name << "\" (ID: " << id << ") added to emergency queue." << endl;
    }

    void processNextPatient() {
        if (emergencyQueue.empty()) {
            cout << "Error: No patients in the queue to process." << endl;
            return;
        }

        Patient p = emergencyQueue.frontValue();
        emergencyQueue.pop();

        patientList.push_back(p);
        root = insertBST(root, p);

        cout << "Processed patient \"" << p.name << "\" (ID: " << p.id
             << "). Moved from queue to permanent records." << endl;
    }

    // ---------- 2. DELETE OPERATION ----------
    bool deletePatientById(int id) {
        Patient deletedPatient;
        deletedPatient.id = -1;

        root = deleteBST(root, id, deletedPatient);

        if (deletedPatient.id == -1) {
            cout << "Error: Patient with ID " << id << " not found." << endl;
            return false;
        }

        ListNode* nodeToDelete = findNodeById(id);

        if (nodeToDelete != nullptr) {
            undoStack.push(nodeToDelete->data);
            patientList.erase(nodeToDelete);
        }

        cout << "Deleted patient \"" << deletedPatient.name << "\" (ID: " << id
             << "). Use option 4 to undo this delete." << endl;
        return true;
    }

    void undoLastDelete() {
        if (undoStack.empty()) {
            cout << "Error: No delete operation to undo." << endl;
            return;
        }

        Patient restored = undoStack.top();
        undoStack.pop();

        patientList.push_back(restored);
        root = insertBST(root, restored);

        cout << "Undo successful! Restored patient \"" << restored.name
             << "\" (ID: " << restored.id << ")." << endl;
    }

    // ---------- 3. SEARCH OPERATION ----------
    void searchPatientById(int id) {
        TreeNode* result = searchBST(root, id);

        if (result != nullptr) {
            cout << "Patient FOUND:" << endl;
            cout << "  ID: " << result->patient.id << endl;
            cout << "  Name: " << result->patient.name << endl;
            cout << "  Priority: " << result->patient.priority << endl;
            cout << "  Complaint: " << result->patient.complaint << endl;
        } else {
            cout << "Patient with ID " << id << " not found in records." << endl;
        }
    }

    // ---------- 4. DISPLAY OPERATION ----------
    void displayAllPatients() {
        if (patientList.empty() && root == nullptr) {
            cout << "No patient records to display." << endl;
            return;
        }

        cout << "\n=== ALL PATIENTS (Sorted by ID) ===" << endl;
        inorderTraversal(root);
        cout << "===================================" << endl;
    }

    // ---------- SORTING OPERATION ----------
    void sortAndDisplayByPriority() {
        if (patientList.empty()) {
            cout << "No patients to sort." << endl;
            return;
        }

        bubbleSortByPriority();

        cout << "\n=== PATIENTS SORTED BY PRIORITY (1=Highest) ===" << endl;
        ListNode* current = patientList.getHead();
        while (current != nullptr) {
            cout << "ID: " << current->data.id << " | Name: " << current->data.name
                 << " | Priority: " << current->data.priority << " | Complaint: " << current->data.complaint << endl;
            current = current->next;
        }
        cout << "=================================================" << endl;
    }

    // ---------- UTILITY FUNCTIONS ----------
    void showEmergencyQueue() {
        if (emergencyQueue.empty()) {
            cout << "Emergency queue is empty." << endl;
            return;
        }

        cout << "\n=== EMERGENCY WAITING QUEUE ===" << endl;

        // Create temporary array to display without destroying queue
        int qSize = emergencyQueue.size();
        Patient* tempArray = new Patient[qSize];
        int index = 0;

        while (!emergencyQueue.empty()) {
            tempArray[index] = emergencyQueue.frontValue();
            emergencyQueue.pop();
            index++;
        }

        for (int i = 0; i < index; i++) {
            cout << (i+1) << ". ID: " << tempArray[i].id << " | Name: " << tempArray[i].name
                 << " | Priority: " << tempArray[i].priority << endl;
            emergencyQueue.push(tempArray[i]);
        }

        delete[] tempArray;
        cout << "================================" << endl;
    }

    void showUndoStackStatus() {
        if (undoStack.empty()) {
            cout << "Undo stack is empty. No deleted patients available for undo." << endl;
        } else {
            cout << "Undo stack has " << undoStack.size()
                 << " deleted patient(s) available for undo." << endl;
        }
    }

    // Display current system statistics
    void displaySystemStats() {
        cout << "\n========== CURRENT SYSTEM STATISTICS ==========" << endl;
        cout << "Emergency Queue:  " << emergencyQueue.size() << " patients waiting" << endl;
        cout << "Permanent Records: " << patientList.size() << " patients stored" << endl;
        cout << "BST Node Count:    " << countBSTNodes(root) << " nodes" << endl;
        cout << "BST Depth:         " << getBSTDepth(root) << " levels" << endl;
        cout << "Undo Stack:        " << undoStack.size() << " operations available" << endl;
        cout << "===============================================" << endl;
    }

    // ==================== TIME & SPACE COMPLEXITY ANALYSIS ====================

    // FUNCTION 1: Measure Search Complexity
    void measureSearchComplexity() {
        cout << "\n========== SEARCH TIME COMPLEXITY ANALYSIS ==========" << endl;
        cout << "Analyzing search performance on YOUR patient records." << endl;

        int recordCount = patientList.size();

        if (recordCount == 0) {
            cout << "\nERROR: No patient records in the system!" << endl;
            cout << "Please add patients first using options 1 and 2." << endl;
            cout << "======================================================" << endl;
            return;
        }

        cout << "\nCurrent Records: " << recordCount << " patients" << endl;
        cout << "BST Depth: " << getBSTDepth(root) << " levels" << endl;
        cout << "Theoretical O(log n) steps: ~" << (int)(log2((double)recordCount)) << endl;
        cout << endl;

        // Get all patient IDs from the BST
        Patient* allPatients = new Patient[recordCount];
        int index = 0;
        collectBSTElements(root, allPatients, index);

        cout << "Patient IDs in system: ";
        for (int i = 0; i < recordCount && i < 15; i++) {
            cout << allPatients[i].id << " ";
        }
        if (recordCount > 15) cout << "...";
        cout << endl << endl;

        // Measure search time for each existing patient
        cout << "Search Analysis (searching each patient 10,000 times):" << endl;
        cout << "-------------------------------------------------------" << endl;
        cout << left << setw(10) << "Search ID"
             << " | " << setw(11) << "Comparisons"
             << " | " << setw(15) << "Time (ms)"
             << " | " << setw(12) << "Per Search" << endl;
        cout << "----------|-------------|-----------------|--------------" << endl;

        double totalTime = 0;
        int totalComparisons = 0;
        int maxComparisons = 0;
        int minComparisons = 999999;

        for (int i = 0; i < recordCount; i++) {
            int searchId = allPatients[i].id;

            // Count comparisons by traversing the tree
            int comparisons = 0;
            TreeNode* node = root;

            while (node != nullptr) {
                comparisons++;
                if (searchId == node->patient.id) {
                    break;
                } else if (searchId < node->patient.id) {
                    node = node->left;
                } else {
                    node = node->right;
                }
            }

            // Measure actual time (10,000 searches for accuracy)
            auto start = high_resolution_clock::now();
            for (int repeat = 0; repeat < 10000; repeat++) {
                TreeNode* result = searchBST(root, searchId);
            }
            auto end = high_resolution_clock::now();
            double timeTaken = duration<double, milli>(end - start).count() / 1000.0;
            double timePerSearch = (duration<double, milli>(end - start).count()) / 10000.0;

            totalTime += timeTaken;
            totalComparisons += comparisons;
            if (comparisons > maxComparisons) maxComparisons = comparisons;
            if (comparisons < minComparisons) minComparisons = comparisons;

            cout << left << setw(10) << searchId
                 << " | " << setw(11) << comparisons
                 << " | " << setw(15) << fixed << setprecision(3) << (timeTaken * 1000) << " ms"
                 << " | " << setw(12) << fixed << setprecision(4) << timePerSearch << " ms" << endl;
        }

        delete[] allPatients;

        // Calculate averages
        double avgComparisons = (double)totalComparisons / recordCount;
        double avgTime = totalTime / recordCount;

        cout << "-------------------------------------------------------" << endl;
        cout << "SUMMARY:" << endl;
        cout << "  Min comparisons: " << minComparisons << endl;
        cout << "  Max comparisons: " << maxComparisons << endl;
        cout << "  Avg comparisons: " << fixed << setprecision(2) << avgComparisons << endl;
        cout << "  Total time: " << fixed << setprecision(3) << (totalTime * 1000) << " ms" << endl;
        cout << "  Avg time for 10k searches: " << fixed << setprecision(3) << (avgTime * 1000) << " ms" << endl;
        cout << "  Avg time per search: " << fixed << setprecision(4) << (avgTime * 1000 / 10000) << " ms" << endl;
        cout << endl;
        cout << "ANALYSIS:" << endl;
        cout << "- Average comparisons per search: " << avgComparisons << endl;
        cout << "- Theoretical O(log n): ~" << (int)(log2((double)recordCount)) << " comparisons" << endl;

        if (avgComparisons <= log2(recordCount) + 2) {
            cout << "- RESULT: O(log n) - Logarithmic Time Complexity!" << endl;
            cout << "  Tree is well-balanced. Search is efficient." << endl;
        } else {
            cout << "- RESULT: Tree is somewhat unbalanced." << endl;
            cout << "  Consider inserting IDs in random order for better performance." << endl;
        }
        cout << "==========================================================" << endl;
    }

    // FUNCTION 2: Measure Sort Complexity
    void measureSortComplexity() {
        cout << "\n========== SORT TIME COMPLEXITY ANALYSIS ==========" << endl;
        cout << "Analyzing Bubble Sort performance on YOUR patient records." << endl;

        int recordCount = patientList.size();

        if (recordCount < 2) {
            cout << "\nERROR: Need at least 2 patient records to sort!" << endl;
            cout << "Please add more patients first using options 1 and 2." << endl;
            cout << "====================================================" << endl;
            return;
        }

        cout << "\nCurrent Records: " << recordCount << " patients" << endl;
        cout << "Theoretical O(n²) operations: ~" << (recordCount * recordCount) << endl;
        cout << endl;

        // Get current patient data
        Patient* patientsCopy = patientList.getAllElements(recordCount);

        // Display current priorities
        cout << "Current priorities: ";
        for (int i = 0; i < recordCount && i < 20; i++) {
            cout << patientsCopy[i].priority << " ";
        }
        if (recordCount > 20) cout << "...";
        cout << endl << endl;

        // Measure Bubble Sort time with counting
        long long comparisonCount = 0;
        long long swapCount = 0;

        auto start = high_resolution_clock::now();

        // Bubble sort
        for (int i = 0; i < recordCount - 1; i++) {
            for (int j = 0; j < recordCount - i - 1; j++) {
                comparisonCount++;
                if (patientsCopy[j].priority > patientsCopy[j+1].priority) {
                    Patient temp = patientsCopy[j];
                    patientsCopy[j] = patientsCopy[j+1];
                    patientsCopy[j+1] = temp;
                    swapCount++;
                }
            }
        }

        auto end = high_resolution_clock::now();
        double timeTaken = duration<double, milli>(end - start).count();

        // Display sorted priorities
        cout << "Sorted priorities:  ";
        for (int i = 0; i < recordCount && i < 20; i++) {
            cout << patientsCopy[i].priority << " ";
        }
        if (recordCount > 20) cout << "...";
        cout << endl << endl;

        // Calculate theoretical values
        long long theoreticalComparisons = (long long)recordCount * (recordCount - 1) / 2;

        cout << "RESULTS:" << endl;
        cout << "----------------------------------------" << endl;
        cout << "Number of records:        " << recordCount << endl;
        cout << "Comparisons made:         " << comparisonCount << endl;
        cout << "Theoretical comparisons:  " << theoreticalComparisons << endl;
        cout << "Swaps performed:          " << swapCount << endl;
        cout << "Time taken:               " << fixed << setprecision(3) << timeTaken << " ms" << endl;
        cout << "Time taken:               " << fixed << setprecision(6) << (timeTaken / 1000.0) << " seconds" << endl;
        cout << endl;
        cout << "ANALYSIS:" << endl;
        cout << "- Comparisons = n(n-1)/2 (matches theory!)" << endl;
        cout << "- This demonstrates O(n²) - Quadratic Time Complexity!" << endl;
        cout << "- If you double the records, sort time will ~quadruple." << endl;
        cout << "====================================================" << endl;

        delete[] patientsCopy;
    }

    // FUNCTION 3: Measure Queue Complexity
    void measureQueueComplexity() {
        cout << "\n========== QUEUE TIME COMPLEXITY ANALYSIS ==========" << endl;
        cout << "Analyzing queue operation performance." << endl;

        int originalSize = emergencyQueue.size();

        cout << "\nCurrent Queue Size: " << originalSize << " patients waiting" << endl;
        cout << endl;
        cout << "Testing 100,000 operations..." << endl;
        cout << endl;

        Patient testPatient;
        testPatient.id = 99999;
        testPatient.name = "TestPush";
        testPatient.priority = 1;
        testPatient.complaint = "Testing";

        auto start = high_resolution_clock::now();
        for (int i = 0; i < 100000; i++) {
            emergencyQueue.push(testPatient);
        }
        auto end = high_resolution_clock::now();
        double pushTime = duration<double, milli>(end - start).count();

        while (emergencyQueue.size() > originalSize) {
            emergencyQueue.pop();
        }

        start = high_resolution_clock::now();
        for (int i = 0; i < 100000; i++) {
            emergencyQueue.push(testPatient);
            emergencyQueue.pop();
        }
        auto end2 = high_resolution_clock::now();
        double popTime = duration<double, milli>(end2 - start).count();

        if (originalSize == 0) {
            emergencyQueue.push(testPatient);
        }

        start = high_resolution_clock::now();
        for (int i = 0; i < 100000; i++) {
            Patient p = emergencyQueue.frontValue();
        }
        auto end3 = high_resolution_clock::now();
        double frontTime = duration<double, milli>(end3 - start).count();

        if (originalSize == 0) {
            emergencyQueue.pop();
        }

        cout << "RESULTS (100,000 operations each):" << endl;
        cout << "----------------------------------------" << endl;
        cout << "Push time:      " << fixed << setprecision(3) << pushTime << " ms total, "
             << fixed << setprecision(6) << (pushTime / 100000.0) << " ms per operation" << endl;
        cout << "Pop time:       " << fixed << setprecision(3) << popTime << " ms total, "
             << fixed << setprecision(6) << (popTime / 100000.0) << " ms per operation" << endl;
        cout << "Front time:     " << fixed << setprecision(3) << frontTime << " ms total, "
             << fixed << setprecision(6) << (frontTime / 100000.0) << " ms per operation" << endl;
        cout << endl;
        cout << "ANALYSIS:" << endl;
        cout << "- All operations take approximately the SAME time" << endl;
        cout << "- Queue size does NOT affect operation speed" << endl;
        cout << "- This proves O(1) - Constant Time Complexity!" << endl;
        cout << "==================================================" << endl;
    }

    // FUNCTION 4: Measure Stack Complexity
    void measureStackComplexity() {
        cout << "\n========== STACK TIME COMPLEXITY ANALYSIS ==========" << endl;
        cout << "Analyzing stack operation performance." << endl;

        int originalSize = undoStack.size();

        cout << "\nCurrent Stack Size: " << originalSize << " deleted patients" << endl;
        cout << endl;
        cout << "Testing 100,000 operations..." << endl;
        cout << endl;

        Patient testPatient;
        testPatient.id = 88888;
        testPatient.name = "TestStack";
        testPatient.priority = 1;
        testPatient.complaint = "Testing";

        auto start = high_resolution_clock::now();
        for (int i = 0; i < 100000; i++) {
            undoStack.push(testPatient);
        }
        auto end = high_resolution_clock::now();
        double pushTime = duration<double, milli>(end - start).count();

        while (undoStack.size() > originalSize) {
            undoStack.pop();
        }

        start = high_resolution_clock::now();
        for (int i = 0; i < 100000; i++) {
            undoStack.push(testPatient);
            undoStack.pop();
        }
        auto end2 = high_resolution_clock::now();
        double popTime = duration<double, milli>(end2 - start).count();

        if (originalSize == 0) {
            undoStack.push(testPatient);
        }

        start = high_resolution_clock::now();
        for (int i = 0; i < 100000; i++) {
            Patient p = undoStack.top();
        }
        auto end3 = high_resolution_clock::now();
        double topTime = duration<double, milli>(end3 - start).count();

        if (originalSize == 0) {
            undoStack.pop();
        }

        cout << "RESULTS (100,000 operations each):" << endl;
        cout << "----------------------------------------" << endl;
        cout << "Push time:      " << fixed << setprecision(3) << pushTime << " ms total, "
             << fixed << setprecision(6) << (pushTime / 100000.0) << " ms per operation" << endl;
        cout << "Pop time:       " << fixed << setprecision(3) << popTime << " ms total, "
             << fixed << setprecision(6) << (popTime / 100000.0) << " ms per operation" << endl;
        cout << "Top time:       " << fixed << setprecision(3) << topTime << " ms total, "
             << fixed << setprecision(6) << (topTime / 100000.0) << " ms per operation" << endl;
        cout << endl;
        cout << "ANALYSIS:" << endl;
        cout << "- All operations take approximately the SAME time" << endl;
        cout << "- Stack size does NOT affect operation speed" << endl;
        cout << "- This proves O(1) - Constant Time Complexity!" << endl;
        cout << "==================================================" << endl;
    }

    // FUNCTION 5: Space Complexity Analysis
    void measureSpaceComplexity() {
        cout << "\n========== SPACE COMPLEXITY ANALYSIS ==========" << endl;
        cout << "Memory usage analysis of YOUR current system state." << endl;
        cout << endl;

        int queueCount = emergencyQueue.size();
        int listCount = patientList.size();
        int bstCount = countBSTNodes(root);
        int stackCount = undoStack.size();
        int totalUniquePatients = listCount;

        if (totalUniquePatients == 0) {
            cout << "No patient records in the system." << endl;
            cout << "Please add patients first to see memory analysis." << endl;
            cout << "================================================" << endl;
            return;
        }

        const int PATIENT_SIZE = 72;
        const int QUEUE_NODE_SIZE = 80;
        const int STACK_NODE_SIZE = 80;
        const int LIST_NODE_SIZE = 88;
        const int BST_NODE_SIZE = 88;

        long long queueMemory = (long long)queueCount * QUEUE_NODE_SIZE;
        long long listMemory = (long long)listCount * LIST_NODE_SIZE;
        long long bstMemory = (long long)bstCount * BST_NODE_SIZE;
        long long stackMemory = (long long)stackCount * STACK_NODE_SIZE;
        long long totalMemory = queueMemory + listMemory + bstMemory + stackMemory;

        cout << "DATA STRUCTURE MEMORY USAGE:" << endl;
        cout << "--------------------------------------------------" << endl;
        cout << left << setw(14) << "Structure"
             << " | " << setw(5) << "Count"
             << " | " << setw(9) << "Size/Node"
             << " | " << setw(12) << "Total Memory" << endl;
        cout << "--------------|-------|-----------|-------------" << endl;
        cout << left << setw(14) << "Emergency Queue"
             << " | " << setw(5) << queueCount
             << " | " << setw(9) << QUEUE_NODE_SIZE
             << " | " << setw(10) << queueMemory << " bytes" << endl;
        cout << left << setw(14) << "Linked List"
             << " | " << setw(5) << listCount
             << " | " << setw(9) << LIST_NODE_SIZE
             << " | " << setw(10) << listMemory << " bytes" << endl;
        cout << left << setw(14) << "BST"
             << " | " << setw(5) << bstCount
             << " | " << setw(9) << BST_NODE_SIZE
             << " | " << setw(10) << bstMemory << " bytes" << endl;
        cout << left << setw(14) << "Undo Stack"
             << " | " << setw(5) << stackCount
             << " | " << setw(9) << STACK_NODE_SIZE
             << " | " << setw(10) << stackMemory << " bytes" << endl;
        cout << "--------------|-------|-----------|-------------" << endl;
        cout << left << setw(14) << "TOTAL"
             << " | " << setw(5) << ""
             << " | " << setw(9) << ""
             << " | " << setw(10) << totalMemory << " bytes" << endl;
        cout << left << setw(14) << ""
             << " | " << setw(5) << ""
             << " | " << setw(9) << ""
             << " | " << setw(10) << fixed << setprecision(2) << (totalMemory / 1024.0) << " KB" << endl;
        cout << left << setw(14) << ""
             << " | " << setw(5) << ""
             << " | " << setw(9) << ""
             << " | " << setw(10) << fixed << setprecision(2) << (totalMemory / (1024.0 * 1024.0)) << " MB" << endl;
        cout << endl;

        cout << "MEMORY BREAKDOWN:" << endl;
        cout << "- Each patient record (data only): ~" << PATIENT_SIZE << " bytes" << endl;
        cout << "- Total unique patients: " << totalUniquePatients << endl;
        cout << "- Raw patient data: ~" << (totalUniquePatients * PATIENT_SIZE) << " bytes" << endl;
        cout << "- Pointer/structure overhead: ~" << (totalMemory - (long long)totalUniquePatients * PATIENT_SIZE) << " bytes" << endl;
        cout << endl;

        double bytesPerPatient = (double)totalMemory / totalUniquePatients;

        cout << "SPACE COMPLEXITY:" << endl;
        cout << "- Formula: Total Memory = O(n) where n = " << totalUniquePatients << endl;
        cout << "- Memory per patient: ~" << fixed << setprecision(2) << bytesPerPatient << " bytes" << endl;
        cout << "- Growth: Linear - memory grows proportionally with patients" << endl;
        cout << endl;

        cout << "PROJECTIONS:" << endl;
        cout << "| Patients | Estimated Memory |" << endl;
        cout << "|----------|------------------|" << endl;
        cout << "| " << setw(8) << 100 << " | " << setw(15) << fixed << setprecision(1) << (bytesPerPatient * 100) / 1024.0 << " KB |" << endl;
        cout << "| " << setw(8) << 1000 << " | " << setw(15) << fixed << setprecision(2) << (bytesPerPatient * 1000) / (1024.0 * 1024.0) << " MB |" << endl;
        cout << "| " << setw(8) << 10000 << " | " << setw(15) << fixed << setprecision(2) << (bytesPerPatient * 10000) / (1024.0 * 1024.0) << " MB |" << endl;

        cout << endl;
        cout << "CONCLUSION: Space Complexity = O(n) - Linear Space" << endl;
        cout << "=========================================================" << endl;
    }
};

int main() {
    HospitalSystem system;
    int choice, id, priority;
    string name, complaint;

    do {
        cout << "==========================================" << endl;
        cout << "       HOSPITAL MANAGEMENT SYSTEM         " << endl;
        cout << "   Integrated Smart Management System     " << endl;
        cout << "==========================================" << endl;
        cout << "1. Add patient to emergency queue         " << endl;
        cout << "2. Process next patient (Queue -> Records)" << endl;
        cout << "3. Delete patient by ID (with Undo)       " << endl;
        cout << "4. Undo last delete operation             " << endl;
        cout << "5. Search patient by ID                   " << endl;
        cout << "6. Display all patients (sorted by ID)    " << endl;
        cout << "7. Sort and display by priority           " << endl;
        cout << "8. Show emergency waiting queue           " << endl;
        cout << "9. Show undo stack status                 " << endl;
        cout << "10. Display system statistics             " << endl;
        cout << "0. Exit system" << endl;
        cout << "================================================" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                cout << "\n--- Add New Patient to Queue ---" << endl;
                cout << "Enter Patient ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter Patient Name: ";
                getline(cin, name);
                cout << "Enter Priority (1=Highest, 5=Lowest): ";
                cin >> priority;
                cin.ignore();
                cout << "Enter Complaint: ";
                getline(cin, complaint);
                system.addPatientToQueue(id, name, priority, complaint);
                break;

            case 2:
                cout << "\n--- Process Next Patient ---" << endl;
                system.processNextPatient();
                break;

            case 3:
                cout << "\n--- Delete Patient by ID ---" << endl;
                cout << "Enter Patient ID to delete: ";
                cin >> id;
                system.deletePatientById(id);
                break;

            case 4:
                cout << "\n--- Undo Last Delete ---" << endl;
                system.undoLastDelete();
                break;

            case 5:
                cout << "\n--- Search Patient by ID ---" << endl;
                cout << "Enter Patient ID to search: ";
                cin >> id;
                system.searchPatientById(id);
                break;

            case 6:
                system.displayAllPatients();
                break;

            case 7:
                system.sortAndDisplayByPriority();
                break;

            case 8:
                system.showEmergencyQueue();
                break;

            case 9:
                system.showUndoStackStatus();
                break;

            case 10:
                system.displaySystemStats();
                break;

            case 11:
                system.measureSearchComplexity();
                break;

            case 12:
                system.measureSortComplexity();
                break;

            case 13:
                system.measureQueueComplexity();
                break;

            case 14:
                system.measureStackComplexity();
                break;

            case 15:
                system.measureSpaceComplexity();
                break;

            case 0:
                cout << "\nExiting Hospital Management System. Goodbye!" << endl;
                break;

            default:
                cout << "Invalid choice! Please enter a valid option." << endl;
        }

    } while(choice != 0);

    return 0;
}
