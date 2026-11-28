/*
 * File:    main.cpp
 * Purpose: KCH-PMTS Phase 2 - fully integrated interactive CLI driver
 *          connecting all four modules in one system:
 *            Module 1  Staff management        (doctor array + nurse lists)
 *            Module 2  ER triage               (Max-Heap priority queue)
 *            Module 3  Outpatient appointments (Binary Search Tree)
 *            Module 4  Patient record index    (hash table, linear probing)
 *
 * Options 1-14 let the user (or the TA) run every operation by hand.
 * Option 15 runs all the scenarios from the assignment (every trace),
 * using its own local data, so it never changes the live system.
 *
 * All input is checked: letters instead of numbers, out-of-range values
 * or the end of the input never crash the program. Every node created
 * with new is freed before the program ends, so valgrind reports no leaks.
 *
 * Build & run:  make && ./kch_pmts
 */

#include "module1_staff.h"
#include "module2_triage.h"
#include "module3_appointments.h"
#include "module4_records.h"
#include <iostream>
#include <string>

using namespace std;

bool inputClosed = false;   // set when cin reaches end of input

// =================================================================
// Input helpers
// =================================================================

// function to read an integer safely (asks again if the user types letters)
int read_int(const string& prompt) {
    int value;
    // loop: keep asking until a valid number is typed or the input ends
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(10000, '\n');   // throw away the rest of the line
            return value;
        }
        if (cin.eof()) {               // input closed (e.g. end of a piped test file)
            inputClosed = true;
            return -1;
        }
        cout << "  Invalid input, please enter a number.\n";
        cin.clear();                   // reset the error flag
        cin.ignore(10000, '\n');       // discard the bad input
    }
}

// function to read one word of text
string read_word(const string& prompt) {
    string value;
    cout << prompt;
    if (!(cin >> value)) {
        inputClosed = true;
        return "";
    }
    cin.ignore(10000, '\n');
    return value;
}

// function to find a doctor's index in the roster by ID (-1 if not found)
int find_doctor(const Doctor roster[], int doctorCount, int doctorID) {
    // loop: linear search through the used part of the array
    for (int i = 0; i < doctorCount; i++) {
        if (roster[i].doctorID == doctorID) {
            return i;
        }
    }
    return -1;
}

// function to free every doctor (and so every nurse)
void free_all_doctors(Doctor roster[], int& doctorCount) {
    // loop: keep deleting the first doctor until the roster is empty
    // (each delete_doctor call also frees that doctor's nurse list)
    while (doctorCount > 0) {
        delete_doctor(roster, doctorCount, roster[0].doctorID);
    }
}

// =================================================================
// Assignment scenarios (menu option 15)
// Runs every example from the assignment on its own local data.
// =================================================================

void run_demonstration() {


    cout << "\n--------------------------------------------\n";
    cout << "ASSIGNMENT SCENARIOS (MODULES 1 TO 4)\n";
    cout << "--------------------------------------------\n";


    // ==================================================
    // Q1.1 - DOCTOR ARRAY MANAGEMENT
    // ==================================================

    cout << "\n========== Q1.1 DOCTOR ARRAY MANAGEMENT ==========\n";

    Doctor doctorRoster[MAX_DOCTORS];
    int doctorCount = 0;

    cout << "\nInitial doctor roster:\n";
    print_roster(doctorRoster, doctorCount);

    cout << "\nStep 1: Insert Dr. Alex (101)\n";
    add_doctor(doctorRoster, doctorCount, 101, "Alex", "Emergency");
    print_roster(doctorRoster, doctorCount);

    cout << "\nStep 2: Insert Dr. Beatrice (102)\n";
    add_doctor(doctorRoster, doctorCount, 102, "Beatrice", "Pediatrics");
    print_roster(doctorRoster, doctorCount);

    cout << "\nStep 3: Insert Dr. Charles (103)\n";
    add_doctor(doctorRoster, doctorCount, 103, "Charles", "Surgery");
    print_roster(doctorRoster, doctorCount);

    cout << "\nDoctor count: " << doctorCount << "\n";


    // ==================================================
    // Q1.2 - NURSE LINKED LIST MANAGEMENT
    // ==================================================

    cout << "\n========== Q1.2 NURSE LINKED LIST MANAGEMENT ==========\n";

    Doctor& alex = doctorRoster[0];
    Doctor& beatrice = doctorRoster[1];

    cout << "\nStep 1: Insert N1 (501) for Dr. Alex\n";
    add_nurse(alex, 501, "N1", "Day");
    print_nurses(alex);

    cout << "\nStep 2: Insert N2 (502) for Dr. Alex\n";
    add_nurse(alex, 502, "N2", "Night");
    print_nurses(alex);

    cout << "\nStep 3: Insert N3 (503) for Dr. Beatrice\n";
    add_nurse(beatrice, 503, "N3", "Day");
    print_nurses(beatrice);

    cout << "\nDr. Alex's nurse list:\n";
    print_nurses(alex);

    cout << "\nDr. Beatrice's nurse list:\n";
    print_nurses(beatrice);

    cout << "\nStep 4: Delete N1 (501) from Dr. Alex's list\n";
    delete_nurse(alex, 501);
    print_nurses(alex);


    // ==================================================
    // Q1.1 - DOCTOR DELETION
    // ==================================================

    cout << "\n========== DOCTOR DELETION ==========\n";

    cout << "\nDoctor roster before deletion:\n";
    print_roster(doctorRoster, doctorCount);

    cout << "\nDelete Dr. Beatrice (102)\n";

    delete_doctor(doctorRoster, doctorCount, 102);

    cout << "\nDoctor roster after deletion and shifting:\n";
    print_roster(doctorRoster, doctorCount);

    cout << "\nUpdated doctor count: " << doctorCount << "\n";


    // ==================================================
    // Q2.1 AND Q2.2 - MAX-HEAP PRIORITY QUEUE
    // ==================================================

    cout << "\n========== Q2.1 AND Q2.2 MAX-HEAP ==========\n";

    PriorityQueue pq{};

    int scores[7] = {14, 22, 45, 10, 8, 30, 95};

    cout << "\nSequential patient insertion:\n";

    for (int i = 0; i < 7; i++) {

        cout << "\nInsert Patient P" << i + 1
             << " with acuity score " << scores[i] << "\n";

        pq_insert(&pq, Patient{i + 1, scores[i]});

        cout << "Heap array after insertion:\n";
        print_heap(&pq);

        cout << "Current patient count: "
             << pq.patientCount << "\n";
    }


    // ==================================================
    // Q2.2 - EXTRACT MAX
    // ==================================================

    cout << "\n========== EXTRACT MAX ==========\n";

    cout << "\nHeap before extraction:\n";
    print_heap(&pq);

    Patient extractedPatient = extract_max(&pq);

    cout << "\nExtracted patient:\n";
    cout << "Patient ID: P" << extractedPatient.patientID << "\n";
    cout << "Acuity score: "
         << extractedPatient.acuityScore << "\n";

    cout << "\nHeap after extraction and bubble_down:\n";
    print_heap(&pq);

    cout << "\nRemaining patient count: "
         << pq.patientCount << "\n";


    // ==================================================
    // Q2.2 - COMPLEXITY ANALYSIS
    // ==================================================

    cout << "\n========== COMPLEXITY ANALYSIS ==========\n";

    cout << "\nUnsorted array:\n";
    cout << "Finding the maximum: O(n)\n";
    cout << "Removing an element while maintaining array order: O(n)\n";
    cout << "Repeated maximum extraction: O(n^2)\n";

    cout << "\nMax-Heap:\n";
    cout << "Accessing maximum: O(1)\n";
    cout << "Insertion: O(log n)\n";
    cout << "Extracting maximum: O(log n)\n";
    cout << "Repeated extraction: O(n log n)\n";

    cout << "\nHeapsort auxiliary space: O(1)\n";


    // ==================================================
    // Q3.1 - BST CONSTRUCTION (APPOINTMENTS)
    // ==================================================

    cout << "\n========== Q3.1 BST APPOINTMENT SCHEDULE ==========\n";

    AppointmentNode* schedule = nullptr;

    // times are written without leading zeros: 0815 would be read as octal
    int times[7] = {1030, 815, 1400, 900, 1130, 745, 1530};
    int patientIDs[7] = {101, 102, 103, 104, 105, 106, 107};

    for (int i = 0; i < 7; i++) {

        cout << "\nStep " << i + 1 << ": Insert appointment ";
        print_time(times[i]);
        cout << " for patient " << patientIDs[i] << "\n";

        schedule = insert_appointment(schedule, times[i], patientIDs[i]);
    }

    cout << "\nFinal BST (root on the left, later times above):\n";
    print_tree(schedule, 0);


    // ==================================================
    // Q3.1 - IN-ORDER TRAVERSAL
    // ==================================================

    cout << "\n========== IN-ORDER TRAVERSAL ==========\n";

    cout << "\nDaily schedule in chronological order:\n";
    print_inorder(schedule);
    cout << "\n";


    // ==================================================
    // Q3.1 AND Q3.2 - SEARCHING FOR A SLOT
    // ==================================================

    cout << "\n========== SEARCH FOR SLOT 0900 ==========\n";

    int comparisons = 0;

    cout << "\nSearch path:\n";
    search_with_trace(schedule, 900, comparisons);

    cout << "Total comparisons: " << comparisons << "\n";

    AppointmentNode* found = find_appointment(schedule, 900);
    if (found != nullptr) {
        cout << "Slot 0900 belongs to patient " << found->patientID << "\n";
    }

    cout << "\nIs 0900 booked? "
         << (search_appointment(schedule, 900) ? "yes" : "no") << "\n";
    cout << "Is 1200 booked? "
         << (search_appointment(schedule, 1200) ? "yes" : "no") << "\n";

    cout << "\nTrying to book 0900 again:\n";
    schedule = insert_appointment(schedule, 900, 108);


    // ==================================================
    // Q4.1 - CITIZEN ID KEY GENERATION
    // ==================================================

    cout << "\n========== Q4.1 KEY GENERATION ==========\n";

    string citizenIDs[7] = {"11998801A", "11998802B", "11998803C", "11998804D",
                            "11998805E", "11998806F", "11998807G"};

    cout << "\nASCII sum keys:\n";

    for (int i = 0; i < 7; i++) {
        int key = generate_key(citizenIDs[i]);
        cout << citizenIDs[i] << " -> key " << key
             << " -> slot " << hash_function(key, TABLE_SIZE) << "\n";
    }


    // ==================================================
    // Q4.2 PART A - SEPARATE CHAINING
    // ==================================================

    cout << "\n========== Q4.2 SEPARATE CHAINING ==========\n";

    // keys from the assignment table
    int keys[7] = {15, 28, 19, 20, 33, 12, 10};

    ChainNode* buckets[TABLE_SIZE] = {nullptr};

    for (int i = 0; i < 7; i++) {
        cout << "Insert key " << keys[i] << " into slot "
             << hash_function(keys[i], TABLE_SIZE) << "\n";
        chain_insert(buckets, TABLE_SIZE, keys[i]);
    }

    cout << "\nFinal chained table:\n";
    print_chains(buckets, TABLE_SIZE);


    // ==================================================
    // Q4.2 PART B AND Q4.3 - LINEAR PROBING
    // ==================================================

    cout << "\n========== Q4.2 AND Q4.3 LINEAR PROBING ==========\n";

    int hashTable[TABLE_SIZE];
    init_table(hashTable, TABLE_SIZE);

    for (int i = 0; i < 7; i++) {

        int slot = hash_function(keys[i], TABLE_SIZE);

        cout << "\nInsert key " << keys[i] << ", primary slot " << slot << "\n";

        // show every occupied slot that is skipped
        while (hashTable[slot] != EMPTY_SLOT) {
            cout << "Slot " << slot << " is taken by " << hashTable[slot]
                 << ", try the next slot\n";
            slot = (slot + 1) % TABLE_SIZE;
        }

        insert_patient_record(hashTable, TABLE_SIZE, keys[i]);
        cout << "Stored in slot " << slot << "\n";
    }

    cout << "\nFinal linear probing table:\n";
    print_table(hashTable, TABLE_SIZE);

    cout << "\nSearch for key 10: slot "
         << search_patient_record(hashTable, TABLE_SIZE, 10) << "\n";


    // ==================================================
    // MODULES 3 AND 4 - COMPLEXITY ANALYSIS
    // ==================================================

    cout << "\n========== MODULES 3 AND 4 COMPLEXITY ==========\n";

    cout << "\nBinary Search Tree:\n";
    cout << "Insert and search: O(log n) when balanced, O(n) in the worst case\n";
    cout << "In-order traversal: O(n)\n";

    cout << "\nHash table:\n";
    cout << "Key generation: O(L) for an ID of length L\n";
    cout << "Hash function: O(1)\n";
    cout << "Insert and search: O(1) expected, O(m) in the worst case\n";


    // ==================================================
    // MEMORY CLEANUP
    // ==================================================

    cout << "\n========== MEMORY CLEANUP ==========\n";

    while (doctorCount > 0) {
        delete_doctor(
            doctorRoster,
            doctorCount,
            doctorRoster[0].doctorID
        );
    }

    cout << "Remaining doctors and their nurse lists cleaned up.\n";

    free_schedule(schedule);
    cout << "All appointment nodes deleted.\n";

    free_chains(buckets, TABLE_SIZE);
    cout << "All chain nodes deleted.\n";

    cout << "\nAll assignment scenarios completed.\n";
}

// =================================================================
// Menu
// =================================================================

void print_menu() {
    cout << "\n================ KCH-PMTS ================\n"
         << " --- Module 1: Staff ---\n"
         << "  1. Add doctor\n"
         << "  2. Delete doctor\n"
         << "  3. Add nurse to a doctor\n"
         << "  4. Delete nurse from a doctor\n"
         << "  5. Show all staff\n"
         << " --- Module 2: ER Triage ---\n"
         << "  6. Admit ER patient\n"
         << "  7. Treat most urgent patient\n"
         << "  8. Show triage queue\n"
         << " --- Module 3: Appointments ---\n"
         << "  9. Book appointment\n"
         << " 10. Check if a slot is booked\n"
         << " 11. Show daily schedule\n"
         << " --- Module 4: Patient Records ---\n"
         << " 12. Register patient (citizen ID)\n"
         << " 13. Find patient record\n"
         << " 14. Show record table\n"
         << " --- Other ---\n"
         << " 15. Run all assignment scenarios\n"
         << "  0. Exit\n";
}

int main() {
    // live system state
    Doctor doctorRoster[MAX_DOCTORS];
    int doctorCount = 0;
    PriorityQueue triage;
    AppointmentNode* schedule = nullptr;
    int recordTable[TABLE_SIZE];
    init_table(recordTable, TABLE_SIZE);

    // menu loop: show the menu, read a choice and run it,
    // until the user picks 0 or the input ends
    while (!inputClosed) {
        print_menu();
        int choice = read_int("Choice: ");
        if (inputClosed || choice == 0) {
            break;
        }

        // ---------------- Module 1 ----------------
        if (choice == 1) {
            int id = read_int("Doctor ID: ");
            string name = read_word("Name: ");
            string spec = read_word("Specialization: ");
            if (inputClosed) break;
            if (id <= 0) {
                cout << "  Error: doctor ID must be positive\n";
            }
            else if (find_doctor(doctorRoster, doctorCount, id) != -1) {
                cout << "  Error: doctor " << id << " already exists\n";
            }
            else if (add_doctor(doctorRoster, doctorCount, id, name, spec)) {
                cout << "  Added Dr. " << name << " at index " << doctorCount - 1 << "\n";
            }
        }
        else if (choice == 2) {
            int id = read_int("Doctor ID to delete: ");
            if (inputClosed) break;
            if (delete_doctor(doctorRoster, doctorCount, id)) {
                cout << "  Doctor " << id << " deleted (nurses freed, array shifted)\n";
                print_roster(doctorRoster, doctorCount);
            }
        }
        else if (choice == 3) {
            int docID = read_int("Doctor ID: ");
            if (inputClosed) break;
            int index = find_doctor(doctorRoster, doctorCount, docID);
            if (index == -1) {
                cout << "  Error: doctor " << docID << " not found\n";
                continue;
            }
            int nurseID = read_int("Nurse ID: ");
            string name = read_word("Nurse name: ");
            string shift = read_word("Shift (Day/Night): ");
            if (inputClosed) break;
            add_nurse(doctorRoster[index], nurseID, name, shift);
            print_nurses(doctorRoster[index]);
        }
        else if (choice == 4) {
            int docID = read_int("Doctor ID: ");
            if (inputClosed) break;
            int index = find_doctor(doctorRoster, doctorCount, docID);
            if (index == -1) {
                cout << "  Error: doctor " << docID << " not found\n";
                continue;
            }
            int nurseID = read_int("Nurse ID to delete: ");
            if (inputClosed) break;
            if (delete_nurse(doctorRoster[index], nurseID)) {
                print_nurses(doctorRoster[index]);
            }
        }
        else if (choice == 5) {
            print_roster(doctorRoster, doctorCount);
            for (int i = 0; i < doctorCount; i++) {
                print_nurses(doctorRoster[i]);
            }
        }

        // ---------------- Module 2 ----------------
        else if (choice == 6) {
            int id = read_int("Patient ID: ");
            int score = read_int("Acuity score (1-100): ");
            if (inputClosed) break;
            if (score < 1 || score > 100) {
                cout << "  Error: acuity must be between 1 and 100\n";
                continue;
            }
            pq_insert(&triage, Patient{id, score});
            print_heap(&triage);
        }
        else if (choice == 7) {
            Patient p = extract_max(&triage);
            if (p.patientID != -1) {
                cout << "  Treating patient " << p.patientID << " (acuity " << p.acuityScore << ")";
                // integration: hand the patient to the first doctor on duty, if any
                if (doctorCount > 0) {
                    cout << " -> assigned to Dr. " << doctorRoster[0].name;
                }
                cout << "\n";
                print_heap(&triage);
            }
        }
        else if (choice == 8) {
            print_heap(&triage);
        }

        // ---------------- Module 3 ----------------
        else if (choice == 9) {
            int time = read_int("Time (24-hour, e.g. 915 for 09:15): ");
            int id = read_int("Patient ID: ");
            if (inputClosed) break;
            if (!is_valid_time(time)) {
                cout << "  Error: " << time << " is not a valid 24-hour time\n";
                continue;
            }
            if (search_appointment(schedule, time)) {
                cout << "  Error: slot ";
                print_time(time);
                cout << " is already booked\n";
                continue;
            }
            // the returned root must be saved: the first booking creates the root
            schedule = insert_appointment(schedule, time, id);
            cout << "  Booked ";
            print_time(time);
            cout << " for patient " << id << "\n";
        }
        else if (choice == 10) {
            int time = read_int("Time to check: ");
            if (inputClosed) break;
            int comparisons = 0;
            bool found = search_with_trace(schedule, time, comparisons);
            cout << "  ";
            print_time(time);
            cout << (found ? " is booked" : " is free") << " (" << comparisons << " comparisons)\n";
        }
        else if (choice == 11) {
            if (schedule == nullptr) {
                cout << "  No appointments booked\n";
            }
            else {
                cout << "  Schedule: ";
                print_inorder(schedule);
                cout << "\n";
            }
        }

        // ---------------- Module 4 ----------------
        else if (choice == 12) {
            string citizenID = read_word("Citizen ID (e.g. 11998801A): ");
            if (inputClosed) break;
            // turn the citizen ID into an integer key (sum of ASCII codes)
            int key = generate_key(citizenID);

            // refuse duplicates: the same key is already stored
            if (search_patient_record(recordTable, TABLE_SIZE, key) != -1) {
                cout << "  Error: key " << key << " is already in the table\n";
                continue;
            }
            cout << "  key = " << key << ", primary slot = " << hash_function(key, TABLE_SIZE) << "\n";
            if (insert_patient_record(recordTable, TABLE_SIZE, key)) {
                cout << "  Stored in slot " << search_patient_record(recordTable, TABLE_SIZE, key) << "\n";
            }
        }
        else if (choice == 13) {
            string citizenID = read_word("Citizen ID: ");
            if (inputClosed) break;
            int key = generate_key(citizenID);
            int slot = search_patient_record(recordTable, TABLE_SIZE, key);
            if (slot == -1) {
                cout << "  No record for " << citizenID << " (key " << key << ")\n";
            }
            else {
                cout << "  Found key " << key << " in slot " << slot << "\n";
            }
        }
        else if (choice == 14) {
            print_table(recordTable, TABLE_SIZE);
        }

        // ---------------- scenarios ----------------
        else if (choice == 15) {
            run_demonstration();
        }
        else {
            cout << "  Unknown option, choose 0-15\n";
        }
    }

    // free all dynamic memory before exit
    free_all_doctors(doctorRoster, doctorCount);
    free_schedule(schedule);
    cout << "\nGoodbye.\n";
    return 0;
}