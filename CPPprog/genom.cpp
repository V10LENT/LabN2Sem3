#include <iostream>
#include <fstream>
#include <unordered_map>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

// сохраняем множество букв в файл, по одной букве на строку
void saveLettersToFile(const string& genome, const string& filename) {
    ofstream fout(filename);
    if (!fout.is_open()) {
        cerr << "Ошибка при создании файла: " << filename << endl;
        return;
    }

    for (char c : genome) {
        fout << c << "\n";
    }

    fout.close();
}

// загружаем буквы из файла и формируем словарь пар соседних букв с количеством
unordered_map<string, int> loadPairsFromFile(const string& filename) {
    vector<char> letters;
    ifstream fin(filename);
    if (!fin.is_open()) {
        cerr << "Ошибка при открытии файла: " << filename << endl;
        return {};
    }

    string line;
    while (getline(fin, line)) {
        if (!line.empty()) {
            letters.push_back(line[0]);
        }
    }

    fin.close();

    unordered_map<string, int> pairs;
    for (size_t i = 0; i + 1 < letters.size(); ++i) {
        string p;
        p += letters[i];
        p += letters[i + 1];
        pairs[p]++;
    }

    return pairs;
}

int main() {
    string genome1, genome2;
    cout << "Введите первый геном: ";
    cin >> genome1;
    cout << "Введите второй геном: ";
    cin >> genome2;

    // создаём файлы с буквами
    saveLettersToFile(genome1, "genome1.txt");
    saveLettersToFile(genome2, "genome2.txt");

    // загружаем словари пар с количеством вхождений
    unordered_map<string, int> pairs1 = loadPairsFromFile("genome1.txt");
    unordered_map<string, int> pairs2 = loadPairsFromFile("genome2.txt");

    // считаем совпадения с учетом кратности
    int similarity = 0;
    map<string, int> commonPairs; // используем map для автоматической сортировки

    // Для каждой пары из первого генома берем минимум из количеств в обоих геномах
    for (const auto& pair1 : pairs1) {
        const string& p = pair1.first;
        int count1 = pair1.second;
        
        auto it = pairs2.find(p);
        if (it != pairs2.end()) {
            int count2 = it->second;
            int minCount = min(count1, count2);
            similarity += minCount;
            
            // Сохраняем пару с количеством совпадений
            if (minCount > 0) {
                commonPairs[p] = minCount;
            }
        }
    }

    // Вывод результатов
    cout << "\n=== РЕЗУЛЬТАТЫ АНАЛИЗА ===" << endl;
    cout << "Первый геном: " << genome1 << endl;
    cout << "Второй геном: " << genome2 << endl;
    
    cout << "\n--- Пары первого генома ---" << endl;
    map<string, int> sortedPairs1(pairs1.begin(), pairs1.end());
    for (const auto& p : sortedPairs1) {
        cout << p.first << ": " << p.second << " раз(а)" << endl;
    }
    
    cout << "\n--- Пары второго генома ---" << endl;
    map<string, int> sortedPairs2(pairs2.begin(), pairs2.end());
    for (const auto& p : sortedPairs2) {
        cout << p.first << ": " << p.second << " раз(а)" << endl;
    }

    cout << "\n--- Общие пары ---" << endl;
    if (!commonPairs.empty()) {
        for (const auto& p : commonPairs) {
            cout << p.first << ": " << p.second << " совпадение(я)" << endl;
        }
    } else {
        cout << "Общих пар не найдено" << endl;
    }

    cout << "\n=== КОНЕЧНЫЙ РЕЗУЛЬТАТ ===" << endl;
    cout << "Степень близости геномов: " << similarity << endl;
    
    // Дополнительная интерпретация результата
    int totalPossiblePairs = min(genome1.length() - 1, genome2.length() - 1);
    if (totalPossiblePairs > 0) {
        double percentage = (static_cast<double>(similarity) / totalPossiblePairs) * 100;
        cout << "Процент совпадения: " << percentage << "%" << endl;
    }

    return 0;
}