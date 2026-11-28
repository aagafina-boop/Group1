/*
 * File:    test_runner.cpp
 * Purpose: Automated test suite for KCH-PMTS (all four modules).
 *
 *   Module 1: doctor insertion + full-array check, doctor deletion with
 *             left shift, nurse tail insertion, nurse deletion edge cases.
 *   Module 2: Max-Heap dominance, exact assignment traces, extract_max
 *             order, empty / full queue handling.
 *   Module 3: BST shape from the assignment bookings, in-order order,
 *             search path and comparison count, duplicates, bad times,
 *             worst-case (sorted) insertion.
 *   Module 4: ASCII key generation, k mod m, linear probing trace,
 *             wrap-around, full table, search, separate chaining.
 *
 * Run with:  make test        (valgrind ./test_runner for memory checks)
 * Error messages printed during the run are EXPECTED - several tests
 * deliberately trigger the error paths (full array, empty queue, ...).
 by the okk
 */


#include "module1_staff.h"
#include "module2_triage.h"
#include "module3_appointments.h"
#include "module4_records.h"
#include <iostream>
#include <string>

using namespace std;

int testsPassed = 0;
int testsFailed = 0;

// function to record and print one test result
void check(bool condition, const string& testName) {
    if (condition) {
        testsPassed++;
        cout << "  [PASS] " << testName << "\n";
    }
    else {
        testsFailed++;
        cout << "  [FAIL] " << testName << "\n";
    }
}

// =================================================================
// Helpers
// =================================================================

// function to check that a nurse list holds exactly the expected IDs in order
bool nurse_list_equals(const Doctor& doc, const int expected[], int size) {
    if (doc.nurseCount != size) return false;

    // loop: walk the list and compare each node with the expected ID
    Nurse* current = doc.nurseHead;
    for (int i = 0; i < size; i++) {
        if (current == nullptr || current->nurseID != expected[i]) return false;
        current = current->next;
    }
    return current == nullptr;   // the tail must point to nullptr
}

// function to check the max-heap rule: every parent >= its children
bool is_max_heap(const PriorityQueue* pq) {
    // loop: compare every node (except the root) with its parent
    for (int i = 1; i < pq->patientCount; i++) {
        if (pq->patientHeap[parent(i)].acuityScore < pq->patientHeap[i].acuityScore) {
            return false;
        }
    }
    return true;
}

// function to compare the heap's acuity scores with an expected array
bool heap_equals(const PriorityQueue* pq, const int expected[], int size) {
    if (pq->patientCount != size) return false;

    // loop: compare slot by slot
    for (int i = 0; i < size; i++) {
        if (pq->patientHeap[i].acuityScore != expected[i]) return false;
    }
    return true;
}

// function to free all doctors (and their nurses) at the end of a test
void free_all(Doctor roster[], int& doctorCount) {
    // loop: delete the first doctor until none are left
    while (doctorCount > 0) {
        delete_doctor(roster, doctorCount, roster[0].doctorID);
    }
}

// function to copy the BST times into an array in in-order (left, node, right)
void collect_inorder(AppointmentNode* root, int times[], int& count) {
    if (root == nullptr) return;
    collect_inorder(root->left, times, count);    // earlier times first
    times[count] = root->appointmentTime;          // then this node
    count++;
    collect_inorder(root->right, times, count);   // then later times
}

// function to count the nodes in the BST
int count_nodes(AppointmentNode* root) {
    if (root == nullptr) return 0;
    return 1 + count_nodes(root->left) + count_nodes(root->right);
}

// function to measure the height of the BST (number of levels)
int tree_height(AppointmentNode* root) {
    if (root == nullptr) return 0;
    int leftHeight = tree_height(root->left);
    int rightHeight = tree_height(root->right);
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

// function to compare the linear-probing table with an expected layout
bool table_equals(const int hashTable[], const int expected[], int m) {
    // loop: compare slot by slot
    for (int i = 0; i < m; i++) {
        if (hashTable[i] != expected[i]) return false;
    }
    return true;
}

// function to check that one chain holds exactly the expected keys in order
bool chain_equals(ChainNode* head, const int expected[], int size) {
    // loop: walk the chain and compare each node with the expected key
    ChainNode* current = head;
    for (int i = 0; i < size; i++) {
        if (current == nullptr || current->key != expected[i]) return false;
        current = current->next;
    }
    return current == nullptr;
}

// =================================================================
// Module 1 - doctor array
// =================================================================

void test_doctor_array() {
    cout << "\nModule 1 - doctor array\n";
    Doctor roster[MAX_DOCTORS];
    int count = 0;

    add_doctor(roster, count, 101, "Alex", "Emergency");
    add_doctor(roster, count, 102, "Beatrice", "Pediatrics");
    add_doctor(roster, count, 103, "Charles", "Surgery");
    check(count == 3 && roster[0].doctorID == 101 && roster[1].doctorID == 102 && roster[2].doctorID == 103,
          "insertion places doctors at consecutive indices 0,1,2");

    // delete from the middle: Charles must shift left into index 1
    add_nurse(roster[1], 503, "N3", "Day");
    check(delete_doctor(roster, count, 102), "delete middle doctor returns true");
    check(count == 2 && roster[0].doctorID == 101 && roster[1].doctorID == 103,
          "remaining doctors shifted left (101, 103), count = 2");
    check(roster[2].nurseHead == nullptr, "vacated last slot cleared (no stale nurseHead)");

    check(!delete_doctor(roster, count, 999) && count == 2, "deleting unknown doctor returns false, count unchanged");

    check(delete_doctor(roster, count, 101) && count == 1 && roster[0].doctorID == 103, "delete first doctor shifts the rest left");
    check(delete_doctor(roster, count, 103) && count == 0, "delete last remaining doctor -> empty roster");
    check(!delete_doctor(roster, count, 103), "delete from empty roster returns false");

    // full-array check: fill all 50 slots, then try one more
    bool allAdded = true;
    for (int i = 0; i < MAX_DOCTORS; i++) {
        allAdded = allAdded && add_doctor(roster, count, 1000 + i, "D", "General");
    }
    check(allAdded && count == MAX_DOCTORS, "roster accepts exactly MAX_DOCTORS (50) doctors");
    check(!add_doctor(roster, count, 9999, "Extra", "General") && count == MAX_DOCTORS,
          "51st doctor rejected, count stays 50");

    free_all(roster, count);
}

// =================================================================
// Module 1 - nurse linked list
// =================================================================

void test_nurse_list() {
    cout << "\nModule 1 - nurse linked list\n";
    Doctor roster[MAX_DOCTORS];
    int count = 0;
    add_doctor(roster, count, 101, "Alex", "Emergency");
    Doctor& alex = roster[0];

    check(!delete_nurse(alex, 501) && alex.nurseCount == 0, "delete from empty list returns false");

    add_nurse(alex, 501, "N1", "Day");
    add_nurse(alex, 502, "N2", "Night");
    add_nurse(alex, 503, "N3", "Day");
    add_nurse(alex, 504, "N4", "Night");
    int afterInsert[] = {501, 502, 503, 504};
    check(nurse_list_equals(alex, afterInsert, 4), "tail insertion keeps arrival order 501->502->503->504, count = 4");

    check(delete_nurse(alex, 501), "delete head nurse returns true");
    int afterHead[] = {502, 503, 504};
    check(nurse_list_equals(alex, afterHead, 3) && alex.nurseHead->nurseID == 502, "head moves to next node after head deletion");

    check(delete_nurse(alex, 503), "delete middle nurse returns true");
    int afterMiddle[] = {502, 504};
    check(nurse_list_equals(alex, afterMiddle, 2), "neighbours re-linked after middle deletion (502->504)");

    check(delete_nurse(alex, 504), "delete tail nurse returns true");
    int afterTail[] = {502};
    check(nurse_list_equals(alex, afterTail, 1), "new tail points to nullptr after tail deletion");

    add_nurse(alex, 505, "N5", "Day");
    int afterReinsert[] = {502, 505};
    check(nurse_list_equals(alex, afterReinsert, 2), "tail insertion still works after a tail deletion");

    check(!delete_nurse(alex, 999) && alex.nurseCount == 2, "unknown nurse returns false, count unchanged");

    delete_nurse(alex, 502);
    delete_nurse(alex, 505);
    check(alex.nurseHead == nullptr && alex.nurseCount == 0, "deleting every nurse leaves head = nullptr, count = 0");

    // independent lists: a nurse added to one doctor never appears in another
    add_doctor(roster, count, 102, "Beatrice", "Pediatrics");
    add_nurse(roster[0], 501, "N1", "Day");
    add_nurse(roster[1], 503, "N3", "Day");
    int alexList[] = {501};
    int beaList[] = {503};
    check(nurse_list_equals(roster[0], alexList, 1) && nurse_list_equals(roster[1], beaList, 1),
          "each doctor's nurse list is independent");

    free_all(roster, count);   // also frees the remaining nurses (checked by valgrind)
}

// =================================================================
// Module 2 - Max-Heap priority queue
// =================================================================

void test_heap() {
    cout << "\nModule 2 - Max-Heap priority queue\n";
    PriorityQueue pq;
    int scores[] = {14, 22, 45, 10, 8, 30, 95};

    // insert the assignment scores and check the heap rule after every insert
    bool alwaysHeap = true;
    for (int i = 0; i < 7; i++) {
        pq_insert(&pq, Patient{i + 1, scores[i]});
        alwaysHeap = alwaysHeap && is_max_heap(&pq) && pq.patientCount == i + 1;
    }
    check(alwaysHeap, "max-heap dominance holds after every insertion");

    int expectedHeap[] = {95, 14, 45, 10, 8, 22, 30};
    check(heap_equals(&pq, expectedHeap, 7), "final heap matches hand trace [95,14,45,10,8,22,30]");

    Patient top = extract_max(&pq);
    check(top.acuityScore == 95 && top.patientID == 7, "extract_max returns acuity 95 with its own patientID (7)");

    int expectedAfter[] = {45, 14, 30, 10, 8, 22};
    check(heap_equals(&pq, expectedAfter, 6) && is_max_heap(&pq), "heap after extraction matches trace [45,14,30,10,8,22]");

    // extract the rest and check they come out from highest to lowest
    int expectedOrder[] = {45, 30, 22, 14, 10, 8};
    bool orderOk = true;
    for (int i = 0; i < 6; i++) {
        orderOk = orderOk && extract_max(&pq).acuityScore == expectedOrder[i];
    }
    check(orderOk && pq.patientCount == 0, "repeated extraction yields descending order 45,30,22,14,10,8");

    check(extract_max(&pq).patientID == -1 && pq.patientCount == 0, "extract on empty queue returns sentinel (-1)");

    // fill the queue with 100 pseudo-random scores (simple formula, no library)
    unsigned int seed = 12345;
    bool stressHeap = true;
    for (int i = 0; i < MAX_PATIENTS; i++) {
        seed = seed * 1103515245u + 12345u;
        int score = (int)((seed / 65536u) % 100u) + 1;   // 1..100
        pq_insert(&pq, Patient{i, score});
        stressHeap = stressHeap && is_max_heap(&pq);
    }
    check(stressHeap && pq.patientCount == MAX_PATIENTS, "100 random insertions keep max-heap dominance");

    pq_insert(&pq, Patient{999, 50});
    check(pq.patientCount == MAX_PATIENTS, "insertion into full queue rejected, count stays 100");

    // empty the queue and check every score is <= the one before it
    bool descending = true;
    int previous = 101;
    while (pq.patientCount > 0) {
        int score = extract_max(&pq).acuityScore;
        descending = descending && score <= previous;
        previous = score;
    }
    check(descending, "extracting all 100 patients gives non-increasing acuity (heapsort order)");
}

// =================================================================
// Module 3 - BST appointments
// =================================================================

void test_bst() {
    cout << "\nModule 3 - BST appointment schedule\n";
    AppointmentNode* root = nullptr;

    check(!search_appointment(root, 900), "search in an empty schedule returns false");

    // the assignment bookings (no leading zeros: 0815 would be octal)
    int times[] = {1030, 815, 1400, 900, 1130, 745, 1530};
    int ids[]   = {101, 102, 103, 104, 105, 106, 107};
    for (int i = 0; i < 7; i++) {
        root = insert_appointment(root, times[i], ids[i]);
    }

    check(root != nullptr && root->appointmentTime == 1030 && root->patientID == 101,
          "first booking (1030) becomes the root");
    check(root->left->appointmentTime == 815 && root->right->appointmentTime == 1400,
          "level 2 is 0815 (left) and 1400 (right)");
    check(root->left->left->appointmentTime == 745 && root->left->right->appointmentTime == 900 &&
          root->right->left->appointmentTime == 1130 && root->right->right->appointmentTime == 1530,
          "level 3 is 0745, 0900, 1130, 1530 (matches hand-drawn tree)");
    check(count_nodes(root) == 7 && tree_height(root) == 3, "7 nodes, height 3 (balanced tree)");

    int ordered[7];
    int n = 0;
    collect_inorder(root, ordered, n);
    int expectedOrder[] = {745, 815, 900, 1030, 1130, 1400, 1530};
    bool sorted = (n == 7);
    for (int i = 0; i < 7 && sorted; i++) {
        sorted = ordered[i] == expectedOrder[i];
    }
    check(sorted, "in-order traversal gives 0745,0815,0900,1030,1130,1400,1530");

    int comparisons = 0;
    cout << "  (search trace for 0900:)\n";
    bool found = search_with_trace(root, 900, comparisons);
    check(found && comparisons == 3, "search for 0900 finds it in 3 comparisons");
    check(find_appointment(root, 900) != nullptr && find_appointment(root, 900)->patientID == 104,
          "slot 0900 belongs to patient 104");

    // every booked time is found, times that are not booked are not
    bool allFound = true;
    for (int i = 0; i < 7; i++) {
        allFound = allFound && search_appointment(root, times[i]);
    }
    check(allFound, "every booked slot is found by search_appointment");
    check(!search_appointment(root, 700) && !search_appointment(root, 1200) && !search_appointment(root, 1600),
          "unbooked slots (0700, 1200, 1600) are not found");
    check(find_appointment(root, 1200) == nullptr, "find_appointment returns nullptr for an unbooked slot");

    root = insert_appointment(root, 900, 999);
    check(count_nodes(root) == 7 && find_appointment(root, 900)->patientID == 104,
          "double booking 0900 is refused (tree and patient unchanged)");

    check(is_valid_time(0) && is_valid_time(745) && is_valid_time(2359), "valid times accepted (0000, 0745, 2359)");
    check(!is_valid_time(2400) && !is_valid_time(1260) && !is_valid_time(-5), "invalid times rejected (2400, 1260, -5)");

    free_schedule(root);

    // worst case: bookings arrive already sorted -> every node goes right
    AppointmentNode* chain = nullptr;
    for (int t = 800; t <= 1400; t += 100) {
        chain = insert_appointment(chain, t, t);
    }
    check(tree_height(chain) == 7, "sorted insertion gives a straight chain (height = n = 7, worst case O(n))");
    free_schedule(chain);
}

// =================================================================
// Module 4 - hash table
// =================================================================

void test_hash_table() {
    cout << "\nModule 4 - patient record hash table\n";

    // key generation: sum of ASCII codes
    check(generate_key("A") == 65 && generate_key("") == 0, "ASCII key: \"A\" = 65, empty ID = 0");
    check(generate_key("11998801A") == 486, "ASCII key of 11998801A = 486");
    check(generate_key("11998810A") == generate_key("11998801A"),
          "different IDs with the same characters get the same key (weakness of ASCII sum)");

    // hash function: k mod 9
    check(hash_function(15, TABLE_SIZE) == 6 && hash_function(28, TABLE_SIZE) == 1 &&
          hash_function(9, TABLE_SIZE) == 0 && hash_function(8, TABLE_SIZE) == 8,
          "h(k) = k mod 9 (15->6, 28->1, 9->0, 8->8)");

    int table[TABLE_SIZE];
    init_table(table, TABLE_SIZE);
    bool allEmpty = true;
    for (int i = 0; i < TABLE_SIZE; i++) {
        allEmpty = allEmpty && table[i] == EMPTY_SLOT;
    }
    check(allEmpty, "init_table sets every slot to -1");

    // linear probing with the assignment keys
    int keys[] = {15, 28, 19, 20, 33, 12, 10};
    bool allInserted = true;
    for (int i = 0; i < 7; i++) {
        allInserted = allInserted && insert_patient_record(table, TABLE_SIZE, keys[i]);
    }
    int expectedTable[] = {-1, 28, 19, 20, 12, 10, 15, 33, -1};
    check(allInserted && table_equals(table, expectedTable, TABLE_SIZE),
          "linear probing matches trace [-1,28,19,20,12,10,15,33,-1]");

    check(search_patient_record(table, TABLE_SIZE, 10) == 5 && search_patient_record(table, TABLE_SIZE, 15) == 6,
          "search finds key 10 in slot 5 and key 15 in slot 6");
    check(search_patient_record(table, TABLE_SIZE, 99) == -1, "search for a missing key returns -1");

    // wrap-around: slot 8 is taken, so the next try is slot 0
    int wrap[TABLE_SIZE];
    init_table(wrap, TABLE_SIZE);
    insert_patient_record(wrap, TABLE_SIZE, 8);    // 8 mod 9 = 8
    insert_patient_record(wrap, TABLE_SIZE, 17);   // 17 mod 9 = 8 -> taken -> wraps to 0
    check(wrap[8] == 8 && wrap[0] == 17, "probing wraps from the last slot (8) back to slot 0");

    // full table: fill the two empty slots, then one more insert must fail
    insert_patient_record(table, TABLE_SIZE, 36);   // 36 mod 9 = 0
    insert_patient_record(table, TABLE_SIZE, 44);   // 44 mod 9 = 8
    check(!insert_patient_record(table, TABLE_SIZE, 53), "insert into a full table returns false (no endless loop)");
    check(search_patient_record(table, TABLE_SIZE, 53) == -1, "search for a missing key in a full table returns -1");

    // separate chaining with the assignment keys
    ChainNode* buckets[TABLE_SIZE] = {nullptr};
    for (int i = 0; i < 7; i++) {
        chain_insert(buckets, TABLE_SIZE, keys[i]);
    }
    int slot1[] = {28, 19, 10};
    int slot6[] = {15, 33};
    int slot2[] = {20};
    int slot3[] = {12};
    check(chain_equals(buckets[1], slot1, 3) && chain_equals(buckets[6], slot6, 2) &&
          chain_equals(buckets[2], slot2, 1) && chain_equals(buckets[3], slot3, 1),
          "chaining: [1] 28->19->10, [2] 20, [3] 12, [6] 15->33");
    check(buckets[0] == nullptr && buckets[4] == nullptr && buckets[5] == nullptr &&
          buckets[7] == nullptr && buckets[8] == nullptr, "chaining: slots 0, 4, 5, 7, 8 stay empty");

    free_chains(buckets, TABLE_SIZE);
    bool allFreed = true;
    for (int i = 0; i < TABLE_SIZE; i++) {
        allFreed = allFreed && buckets[i] == nullptr;
    }
    check(allFreed, "free_chains empties every bucket");
}

int main() {
    cout << "===== KCH-PMTS test suite (Modules 1-4) =====\n";
    test_doctor_array();
    test_nurse_list();
    test_heap();
    test_bst();
    test_hash_table();

    cout << "\n===== Results: " << testsPassed << " passed, " << testsFailed << " failed =====\n";
    return testsFailed == 0 ? 0 : 1;   // non-zero exit code makes "make test" fail
}