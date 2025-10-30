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

    int hashFunction(const string& key, int mod) const {
        unsigned long hash = 0;
        for (char c : key)
            hash = (hash * 31 + c) % mod;
        return hash % mod;
    }

    // ==================== Увеличение таблицы ====================
    void resize() {
        int oldCapacity = capacity;
        capacity *= 2;
        vector<string> newTable(capacity, "");

        // Перехешируем все элементы
        for (int i = 0; i < oldCapacity; ++i) {
            if (table[i] != "" && table[i] != "DELETED") {
                string key = table[i];
                int index = hashFunction(key, capacity);
                while (newTable[index] != "") {
                    index = (index + 1) % capacity;
                }
                newTable[index] = key;
            }
        }

        table = move(newTable);
        cout << "\nТаблица увеличена до " << capacity << " ячеек (resize выполнен)\n";
        saveToFile();
    }

public:
    OpenHashTable(int cap = 10) : capacity(cap), size(0) {
        table.resize(capacity, "");
    }

    void insert(const string& key) {
        // Проверяем заполненность перед вставкой
        if (loadFactor() > 0.9)
            resize();

        int index = hashFunction(key, capacity);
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
        int index = hashFunction(key, capacity);
        int start = index;

        do {
            if (table[index] == "")
                return false;
            if (table[index] == key)
                return true;
            index = (index + 1) % capacity;
        } while (index != start);
        return false;
    }

    void remove(const string& key) {
        int index = hashFunction(key, capacity);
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
        ofstream file("openRestructure.txt", ios::trunc);
        if (!file.is_open()) {
            cerr << "Ошибка при записи файла openRestructure.txt\n";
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

// ==================== ТЕСТ ====================
int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    OpenHashTable table(10);

    // вставляем элементы, чтобы вызвать resize
    table.insert("apple");
    table.insert("banana");
    table.insert("cherry");
    table.insert("melon");
    table.insert("pear");
    table.insert("orange");
    table.insert("grape");
    table.insert("kiwi");
    table.insert("mango");
    table.insert("lime");
    table.insert("lemon"); // вызовет resize

    table.print();

    cout << "\nLoad Factor: " << table.loadFactor() << endl;

    return 0;
}
