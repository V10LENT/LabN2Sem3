#pragma once
#ifndef TREE_H
#define TREE_H

#include <iostream>
#include <queue>
#include <string>
#include <limits>
#include <cctype>
#include <fstream>
#include <vector>
#include <cmath>
#include <iomanip>

class Tree {
private:
    struct Node {
        int data;
        Node* left;
        Node* right;
        Node(int v);
    };

    Node* root;
    int maxHeight;

    // helpers
    static void clearCin();
    void deleteRecursive(Node* node);
    int getHeight(Node* node) const;
    Node* findRecursive(Node* node, int value, Node* parent) const;
    Node* findNode(Node* node, int value) const;
    void printRecursiveToFile(Node* node, int level, std::ofstream& out) const;

    // traversal helpers
    void preorderRec(Node* node) const;
    void inorderRec(Node* node) const;
    void postorderRec(Node* node) const;

    bool checkFull(Node* node) const;


public:
    Tree();
    ~Tree();

    // building / IO
    void fillInteractive();
    void printTreeToFile(const std::string& outFilename = "FBT.txt") const;
    void find(int value) const;

    // modification & check
    bool addTwoLeaves(int parentValue, int leftValue, int rightValue);
    bool isFullBinaryTree() const;
    
    // new: print to generic ostream
    void printTreeToStream(std::ostream& out) const;

    // traversals
    void printLevelOrder() const;
    void printPreorder() const;
    void printInorder() const;
    void printPostorder() const;

    // serialization for file storage (level-order tokens, "null" placeholders)
    std::vector<std::string> serializeToArray() const;
    void deserializeFromArray(const std::vector<std::string>& arr);

    // data-file helpers (save/load a single tree to/from a token line)
    bool saveDataFile(const std::string& filename) const;
    bool loadDataFile(const std::string& filename);
};

#endif // TREE_H
