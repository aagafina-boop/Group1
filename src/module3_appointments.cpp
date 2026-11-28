/*
 * File:    module3_appointments.cpp
 * Module:  3 - Outpatient Appointment Indexing (KCH-PMTS)
 *
 *   insert_appointment -> walk left (smaller) or right (larger) until an
 *                         empty spot (nullptr) is reached, create the node
 *                         there, and return the (unchanged) root.
 *   search_appointment -> same walk; true on a match, false at nullptr.
 *
 * Both are recursive. Each call goes one level down, so the cost is
 * O(h), where h is the tree height: O(log n) for a balanced tree,
 * O(n) in the worst case (bookings inserted already in sorted order).
 *
 * Every node is created with new, so free_schedule deletes the whole
 * tree in post-order (children first, then the parent).
 */

#include "module3_appointments.h"
#include <iostream>

using namespace std;

// function to check that a time is a real 24-hour clock time (0000..2359)
bool is_valid_time(int appointmentTime){
    // split the 4-digit time into hours and minutes (1435 -> 14 and 35)
    int hours = appointmentTime / 100;
    int minutes = appointmentTime % 100;

    // valid only if not negative, hours 0-23 and minutes 0-59
    return appointmentTime >= 0 && hours <= 23 && minutes <= 59;
}

// function to insert a new appointment slot into the BST (recursive)
AppointmentNode* insert_appointment(AppointmentNode* root, int appointmentTime, int patientID){
    // base case: empty spot found -> create the new node here and hand it back to the caller
    if(root == nullptr){
        return new AppointmentNode(appointmentTime, patientID);
    }

    // if the time is smaller -> it belongs in the left subtree
    if(appointmentTime < root->appointmentTime){
        // recursive call: insert into the left subtree, then re-attach the
        // returned subtree to root->left (this links the new node to its parent)
        root->left = insert_appointment(root->left, appointmentTime, patientID);
    }

    // if the time is larger -> it belongs in the right subtree
    else if(appointmentTime > root->appointmentTime){
        // recursive call: same idea as above, but on the right side
        root->right = insert_appointment(root->right, appointmentTime, patientID);
    }

    // equal time -> slot already booked, the tree is not changed
    else{
        cout << "Error: slot ";
        print_time(appointmentTime);
        cout << " is already booked (patient " << root->patientID << ")\n";
    }

    // give this node back to the level above, so the links above stay the same
    return root;
}

// function to check if an appointment slot is booked (recursive)
bool search_appointment(AppointmentNode* root, int appointmentTime){
    // base case 1: fell off the tree -> not booked
    if(root == nullptr){
        return false;
    }

    // base case 2: when a match is found
    if(appointmentTime == root->appointmentTime){
        return true;
    }

    // recursive step: smaller -> search only the left subtree
    if(appointmentTime < root->appointmentTime){
        return search_appointment(root->left, appointmentTime);
    }

    // recursive step: larger -> search only the right subtree
    return search_appointment(root->right, appointmentTime);
}

// function to search while printing every visited node and counting comparisons
bool search_with_trace(AppointmentNode* root, int appointmentTime, int& comparisons){
    // base case: fell off the tree -> the slot is free
    if(root == nullptr){
        cout << "  reached nullptr -> slot not booked\n";
        return false;
    }

    comparisons++; // one node visited = one key comparison
    cout << "  visit ";
    print_time(root->appointmentTime);

    // match -> stop and report the patient
    if(appointmentTime == root->appointmentTime){
        cout << " -> match (patient " << root->patientID << ")\n";
        return true;
    }

    // smaller -> continue the search in the left subtree
    if(appointmentTime < root->appointmentTime){
        cout << " -> smaller, go left\n";
        return search_with_trace(root->left, appointmentTime, comparisons);
    }

    // larger -> continue the search in the right subtree
    cout << " -> larger, go right\n";
    return search_with_trace(root->right, appointmentTime, comparisons);
}

// function to return the node for a time (nullptr if not booked) - used to read the patientID
AppointmentNode* find_appointment(AppointmentNode* root, int appointmentTime){
    // stop when the tree runs out (not found) or the time matches (found)
    if(root == nullptr || appointmentTime == root->appointmentTime){
        return root;
    }

    // smaller -> keep looking on the left, larger -> keep looking on the right
    if(appointmentTime < root->appointmentTime){
        return find_appointment(root->left, appointmentTime);
    }
    return find_appointment(root->right, appointmentTime);
}

// function to print a time as 4 digits with a leading zero (815 -> 0815)
void print_time(int appointmentTime){
    // add one "0" for every missing digit, then print the number itself
    if(appointmentTime < 1000) cout << "0";
    if(appointmentTime < 100)  cout << "0";
    if(appointmentTime < 10)   cout << "0";
    cout << appointmentTime;
}

// function to print the daily schedule in time order (in-order: left, node, right)
void print_inorder(AppointmentNode* root){
    // base case: empty subtree -> nothing to print
    if(root == nullptr){
        return;
    }

    print_inorder(root->left);                  // 1. print all EARLIER times first
    print_time(root->appointmentTime);          // 2. then this appointment
    cout << " (P" << root->patientID << ")  ";
    print_inorder(root->right);                 // 3. then all LATER times
}

// function to draw the tree on its side (root on the left, right subtree on top)
void print_tree(AppointmentNode* root, int depth){
    // base case: empty subtree -> nothing to draw
    if(root == nullptr){
        return;
    }

    // draw the right subtree first so that later times appear ABOVE this node
    print_tree(root->right, depth + 1);

    // loop: indent 8 spaces for every level below the root,
    // so deeper nodes are printed further to the right
    for(int i = 0; i < depth; i++){
        cout << "        ";
    }
    print_time(root->appointmentTime);
    cout << "(P" << root->patientID << ")\n";

    // draw the left subtree last so that earlier times appear BELOW this node
    print_tree(root->left, depth + 1);
}

// function to delete every node (post-order: both children before the parent)
void free_schedule(AppointmentNode* root){
    // base case: empty subtree -> nothing to delete
    if(root == nullptr){
        return;
    }

    free_schedule(root->left);    // 1. delete the whole left subtree
    free_schedule(root->right);   // 2. delete the whole right subtree
    delete root;                  // 3. only now delete this node (its child pointers are no longer needed)
}