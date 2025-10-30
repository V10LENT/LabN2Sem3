#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <cctype>
#include "array.h"

using namespace std;

// Подсчет заглавных букв в слове
int countCapitalLetters(const string& word) {
    int count = 0;
    for (char c : word)
        if (isupper(c)) count++;
    return count;
}

// Проверка, совпадают ли буквы слова без учета регистра
bool lettersMatch(const string& word, const string& dictWord) {
    if (word.length() != dictWord.length()) return false;
    for (size_t i = 0; i < word.length(); ++i)
        if (tolower(word[i]) != tolower(dictWord[i])) return false;
    return true;
}

// Проверка ударения
bool stressMatches(const string& word, const string& dictWord) {
    for (size_t i = 0; i < word.length(); ++i)
        if (isupper(word[i]) != isupper(dictWord[i])) return false;
    return true;
}

// Проверка корректности слова
bool isWordCorrect(const string& word, const Array& dictionary) {
    for (int i = 0; i < dictionary.length(); ++i) {
        string dictWord = dictionary.get(i);
        if (lettersMatch(word, dictWord)) {
            // Слово есть в словаре по буквам -> проверяем ударение
            return stressMatches(word, dictWord);
        }
    }
    // Слова нет в словаре -> корректно, если ровно одно ударение
    return countCapitalLetters(word) == 1;
}

// Сохранение словаря в файл
void saveDictionaryToFile(const Array& dictionary, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Ошибка: не удалось открыть файл " << filename << " для записи." << endl;
        return;
    }

    for (int i = 0; i < dictionary.length(); ++i) {
        file << dictionary.get(i) << "\n";
    }

    file.close();
    cout << "Словарь сохранен в файл: " << filename << endl;
}

int main() {
    Array dictionary("Dictionary");

    cout << "Введите слова для словаря (0 для завершения):" << endl;
    while (true) {
        string word;
        cin >> word;
        if (word == "0") break;
        if (countCapitalLetters(word) != 1) {
            cout << "Слово должно содержать ровно одно ударение. Попробуйте снова." << endl;
            continue;
        }
        dictionary.push_back(word);
    }

    // Сохраняем словарь в файл после ввода
    saveDictionaryToFile(dictionary, "dictionary.txt");

    cin.ignore(); // очищаем символ новой строки после словаря
    cout << "Введите текст Пети:" << endl;
    string textLine;
    getline(cin, textLine);

    stringstream ss(textLine);
    string word;
    int errors = 0;
    Array incorrectWords("Ошибочные слова");

    while (ss >> word) {
        if (!isWordCorrect(word, dictionary)) {
            errors++;
            incorrectWords.push_back(word);
        }
    }

    cout << "Количество ошибок: " << errors << endl;
    if (errors > 0) {
        cout << "Ошибочные слова: ";
        incorrectWords.print();
    }

    return 0;
}
