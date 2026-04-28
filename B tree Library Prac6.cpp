#include <iostream>
using namespace std;

const int T = 2;

struct BNode {
    int keys[2*T - 1];
    BNode* children[2*T];
    int n;
    bool leaf;

    BNode(bool isLeaf) {
        leaf = isLeaf;
        n = 0;
        for (int i = 0; i < 2*T; i++)
            children[i] = nullptr;
    }
};

class BTree {
    BNode* root;

    void splitChild(BNode* parent, int i) {
        BNode* y = parent->children[i];
        BNode* z = new BNode(y->leaf);

        for (int j = 0; j < T-1; j++)
            z->keys[j] = y->keys[j + T];

        if (!y->leaf)
            for (int j = 0; j < T; j++)
                z->children[j] = y->children[j + T];

        z->n = T - 1;
        y->n = T - 1;

        for (int j = parent->n; j >= i+1; j--)
            parent->children[j+1] = parent->children[j];
        parent->children[i+1] = z;

        for (int j = parent->n-1; j >= i; j--)
            parent->keys[j+1] = parent->keys[j];
        parent->keys[i] = y->keys[T-1];
        parent->n++;
    }

    void insertNonFull(BNode* node, int k) {
        int i = node->n - 1;

        if (node->leaf) {
            while (i >= 0 && node->keys[i] > k) {
                node->keys[i+1] = node->keys[i];
                i--;
            }
            node->keys[i+1] = k;
            node->n++;
        } else {
            while (i >= 0 && node->keys[i] > k)
                i--;
            i++;
            if (node->children[i]->n == 2*T - 1) {
                splitChild(node, i);
                if (k > node->keys[i])
                    i++;
            }
            insertNonFull(node->children[i], k);
        }
    }

    bool searchHelper(BNode* node, int k) {
        int i = 0;
        while (i < node->n && k > node->keys[i])
            i++;
        if (i < node->n && k == node->keys[i])
            return true;
        if (node->leaf)
            return false;
        return searchHelper(node->children[i], k);
    }

    void traverseHelper(BNode* node) {
        for (int i = 0; i < node->n; i++) {
            if (!node->leaf)
                traverseHelper(node->children[i]);
            cout << node->keys[i] << " ";
        }
        if (!node->leaf)
            traverseHelper(node->children[node->n]);
    }

    int getPredecessor(BNode* node, int i) {
        BNode* cur = node->children[i];
        while (!cur->leaf)
            cur = cur->children[cur->n];
        return cur->keys[cur->n - 1];
    }

    int getSuccessor(BNode* node, int i) {
        BNode* cur = node->children[i+1];
        while (!cur->leaf)
            cur = cur->children[0];
        return cur->keys[0];
    }

    void merge(BNode* node, int i) {
        BNode* left  = node->children[i];
        BNode* right = node->children[i+1];

        left->keys[T-1] = node->keys[i];

        for (int j = 0; j < right->n; j++)
            left->keys[T + j] = right->keys[j];

        if (!left->leaf)
            for (int j = 0; j <= right->n; j++)
                left->children[T + j] = right->children[j];

        left->n = 2*T - 1;

        for (int j = i+1; j < node->n; j++)
            node->keys[j-1] = node->keys[j];

        for (int j = i+2; j <= node->n; j++)
            node->children[j-1] = node->children[j];

        node->n--;
        delete right;
    }

    void borrowFromPrev(BNode* node, int i) {
        BNode* child = node->children[i];
        BNode* sib   = node->children[i-1];

        for (int j = child->n - 1; j >= 0; j--)
            child->keys[j+1] = child->keys[j];

        if (!child->leaf)
            for (int j = child->n; j >= 0; j--)
                child->children[j+1] = child->children[j];

        child->keys[0] = node->keys[i-1];

        if (!child->leaf)
            child->children[0] = sib->children[sib->n];

        node->keys[i-1] = sib->keys[sib->n - 1];
        child->n++;
        sib->n--;
    }

    void borrowFromNext(BNode* node, int i) {
        BNode* child = node->children[i];
        BNode* sib   = node->children[i+1];

        child->keys[child->n] = node->keys[i];

        if (!child->leaf)
            child->children[child->n + 1] = sib->children[0];

        node->keys[i] = sib->keys[0];

        for (int j = 1; j < sib->n; j++)
            sib->keys[j-1] = sib->keys[j];

        if (!sib->leaf)
            for (int j = 1; j <= sib->n; j++)
                sib->children[j-1] = sib->children[j];

        child->n++;
        sib->n--;
    }

    void fill(BNode* node, int i) {
        if (i != 0 && node->children[i-1]->n >= T)
            borrowFromPrev(node, i);
        else if (i != node->n && node->children[i+1]->n >= T)
            borrowFromNext(node, i);
        else {
            if (i != node->n) merge(node, i);
            else merge(node, i-1);
        }
    }

    void deleteHelper(BNode* node, int k) {
        int i = 0;
        while (i < node->n && node->keys[i] < k)
            i++;

        if (i < node->n && node->keys[i] == k) {
            if (node->leaf) {
                for (int j = i+1; j < node->n; j++)
                    node->keys[j-1] = node->keys[j];
                node->n--;
            } else {
                if (node->children[i]->n >= T) {
                    int pred = getPredecessor(node, i);
                    node->keys[i] = pred;
                    deleteHelper(node->children[i], pred);
                } else if (node->children[i+1]->n >= T) {
                    int succ = getSuccessor(node, i);
                    node->keys[i] = succ;
                    deleteHelper(node->children[i+1], succ);
                } else {
                    merge(node, i);
                    deleteHelper(node->children[i], k);
                }
            }
        } else {
            if (node->leaf) {
                cout << "Book not found.\n";
                return;
            }
            bool last = (i == node->n);
            if (node->children[i]->n < T)
                fill(node, i);
            if (last && i > node->n)
                deleteHelper(node->children[i-1], k);
            else
                deleteHelper(node->children[i], k);
        }
    }

public:
    BTree() {
        root = new BNode(true);
    }

    void insert(int k) {
        if (searchHelper(root, k)) {
            cout << "Book ID " << k << " already exists.\n";
            return;
        }
        if (root->n == 2*T - 1) {
            BNode* s = new BNode(false);
            s->children[0] = root;
            splitChild(s, 0);
            int i = (k > s->keys[0]) ? 1 : 0;
            insertNonFull(s->children[i], k);
            root = s;
        } else {
            insertNonFull(root, k);
        }
        cout << "Book ID " << k << " inserted.\n";
    }

    void deleteBook(int k) {
        if (!searchHelper(root, k)) {
            cout << "Book ID " << k << " not found.\n";
            return;
        }
        deleteHelper(root, k);
        if (root->n == 0 && !root->leaf) {
            BNode* old = root;
            root = root->children[0];
            delete old;
        }
        cout << "Book ID " << k << " deleted.\n";
    }

    void search(int k) {
        if (searchHelper(root, k))
            cout << "Book ID " << k << " found.\n";
        else
            cout << "Book ID " << k << " not found.\n";
    }

    void display() {
        cout << "Books in sorted order: ";
        traverseHelper(root);
        cout << endl;
    }
};

int main() {
    BTree library;
    int choice, id;

    do {
        cout << "\n====== Library Management ======\n";
        cout << "1. Add Book\n";
        cout << "2. Delete Book\n";
        cout << "3. Search Book\n";
        cout << "4. Display All\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                cout << "Enter Book ID: "; cin >> id;
                library.insert(id);
                break;
            case 2:
                cout << "Enter Book ID: "; cin >> id;
                library.deleteBook(id);
                break;
            case 3:
                cout << "Enter Book ID: "; cin >> id;
                library.search(id);
                break;
            case 4:
                library.display();
                break;
            case 0:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while(choice != 0);

    return 0;
}