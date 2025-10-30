#include <iostream>
#include <vector>
#include <list>
#include <fstream>
#include <string>
#include <windows.h>

using namespace std;

class ChainHashTable {
private:
    int capacity;
    int size;
    vector<list<string>> table;

    int hashFunction(const string& key) const {
        unsigned long hash = 0;
        for (char c : key)
            hash = (hash * 31 + c) % capacity;
        return hash % capacity;
    }

public:
    ChainHashTable(int cap = 10) : capacity(cap), size(0) {
        table.resize(capacity);
    }

    void insert(const string& key) {
        int index = hashFunction(key);

        for (const auto& k : table[index]) {
            if (k == key) {
                cout << "Элемент уже существует.\n";
                return;
            }
        }

        table[index].push_back(key);
        size++;
        saveToFile();
    }

    bool search(const string& key) const {
        int index = hashFunction(key);
        for (const auto& k : table[index])
            if (k == key)
                return true;
        return false;
    }

    void remove(const string& key) {
        int index = hashFunction(key);
        auto& chain = table[index];

        for (auto it = chain.begin(); it != chain.end(); ++it) {
            if (*it == key) {
                chain.erase(it);
                size--;
                saveToFile();
                return;
            }
        }
        cout << "Элемент не найден.\n";
    }

    double loadFactor() const {
        return static_cast<double>(size) / capacity;
    }

    void saveToFile() const {
        ofstream file("chainhash.txt", ios::trunc);
        if (!file.is_open()) {
            cerr << "Ошибка при записи файла chainhash.txt\n";
            return;
        }
        for (int i = 0; i < capacity; ++i) {
            file << i << ": ";
            for (const auto& k : table[i])
                file << k << " -> ";
            file << "NULL\n";
        }
        file.close();
    }

    void print() const {
        cout << "CHAINING TABLE:\n";
        for (int i = 0; i < capacity; ++i) {
            cout << i << ": ";
            for (const auto& k : table[i])
                cout << k << " -> ";
            cout << "NULL\n";
        }
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    ChainHashTable table(10);

    table.insert("apple");
    table.insert("banana");
    table.insert("cherry");
    table.insert("melon");
    table.insert("pear");
    table.insert("orange");

    table.print();

    cout << "\nLoad Factor: " << table.loadFactor() << endl;
    cout << "Поиск 'cherry': " << (table.search("cherry") ? "найден" : "не найден") << endl;

    table.remove("banana");
    cout << "\nПосле удаления 'banana':\n";
    table.print();

    return 0;
}
