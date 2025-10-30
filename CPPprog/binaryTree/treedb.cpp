#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include "tree.h"

using namespace std;

class TreeDB {
public:
    void execute(const string& fileName, const string& query);

private:
    unordered_map<string, Tree*> trees;

    void loadFromFile(const string& fileName);
    void saveToFile(const string& fileName);
};

void TreeDB::loadFromFile(const string& fileName) {
    ifstream in(fileName);
    if (!in.is_open()) {
        cout << "File \"" << fileName << "\" not found. It will be created on save.\n";
        return;
    }

    // читаем весь файл, ищем маркер "#STRUCT"
    std::string line;
    std::vector<std::string> lines;
    bool hasStruct = false;
    while (std::getline(in, line)) {
        if (line == "#STRUCT") { hasStruct = true; break; }
        lines.push_back(line);
    }

    // если нет структурного блока
    if (!hasStruct) {
        cout << "Warning: file \"" << fileName << "\" has no structural block. Use TBUILD to recreate the tree.\n";
        in.close();
        return;
    }

    // теперь читаем блок структур (name token... #END)
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::istringstream iss(line);
        std::string name;
        iss >> name;
        if (name.empty()) continue;
        std::vector<std::string> tokens;
        std::string tok;
        while (iss >> tok && tok != "#END") tokens.push_back(tok);
        Tree* t = new Tree();
        t->deserializeFromArray(tokens);
        // replace existing if any
        if (trees.find(name) != trees.end()) delete trees[name];
        trees[name] = t;
    }

    in.close();
}

void TreeDB::saveToFile(const string& fileName) {
    ofstream out(fileName);
    if (!out.is_open()) {
        cout << "Error: cannot open \"" << fileName << "\" for writing.\n";
        return;
    }

    // 1) визуальная часть
    for (auto& [name, tree] : trees) {
        out << "Tree name: " << name << "\n";
        out << "--------------------------------------------\n\n";
        tree->printTreeToStream(out);
        out << "\n\n";
    }

    // 2) структурная сериализация (отдельный блок внизу файла)
    out << "#STRUCT\n";
    // Записываем все деревья в формате:
    // name token1 token2 ... #END
    for (auto& [name, tree] : trees) {
        out << name << " ";
        auto arr = tree->serializeToArray();
        for (size_t i = 0; i < arr.size(); ++i) {
            out << arr[i];
            if (i + 1 < arr.size()) out << " ";
        }
        out << " #END\n";
    }

    out.close();
    cout << "Tree saved (visual + structural) to \"" << fileName << "\"\n";
}


void TreeDB::execute(const string& fileName, const string& query) {
    loadFromFile(fileName);

    istringstream iss(query);
    string command, treeName;
    iss >> command >> treeName;

    if (treeName.empty()) {
        cout << "incorrect\n";
        return;
    }

    try {
        if (command == "TBUILD") {
            Tree* t = new Tree();
            cout << "Interactive tree builder for \"" << treeName << "\"\n";
            t->fillInteractive();

            if (trees.find(treeName) != trees.end()) {
                delete trees[treeName];
            }
            trees[treeName] = t;

            saveToFile(fileName);

            cout << "\nInteractive tree \"" << treeName
                 << "\" built and saved visually to " << fileName << ".\n";
        }
        else if (command == "TADD") {
            int parent, left, right;
            if (!(iss >> parent >> left >> right)) { cout << "incorrect\n"; return; }
            if (trees.find(treeName) == trees.end()) {
                cout << "Tree " << treeName << " not found.\n";
                return;
            }
            if (trees[treeName]->addTwoLeaves(parent, left, right))
                saveToFile(fileName);
        }
        else if (command == "TSEARCH") {
            int val;
            if (!(iss >> val)) { cout << "incorrect\n"; return; }
            if (trees.find(treeName) == trees.end()) { cout << "Tree not found\n"; return; }
            trees[treeName]->find(val);
        }
        else if (command == "TLEVEL") {
            if (trees.find(treeName) == trees.end()) { cout << "Tree not found\n"; return; }
            trees[treeName]->printLevelOrder();
        }
        else if (command == "TPRE") {
            trees[treeName]->printPreorder();
        }
        else if (command == "TIN") {
            trees[treeName]->printInorder();
        }
        else if (command == "TPOST") {
            trees[treeName]->printPostorder();
        }
        else if (command == "TFULL") {
            if (trees[treeName]->isFullBinaryTree())
                cout << "The tree IS a full binary tree.\n";
            else
                cout << "The tree is NOT a full binary tree.\n";
        }
        else if (command == "TPRINT") {
            if (trees.find(treeName) == trees.end()) { cout << "Tree not found\n"; return; }
            ofstream out(fileName);
            out << "Tree name: " << treeName << "\n";
            out << "--------------------------------------------\n\n";
            trees[treeName]->printTreeToStream(out);
            out.close();
            cout << "Tree \"" << treeName << "\" printed to " << fileName << "\n";
        }
        else {
            cout << "incorrect\n";
        }
    }
    catch (...) {
        cout << "incorrect\n";
    }
}
