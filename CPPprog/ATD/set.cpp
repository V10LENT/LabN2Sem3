#include "set.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

void MySet::insert(int value) {
    // если элемент уже есть, не добавляем и предупреждаем
    if (data.find(value) != data.end()) {
        cout << "Элемент " << value << " уже существует во множестве. Добавление пропущено.\n";
        return;
    }
    data.insert(value);
    cout << "Элемент " << value << " успешно добавлен.\n";
}

void MySet::remove(int value) {
    // если элемента нет, не удаляем и предупреждаем
    if (data.find(value) == data.end()) {
        cout << "Элемент " << value << " отсутствует во множестве. Удаление пропущено.\n";
        return;
    }
    data.erase(value);
    cout << "Элемент " << value << " успешно удалён.\n";
}

bool MySet::contains(int value) const {
    return data.find(value) != data.end();
}

void MySet::loadFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Ошибка: не удалось открыть файл " << filename << endl;
        return;
    }

    int x;
    while (file >> x) {
        data.insert(x);
    }

    file.close();
}

void MySet::saveToFile(const string& filename) const {
    ofstream file(filename, ios::trunc); // перезаписываем файл
    if (!file.is_open()) {
        cerr << "Ошибка: не удалось открыть файл для записи " << filename << endl;
        return;
    }

    // Стабилизируем порядок (иначе может "переворачиваться" из-за rehash)
    vector<int> elems(data.begin(), data.end());
    sort(elems.begin(), elems.end());

    for (int x : elems)
        file << x << "\n";

    file.close();
}

vector<int> MySet::getElements() const {
    vector<int> elems;
    elems.reserve(data.size());
    for (int x : data)
        elems.push_back(x);
    return elems;
}
