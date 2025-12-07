#include <iostream>

using namespace std;

#include "IntList.h"

/*
    Inititalizes an empty list
*/
IntList::IntList(){
    head = nullptr;
    tail = nullptr;
}

/*
    Deallcoates all remaining dynamically allocated memory (all remaining IntNodes). Once the clear function is working
    this destructor just needs to call the clear funciton.
*/
IntList::~IntList(){
    clear();
}

/*
    Removes (deallocates) all IntNodes in the IntList. Don't forget to set both head and tail to appropriate values for an emtpy list.
    DO NOT LEAVE THEM DANGLING
*/
void IntList::clear(){
    // iterate through the linked list until head returns nullptr. that means that we have our list is empty
    while(head){
        IntNode* next = head->next; // don't have to delete next because we are just repointing, no allocation
        delete head; // delete the node
        head = next; // head is set to the temp node ready to get deleted later
    }
}

/*
    Inserts a data value (within a new node) at the front end of the list).
    PREPEND

    problem is that the list is adding the value, but also getting rid of the previous one. The list is not getting built. 
*/
void IntList::push_front(int value){
    IntNode *newNode = new IntNode(value); // we have created a new node (it has value 10, next points to null)
    newNode->next = head;
    head = newNode; // the head of the list points to newNode
    if(tail == nullptr){ // If the tail is empty, the tail will point to the head.
        tail = head;
    }
}

/*
    Removes the value (actually removes the node that contains the value) at the front end of the list. 
    Does nothing if the list is alreayd empty.
*/
void IntList::pop_front(){
    if(head == tail){
        delete head;
        head = nullptr;
        tail = nullptr;
    }
    /*
    if the head and tail point to the same item, that means there's 1 item in the list.
    therefore, we need to set both head and tail to nullptr because when we delete it later,
    tail's value is still pointing to the value. It only deletes the pointer. 
    */
    if(head != nullptr){
        IntNode *deletedNode;
        deletedNode = head;
        head = head->next;
        delete deletedNode;
    }
}

// /*
//     Returns true if the list does not store any data values (does not have any nodes),
//     otherwise returns false
// */
bool IntList::empty() const{
    if(head == nullptr){ // tail doesn't matter when checking if empty
        return true;
    }
    return false;
}

// /*
//     Returns a reference to the first value in the list. Calling this on an empty list causes undefined behavior.
//     Make a check for empty list
// */
const int & IntList::front() const{
    // if(empty()){
    //     return 0;
    // }
    return head->value;
}


// /*
//     Returns a reference to the last value in the list. Calling this on an empty list causes undefined behavior.
//     make a check for empty list
// */
const int & IntList::back() const{
    return tail->value;
}

/* 
    Overloads the insertion operator so that it sends to the output stream in a single line
    all of the int values stored in the list, each separated by a space. This function does not send a new line
    or space at the end of line 
    NO NEW LINE OR SPACE at end
*/
ostream & operator<<(ostream &out, const IntList &rhs){
    struct IntNode *currNode = rhs.head;
    while(currNode != nullptr){
        out << currNode->value;
        if(currNode->value != rhs.tail->value){
            out << ' ';
        }
        currNode = currNode->next;
    }
    return out;

}


