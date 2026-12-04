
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

            // Node has only right child
            if (root->left == NULL) {
                Node* temp = root->right;
                delete root;
                return temp;
            }

            // Node has only left child
            else if (root->right == NULL) {
                Node* temp = root->left;
                delete root;
                return temp;
            }
        }

        return root;
    }
};

int main() {

    BST tree;
    Node* root = NULL;

    int arr[] = {50, 30, 70, 20, 40, 60};

    for (int i = 0; i < 6; i++) {
        root = tree.insertNode(root, arr[i]);
    }

    cout << "Before deletion: ";
    tree.inorder(root);

    int id;

    cout << "\nEnter node having exactly one child: ";
    cin >> id;

    root = tree.deleteNode(root, id);

    cout << "\nAfter deletion: ";
    tree.inorder(root);

    return 0;
}
