#pragma once
#include <unordered_set>
#include <string>
#include <vector>

class MySet {
private:
    std::unordered_set<int> data;

public:
    MySet() = default;

    void insert(int value);
    void remove(int value);
    bool contains(int value) const;

    void loadFromFile(const std::string& filename);
    void saveToFile(const std::string& filename) const; // <- новый метод

    std::vector<int> getElements() const;
};
