
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
    }
};

class BST {
public:

    Node* insertNode(Node* root, int key) {

        if (root == NULL) {
            return new Node(key);
        }

        if (key < root->data) {
            root->left = insertNode(root->left, key);
        }
        else if (key > root->data) {
            root->right = insertNode(root->right, key);
        }

        return root;
    }

    bool search(Node* root, int key) {

        if (root == NULL) {
            return false;
        }

        if (root->data == key) {
            return true;
        }

        if (key < root->data) {
            return search(root->left, key);
        }
        else {
            return search(root->right, key);
        }
    }
};

int main() {

    BST tree;
    Node* root = NULL;

    int arr[] = {45, 25, 65, 15, 35, 55, 75};

    for (int i = 0; i < 7; i++) {
        root = tree.insertNode(root, arr[i]);
    }

    int id;

    cout << "Enter book ID to search: ";
    cin >> id;

    if (tree.search(root, id)) {
        cout << "Book exists in the library.";
    }
    else {
        cout << "Book does not exist in the library.";
    }

    return 0;
}
