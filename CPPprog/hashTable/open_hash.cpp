#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <windows.h>

using namespace std;

class OpenHashTable {
private:
    int capacity;
    int size;
    vector<string> table;

    int hashFunction(const string& key) const {
        unsigned long hash = 0;
        for (char c : key)
            hash = (hash * 31 + c) % capacity;
        return hash % capacity;
    }

public:
    OpenHashTable(int cap = 10) : capacity(cap), size(0) {
        table.resize(capacity, "");
    }

    void insert(const string& key) {
        int index = hashFunction(key);
        int start = index;

        do {
            if (table[index] == "" || table[index] == "DELETED") {
                table[index] = key;
                size++;
                saveToFile();
                return;
            }
            if (table[index] == key) {
                cout << "Элемент уже существует.\n";
                return;
            }
            index = (index + 1) % capacity;
        } while (index != start);

        cout << "Таблица переполнена.\n";
    }

    bool search(const string& key) const {
        int index = hashFunction(key);
        int start = index;

        do {
            if (table[index] == "") return false;
            if (table[index] == key) return true;
            index = (index + 1) % capacity;
        } while (index != start);
        return false;
    }

    void remove(const string& key) {
        int index = hashFunction(key);
        int start = index;

        do {
            if (table[index] == "") {
                cout << "Элемент не найден.\n";
                return;
            }
            if (table[index] == key) {
                table[index] = "DELETED";
                size--;
                saveToFile();
                return;
            }
            index = (index + 1) % capacity;
        } while (index != start);

        cout << "Элемент не найден.\n";
    }

    double loadFactor() const {
        return static_cast<double>(size) / capacity;
    }

    void saveToFile() const {
        ofstream file("openhash.txt", ios::trunc);
        if (!file.is_open()) {
            cerr << "Ошибка при записи файла openhash.txt\n";
            return;
        }
        for (int i = 0; i < capacity; ++i)
            file << i << ": " << (table[i] == "" ? "EMPTY" : table[i]) << "\n";
        file.close();
    }

    void print() const {
        cout << "OPEN ADDRESSING TABLE:\n";
        for (int i = 0; i < capacity; ++i)
            cout << i << ": " << (table[i] == "" ? "EMPTY" : table[i]) << "\n";
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    OpenHashTable table(10);

    table.insert("apple");
    table.insert("banana");
    table.insert("cherry");
    table.insert("melon");
    table.insert("pear");
    table.insert("orange");

    table.print();

    cout << "\nLoad Factor: " << table.loadFactor() << endl;
    cout << "Поиск 'melon': " << (table.search("melon") ? "найден" : "не найден") << endl;

    table.remove("banana");
    cout << "\nПосле удаления 'banana':\n";
    table.print();

    return 0;
}
