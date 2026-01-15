/// @file prqueue.h
/// @author Yusuf Ahmedjeelani
/// @date October 20, 2023

#pragma once

#include <iostream>
#include <sstream>
#include <set>
#include <stack>

using namespace std;

template<typename T>
class prqueue {
private:
    struct NODE {
        int priority;  // used to build BST
        T value;       // stored data for the p-queue
        bool dup;      // marked true when there are duplicate priorities
        NODE* parent;  // links back to parent
        NODE* link;    // links to linked list of NODES with duplicate priorities
        NODE* left;    // links to left child
        NODE* right;   // links to right child
    };
    NODE* root; // pointer to root node of the BST
    int sz;     // # of elements in the prqueue
    NODE* curr; // pointer to next item in prqueue (see begin and next)

    NODE* recussiveOperator(const NODE* node){
        if(node == nullptr){
            return nullptr;
        }//Base case and empty node

        NODE* newNode = new NODE;
        newNode->left = recussiveOperator(node->left); //Set left node
        newNode->right = recussiveOperator(node->right); //Set right node
        newNode->value = node->value;
        newNode->priority = node->priority;
        newNode->dup = node->dup;
        newNode->parent = nullptr;
        newNode->link = nullptr;
 
        if (newNode->left) newNode->left->parent = newNode; //Sets Parents
        if (newNode->right) newNode->right->parent = newNode; //Sets Parents

        if(node->link != nullptr){
            newNode->link = recussiveOperator(node->link);
        }//Traverses linked list
        return newNode;
    }

    void recussiveClear(NODE* temp){
        if (temp == NULL)
            return; //Empty 
        recussiveClear(temp->left);
        if (temp->link != nullptr) {
            NODE* current = temp->link;
            while (current != nullptr) {
                NODE* next = current->link;
                delete current; 
                current = next;
            }//Delete all linked list nodes
            temp->link = nullptr;
        }//Linked list for duplicates
        recussiveClear(temp->right);
        delete temp;
    }

    void recursionString(NODE* node, ostream& output) {
        if (node == NULL) {
            return;
        }//Base case and empty node
        recursionString(node->left, output);
        output << node->priority << " value: " <<node->value << endl; //Output general nodes
        NODE* current = node->link;
        while (current != nullptr) {
            output << current->priority << " value: " << current->value << endl;
            current = current->link;
        }//Loop through duplicates 
          recursionString(node->right, output);
    }
    
public:
    prqueue() {
        root = nullptr;
        sz = 0;   
        curr = nullptr;
    }

    prqueue& operator=(const prqueue& other) {
        if(this != &other){
            clear();
            sz = other.sz; 
            root = recussiveOperator(other.root);
            curr = nullptr;
        }//Checks inequality
        return *this;
    }

    void clear(){
        recussiveClear(root);
        root = nullptr;
        sz = 0;
    }
    
    ~prqueue() {
        clear();
    }//DESTRUCTOR FUNCTION
    
    void enqueue(T value, int priority) {
        NODE* newNode = new NODE; 
        newNode->value = value;
        newNode->priority = priority;
        newNode->dup = false;
        newNode->parent = nullptr;
        newNode->link = nullptr;
        newNode->left = nullptr;
        newNode->right = nullptr;

        if (root == nullptr) {
            root = newNode;
        }//If tree is empty

        else{
            NODE* currentNode = root;
            NODE* parent = nullptr;
            while(currentNode != nullptr){
                parent = currentNode; //Start with the parent
                if(priority == currentNode->priority){
                    newNode->dup = true;
                    while(currentNode->link){
                        currentNode = currentNode->link;
                    }//Traverses linked list
                    newNode->parent = currentNode;
                    currentNode->link = newNode;
                    break;
                }//Handles duplicates 
                
                if(priority < currentNode->priority){
                    currentNode = currentNode->left;
                }// Higher priority

                else{
                    currentNode = currentNode->right;
                }//Lower priority
            }//Traverse tree

            if(currentNode == nullptr){
                if(priority < parent->priority){
                    parent->left = newNode;
                }//Set left child
                else{
                    parent->right = newNode;
                }//Set right child
                newNode->parent = parent; 
            }//At tree positon to insert
        }//If tree is empty
        sz++;
    }

    T dequeue() {
        T valueOut;
        if (root == nullptr){
            return valueOut;}//Empty case

        NODE* current = root;
        while(current->left != nullptr){
            current = current->left;
        }//Traverse to leftest node
        valueOut = current->value;
        if(current != nullptr){
            NODE* parentNode = current->parent;
            if(current->link != nullptr){
                NODE* prev = current->link;
                prev->parent = parentNode; //Set parent
                prev->left = current->left; //Set left
                prev->right = current->right; //Set right

                if(parentNode != nullptr){
                    if(parentNode->left == current){
                        parentNode->left = prev;
                    }//Traverse through left child 
                    else{
                        parentNode->right = prev;
                    }//Traverse through right child
                } 
                else{
                    root = prev;
                }
            }//Checks for duplicates 
            else{
                if(current->right != nullptr){
                    current->right->parent = parentNode;
                    if(parentNode != nullptr){
                        if(parentNode->left == current){
                            parentNode->left = current->right;
                        } 
                        else{
                            parentNode->right = current->right;
                        }
                    } 
                    else {
                        root = current->right;
                    }
                }//Traverse through right 
                else{
                    if (parentNode != nullptr) {
                        if(parentNode->left == current){
                            parentNode->left = nullptr;
                        }//Set to nullptr 
                        else {
                            parentNode->right = nullptr;
                        }//Set to nullptr
                    }//Setting child nodes 
                    else {
                        root = nullptr;
                    }
                }//Traverse through left
            }//Not a duplicate
            delete current;
        }//Non empty tree
        sz--;
        return valueOut; 
    }

    int size() {
        return sz; 
    }
    
    void begin() {
        curr = root;
        if (curr != nullptr){
            while (curr->left != nullptr){ 
                curr = curr->left;
            }//Traverse to leftest node
        }//Check for valid
    }

    bool next(T& value, int &priority){

         if(curr == nullptr){
            return false;
        }//Check if curr is empty
        priority = curr->priority;
        value = curr->value;

        if(curr->link != nullptr){
           curr = curr->link;
           return true;
        }//Check of duplicates
        
        while(curr->parent != nullptr && curr->priority == curr->parent->priority){
            curr = curr->parent;
        }
        if(curr->right != nullptr){
            curr = curr->right;
           
            while(curr->left != nullptr){
                curr = curr->left;
            }//Traverse right to left child
            return true;
        }//Traverse right side
        else{
            while(curr != nullptr){
                if(curr->parent != nullptr && curr->parent->left == curr){
                   curr = curr->parent;
                   return true; 
                }//Traverse upwards to parents
                else{
                    curr = curr->parent;
                } 
            }
        }

        return false;
    }

    string toString() {
        stringstream str;
        recursionString(root, str);
        return str.str();
    }
    
    T peek() {
        T valueOut;
        if(root == nullptr) return valueOut; //Empty case

        NODE* current = root;
        while(current->left != nullptr){
            current = current->left;
        }//Traverse to leftest node
         valueOut = current->value;
        return valueOut;
    }
    
    bool operator==(const prqueue& other) const{
        if(sz != other.sz){
            return false;
        }//Equality check
        stack<pair<NODE*, NODE*> > compareNodes; //stack dst to compare nodes
        compareNodes.push(make_pair(root, other.root)); 

        while(!compareNodes.empty()){
            NODE* currentNode1, *currentNode2;
            tie(currentNode1, currentNode2) = compareNodes.top();
            compareNodes.pop();

            if(!currentNode1 && !currentNode2){
                continue;
            }
            if(!currentNode1 || !currentNode2 || currentNode1->value != currentNode2->value || currentNode1->priority != currentNode2->priority){
                return false;
            }
            compareNodes.push(make_pair(currentNode1->left, currentNode2->left)); //Push into 
            compareNodes.push(make_pair(currentNode1->right, currentNode2->right)); //Push into 
            compareNodes.push(make_pair(currentNode1->link, currentNode2->link)); //Push into 
        }//Loop thru stack
        return true;  
    }
    
    void* getRoot() {
        return root;
    }
};