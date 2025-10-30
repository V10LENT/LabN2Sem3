#pragma once
#include <string>
#include <sstream>
#include <iostream>
using namespace std;

class Stack {
public:
    Stack(const string& name = "default");
    ~Stack();

    void push(const string& value);
    bool pop();
    string read() const;
    bool isEmpty() const;
    void print() const;
    string toString() const;
    string getName() const { return name; }

private:
    class Node {
    public:
        string data;
        Node* next;
        Node(const string& data = "", Node* next = nullptr);
    };

    string name;
    Node* top;
    int size;
};
