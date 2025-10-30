#include "stack.h"
#include <sstream>
#include <algorithm>
#include <vector>
using namespace std;

Stack::Node::Node(const string& data, Node* next) {
    this->data = data;
    this->next = next;
}

Stack::Stack(const string& name) {
    this->name = name;
    top = nullptr;
    size = 0;
}

Stack::~Stack() {
    while (!isEmpty()) pop();
}

void Stack::push(const string& value) {
    top = new Node(value, top);
    size++;
}

bool Stack::pop() {
    if (isEmpty()) {
        cout << "incorrect" << endl;
        return false;
    }
    Node* temp = top;
    top = top->next;
    delete temp;
    size--;
    return true;
}

string Stack::read() const {
    if (isEmpty()) {
        cout << "incorrect" << endl;
        return "";
    }
    return top->data;
}

bool Stack::isEmpty() const {
    return top == nullptr;
}

void Stack::print() const {
    cout << name << " = [ ";
    Node* current = top;
    while (current) {
        cout << "\"" << current->data << "\"";
        if (current->next) cout << ", ";
        current = current->next;
    }
    cout << " ]" << endl;
}

string Stack::toString() const {
    vector<string> elems;
    Node* current = top;
    while (current) {
        elems.push_back(current->data);
        current = current->next;
    }
    // elems сейчас: [top, ..., bottom]
    // нужно записать bottom ... top
    reverse(elems.begin(), elems.end());

    stringstream ss;
    for (const auto &e : elems)
        ss << e << " ";
    return ss.str();
}