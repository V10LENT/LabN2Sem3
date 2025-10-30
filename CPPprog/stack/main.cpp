#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <sstream>
#include <unordered_map>
#include "stack.h"
using namespace std;

struct Task {
    char op;
    string left;
    string right;
    string result;
    int depth;
    int pos;
    int priority;
};

bool toBoolChar(char c) { return c == '1'; }
char toCharBool(bool b) { return b ? '1' : '0'; }
int opPriority(char op) {
    if (op == '!') return 3;
    if (op == '&') return 2;
    if (op == '|' || op == '^') return 1;
    return 0;
}
bool applyOpChar(char op, bool a, bool b = false) {
    switch (op) {
        case '!': return !a;
        case '&': return a && b;
        case '|': return a || b;
        case '^': return a ^ b;
        default: return false;
    }
}

vector<string> tokenize(const string &s) {
    vector<string> toks;
    for (size_t i = 0; i < s.size(); ++i) toks.push_back(string(1, s[i]));
    return toks;
}

// parseCollect: рекурсивно собирает задачи с depth, возвращает токен результата
string parseCollect(vector<string> tokens, vector<Task> &tasks, int &tempCounter, int depth) {
    // 1) рекурсивно обрабатываем скобки
    for (size_t i = 0; i < tokens.size(); ++i) {
        if (tokens[i] == "(") {
            int d = 1;
            size_t j = i + 1;
            for (; j < tokens.size(); ++j) {
                if (tokens[j] == "(") d++;
                else if (tokens[j] == ")") {
                    d--;
                    if (d == 0) break;
                }
            }
            if (j >= tokens.size()) {
                cerr << "Ошибка: несбалансированные скобки\n";
                return "0";
            }
            // рекурсивно парсим выражение внутри скобок
            vector<string> inside(tokens.begin() + i + 1, tokens.begin() + j);
            string innerTok = parseCollect(inside, tasks, tempCounter, depth + 1);
            // заменяем скобки и внутреннее выражение на один токен результата
            tokens.erase(tokens.begin() + i, tokens.begin() + j + 1);
            tokens.insert(tokens.begin() + i, innerTok);
            i = (size_t)-1; // сбрасываем индекс, чтобы пересканировать заново
            continue;
        }
    }

    // 2) обработка в порядке приоритетов: сначала '!' (унарный), затем '&', затем '|' и '^'.
    // Унарный '!'
    for (size_t i = 0; i < tokens.size(); ++i) {
        if (tokens[i] == "!") {
            if (i + 1 >= tokens.size()) {
                cerr << "Ошибка: нет операнда после '!'\n";
                continue;
            }
            string arg = tokens[i + 1];
            ++tempCounter;
            string res = "t" + to_string(tempCounter);
            Task tk;
            tk.op = '!';
            tk.left = arg;
            tk.right = "";
            tk.result = res;
            tk.depth = depth;
            tk.pos = (int)i;
            tk.priority = opPriority('!');
            tasks.push_back(tk);
            //замена оператора и операнда на временный токен
            tokens.erase(tokens.begin() + i, tokens.begin() + i + 2);
            tokens.insert(tokens.begin() + i, res);
            i = (size_t)-1;
        }
    }

    // Средний: '&'
    auto processBinaryLeftToRight = [&](const vector<char> &opSet) {
        for (size_t i = 1; i + 1 < tokens.size(); ++i) {
            if (tokens[i].size() == 1) {
                char op = tokens[i][0];
                //проверка входит ли оператор в множество операторов этого приоритета
                if (find(opSet.begin(), opSet.end(), op) != opSet.end()) {
                    string left = tokens[i - 1];
                    string right = tokens[i + 1];
                    ++tempCounter;
                    string res = "t" + to_string(tempCounter);
                    Task tk;
                    tk.op = op;
                    tk.left = left;
                    tk.right = right;
                    tk.result = res;
                    tk.depth = depth;
                    tk.pos = (int)i;
                    tk.priority = opPriority(op);
                    tasks.push_back(tk);
                    tokens.erase(tokens.begin() + i - 1, tokens.begin() + i + 2);
                    tokens.insert(tokens.begin() + i - 1, res);
                    i = 0;
                }
            }
        }
    };

    processBinaryLeftToRight({ '&' });
    processBinaryLeftToRight({ '|', '^' });

    if (tokens.empty()) return "0";
    if (tokens.size() != 1) {
        stringstream ss;
        for (auto &t : tokens) ss << t;
        return ss.str();
    }
    return tokens[0];
}

int main() {
    string expr;
    cout << "Введите логическое выражение без пробелов: ";
    getline(cin, expr);
    if (expr.empty()) { cout << "Пустое выражение\n"; return 0; }

    expr.erase(remove(expr.begin(), expr.end(), ' '), expr.end());
    vector<string> tokens = tokenize(expr);

    vector<Task> tasks;
    int tempCounter = 0;
    string rootToken = parseCollect(tokens, tasks, tempCounter, 1);

    if (tasks.empty()) {
        char res = (rootToken.size() == 1 ? rootToken[0] : '0');
        cout << "\nРезультат (без задач): " << res << endl;
        return 0;
    }

    int maxDepth = 1;
    for (auto &t : tasks) if (t.depth > maxDepth) maxDepth = t.depth;

    Stack tasksStack("Operations");
    for (int depth = 1; depth <= maxDepth; ++depth) {
        for (int priority = 1; priority <= 3; ++priority) {
            vector<Task> group;
            for (auto &t : tasks) if (t.depth == depth && t.priority == priority) group.push_back(t);
            sort(group.begin(), group.end(), [](const Task &a, const Task &b){ return a.pos < b.pos; });
            for (int i = (int)group.size() - 1; i >= 0; --i) {
                Task &tk = group[i];
                string s = string(1, tk.op) + ":" + tk.left + ":" + tk.right + ":" + tk.result + ":" 
                           + to_string(tk.depth) + ":" + to_string(tk.pos);
                tasksStack.push(s);
            }
        }
    }

    cout << "\nСтек после записи всех операций (верх стека — первый в pop):\n";
    tasksStack.print();

    unordered_map<string, char> value;
    value["0"] = '0';
    value["1"] = '1';

    cout << "\nВыполнение операций (pop из стека, LIFO):\n";
    int step = 0;
    while (!tasksStack.isEmpty()) {
        string task = tasksStack.read();
        tasksStack.pop();
        ++step;
        vector<string> parts;
        string tmp;
        stringstream ss(task);
        while (getline(ss, tmp, ':')) parts.push_back(tmp);

        if (parts.size() >= 4) {
            char op = parts[0][0];
            string left = parts[1];
            string right = parts[2];
            string res = parts[3];
            int depth = (parts.size() > 4) ? stoi(parts[4]) : -1;
            int pos = (parts.size() > 5) ? stoi(parts[5]) : -1;

            char vl = value.count(left) ? value[left] : (left.size()==1 ? left[0] : '0');
            char vr = value.count(right) ? value[right] : (right.size()==1 ? right[0] : '0');
            bool a = toBoolChar(vl);
            bool b = toBoolChar(vr);
            bool r = applyOpChar(op, a, b);
            value[res] = toCharBool(r);

            cout << "Шаг " << step << ": ";
            if (op == '!') cout << "!" << left;
            else cout << left << " " << op << " " << right;
            cout << " -> " << res << " = " << value[res] << " (depth " << depth << ", pos " << pos << ")\n";
        } else {
            cout << "Шаг " << step << ": Непредвидимый формат задачи: " << task << "\n";
        }
    }

    char finalChar = '0';
    if (value.count(rootToken)) finalChar = value[rootToken];
    else if (rootToken.size() == 1) finalChar = rootToken[0];
    cout << "\nОкончательный результат выражения: " << finalChar << " (токен " << rootToken << ")\n";

    return 0;
}
