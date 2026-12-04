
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

    // Find Inorder Successor
    Node* getSuccessor(Node* curr) {

        curr = curr->right;

        while (curr != nullptr && curr->left != nullptr) {
            curr = curr->left;
        }

        return curr;
    }

    // Delete a node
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
            // Case 1: No left child
            if (root->left == NULL) {
                Node* temp = root->right;
                delete root;
                return temp;
            }
            // Case 2: No right child
            else if (root->right == NULL) {
                Node* temp = root->left;
                delete root;
                return temp;
            }
            // Case 3: Two children
            Node* succ = getSuccessor(root);

            root->data = succ->data;

            root->right = deleteNode(root->right, succ->data);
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

    cout << "Inorder before deletion: ";
    tree.inorder(root);

    int id;
    cout << "\nEnter employee ID to delete: ";
    cin >> id;

    root = tree.deleteNode(root, id);

    cout << "\nInorder after deletion: ";
    tree.inorder(root);

    return 0;
}
