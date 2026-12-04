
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

    void inorder(Node* root) {

        if (root == NULL)
            return;

        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }

    Node* deleteNode(Node* root, int key) {

        if (root == NULL)
            return root;

        if (key < root->data) {
            root->left = deleteNode(root->left, key);
        }

        else if (key > root->data) {
            root->right = deleteNode(root->right, key);
        }

        else {

            // Leaf node: no children
            if (root->left == NULL && root->right == NULL) {
                delete root;
                return NULL;
            }
        }

        return root;
    }
};

int main() {

    BST tree;
    Node* root = NULL;

    int arr[] = {50, 30, 70, 20, 40, 60, 80};

    for (int i = 0; i < 7; i++) {
        root = tree.insertNode(root, arr[i]);
    }

    cout << "Before deletion: ";
    tree.inorder(root);

    int id;

    cout << "\nEnter leaf node to delete: ";
    cin >> id;

    root = tree.deleteNode(root, id);

    cout << "\nAfter deletion: ";
    tree.inorder(root);

    return 0;
}
