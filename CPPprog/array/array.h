#pragma once
#include <iostream>
#include <string>
using namespace std;

class Array {
public:
    Array(string name = "default", int capacity = 10);
    ~Array();

    void push_back(const string& value);
    bool insert(int index, const string& value);
    string get(int index) const;
    bool remove(int index);
    bool replace(int index, const string& value);
    int length() const;
    void print() const;

    string getName() const { return name; }

private:
    string name;
    string* data;
    int size;
    int capacity;

    void resize();
};
