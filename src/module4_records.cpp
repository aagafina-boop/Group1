/*
 * File:    module4_records.cpp
 * Module:  4 - Patient Record Identifier & Hash Table Indexing (KCH-PMTS)
 *
 *   generate_key          -> add up the ASCII codes of every character.  O(L)
 *   hash_function         -> k mod m gives a slot between 0 and m-1.     O(1)
 *   insert_patient_record -> start at the primary slot; while it is taken,
 *                            step to the next slot (wrapping around with
 *                            mod m); store the key in the first empty one.
 *                            Expected O(1), worst case O(m) (table full).
 */

#include "module4_records.h"
#include <iostream>

using namespace std;

// ---------------- Q4.1 key generation ----------------

// function to turn a citizen ID like "11998801A" into an integer key
int generate_key(const string& citizenID){
    int key = 0;

    // loop: visit every character of the ID and add its ASCII code to the key
    // ('0' = 48 ... '9' = 57, 'A' = 65 ... 'Z' = 90)
    for(int i = 0; i < (int)citizenID.length(); i++){
        key += (int)citizenID[i];
    }
    return key;
}

// ---------------- Q4.3 linear probing ----------------

// function to compute the primary hash index h(k) = k mod m
int hash_function(int key, int m){
    // the remainder after dividing by m is always between 0 and m-1,
    // so it is always a valid index into a table of size m
    return key % m;
}

// function to fill every slot with -1 (empty)
void init_table(int hashTable[], int m){
    // loop: mark all m slots as empty before any key is inserted
    for(int i = 0; i < m; i++){
        hashTable[i] = EMPTY_SLOT;
    }
}

// function to insert a key using linear probing; false if the table is full
bool insert_patient_record(int hashTable[], int m, int key){
    // primary slot: where the key would go if there were no collision
    int initialSlot = hash_function(key, m);

    // probing loop: try initialSlot, then initialSlot+1, +2, ...
    // "% m" wraps around from the last slot back to slot 0.
    // At most m tries, so a full table cannot cause an endless loop.
    for(int i = 0; i < m; i++){
        int slot = (initialSlot + i) % m;

        // first empty slot found -> store the key here and stop
        if(hashTable[slot] == EMPTY_SLOT){
            hashTable[slot] = key;          // FIXED: "=" stores the key ("==" only compared)
            return true;
        }
        // otherwise the slot is taken (collision) -> the loop tries the next one
    }

    // the loop checked every slot and none was empty
    cerr << "Error: hash table full, cannot insert key " << key << "\n";
    return false;
}

// function to find a key; returns its slot or -1 if it is not stored
int search_patient_record(const int hashTable[], int m, int key){
    // start where insertion would have started
    int initialSlot = hash_function(key, m);

    // probing loop: follow the same path that insert_patient_record used
    for(int i = 0; i < m; i++){
        int slot = (initialSlot + i) % m;

        // found the key -> return the slot it is in
        if(hashTable[slot] == key){
            return slot;
        }
        // an empty slot ends the search: insertion would have stopped here,
        // so the key was never stored further along
        if(hashTable[slot] == EMPTY_SLOT){
            return -1;
        }
    }

    // every slot was checked without finding the key
    return -1;
}

// function to print the table as index: key
void print_table(const int hashTable[], int m){
    // loop: print each slot with its key, or "empty"
    for(int i = 0; i < m; i++){
        cout << "  [" << i << "] ";
        if(hashTable[i] == EMPTY_SLOT) cout << "empty\n";
        else cout << hashTable[i] << "\n";
    }
}

// ---------------- separate chaining ----------------

// function to add a key at the END of its bucket's linked list
void chain_insert(ChainNode* buckets[], int m, int key){
    // pick the bucket with the same hash function
    int slot = hash_function(key, m);

    // create the new node on the heap (freed later by free_chains)
    ChainNode* newNode = new ChainNode;
    newNode->key = key;
    newNode->next = nullptr;

    // empty bucket -> the new node becomes the first node of the chain
    if(buckets[slot] == nullptr){
        buckets[slot] = newNode;
        return;
    }

    // loop: walk to the last node of the chain (stop ON the last node)
    ChainNode* current = buckets[slot];
    while(current->next != nullptr){
        current = current->next;
    }

    // link the new node after the last one (collision handled by the chain)
    current->next = newNode;
}

// function to print every bucket as a chain
void print_chains(ChainNode* const buckets[], int m){
    // outer loop: go through every bucket
    for(int i = 0; i < m; i++){
        cout << "  [" << i << "] ";

        // inner loop: follow the next pointers and print every key in this chain
        ChainNode* current = buckets[i];
        while(current != nullptr){
            cout << current->key << " -> ";
            current = current->next;
        }
        cout << "nullptr\n";
    }
}

// function to delete every chain node
void free_chains(ChainNode* buckets[], int m){
    // outer loop: go through every bucket
    for(int i = 0; i < m; i++){
        ChainNode* current = buckets[i];

        // inner loop: delete the chain one node at a time
        while(current != nullptr){
            ChainNode* nextNode = current->next;   // save next BEFORE deleting current
            delete current;
            current = nextNode;
        }

        // the bucket is now empty
        buckets[i] = nullptr;
    }
}