#include <iostream>
#include <algorithm> // swap() function ke liye zaroori header
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;
};

// Naya node banane ke liye safe helper function
Node* createNode(int value) {
    Node* newNode = new Node();
    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

// Do nodes ko swap karne ka bug-free function
Node* swapNodes(Node* head, int x, int y) {
    if (x == y || head == NULL) return head;

    Node* nodeX = NULL;
    Node* nodeY = NULL;
    Node* temp = head;

    // Dono values ko list mein dhondna
    while (temp != NULL) {
        if (temp->data == x) nodeX = temp;
        if (temp->data == y) nodeY = temp;
        temp = temp->next;
    }

    // Agar koi value na mile
    if (nodeX == NULL || nodeY == NULL) {
        cout << "Value not found!" << endl;
        return head;
    }

    // Pehle pointers swap karein
    swap(nodeX->prev, nodeY->prev);
    swap(nodeX->next, nodeY->next);

    // Adjacent (sath wale) nodes ka self-loop khatam karna
    if (nodeX->prev == nodeX) nodeX->prev = nodeY;
    if (nodeX->next == nodeX) nodeX->next = nodeY;
    if (nodeY->prev == nodeY) nodeY->prev = nodeX;
    if (nodeY->next == nodeY) nodeY->next = nodeX;

    // Neighbors (as-paas wale nodes) ke links update karna
    if (nodeX->prev != NULL) nodeX->prev->next = nodeX;
    else head = nodeX; // Agar nodeX ab pehla node ban gaya hai

    if (nodeX->next != NULL) nodeX->next->prev = nodeX;

    if (nodeY->prev != NULL) nodeY->prev->next = nodeY;
    else head = nodeY; // Agar nodeY ab pehla node ban gaya hai

    if (nodeY->next != NULL) nodeY->next->prev = nodeY;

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
    // List create: 1 <-> 2 <-> 3 <-> 4
    Node* head = createNode(1);
    Node* n2 = createNode(2);
    Node* n3 = createNode(3);
    Node* n4 = createNode(4);

    // Nodes ko aapas mein jorna
    head->next = n2;
    n2->prev = head;
    n2->next = n3;
    n3->prev = n2;
    n3->next = n4;
    n4->prev = n3;

    cout << "Original List: ";
    printList(head);

    head = swapNodes(head, 2, 4);

    cout << "After Swapping 2 and 4: ";
    printList(head);

    // Memory free karna
    deleteList(head);

    return 0;
}

