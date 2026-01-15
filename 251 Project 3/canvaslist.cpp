#include "canvaslist.h"

using namespace std;

CanvasList::CanvasList(){
    listSize = 0;
    listFront = nullptr;

}//Default Constructor

CanvasList::CanvasList(const CanvasList & cList){
    listSize = 0;      
    listFront = nullptr; 

    ShapeNode *originalNode = cList.listFront;
    ShapeNode *lastNode = nullptr;

    while (originalNode != nullptr){
        ShapeNode *newNode = new ShapeNode;

        newNode->value = originalNode->value->copy(); 

        newNode->next = nullptr;

        if (lastNode == nullptr){
            listFront = newNode; 
        } 
        else{
            lastNode->next = newNode; 
        }

        lastNode = newNode;
        originalNode = originalNode->next;

        listSize++;
    }

}//Constructor

CanvasList& CanvasList::operator=(const CanvasList &cList){
    clear();

    listSize = 0; 
    listFront = nullptr; 


    ShapeNode* cListNode = cList.listFront;
    ShapeNode* clastNode = nullptr;

    while (cListNode != nullptr){
     
        ShapeNode *newNode = new ShapeNode;

        newNode->value = cListNode->value->copy(); 
        newNode->next = nullptr;

        if (clastNode == nullptr){
            listFront = newNode; 
        } 
        else{
            clastNode->next = newNode; 
        }
        clastNode = newNode;
        cListNode = cListNode->next;

        listSize++;
    }

    return *this; 

}//Constructor 3

CanvasList:: ~CanvasList(){
    clear();
}//Virtual

void CanvasList::clear(){
    ShapeNode* current = listFront;
    while(current != nullptr){
        ShapeNode* nodeNext = current->next;
        delete current->value;
        delete current;
        current = nodeNext;
    }

    listFront = nullptr;
    listSize = 0;
}//Clear

/*   Tough ones above                   */

void CanvasList::insertAfter(int index, Shape *newShape){
    if(index < 0 || index >= listSize){
        return;
    }//Error Checking Index

    else if(index != listSize){
        ShapeNode *newNode = new ShapeNode();
        newNode->value = newShape;

        ShapeNode *current = listFront;
        
        for(int i = 0; i < index; i++){
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
        listSize++;
    }
    else{

    }//LAST NODE

}//insertAfter

void CanvasList::push_front(Shape *newShape){
    ShapeNode *newNode = new ShapeNode();
    newNode->value = newShape;
    newNode->next = listFront;
    listFront = newNode;
    listSize++;
}//Push front

void CanvasList::push_back(Shape *newShape){
    ShapeNode *newNode = new ShapeNode();
    newNode->value = newShape;
    newNode->next = nullptr;

    if (listFront == nullptr) {
        listFront = newNode;
    }//Checks if list is empty
    else{
        ShapeNode *current = listFront;
        while(current->next != nullptr){
            current = current->next;
        }
        current->next = newNode;
    }//Otherwise traverse the list and push the node at the back of the list
    listSize++;
}//Push back

void CanvasList::removeAt(int index){

    if(index < 0 || index >= listSize){
        return;
    }
 
    if(index == 0){
        ShapeNode *temp = listFront;
        listFront = listFront->next;
        delete temp->value; //Test for mem
        delete temp;
    }//Remove head

    else {
        ShapeNode *previous = listFront;
        for (int i = 0; i < index - 1; i++) {
            previous = previous->next;
        }
        ShapeNode *current = previous->next;
        previous->next = current->next;
        delete current->value; //Test for mem
        delete current;
    }
    listSize--;
}//removeAt

void CanvasList::removeEveryOther(){

    if (listSize <= 1) {
        return;
    }
    ShapeNode* current = listFront;
    ShapeNode* lastNode = nullptr;
    int index = 0;

    while (current != nullptr){
        if (index % 2 == 1) {
            if (lastNode != nullptr){
                lastNode->next = current->next;
            } 
            else{

                listFront = current->next;
            }

            delete current->value;
            delete current;

            listSize--;
            current = lastNode;
        }

        lastNode = current;
        current = current->next;
        index++;
    }
}//removeEveryOther

Shape* CanvasList::pop_front(){
    if(listFront == nullptr){
        return nullptr;
    }//Check for empty linked lists

    else{
        ShapeNode* frontNode = listFront;
        Shape* outputShape = listFront->value;
        listFront = listFront->next;
        delete(frontNode);
        listSize--;
        return outputShape;
    }//Main pop function
}//CanvasList front

Shape* CanvasList::pop_back(){
    if(listFront == nullptr){
        return nullptr;
    }//Check for empty linked lists

    if(listFront != nullptr && listFront->next == nullptr){
        /*Shape* outputShape = listFront->value;
        delete listFront;
        listFront = nullptr;
        listSize = 0;
        return outputShape;*/
        Shape* outputShape = pop_front();
        return outputShape;
    }//For linked lists with one node

    else{
        ShapeNode* current = listFront;
        while(current->next->next != nullptr){
            current = current->next;
        }//Traverse to second last node

        ShapeNode* lastNode = current->next;
        Shape* outputShape = lastNode->value; 
        current->next = nullptr; 
        delete lastNode;
        listSize--; 
        return outputShape;
    }//Linked lists with multiple nodes
}

ShapeNode *CanvasList::front() const{
    return listFront;
}

bool CanvasList::isempty() const{
    if(listFront == nullptr){
        return true;
    }
    else{
        return false;
    }
}

int CanvasList::size() const{
    return listSize;
    //TEMP MIGHT HAVE TRAVERSE LINKED LIST AND USE COUNTER
}

int CanvasList::find(int x, int y) const{
    int index = 0;
    ShapeNode* current;
    current = listFront;

    while(current != nullptr){
        if(current->value->getX() == x && current->value->getY() == y ){
            return index;
        }
        current = current->next;
        index++;
    }
    return -1;
}

Shape *CanvasList::shapeAt(int index) const{
    if(index < 0 || index >= listSize){
        return nullptr;
    }
    else{
        ShapeNode* current = listFront;
        for(int i = 0; i < index; i++){
           current = current->next;
        }
        return current->value;
    }
}

void CanvasList::draw() const{
    ShapeNode* current = listFront;
    while(current != nullptr){
        cout << current->value->printShape() << endl;
        current = current->next;
    }
}

void CanvasList::printAddresses() const{
    ShapeNode* current = listFront;

    while(current->next != nullptr){
        cout << "Node Address: " << current << "\tShape Address: " << current->value << endl;
        current = current->next;
    }
}
