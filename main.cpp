#include <iostream>
#include <fstream>
using namespace std;

/* ================= GLOBAL ================= */
int GLOBAL_SPLITS = 0;

/* ================= NODE ================= */

class BTreeNode {
public:
    int* keys;
    int t;
    BTreeNode** children;
    int n;
    bool leaf;

    BTreeNode(int _t, bool _leaf) {
        t = _t;
        leaf = _leaf;
        keys = new int[2 * t - 1];
        children = new BTreeNode * [2 * t];
        n = 0;
    }

    bool search(int k) {
        int i = 0;
        while (i < n && k > keys[i]) i++;

        if (i < n && keys[i] == k) return true;
        if (leaf) return false;

        return children[i]->search(k);
    }

    void levelOrder(ofstream& out) {
        BTreeNode* q[2000];
        int f = 0, r = 0;

        q[r++] = this;
        int level = 0;

        while (f < r) {
            int size = r - f;
            out << "Level " << level++ << ": ";

            for (int i = 0; i < size; i++) {
                BTreeNode* node = q[f++];

                out << "[";
                for (int j = 0; j < node->n; j++)
                    out << node->keys[j] << " ";
                out << "] ";

                if (!node->leaf) {
                    for (int j = 0; j <= node->n; j++)
                        q[r++] = node->children[j];
                }
            }
            out << endl;
        }
    }

    void splitChild(int i, BTreeNode* y) {
        GLOBAL_SPLITS++;

        BTreeNode* z = new BTreeNode(y->t, y->leaf);
        z->n = t - 1;

        for (int j = 0; j < t - 1; j++)
            z->keys[j] = y->keys[j + t];

        if (!y->leaf) {
            for (int j = 0; j < t; j++)
                z->children[j] = y->children[j + t];
        }

        y->n = t - 1;

        for (int j = n; j >= i + 1; j--)
            children[j + 1] = children[j];

        children[i + 1] = z;

        for (int j = n - 1; j >= i; j--)
            keys[j + 1] = keys[j];

        keys[i] = y->keys[t - 1];
        n++;
    }

    void insertNonFull(int k) {
        int i = n - 1;

        if (leaf) {
            while (i >= 0 && keys[i] > k) {
                keys[i + 1] = keys[i];
                i--;
            }

            if (i >= 0 && keys[i] == k) return;

            keys[i + 1] = k;
            n++;
        }
        else {
            while (i >= 0 && keys[i] > k) i--;

            if (children[i + 1]->n == 2 * t - 1) {
                splitChild(i + 1, children[i + 1]);

                if (keys[i + 1] < k)
                    i++;
            }

            children[i + 1]->insertNonFull(k);
        }
    }

    /* DELETE HELPERS */
    int findKey(int k) {
        int idx = 0;
        while (idx < n && keys[idx] < k) idx++;
        return idx;
    }

    void remove(int k);
    void removeFromLeaf(int idx);
    void removeFromNonLeaf(int idx);
    int getPred(int idx);
    int getSucc(int idx);
    void fill(int idx);
    void borrowFromPrev(int idx);
    void borrowFromNext(int idx);
    void merge(int idx);
};

/* ================= DELETE ================= */

void BTreeNode::remove(int k) {
    int idx = findKey(k);

    if (idx < n && keys[idx] == k) {
        if (leaf)
            removeFromLeaf(idx);
        else
            removeFromNonLeaf(idx);
    }
    else {
        if (leaf) return;

        bool flag = (idx == n);

        if (children[idx]->n < t)
            fill(idx);

        if (flag && idx > n)
            children[idx - 1]->remove(k);
        else
            children[idx]->remove(k);
    }
}

void BTreeNode::removeFromLeaf(int idx) {
    for (int i = idx + 1; i < n; i++)
        keys[i - 1] = keys[i];
    n--;
}

void BTreeNode::removeFromNonLeaf(int idx) {
    int k = keys[idx];

    if (children[idx]->n >= t) {
        int pred = getPred(idx);
        keys[idx] = pred;
        children[idx]->remove(pred);
    }
    else if (children[idx + 1]->n >= t) {
        int succ = getSucc(idx);
        keys[idx] = succ;
        children[idx + 1]->remove(succ);
    }
    else {
        merge(idx);
        children[idx]->remove(k);
    }
}

int BTreeNode::getPred(int idx) {
    BTreeNode* cur = children[idx];
    while (!cur->leaf)
        cur = cur->children[cur->n];
    return cur->keys[cur->n - 1];
}

int BTreeNode::getSucc(int idx) {
    BTreeNode* cur = children[idx + 1];
    while (!cur->leaf)
        cur = cur->children[0];
    return cur->keys[0];
}

void BTreeNode::fill(int idx) {
    if (idx != 0 && children[idx - 1]->n >= t)
        borrowFromPrev(idx);
    else if (idx != n && children[idx + 1]->n >= t)
        borrowFromNext(idx);
    else {
        if (idx != n)
            merge(idx);
        else
            merge(idx - 1);
    }
}

void BTreeNode::borrowFromPrev(int idx) {
    BTreeNode* child = children[idx];
    BTreeNode* sib = children[idx - 1];

    for (int i = child->n - 1; i >= 0; i--)
        child->keys[i + 1] = child->keys[i];

    child->keys[0] = keys[idx - 1];

    if (!child->leaf) {
        for (int i = child->n; i >= 0; i--)
            child->children[i + 1] = child->children[i];
        child->children[0] = sib->children[sib->n];
    }

    keys[idx - 1] = sib->keys[sib->n - 1];

    child->n++;
    sib->n--;
}

void BTreeNode::borrowFromNext(int idx) {
    BTreeNode* child = children[idx];
    BTreeNode* sib = children[idx + 1];

    child->keys[child->n] = keys[idx];

    if (!child->leaf)
        child->children[child->n + 1] = sib->children[0];

    keys[idx] = sib->keys[0];

    for (int i = 1; i < sib->n; i++)
        sib->keys[i - 1] = sib->keys[i];

    if (!sib->leaf) {
        for (int i = 1; i <= sib->n; i++)
            sib->children[i - 1] = sib->children[i];
    }

    child->n++;
    sib->n--;
}

void BTreeNode::merge(int idx) {
    BTreeNode* child = children[idx];
    BTreeNode* sib = children[idx + 1];

    child->keys[t - 1] = keys[idx];

    for (int i = 0; i < sib->n; i++)
        child->keys[i + t] = sib->keys[i];

    if (!child->leaf) {
        for (int i = 0; i <= sib->n; i++)
            child->children[i + t] = sib->children[i];
    }

    for (int i = idx + 1; i < n; i++)
        keys[i - 1] = keys[i];

    for (int i = idx + 2; i <= n; i++)
        children[i - 1] = children[i];

    child->n += sib->n + 1;
    n--;

    delete sib;
}

/* ================= TREE ================= */

class BTree {
public:
    BTreeNode* root;
    int t;

    BTree(int _t) {
        root = NULL;
        t = _t;
    }

    bool search(int k) {
        return root && root->search(k);
    }

    void insert(int k) {
        if (search(k)) return;

        if (!root) {
            root = new BTreeNode(t, true);
            root->keys[0] = k;
            root->n = 1;
            return;
        }

        if (root->n == 2 * t - 1) {
            BTreeNode* s = new BTreeNode(t, false);
            s->children[0] = root;

            s->splitChild(0, root);

            int i = (s->keys[0] < k) ? 1 : 0;
            s->children[i]->insertNonFull(k);

            root = s;
        }
        else {
            root->insertNonFull(k);
        }
    }

    void remove(int k) {
        if (root) root->remove(k);
    }

    void levelOrder(ofstream& out) {
        if (root) root->levelOrder(out);
    }

    /* SAVE */
    void save(ofstream& out, BTreeNode* node) {
        if (!node) {
            out << "# ";
            return;
        }

        out << node->n << " " << node->leaf << " ";

        for (int i = 0; i < node->n; i++)
            out << node->keys[i] << " ";

        out << "# ";

        if (!node->leaf) {
            for (int i = 0; i <= node->n; i++)
                save(out, node->children[i]);
        }
    }

    /* RESTORE (NO sscanf, NO stoi) */
    BTreeNode* load(ifstream& in) {
        if (!in) return NULL;

        char c;
        in >> c;

        if (!in) return NULL;

        if (c == '#')
            return NULL;

        in.putback(c);

        int n;
        in >> n;

        bool leaf;
        in >> leaf;

        BTreeNode* node = new BTreeNode(t, leaf);
        node->n = n;

        for (int i = 0; i < n; i++)
            in >> node->keys[i];

        in >> c; // read '#'

        if (!leaf) {
            for (int i = 0; i <= n; i++)
                node->children[i] = load(in);
        }

        return node;
    }

    void rebuildReverse(int arr[], int n) {
        root = NULL;
        GLOBAL_SPLITS = 0;

        for (int i = n - 1; i >= 0; i--)
            insert(arr[i]);
    }
};

/* ================= MAIN ================= */

int main() {
    BTree tree(2);

    ifstream in("input.txt");
    ofstream out("output.txt");
    ofstream log("log.txt");

    char op;
    int x;

    int inserted[1000];
    int cnt = 0;

    while (in >> op >> x) {

        out << "=== After Operation ===\n";

        if (op == 'I') {
            tree.insert(x);
            inserted[cnt++] = x;
            out << "Insert " << x << endl;
        }
        else if (op == 'S') {
            out << "Search " << x << ": "
                << (tree.search(x) ? "Found" : "Not Found") << endl;
        }
        else if (op == 'D') {
            tree.remove(x);
            out << "Delete " << x << endl;
        }

        tree.levelOrder(out);
        out << "-------------------\n";

        log << "After " << op << " " << x << endl;
        tree.levelOrder(log);
        log << "Splits: " << GLOBAL_SPLITS << endl;
        log << "-------------------\n";
    }

    out << "\nTotal splits = " << GLOBAL_SPLITS << endl;

    out << "\n=== Reverse Reconstruction ===\n";
    tree.rebuildReverse(inserted, cnt);
    tree.levelOrder(out);

    ofstream snap("snapshot.dat");
    tree.save(snap, tree.root);
    snap.close();

    ifstream snapIn("snapshot.dat");
    tree.root = tree.load(snapIn);

    out << "\n=== Restored Tree ===\n";
    tree.levelOrder(out);

    return 0;
}