#include <iostream>
#include <string>
#include "treedb.cpp"
using namespace std;

int main(int argc, char* argv[]) {
    string fileName;
    string query;

    // Парсинг аргументов
    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];
        if (arg == "--file" && i + 1 < argc) {
            fileName = argv[++i];
        } else if (arg == "--query" && i + 1 < argc) {
            ++i;
            query.clear();
            for (; i < argc; ++i) {
                if (!query.empty()) query += " ";
                query += argv[i];
            }
            break;
        }
    }

    // Если нет аргументов — показать справку
    if (argc < 3 || fileName.empty() || query.empty()) {
        cout << "Usage:\n";
        cout << "  ./prog --file tree.txt --query 'TBUILD myTree'\n";
        cout << "  ./prog --file tree.txt --query 'TADD myTree 6 13 14'\n";
        cout << "  ./prog --file tree.txt --query 'TSEARCH myTree 13'\n";
        cout << "  ./prog --file tree.txt --query 'TLEVEL myTree'\n";
        cout << "  ./prog --file tree.txt --query 'TPRE myTree'\n";
        cout << "  ./prog --file tree.txt --query 'TIN myTree'\n";
        cout << "  ./prog --file tree.txt --query 'TPOST myTree'\n";
        cout << "  ./prog --file tree.txt --query 'TFULL myTree'\n";
        return 0;
    }

    // Убрать внешние кавычки, если они есть
    if (!query.empty()) {
        if (query.front() == '\'' || query.front() == '"') query.erase(0, 1);
        if (!query.empty() && (query.back() == '\'' || query.back() == '"')) query.pop_back();
    }

    TreeDB db;
    db.execute(fileName, query);
    return 0;
}
