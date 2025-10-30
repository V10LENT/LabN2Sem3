#include "array.h"

Array::Array(string name, int capacity) {
    this->name = name;
    this->capacity = capacity;
    this->size = 0;
    this->data = new string[capacity];
}

Array::~Array() {
    delete[] data;
}

void Array::resize() {
    int newCapacity = capacity * 2;
    string* newData = new string[newCapacity];
    for (int i = 0; i < size; i++)
        newData[i] = data[i];
    delete[] data;
    data = newData;
    capacity = newCapacity;
}

void Array::push_back(const string& value) {
    if (size >= capacity)
        resize();
    data[size++] = value;
}

bool Array::insert(int index, const string& value) {
    if (index < 0 || index > size) {
        cout << "incorrect" << endl;
        return false;
    }
    if (size >= capacity)
        resize();

    for (int i = size; i > index; --i)
        data[i] = data[i - 1];

    data[index] = value;
    size++;
    return true;
}

string Array::get(int index) const {
    if (index < 0 || index >= size) {
        cout << "incorrect" << endl;
        return "";
    }
    return data[index];
}

bool Array::remove(int index) {
    if (index < 0 || index >= size) {
        cout << "incorrect" << endl;
        return false;
    }
    for (int i = index; i < size - 1; ++i)
        data[i] = data[i + 1];
    size--;
    return true;
}

bool Array::replace(int index, const string& value) {
    if (index < 0 || index >= size) {
        cout << "incorrect" << endl;
        return false;
    }
    data[index] = value;
    return true;
}

int Array::length() const {
    return size;
}

void Array::print() const {
    cout << name << " = [ ";
    for (int i = 0; i < size; ++i) {
        cout << "\"" << data[i] << "\"";
        if (i < size - 1) cout << ", ";
    }
    cout << " ]" << endl;
}
