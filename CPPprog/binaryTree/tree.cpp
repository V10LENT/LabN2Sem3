#include "tree.h"

using namespace std;

// ---------------- Node ----------------
Tree::Node::Node(int v) : data(v), left(nullptr), right(nullptr) {}

// ---------------- Tree ----------------
Tree::Tree() : root(nullptr), maxHeight(0) {}
Tree::~Tree() { deleteRecursive(root); }

void Tree::clearCin() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void Tree::deleteRecursive(Node* node) {
    if (!node) return;
    deleteRecursive(node->left);
    deleteRecursive(node->right);
    delete node;
}

int Tree::getHeight(Node* node) const {
    if (!node) return 0;
    return 1 + std::max(getHeight(node->left), getHeight(node->right));
}

// ---------------- interactive build ----------------
void Tree::fillInteractive() {
    int h;
    std::cout << "Enter max height (>=1): ";
    while (!(std::cin >> h) || h < 1) {
        std::cout << "Invalid number. Enter max height (>=1): ";
        clearCin();
    }
    maxHeight = h;

    int rootVal;
    std::cout << "Enter root value (integer): ";
    while (!(std::cin >> rootVal)) {
        std::cout << "Invalid integer. Enter root value: ";
        clearCin();
    }

    // free previous tree if any
    deleteRecursive(root);
    root = new Node(rootVal);

    std::queue<Node*> q;
    q.push(root);

    int currentLevel = 1;
    while (!q.empty() && currentLevel < maxHeight) {
        int nodesAtLevel = (int)q.size();
        for (int i = 0; i < nodesAtLevel; ++i) {
            Node* cur = q.front();
            q.pop();

            std::string answer;
            while (true) {
                std::cout << "Will node [" << cur->data << "] have two children? (y/n): ";
                if (!(std::cin >> answer)) { clearCin(); continue; }
                char c = std::tolower(static_cast<unsigned char>(answer[0]));

                if (c == 'y') {
                    int lv, rv;
                    while (true) {
                        std::cout << "  Left child value (must be < " << cur->data << "): ";
                        while (!(std::cin >> lv)) { std::cout << "  Invalid. Enter integer: "; clearCin(); }

                        std::cout << "  Right child value (must be > " << cur->data << "): ";
                        while (!(std::cin >> rv)) { std::cout << "  Invalid. Enter integer: "; clearCin(); }

                        if (lv < cur->data && rv > cur->data) break;
                        std::cout << "Error: left must be < parent, right must be > parent.\nTry again.\n";
                    }

                    cur->left = new Node(lv);
                    cur->right = new Node(rv);
                    q.push(cur->left);
                    q.push(cur->right);
                    break;
                } 
                else if (c == 'n') break;
                else std::cout << "Please answer with 'y' or 'n'.\n";
            }
        }
        ++currentLevel;
    }
}

// ---------------- print to ostream (visual top-down neat) ----------------
void Tree::printTreeToStream(std::ostream& out) const {
    if (!root) {
        out << "(empty tree)\n";
        return;
    }

    int h = getHeight(root);
    queue<Node*> q;
    q.push(root);

    out << "FULL BINARY TREE (top-down view)\n\n";

    const int slotWidth = 3; // chars per slot (approx for numbers up to 3 digits)
    for (int level = 1; level <= h; ++level) {
        int nodesAtLevel = (int)q.size();
        int betweenSlots = (1 << (h - level + 1)) - 1;
        int leadSlots = (1 << (h - level)) - 1;//k

        out << string(max(0, leadSlots * slotWidth), ' ');

        for (int i = 0; i < nodesAtLevel; ++i) {
            Node* cur = q.front(); q.pop();
            if (cur) {
                if (cur->data < 0) out << setw(3) << cur->data;
                else if (cur->data < 10) out << ' ' << cur->data << ' ';
                else if (cur->data < 100) out << ' ' << cur->data;
                else out << cur->data;
                q.push(cur->left);
                q.push(cur->right);
            } else {
                out << "   ";
                q.push(nullptr);
                q.push(nullptr);
            }
            out << string(max(0, betweenSlots * slotWidth), ' ');
        }
        out << "\n";

        // stop early if all remaining are null
        bool allNull = true;
        queue<Node*> tmp = q;
        while (!tmp.empty()) {
            if (tmp.front() != nullptr) { allNull = false; break; }
            tmp.pop();
        }
        if (allNull) break;
    }
}

void Tree::printTreeToFile(const std::string& outFilename) const {
    ofstream out(outFilename);
    if (!out.is_open()) {
        cerr << "Error creating " << outFilename << "\n";
        return;
    }
    printTreeToStream(out);
    out.close();
}

// ---------------- search (prints info) ----------------
// ---------------- search (prints info) ----------------
Tree::Node* Tree::findRecursive(Node* node, int value, Node* parent) const {
    if (!node) return nullptr;

    if (node->data == value) {
        std::cout << "\nFound node: " << node->data << "\n";

        if (parent)
            std::cout << "Parent: " << parent->data << "\n";
        else
            std::cout << "This is the root node.\n";

        // 🔹 Показываем потомков, независимо от способа поиска
        if (node->left)
            std::cout << "Left child: " << node->left->data << "\n";
        else
            std::cout << "Left child: (none)\n";

        if (node->right)
            std::cout << "Right child: " << node->right->data << "\n";
        else
            std::cout << "Right child: (none)\n";

        return node;
    }

    if (value < node->data && node->left)
        return findRecursive(node->left, value, node);
    else if (value > node->data && node->right)
        return findRecursive(node->right, value, node);
    else {
        Node* leftResult = findRecursive(node->left, value, node);
        if (leftResult) return leftResult;
        return findRecursive(node->right, value, node);
    }
}

void Tree::find(int value) const {
    if (!root) {
        std::cout << "Tree is empty.\n";
        return;
    }

    Node* found = findRecursive(root, value, nullptr);
    if (!found)
        std::cout << "\nValue " << value << " not found in tree.\n";
}


Tree::Node* Tree::findNode(Node* node, int value) const {
    if (!node) return nullptr;
    if (node->data == value) return node;
    Node* leftResult = findNode(node->left, value);
    if (leftResult) return leftResult;
    return findNode(node->right, value);
}

bool Tree::addTwoLeaves(int parentValue, int leftValue, int rightValue) {
    Node* parent = findNode(root, parentValue);
    if (!parent) {
        cout << "Node with value " << parentValue << " not found.\n";
        return false;
    }
    if (parent->left || parent->right) {
        cout << "Node " << parentValue << " already has children.\n";
        return false;
    }

    // Проверка BST свойства
    if (!(leftValue < parentValue && rightValue > parentValue)) {
        cout << "Error: left must be < parent, right must be > parent (" 
             << leftValue << " < " << parentValue << " < " << rightValue << " required).\n";
        return false;
    }

    parent->left = new Node(leftValue);
    parent->right = new Node(rightValue);

    cout << "Added leaves " << leftValue << " and " << rightValue
         << " to node " << parentValue << " maintaining BST property.\n";
    return true;
}

// ---------------- traversals (console) ----------------
void Tree::printLevelOrder() const {
    if (!root) { cout << "(empty tree)\n"; return; }
    queue<Node*> q; q.push(root);
    cout << "Level-order (BFS): ";
    while (!q.empty()) {
        Node* cur = q.front(); q.pop();
        if (!cur) continue;
        cout << cur->data << ' ';
        if (cur->left) q.push(cur->left);
        if (cur->right) q.push(cur->right);
    }
    cout << '\n';
}

void Tree::preorderRec(Node* node) const { 
    if (!node) return; 
    cout << node->data << ' '; 
    preorderRec(node->left); 
    preorderRec(node->right); 
}
void Tree::printPreorder() const { 
    cout << "Preorder (DFS root-left-right): "; 
    preorderRec(root); cout << '\n'; 
}

void Tree::inorderRec(Node* node) const { 
    if (!node) return; 
    inorderRec(node->left); 
    cout << node->data << ' '; 
    inorderRec(node->right); 
}

void Tree::printInorder() const { 
    cout << "Inorder (DFS left-root-right): "; 
    inorderRec(root); 
    cout << '\n'; 
}

void Tree::postorderRec(Node* node) const { 
    if (!node) return; 
    postorderRec(node->left); 
    postorderRec(node->right); 
    cout << node->data << ' '; 
}

void Tree::printPostorder() const { 
    cout << "Postorder (DFS left-right-root): "; 
    postorderRec(root); 
    cout << '\n'; 
}

// ---------------- full check ----------------
bool Tree::checkFull(Node* node) const {
    if (!node) return true;
    if (!node->left && !node->right) return true;
    if (node->left && node->right) return checkFull(node->left) && checkFull(node->right);
    return false;
}

bool Tree::isFullBinaryTree() const { return checkFull(root); }

// ---------------- serialization ----------------
vector<string> Tree::serializeToArray() const {
    vector<string> arr;
    if (!root) return arr;
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        Node* cur = q.front(); q.pop();
        if (cur) {
            arr.push_back(to_string(cur->data));
            q.push(cur->left);
            q.push(cur->right);
        } else {
            arr.push_back("null");
        }
    }
    while (!arr.empty() && arr.back() == "null") arr.pop_back();
    return arr;
}

void Tree::deserializeFromArray(const vector<string>& arr) {
    deleteRecursive(root);
    root = nullptr;
    if (arr.empty()) return;

    vector<Node*> nodes(arr.size(), nullptr);
    for (size_t i = 0; i < arr.size(); ++i) {
        if (arr[i] != "null") {
            int val = stoi(arr[i]);//str->int
            nodes[i] = new Node(val);
        }
    }
    for (size_t i = 0; i < arr.size(); ++i) {
        if (!nodes[i]) continue;
        size_t l = 2 * i + 1;
        size_t r = 2 * i + 2;
        if (l < arr.size()) nodes[i]->left = nodes[l];
        if (r < arr.size()) nodes[i]->right = nodes[r];
    }
    root = nodes[0];
}