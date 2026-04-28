#include<iostream>
#include<string>
using namespace std;

struct Node {
    string key;
    string meaning;
    Node* left;
    Node* right;
    int height;
};

int getHeight(Node* n) {
    if (n == NULL) return 0;
    return n->height;
}

int getBalance(Node* n) {
    if (n == NULL) return 0;
    return getHeight(n->left) - getHeight(n->right);
}

Node* newNode(string key, string meaning) {
    Node* node    = new Node();
    node->key     = key;
    node->meaning = meaning;
    node->left    = NULL;
    node->right   = NULL;
    node->height  = 1;
    return node;
}

void updateHeight(Node* n) {
    n->height = 1 + max(getHeight(n->left), getHeight(n->right));
}

Node* rotateRight(Node* y) {
    Node* x  = y->left;
    Node* T2 = x->right;
    x->right = y;
    y->left  = T2;
    updateHeight(y);
    updateHeight(x);
    return x;
}

Node* rotateLeft(Node* x) {
    Node* y  = x->right;
    Node* T2 = y->left;
    y->left  = x;
    x->right = T2;
    updateHeight(x);
    updateHeight(y);
    return y;
}

Node* insert(Node* root, string key, string meaning) {
    if (root == NULL)
        return newNode(key, meaning);

    if (key < root->key)
        root->left = insert(root->left, key, meaning);
    else if (key > root->key)
        root->right = insert(root->right, key, meaning);
    else {
        cout << "Word already exists!\n";
        return root;
    }

    updateHeight(root);
    int bal = getBalance(root);

    if (bal > 1 && key < root->left->key)
        return rotateRight(root);

    if (bal < -1 && key > root->right->key)
        return rotateLeft(root);

    if (bal > 1 && key > root->left->key) {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }

    if (bal < -1 && key < root->right->key) {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }

    return root;
}

void search(Node* root, string key, int count = 0) {
    if (root == NULL) {
        cout << "Word not found! Comparisons: " << count << "\n";
        return;
    }
    count++;
    if (key == root->key) {
        cout << "Found: " << root->key << " => " << root->meaning << "\n";
        cout << "Total comparisons: " << count << "\n";
    }
    else if (key < root->key)
        search(root->left, key, count);
    else
        search(root->right, key, count);
}

void update(Node* root, string key, string newMeaning) {
    if (root == NULL) {
        cout << "Word not found!\n";
        return;
    }
    if (key == root->key) {
        root->meaning = newMeaning;
        cout << "Updated successfully!\n";
    }
    else if (key < root->key)
        update(root->left, key, newMeaning);
    else
        update(root->right, key, newMeaning);
}

Node* minNode(Node* root) {
    while (root->left != NULL)
        root = root->left;
    return root;
}

Node* deleteNode(Node* root, string key) {
    if (root == NULL) {
        cout << "Word not found!\n";
        return NULL;
    }

    if (key < root->key)
        root->left = deleteNode(root->left, key);
    else if (key > root->key)
        root->right = deleteNode(root->right, key);
    else {
        if (root->left == NULL) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        if (root->right == NULL) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        Node* successor = minNode(root->right);
        root->key       = successor->key;
        root->meaning   = successor->meaning;
        root->right     = deleteNode(root->right, successor->key);
    }

    updateHeight(root);
    int bal = getBalance(root);

    if (bal > 1 && getBalance(root->left) >= 0)
        return rotateRight(root);

    if (bal > 1 && getBalance(root->left) < 0) {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }

    if (bal < -1 && getBalance(root->right) <= 0)
        return rotateLeft(root);

    if (bal < -1 && getBalance(root->right) > 0) {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }

    return root;
}

void displayAsc(Node* root) {
    if (root == NULL) return;
    displayAsc(root->left);
    cout << root->key << " : " << root->meaning << "\n";
    displayAsc(root->right);
}

void displayDesc(Node* root) {
    if (root == NULL) return;
    displayDesc(root->right);
    cout << root->key << " : " << root->meaning << "\n";
    displayDesc(root->left);
}

int main() {
    Node* root = NULL;
    int choice;
    string key, meaning;

    do {
        cout << "\n===== Dictionary Menu =====\n";
        cout << "1. Add word\n";
        cout << "2. Search word\n";
        cout << "3. Update word\n";
        cout << "4. Delete word\n";
        cout << "5. Display A to Z\n";
        cout << "6. Display Z to A\n";
        cout << "7. Max comparisons\n";
        cout << "8. Exit\n";
        cout << "Choice: ";
        cin >> choice;
        cin.ignore();

        switch(choice) {
            case 1:
                cout << "Enter word: ";    getline(cin, key);
                cout << "Enter meaning: "; getline(cin, meaning);
                root = insert(root, key, meaning);
                cout << "Word added!\n";
                break;
            case 2:
                cout << "Enter word to search: "; getline(cin, key);
                search(root, key);
                break;
            case 3:
                cout << "Enter word to update: "; getline(cin, key);
                cout << "Enter new meaning: ";    getline(cin, meaning);
                update(root, key, meaning);
                break;
            case 4:
                cout << "Enter word to delete: "; getline(cin, key);
                root = deleteNode(root, key);
                cout << "Done.\n";
                break;
            case 5:
                cout << "\n--- A to Z ---\n";
                displayAsc(root);
                break;
            case 6:
                cout << "\n--- Z to A ---\n";
                displayDesc(root);
                break;
            case 7:
                cout << "Tree height = " << getHeight(root) << "\n";
                cout << "Max comparisons = " << getHeight(root) << "\n";
                cout << "Complexity = O(log n)\n";
                break;
            case 8:
                cout << "Bye!\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }

    } while(choice != 8);

    return 0;
}