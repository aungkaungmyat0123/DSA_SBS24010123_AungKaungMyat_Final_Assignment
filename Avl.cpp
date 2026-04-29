#include "Avl.h"
#include <iostream>
#include <iomanip>

using namespace std;

AVLTree::AVLTree() : root(nullptr), insertCount(0), rotationCount(0), searchSteps(0) {}
AVLTree::~AVLTree() { destroy(root); }

int AVLTree::height(AVLNode* n) const { return n ? n->height : 0; }
void AVLTree::updateHeight(AVLNode* n) { if (n) n->height = 1 + std::max(height(n->left), height(n->right)); }
int AVLTree::balanceFactor(AVLNode* n) const { return n ? height(n->left) - height(n->right) : 0; }

// ── Rotations ─────────────────────────────────────────────────
AVLNode* AVLTree::rotateRight(AVLNode* y) {
    AVLNode* x  = y->left;
    AVLNode* T2 = x ? x->right : nullptr;
    x->right = y;
    y->left  = T2;
    updateHeight(y);
    updateHeight(x);
    rotationCount++;
    cout << "    [ROT-R] key=" << fixed << setprecision(1) << y->key
         << " → new root=" << (x ? x->key : 0) << "\n";
    return x;
}

AVLNode* AVLTree::rotateLeft(AVLNode* x) {
    AVLNode* y  = x->right;
    AVLNode* T2 = y ? y->left : nullptr;
    y->left  = x;
    x->right = T2;
    updateHeight(x);
    updateHeight(y);
    rotationCount++;
    cout << "    [ROT-L] key=" << fixed << setprecision(1) << x->key
         << " → new root=" << (y ? y->key : 0) << "\n";
    return y;
}

// ── Rebalance ─────────────────────────────────────────────────
AVLNode* AVLTree::rebalance(AVLNode* n) {
    if (!n) return n;
    updateHeight(n);
    int bf = balanceFactor(n);

    if (bf > 1 && balanceFactor(n->left) >= 0) {
        cout << "    [LL] at key=" << fixed << setprecision(1) << n->key << "\n";
        return rotateRight(n);
    }
    if (bf > 1 && balanceFactor(n->left) < 0) {
        cout << "    [LR] at key=" << fixed << setprecision(1) << n->key << "\n";
        n->left = rotateLeft(n->left);
        return rotateRight(n);
    }
    if (bf < -1 && balanceFactor(n->right) <= 0) {
        cout << "    [RR] at key=" << fixed << setprecision(1) << n->key << "\n";
        return rotateLeft(n);
    }
    if (bf < -1 && balanceFactor(n->right) > 0) {
        cout << "    [RL] at key=" << fixed << setprecision(1) << n->key << "\n";
        n->right = rotateRight(n->right);
        return rotateLeft(n);
    }
    return n;
}

// ── Insert ────────────────────────────────────────────────────
AVLNode* AVLTree::insertNode(AVLNode* node, float key, const string& name, const string& type) {
    if (!node) return new AVLNode(key, name, type);

    if (key < node->key)
        node->left  = insertNode(node->left,  key, name, type);
    else if (key > node->key)
        node->right = insertNode(node->right, key, name, type);
    else {
        // duplicate: update
        node->name = name;
        node->type = type;
        return node;
    }
    return rebalance(node);
}

void AVLTree::insert(float key, const string& name, const string& type) {
    if (name.empty()) throw invalid_argument("Name must not be empty.");
    if (key <= 0)     throw invalid_argument("Key must be greater than 0.");

    cout << "  INSERT " << fixed << setprecision(1) << key
         << " kg [" << name << " | " << type << "]\n";
    root = insertNode(root, key, name, type);
    insertCount++;
    cout << "    Height: " << height(root)
         << " | Balanced: " << (isBalanced(root) ? "YES" : "NO") << "\n";
}

// ── Search ───────────────────────────────────────────────────
AVLNode* AVLTree::searchNode(AVLNode* node, float key) {
    if (!node) return nullptr;
    searchSteps++;
    if (key == node->key) return node;
    return key < node->key ? searchNode(node->left, key) : searchNode(node->right, key);
}

AVLNode* AVLTree::search(float key) {
    searchSteps = 0;
    AVLNode* result = searchNode(root, key);
    cout << "  SEARCH " << fixed << setprecision(1) << key << " kg → "
         << (result ? string("FOUND: ") + result->toString() : string("NOT FOUND"))
         << "  (" << searchSteps << " steps)\n";
    return result;
}

// ── Delete ────────────────────────────────────────────────────
AVLNode* AVLTree::findMin(AVLNode* node) const {
    return node->left ? findMin(node->left) : node;
}

AVLNode* AVLTree::deleteNode(AVLNode* node, float key) {
    if (!node) return nullptr;

    if (key < node->key)
        node->left  = deleteNode(node->left,  key);
    else if (key > node->key)
        node->right = deleteNode(node->right, key);
    else {
        if (!node->left || !node->right) {
            AVLNode* child = node->left ? node->left : node->right;
            delete node;
            return child;
        }
        AVLNode* successor = findMin(node->right);
        node->key  = successor->key;
        node->name = successor->name;
        node->type = successor->type;
        node->right = deleteNode(node->right, successor->key);
    }
    return rebalance(node);
}

void AVLTree::remove(float key) {
    cout << "  DELETE " << fixed << setprecision(1) << key << " kg\n";
    root = deleteNode(root, key);
    cout << "    Height: " << height(root)
         << " | Balanced: " << (isBalanced(root) ? "YES" : "NO") << "\n";
}

// ── Traversal & Utils ─────────────────────────────────────────
void AVLTree::inorder(AVLNode* node, int& rank) const {
    if (!node) return;
    inorder(node->left, rank);
    cout << "    " << setw(2) << rank++ << ". " << node->toString()
         << "  (BF=" << balanceFactor(node) << ")\n";
    inorder(node->right, rank);
}

void AVLTree::printInorder() const {
    cout << "  Inventory (sorted by weight):\n";
    int rank = 1;
    inorder(root, rank);
}

void AVLTree::printStats() const {
    cout << "  Stats: inserted=" << insertCount
         << "  rotations=" << rotationCount
         << "  height=" << height(root)
         << "  balanced=" << (isBalanced(root) ? "YES" : "NO") << "\n";
}

bool AVLTree::isBalanced(AVLNode* node) const {
    if (!node) return true;
    int bf = balanceFactor(node);
    if (bf < -1 || bf > 1) return false;
    return isBalanced(node->left) && isBalanced(node->right);
}

void AVLTree::destroy(AVLNode* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

// ── Linear Search ─────────────────────────────────────────────
int linearSearch(const vector<CargoItem>& arr, float key) {
    int steps = 0;
    for (const auto& item : arr) {
        steps++;
        if (item.key == key) return steps;
    }
    return steps;
}

// ── Memory Measurement ────────────────────────────────────────
void measureAVLMemory() {
    size_t nodeSize = sizeof(AVLNode);
    size_t totalBytes = nodeSize * 1000;
    int approxKB = static_cast<int>(totalBytes / 1024.0);
    const size_t flatBytes = 72000;
    int flatKB = static_cast<int>(flatBytes / 1024.0);

    cout << "AVLNode size     : " << nodeSize << " bytes\n";
    cout << "For 1000 items   : ~" << approxKB << " KB\n";
    cout << "vs flat array    : " << flatBytes << " bytes (~" << flatKB << " KB)\n";
    cout << "AVL overhead     : pointer + height fields per node\n\n";
}

// ── AVL Unit Tests ────────────────────────────────────────────
void runAVLTests() {
    cout << "\n-- AVL Unit Tests --\n";
    int passed = 0, total = 0;
    auto expect = [&](bool cond, const std::string& msg) {
        total++;
        if (cond) {
            passed++;
            std::cout << "  [PASS] " << msg << "\n";
        } else {
            std::cout << "  [FAIL] " << msg << "\n";
        }
    };

    AVLTree t;
    // Insert nodes to build a balanced-ish tree
    t.insert(50.0f, "Item50", "TypeA");
    t.insert(20.0f, "Item20", "TypeB");
    t.insert(70.0f, "Item70", "TypeC");
    t.insert(10.0f, "Item10", "TypeD");
    t.insert(30.0f, "Item30", "TypeE");
    t.insert(60.0f, "Item60", "TypeF");
    t.insert(80.0f, "Item80", "TypeG");

    // Tests
    expect(t.search(30.0f) != nullptr, "search(30) found");
    expect(t.search(999.0f) == nullptr, "search(999) not found");

    t.remove(20.0f);
    expect(t.search(20.0f) == nullptr, "remove(20) removed");

    expect(t.getBalanced(), "tree is balanced after operations");
    expect(t.getHeight() >= 1, "height >= 1");

    std::cout << "  Results: " << passed << " passed, " << (total - passed) << " failed\n";
}
