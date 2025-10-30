#include <iostream>
#include <string>
#include "set.h"
using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 5) {
        cerr << "Использование: ./program --file <путь> --query <операция>\n";
        cerr << "Примеры операций:\n";
        cerr << "  insert <число>\n";
        cerr << "  remove <число>\n";
        cerr << "  contains <число>\n";
        return 1;
    }

    string fileFlag = argv[1];
    string filename = argv[2];
    string queryFlag = argv[3];
    string query = argv[4];

    if (fileFlag != "--file" || queryFlag != "--query") {
        cerr << "Ошибка: неверные параметры.\n";
        return 1;
    }

    MySet set;
    set.loadFromFile(filename);

    if (query == "insert") {
        if (argc < 6) { cerr << "Укажите число для вставки.\n"; return 1; }
        int val = stoi(argv[5]);
        set.insert(val);
        set.saveToFile(filename);
    }
    else if (query == "remove") {
        if (argc < 6) { cerr << "Укажите число для удаления.\n"; return 1; }
        int val = stoi(argv[5]);
        set.remove(val);
        set.saveToFile(filename);
    }
    else if (query == "contains") {
        if (argc < 6) { cerr << "Укажите число для проверки.\n"; return 1; }
        int val = stoi(argv[5]);
        cout << (set.contains(val)
                 ? "Элемент присутствует в множестве.\n"
                 : "Элемент отсутствует в множестве.\n");
    }
    else {
        cerr << "Неизвестная операция: " << query << endl;
    }

    return 0;
}
