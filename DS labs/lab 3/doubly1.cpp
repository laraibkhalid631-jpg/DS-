#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;
};

// Naya node banane ke liye function
Node* createNode(int value) {
    Node* newNode = new Node();
    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

// Doubly linked list ko reverse karne ka function
Node* reverseDoubly(Node* head) {
    Node* current = head;
    Node* temp = NULL;

    while (current != NULL) {
        temp = current->prev;          // Purana prev save karo
        current->prev = current->next; // prev ko next bana do
        current->next = temp;          // next ko purana prev bana do
        current = current->prev;       // Aglay node par jao
    }

    if (temp != NULL) {
        head = temp->prev;             // New head set karo
    }
    return head;
}

// List print karne ka function
void printList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

// Memory clean karne ka function
void deleteList(Node* head) {
    Node* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    // List create: 1 <-> 2 <-> 3
    Node* head = createNode(1);
    Node* n2 = createNode(2);
    Node* n3 = createNode(3);

    // Nodes ko aapas mein jorna
    head->next = n2;
    n2->prev = head;
    n2->next = n3;
    n3->prev = n2;

    cout << "Original List: ";
    printList(head);

    head = reverseDoubly(head);

    cout << "Reversed List: ";
    printList(head);

    // Memory free karna
    deleteList(head);

    return 0;
}

