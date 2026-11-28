/*
 * File:    module4_records.h
 * Module:  4 - Patient Record Identifier & Hash Table Indexing (KCH-PMTS)
 *
 * Pipeline: citizen ID string -> integer key k (sum of ASCII values)
 *           -> primary slot h(k) = k mod m -> collision resolution.
 *
 * The main table uses Open Addressing with Linear Probing:
 *     slot = (h(k) + i) mod m,  i = 0, 1, 2, ...
 * Empty slots hold -1. Separate Chaining is also provided to support
 * the Q4.2 Part A comparison.
 */

#ifndef MODULE4_RECORDS_H
#define MODULE4_RECORDS_H

#include <string>

const int TABLE_SIZE = 9;
const int EMPTY_SLOT = -1;

// Q4.1 - key generation
int generate_key(const std::string& citizenID);

// Q4.3 - required functions (linear probing)
int hash_function(int key, int m);
bool insert_patient_record(int hashTable[], int m, int key);

// supporting functions for linear probing
void init_table(int hashTable[], int m);
int search_patient_record(const int hashTable[], int m, int key);
void print_table(const int hashTable[], int m);

// separate chaining (Q4.2 Part A)
struct ChainNode {
    int key;
    ChainNode* next = nullptr;
};
void chain_insert(ChainNode* buckets[], int m, int key);
void print_chains(ChainNode* const buckets[], int m);
void free_chains(ChainNode* buckets[], int m);

#endif