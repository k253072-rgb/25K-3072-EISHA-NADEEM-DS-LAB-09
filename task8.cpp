
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    int height;

    Node(int val) {
        data = val;
        left = right = NULL;
        height = 1;
    }
};

class AVL {
public:

    int rotations = 0;

    int height(Node* root) {
        if (root == NULL)
            return 0;
        return root->height;
    }

    int BF(Node* root) {
        if (root == NULL)
            return 0;

        return height(root->left) - height(root->right);
    }

    int max(int a, int b) {
        return (a > b) ? a : b;
    }

    void update(Node* root) {
        root->height = 1 + max(height(root->left), height(root->right));
    }

    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        update(y);
        update(x);

        rotations++;

        return x;
    }

    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        update(x);
        update(y);

        rotations++;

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

        update(root);

        int bf = BF(root);

        if (bf > 1 && key < root->left->data)
            return rightRotate(root);

        if (bf < -1 && key > root->right->data)
            return leftRotate(root);

        if (bf > 1 && key > root->left->data) {
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }

        if (bf < -1 && key < root->right->data) {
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

        if (key < root->data)
            root->left = deleteNode(root->left, key);

        else if (key > root->data)
            root->right = deleteNode(root->right, key);

        else {

            if (root->left == NULL || root->right == NULL) {

                Node* temp = (root->left != NULL) ? root->left : root->right;
                delete root;
                return temp;
            }

            Node* succ = getSuccessor(root);
            root->data = succ->data;
            root->right = deleteNode(root->right, succ->data);
        }

        if (root == NULL)
            return root;

        update(root);

        int bf = BF(root);

        if (bf > 1 && BF(root->left) >= 0)
            return rightRotate(root);

        if (bf > 1 && BF(root->left) < 0) {
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }

        if (bf < -1 && BF(root->right) <= 0)
            return leftRotate(root);

        if (bf < -1 && BF(root->right) > 0) {
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }

        return root;
    }

    void displayBF(Node* root) {

        if (root == NULL)
            return;

        displayBF(root->left);
        cout << root->data << "(BF=" << BF(root) << ") ";
        displayBF(root->right);
    }

    void display(Node* root) {

        cout << "\nRoot: ";

        if (root != NULL)
            cout << root->data;
        else
            cout << "NULL";

        cout << "\nHeight: " << height(root);

        cout << "\nBalance Factors: ";
        displayBF(root);

        cout << "\nTotal Rotations: " << rotations;
        cout << "\n-------------------------\n";
    }
};

int main() {

    AVL tree;
    Node* root = NULL;

    int initial[] = {50, 30, 70, 20, 40,
                     60, 80, 10, 25, 35, 45};

    cout << "INITIAL CONSTRUCTION\n";

    for (int i = 0; i < 11; i++) {
        root = tree.insert(root, initial[i]);
    }

    tree.display(root);

    int insertions[] = {5, 15, 22, 27};

    for (int i = 0; i < 4; i++) {

        cout << "\nInsert " << insertions[i];

        root = tree.insert(root, insertions[i]);

        tree.display(root);
    }

    cout << "\nDelete 80";

    root = tree.deleteNode(root, 80);
    tree.display(root);

    int moreInsertions[] = {90, 100};

    for (int i = 0; i < 2; i++) {

        cout << "\nInsert " << moreInsertions[i];

        root = tree.insert(root, moreInsertions[i]);

        tree.display(root);
    }

    int deletions[] = {70, 60};

    for (int i = 0; i < 2; i++) {

        cout << "\nDelete " << deletions[i];

        root = tree.deleteNode(root, deletions[i]);

        tree.display(root);
    }

    return 0;
}
