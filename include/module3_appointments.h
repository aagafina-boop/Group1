/*
 * File:    module3_appointments.h
 * Module:  3 - Outpatient Appointment Indexing (KCH-PMTS)
 *
 * Binary Search Tree (BST) of appointments, keyed by appointmentTime
 * (24-hour clock stored as an int: 9:15 AM = 915, 2:00 PM = 1400).
 * BST rule: every key in a node's LEFT subtree is smaller and every key
 * in its RIGHT subtree is larger, so an in-order traversal is sorted.
 *
 * NOTE: never write a time with a leading zero in C++ code. 0815 is
 * read as an OCTAL number (and 0815 does not even compile). Use 815.
 */

 #ifndef MODULE3_APPOINTMENT_H
 #define MODULE3_APPOINTMENT_H

 // given in the specifications

 struct AppointmentNode {
    int appointmentTime;
    int patientID;
    AppointmentNode* left;
    AppointmentNode* right;


    AppointmentNode(int time, int id)
        : appointmentTime(time),
          patientID(id),
          left(nullptr),
          right(nullptr) {}
 };

// Q3.2 - required functions
AppointmentNode* insert_appointment(AppointmentNode* root, int appointmentTime, int patientID);
bool search_appointment(AppointmentNode* root, int appointmentTime);

// supporting functions (validation, traces, printing, memory)
bool is_valid_time(int appointmentTime);
AppointmentNode* find_appointment(AppointmentNode* root, int appointmentTime);
bool search_with_trace(AppointmentNode* root, int appointmentTime, int& comparisons);
void print_time(int appointmentTime);
void print_inorder(AppointmentNode* root);
void free_schedule(AppointmentNode* root);
void print_tree(AppointmentNode* root, int depth);

#endif