#include <iostream>
#include <unordered_map>
#include <list>
#include <string>
#include <sstream>

using namespace std;

class LRUCache {
private:
    int capacity;
    list<pair<int, int>> cacheList; // (key, value)
    unordered_map<int, list<pair<int,int>>::iterator> cacheMap; // key -> итератор в списке

    void moveToFront(int key, int value) {
        cacheList.erase(cacheMap[key]);
        cacheList.push_back({key, value});
        cacheMap[key] = prev(cacheList.end());
    }

public:
    LRUCache(int cap) : capacity(cap) {}

    void set(int key, int value) {
        if (cacheMap.find(key) != cacheMap.end()) {
            moveToFront(key, value);
        } else {
            if ((int)cacheList.size() >= capacity) {
                auto oldest = cacheList.front();
                cacheMap.erase(oldest.first);
                cacheList.pop_front();
            }
            cacheList.push_back({key, value});
            cacheMap[key] = prev(cacheList.end());
        }
    }

    int get(int key) {
        if (cacheMap.find(key) == cacheMap.end())
            return -1;
        int value = cacheMap[key]->second;
        moveToFront(key, value);
        return value;
    }

    void printCache() const {
        cout << "Cache Size = " << cacheList.size() << " : ";
        for (auto it = cacheList.begin(); it != cacheList.end(); ++it) {
            cout << it->first << " -> " << it->second;
            if (next(it) != cacheList.end()) cout << ", ";
        }
        cout << endl;
    }
};

int main() {
    int cap, q;
    cout << "Введите емкость кэша: ";
    cin >> cap;
    cout << "Введите количество запросов: ";
    cin >> q;
    cin.ignore(); // сброс буфера после числа

    LRUCache cache(cap);

    cout << "Введите " << q << " запросов (SET x y или GET x):\n";

    for (int i = 0; i < q; ++i) {
        string line;
        getline(cin, line);
        stringstream ss(line);
        string cmd;
        ss >> cmd;

        if (cmd == "SET") {
            int key, value;
            ss >> key >> value;
            cache.set(key, value);
            cout << "SET " << key << " " << value << " : ";
            cache.printCache();
        } else if (cmd == "GET") {
            int key;
            ss >> key;
            int res = cache.get(key);
            cout << "GET " << key << " : " << res << " | ";
            cache.printCache();
        } else {
            cout << "Некорректная команда: " << cmd << endl;
        }
    }

    return 0;
}
