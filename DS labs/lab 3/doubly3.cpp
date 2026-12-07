#include <iostream>
using namespace std;

// Singly linked list node
struct SNode {
    int data;
    SNode* next;
};

// Doubly linked list node
struct DNode {
    int data;
    DNode* prev;
    DNode* next;
};

// Singly node banane ka safe function
SNode* createSNode(int value) {
    SNode* newNode = new SNode();
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

// Doubly node banane ka safe function
DNode* createDNode(int value, DNode* prevNode) {
    DNode* newNode = new DNode();
    newNode->data = value;
    newNode->prev = prevNode;
    newNode->next = NULL;
    return newNode;
}

// Function to convert singly list into doubly list
DNode* convertToDoubly(SNode* headS) {
    if (headS == NULL) return NULL;

    // Pehla node doubly list ka banao
    DNode* headD = createDNode(headS->data, NULL);
    DNode* currentD = headD;
    SNode* currentS = headS->next;

    // Har singly node ko doubly node mein badalna
    while (currentS != NULL) {
        DNode* newNode = createDNode(currentS->data, currentD);
        currentD->next = newNode;   // forward link
        currentD = newNode;         // move to new node
        currentS = currentS->next;  // singly list mein agay jao
    }
    return headD;
}

// Singly list print karne ka function
void printSingly(SNode* head) {
    SNode* temp = head;
    while (temp != NULL) {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

// Doubly list print karne ka function
void printDoubly(DNode* head) {
    DNode* temp = head;
    while (temp != NULL) {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

// Memory clean karne ke functions
void deleteSingly(SNode* head) {
    SNode* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        delete temp;
    }
}

void deleteDoubly(DNode* head) {
    DNode* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    // Singly linked list create: 10 -> 20 -> 30
    SNode* sHead = createSNode(10);
    sHead->next = createSNode(20);
    sHead->next->next = createSNode(30);

    cout << "Singly Linked List: ";
    printSingly(sHead);

    // Convert singly to doubly
    DNode* dHead = convertToDoubly(sHead);

    cout << "Converted Doubly Linked List: ";
    printDoubly(dHead);

    // Memory free karna
    deleteSingly(sHead);
    deleteDoubly(dHead);

    return 0;
}

