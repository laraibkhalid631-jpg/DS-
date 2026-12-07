#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = NULL;
        right = NULL;
    }
};

class BSTLeafOperations {
public:
    // Helper function to insert data into the Binary Search Tree
    Node* insert(Node* root, int val) {
        if (root == NULL) return new Node(val);
        if (val < root->data) root->left = insert(root->left, val);
        else if (val > root->data) root->right = insert(root->right, val); // Duplicate values avoid karne ke liye
        return root;
    }

    // Function that prints leaf node values and keeps track of the total count
    void printAndCountLeafNodes(Node* root, int &count) {
        if (root == NULL) return;

        // Condition checking if the current node has no children (Leaf Node)
        if (root->left == NULL && root->right == NULL) {
            cout << root->data << " ";
            count++;
            return;
        }

        // Recursively traverse both left and right branches
        printAndCountLeafNodes(root->left, count);
        printAndCountLeafNodes(root->right, count);
    }

    // Memory clean karne ka function (Memory leak se bachne ke liye)
    void deleteTree(Node* root) {
        if (root == NULL) return;
        deleteTree(root->left);
        deleteTree(root->right);
        delete root;
    }
};

int main() {
    BSTLeafOperations bst;
    Node* root = NULL;

    // Building a sample BST
    root = bst.insert(root, 50);
    bst.insert(root, 30);
    bst.insert(root, 70);
    bst.insert(root, 20);
    bst.insert(root, 40);
    bst.insert(root, 60);
    bst.insert(root, 80);

    int leafCount = 0;
    cout << "Leaf Nodes in the BST: ";
    bst.printAndCountLeafNodes(root, leafCount);
    
    cout << "\nTotal Count of Leaf Nodes: " << leafCount << endl;

    // Program khatam hone se pehle memory free karna
    bst.deleteTree(root);

    return 0;
}
 
