#ifndef AVL_H
#define AVL_H

#include <string>
#include <vector>
#include <sstream>
#include <iomanip>

// Lightweight cargo item used for timing comparisons
struct CargoItem {
    float key;
    std::string name;
    std::string type;
};

// Node for AVL tree
struct AVLNode {
    float key;
    std::string name;
    std::string type;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(float k, const std::string& n, const std::string& t)
        : key(k), name(n), type(t), left(nullptr), right(nullptr), height(1) {}

    std::string toString() const {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(1);
        oss << "[" << name << " | " << type << " | " << key << " kg]";
        return oss.str();
    }
};

class AVLTree {
private:
    AVLNode* root;
    int insertCount;
    int rotationCount;
    int searchSteps;

    // Core operations (defined in Avl.cpp)
    AVLNode* rotateRight(AVLNode* y);
    AVLNode* rotateLeft(AVLNode* x);
    AVLNode* rebalance(AVLNode* n);
    AVLNode* insertNode(AVLNode* node, float key, const std::string& name, const std::string& type);
    AVLNode* searchNode(AVLNode* node, float key);
    AVLNode* findMin(AVLNode* node) const;
    AVLNode* deleteNode(AVLNode* node, float key);
    void inorder(AVLNode* node, int& rank) const;
    void destroy(AVLNode* node);

    // Helpers
    int height(AVLNode* n) const;
    void updateHeight(AVLNode* n);
    int balanceFactor(AVLNode* n) const;
    bool isBalanced(AVLNode* node) const;

public:
    AVLTree();
    ~AVLTree();

    void insert(float key, const std::string& name, const std::string& type);
    void remove(float key);
    AVLNode* search(float key);
    void printInorder() const;
    void printStats() const;

    // Small accessors used by tests in main.cpp
    int getHeight() const { return height(root); }
    bool getBalanced() const { return isBalanced(root); }
};

void measureAVLMemory();
void runAVLTests();
int linearSearch(const std::vector<CargoItem>& arr, float key);

#endif // AVL_H
