
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    int height;

    Node(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
        height = 1;
    }
};

class AVL {
public:

    int getHeight(Node* root) {
        if (root == NULL)
            return 0;
        return root->height;
    }

    int getBF(Node* root) {
        if (root == NULL)
            return 0;

        return getHeight(root->left) - getHeight(root->right);
    }

    int max(int a, int b) {
        return (a > b) ? a : b;
    }

    void updateHeight(Node* root) {
        root->height = 1 + max(getHeight(root->left),
                               getHeight(root->right));
    }

    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        updateHeight(y);
        updateHeight(x);

        return x;
    }

    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        updateHeight(x);
        updateHeight(y);

        return y;
    }

    Node* insert(Node* root, int key) {

        if (root == NULL)
            return new Node(key);

        if (key < root->data)
            root->left = insert(root->left, key);

        else if (key > root->data)
            root->right = insert(root->right, key);

        else
            return root;

        updateHeight(root);

        int bf = getBF(root);

        // LL Case
        if (bf > 1 && key < root->left->data) {
            cout << "LL Rotation at " << root->data << endl;
            return rightRotate(root);
        }

        // RR Case
        if (bf < -1 && key > root->right->data) {
            cout << "RR Rotation at " << root->data << endl;
            return leftRotate(root);
        }

        // LR Case
        if (bf > 1 && key > root->left->data) {
            cout << "LR Rotation at " << root->data << endl;
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }

        // RL Case
        if (bf < -1 && key < root->right->data) {
            cout << "RL Rotation at " << root->data << endl;
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }

        return root;
    }

    Node* getSuccessor(Node* root) {
        Node* curr = root->right;

        while (curr->left != NULL)
            curr = curr->left;

        return curr;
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
            if (root->left == NULL || root->right == NULL) {

                Node* temp;

                if (root->left != NULL)
                    temp = root->left;
                else
                    temp = root->right;

                delete root;
                return temp;
            }
            else {
                Node* succ = getSuccessor(root);
                root->data = succ->data;
                root->right = deleteNode(root->right, succ->data);
            }
        }

        if (root == NULL)
            return root;

        updateHeight(root);

        int bf = getBF(root);

        if (bf > 1 && getBF(root->left) >= 0) {
            cout << "LL Rotation at " << root->data << endl;
            return rightRotate(root);
        }

        if (bf > 1 && getBF(root->left) < 0) {
            cout << "LR Rotation at " << root->data << endl;
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }

        if (bf < -1 && getBF(root->right) <= 0) {
            cout << "RR Rotation at " << root->data << endl;
            return leftRotate(root);
        }

        if (bf < -1 && getBF(root->right) > 0) {
            cout << "RL Rotation at " << root->data << endl;
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }

        return root;
    }

    void displayBF(Node* root) {

        if (root == NULL)
            return;

        displayBF(root->left);

        cout << root->data << " (BF = " << getBF(root) << ")  ";

        displayBF(root->right);
    }

    // Inorder traversal
    void inorder(Node* root) {

        if (root == NULL)
            return;

        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }

    // Level order traversal using array queue
    void levelOrder(Node* root) {

        if (root == NULL)
            return;

        Node* q[100];
        int front = 0, rear = 0;

        q[rear++] = root;

        while (front < rear) {

            Node* curr = q[front++];

            cout << curr->data << " ";

            if (curr->left != NULL)
                q[rear++] = curr->left;

            if (curr->right != NULL)
                q[rear++] = curr->right;
        }
    }
};

int main() {

    AVL tree;
    Node* root = NULL;

    int arr[] = {45, 25, 65, 15, 35, 55, 75, 10, 20, 30, 40, 5};

    cout << "INSERTION PROCESS\n";

    for (int i = 0; i < 12; i++) {

        cout << "\nInserting: " << arr[i] << endl;

        root = tree.insert(root, arr[i]);

        cout << "Balance Factors: ";
        tree.displayBF(root);

        cout << endl;
    }

    int del[] = {75, 65, 55};

    cout << "\nDELETION PROCESS\n";

    for (int i = 0; i < 3; i++) {

        cout << "\nDeleting: " << del[i] << endl;

        root = tree.deleteNode(root, del[i]);

        cout << "Balance Factors: ";
        tree.displayBF(root);

        cout << endl;
    }

    cout << "\nFINAL INORDER: ";
    tree.inorder(root);

    cout << "\nFINAL LEVEL ORDER: ";
    tree.levelOrder(root);

    return 0;
}
