#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

const int MAX_WORDS = 50;
const int MAX_WORD_LEN = 10;
const int ALPHABET_SIZE = 256;
const int BENCH_REPS = 5;

// ===================== Проверки символов =====================

bool isLower(char c) { return c >= 'a' && c <= 'z'; }
bool isUpper(char c) { return c >= 'A' && c <= 'Z'; }
bool isLetter(char c) { return isLower(c) || isUpper(c); }
bool isDigit(char c)  { return c >= '0' && c <= '9'; }
bool isSpace(char c)  { return c == ' '; }

bool isPunct(char c) {
    return c == '.' || c == ',' || c == '!' || c == '?' ||
           c == ';' || c == ':' || c == '-' || c == '\'' || c == '"';
}

char toLowerChar(char c) {
    if (isUpper(c)) return static_cast<char>(c - 'A' + 'a');
    return c;
}

char toUpperChar(char c) {
    if (isLower(c)) return static_cast<char>(c - 'a' + 'A');
    return c;
}

bool isWordChar(char c) {
    return isLetter(c) || isDigit(c);
}

// ===================== Слова: ввод и редактирование =====================

vector<string> splitWords(const string& s) {
    vector<string> words;
    string cur;
    for (int i = 0; i < (int)s.length(); ++i) {
        char c = s[i];
        if (isWordChar(c)) {
            cur += c;
        } else if (!cur.empty()) {
            words.push_back(cur);
            cur.clear();
        }
    }
    if (!cur.empty()) words.push_back(cur);
    return words;
}

void printWords(const vector<string>& words, const string& title) {
    cout << title << endl;
    if (words.empty()) {
        cout << "(пусто)" << endl;
        return;
    }
    for (int i = 0; i < (int)words.size(); ++i) {
        if (i > 0) cout << ' ';
        cout << words[i];
    }
    cout << endl;
}

string readFromKeyboard() {
    cout << "Введите последовательность (1.." << MAX_WORDS
         << " слов, каждое 1.." << MAX_WORD_LEN << " символов,\n"
         << "строчные латинские буквы и/или цифры; после последнего слова — точка):\n";
    string line;
    getline(cin, line);
    return line;
}

string readFromFile() {
    cout << "Введите имя файла: ";
    string name;
    getline(cin, name);
    ifstream in(name.c_str());
    if (!in) {
        cout << "Не удалось открыть файл." << endl;
        return "";
    }
    string line;
    getline(in, line);
    return line;
}

string inputSequence() {
    cout << "Способ ввода:\n  1 — с клавиатуры\n  2 — из файла\nВыбор: ";
    string choice;
    getline(cin, choice);
    if (!choice.empty() && choice[0] == '2') return readFromFile();
    return readFromKeyboard();
}

string collapseSpaces(const string& s) {
    string res;
    bool prevSpace = false;
    for (int i = 0; i < (int)s.length(); ++i) {
        char c = s[i];
        if (isSpace(c)) {
            if (!prevSpace && !res.empty()) {
                res += ' ';
                prevSpace = true;
            }
        } else {
            res += c;
            prevSpace = false;
        }
    }
    string cleaned;
    for (int i = 0; i < (int)res.length(); ++i) {
        if (isSpace(res[i])) {
            if (i + 1 < (int)res.length() && res[i + 1] == '.') continue;
            if (i + 1 >= (int)res.length()) continue;
        }
        cleaned += res[i];
    }
    return cleaned;
}

string collapsePunctuation(const string& s) {
    string res;
    int i = 0;
    int n = (int)s.length();
    while (i < n) {
        char c = s[i];
        if (isPunct(c)) {
            if (c == '.' && i + 2 < n && s[i + 1] == '.' && s[i + 2] == '.') {
                res += "...";
                i += 3;
                while (i < n && s[i] == '.') ++i;
                continue;
            }
            res += c;
            ++i;
            while (i < n && isPunct(s[i])) {
                if (s[i] == '.' && i + 2 < n && s[i + 1] == '.' && s[i + 2] == '.') break;
                ++i;
            }
        } else {
            res += c;
            ++i;
        }
    }
    return res;
}

string fixCaseWord(const string& w) {
    if (w.empty()) return w;
    string res;
    res += toUpperChar(w[0]);
    for (int i = 1; i < (int)w.length(); ++i) {
        if (isLetter(w[i])) res += toLowerChar(w[i]);
        else res += w[i];
    }
    return res;
}

string fixCaseInText(const string& s) {
    string res;
    string cur;
    for (int i = 0; i < (int)s.length(); ++i) {
        char c = s[i];
        if (isWordChar(c)) {
            cur += c;
        } else {
            if (!cur.empty()) {
                res += fixCaseWord(cur);
                cur.clear();
            }
            res += c;
        }
    }
    if (!cur.empty()) res += fixCaseWord(cur);
    return res;
}

string editText(const string& raw) {
    string t = collapseSpaces(raw);
    t = collapsePunctuation(t);
    t = fixCaseInText(t);
    return t;
}

// ===================== Выборка слов =====================

vector<string> reverseOrder(const vector<string>& words) {
    vector<string> res;
    for (int i = (int)words.size() - 1; i >= 0; --i) res.push_back(words[i]);
    return res;
}

bool lessLex(const string& a, const string& b) {
    int na = (int)a.length();
    int nb = (int)b.length();
    int n = na < nb ? na : nb;
    for (int i = 0; i < n; ++i) {
        char ca = toLowerChar(a[i]);
        char cb = toLowerChar(b[i]);
        if (ca < cb) return true;
        if (ca > cb) return false;
    }
    return na < nb;
}

vector<string> sortAlpha(const vector<string>& words) {
    vector<string> res = words;
    for (int i = 0; i < (int)res.size(); ++i) {
        for (int j = 0; j + 1 < (int)res.size() - i; ++j) {
            if (lessLex(res[j + 1], res[j])) {
                string tmp = res[j];
                res[j] = res[j + 1];
                res[j + 1] = tmp;
            }
        }
    }
    return res;
}

bool hasDigit(const string& w) {
    for (int i = 0; i < (int)w.length(); ++i)
        if (isDigit(w[i])) return true;
    return false;
}

vector<string> wordsWithoutDigits(const vector<string>& words) {
    vector<string> res;
    for (int i = 0; i < (int)words.size(); ++i)
        if (!hasDigit(words[i])) res.push_back(words[i]);
    return res;
}

bool hasDuplicateLetters(const string& w) {
    for (int i = 0; i < (int)w.length(); ++i) {
        if (!isLetter(w[i])) continue;
        char a = toLowerChar(w[i]);
        for (int j = i + 1; j < (int)w.length(); ++j) {
            if (isLetter(w[j]) && toLowerChar(w[j]) == a) return true;
        }
    }
    return false;
}

vector<string> wordsWithDupLetters(const vector<string>& words) {
    vector<string> res;
    for (int i = 0; i < (int)words.size(); ++i)
        if (hasDuplicateLetters(words[i])) res.push_back(words[i]);
    return res;
}

bool firstLetterRepeats(const string& w) {
    if (w.empty() || !isLetter(w[0])) return false;
    char first = toLowerChar(w[0]);
    for (int i = 1; i < (int)w.length(); ++i)
        if (isLetter(w[i]) && toLowerChar(w[i]) == first) return true;
    return false;
}

vector<string> wordsFirstRepeats(const vector<string>& words) {
    vector<string> res;
    for (int i = 0; i < (int)words.size(); ++i)
        if (firstLetterRepeats(words[i])) res.push_back(words[i]);
    return res;
}

bool onlyLetters(const string& w) {
    if (w.empty()) return false;
    for (int i = 0; i < (int)w.length(); ++i)
        if (!isLetter(w[i])) return false;
    return true;
}

bool onlyDigits(const string& w) {
    if (w.empty()) return false;
    for (int i = 0; i < (int)w.length(); ++i)
        if (!isDigit(w[i])) return false;
    return true;
}

vector<string> groupByContent(const vector<string>& words) {
    vector<string> letters, digits, mixed;
    for (int i = 0; i < (int)words.size(); ++i) {
        if (onlyLetters(words[i])) letters.push_back(words[i]);
        else if (onlyDigits(words[i])) digits.push_back(words[i]);
        else mixed.push_back(words[i]);
    }
    vector<string> res;
    for (int i = 0; i < (int)letters.size(); ++i) res.push_back(letters[i]);
    for (int i = 0; i < (int)digits.size(); ++i) res.push_back(digits[i]);
    for (int i = 0; i < (int)mixed.size(); ++i) res.push_back(mixed[i]);
    return res;
}

void runSelectionMenu(const vector<string>& words) {
    while (true) {
        cout << "\n--- Выборка слов ---\n"
             << "1. Обратный порядок\n"
             << "2. Алфавитный порядок\n"
             << "3. Без цифр\n"
             << "4. С одинаковыми буквами\n"
             << "5. Первая буква повторяется\n"
             << "6. Буквы → цифры → смешанные\n"
             << "7. Выполнить все\n"
             << "0. Назад\nВыбор: ";
        string ch;
        getline(cin, ch);
        if (ch.empty() || ch[0] == '0') break;
        if (ch[0] == '1' || ch[0] == '7') printWords(reverseOrder(words), "Обратный порядок:");
        if (ch[0] == '2' || ch[0] == '7') printWords(sortAlpha(words), "Алфавитный порядок:");
        if (ch[0] == '3' || ch[0] == '7') printWords(wordsWithoutDigits(words), "Без цифр:");
        if (ch[0] == '4' || ch[0] == '7') printWords(wordsWithDupLetters(words), "С одинаковыми буквами:");
        if (ch[0] == '5' || ch[0] == '7') printWords(wordsFirstRepeats(words), "Первая буква повторяется:");
        if (ch[0] == '6' || ch[0] == '7') printWords(groupByContent(words), "Буквы → цифры → смешанные:");
    }
}

// ===================== Преобразование слов =====================

vector<string> capitalizeFirst(const vector<string>& words) {
    vector<string> res;
    for (int i = 0; i < (int)words.size(); ++i) {
        string w = words[i];
        if (!w.empty() && isLetter(w[0])) w[0] = toUpperChar(w[0]);
        res.push_back(w);
    }
    return res;
}

void printLengths(const vector<string>& words) {
    cout << "Длины слов:" << endl;
    for (int i = 0; i < (int)words.size(); ++i)
        cout << words[i] << " → " << words[i].length() << endl;
}

bool charInSet(char c, const string& set) {
    char lc = toLowerChar(c);
    for (int i = 0; i < (int)set.length(); ++i)
        if (toLowerChar(set[i]) == lc) return true;
    return false;
}

vector<string> removeChars(const vector<string>& words, const string& set) {
    vector<string> res;
    for (int i = 0; i < (int)words.size(); ++i) {
        string w;
        for (int j = 0; j < (int)words[i].length(); ++j) {
            if (!charInSet(words[i][j], set)) w += words[i][j];
        }
        res.push_back(w);
    }
    return res;
}

vector<string> digitsToLetters(const vector<string>& words) {
    vector<string> res;
    for (int i = 0; i < (int)words.size(); ++i) {
        string w;
        for (int j = 0; j < (int)words[i].length(); ++j) {
            char c = words[i][j];
            if (c >= '1' && c <= '9') w += static_cast<char>('a' + (c - '1'));
            else w += c;
        }
        res.push_back(w);
    }
    return res;
}

vector<string> digitsToEnd(const vector<string>& words) {
    vector<string> res;
    for (int i = 0; i < (int)words.size(); ++i) {
        string letters, digits;
        for (int j = 0; j < (int)words[i].length(); ++j) {
            char c = words[i][j];
            if (isDigit(c)) digits += c;
            else letters += c;
        }
        res.push_back(letters + digits);
    }
    return res;
}

void printVertical(const vector<string>& words) {
    cout << "Слова вертикально:" << endl;
    for (int i = 0; i < (int)words.size(); ++i) {
        for (int j = 0; j < (int)words[i].length(); ++j)
            cout << words[i][j] << endl;
        if (i + 1 < (int)words.size()) cout << endl;
    }
}

void printColumns(const vector<string>& words) {
    int n = (int)words.size();
    if (n == 0) {
        cout << "Колонки: (пусто)" << endl;
        return;
    }
    int cols = (n % 3 == 0 || n > 6) ? 3 : 2;
    if (n < 2) cols = 1;

    int width = 1;
    for (int i = 0; i < n; ++i) {
        int len = (int)words[i].length();
        if (len > width) width = len;
    }

    int rows = (n + cols - 1) / cols;
    cout << "В " << cols << " колонк(и/ах), выравнивание вправо:" << endl;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            int idx = r * cols + c;
            if (idx < n) {
                int pad = width - (int)words[idx].length();
                for (int p = 0; p < pad; ++p) cout << ' ';
                cout << words[idx];
            } else {
                for (int p = 0; p < width; ++p) cout << ' ';
            }
            if (c + 1 < cols) cout << "  ";
        }
        cout << endl;
    }
}

void runTransformMenu(const vector<string>& words) {
    while (true) {
        cout << "\n--- Преобразование слов ---\n"
             << "1. Первая буква прописная\n"
             << "2. Длины слов\n"
             << "3. Удалить набор символов\n"
             << "4. Цифры → буквы (1→a … 9→i)\n"
             << "5. Цифры в конец слова\n"
             << "6. Вертикальный вывод\n"
             << "7. Вывод в колонки\n"
             << "8. Выполнить все\n"
             << "0. Назад\nВыбор: ";
        string ch;
        getline(cin, ch);
        if (ch.empty() || ch[0] == '0') break;

        if (ch[0] == '1' || ch[0] == '8')
            printWords(capitalizeFirst(words), "Первая буква прописная:");
        if (ch[0] == '2' || ch[0] == '8')
            printLengths(words);
        if (ch[0] == '3' || ch[0] == '8') {
            cout << "Набор букв/цифр для удаления: ";
            string set;
            getline(cin, set);
            printWords(removeChars(words, set), "После удаления:");
        }
        if (ch[0] == '4' || ch[0] == '8')
            printWords(digitsToLetters(words), "Цифры → буквы:");
        if (ch[0] == '5' || ch[0] == '8')
            printWords(digitsToEnd(words), "Цифры в конец:");
        if (ch[0] == '6' || ch[0] == '8')
            printVertical(words);
        if (ch[0] == '7' || ch[0] == '8')
            printColumns(words);
    }
}

// ===================== Поиск подстроки =====================

vector<int> searchNaive(const string& text, const string& pat) {
    vector<int> pos;
    int n = (int)text.length();
    int m = (int)pat.length();
    if (m == 0 || m > n) return pos;
    for (int i = 0; i <= n - m; ++i) {
        int j = 0;
        while (j < m && text[i + j] == pat[j]) ++j;
        if (j == m) pos.push_back(i);
    }
    return pos;
}

vector<int> buildPrefix(const string& pat) {
    int m = (int)pat.length();
    vector<int> pi(m, 0);
    for (int i = 1; i < m; ++i) {
        int j = pi[i - 1];
        while (j > 0 && pat[i] != pat[j]) j = pi[j - 1];
        if (pat[i] == pat[j]) ++j;
        pi[i] = j;
    }
    return pi;
}

vector<int> searchKMP(const string& text, const string& pat) {
    vector<int> pos;
    int n = (int)text.length();
    int m = (int)pat.length();
    if (m == 0 || m > n) return pos;
    vector<int> pi = buildPrefix(pat);
    int j = 0;
    for (int i = 0; i < n; ++i) {
        while (j > 0 && text[i] != pat[j]) j = pi[j - 1];
        if (text[i] == pat[j]) ++j;
        if (j == m) {
            pos.push_back(i - m + 1);
            j = pi[j - 1];
        }
    }
    return pos;
}

vector<int> searchBoyerMoore(const string& text, const string& pat) {
    vector<int> pos;
    int n = (int)text.length();
    int m = (int)pat.length();
    if (m == 0 || m > n) return pos;

    vector<int> bad(ALPHABET_SIZE, -1);
    for (int i = 0; i < m; ++i)
        bad[(unsigned char)pat[i]] = i;

    vector<int> shift(m + 1, 0);
    vector<int> border(m + 1, 0);

    int i = m, j = m + 1;
    border[i] = j;
    while (i > 0) {
        while (j <= m && pat[i - 1] != pat[j - 1]) {
            if (shift[j] == 0) shift[j] = j - i;
            j = border[j];
        }
        --i;
        --j;
        border[i] = j;
    }

    j = border[0];
    for (i = 0; i <= m; ++i) {
        if (shift[i] == 0) shift[i] = j;
        if (i == j) j = border[j];
    }

    int s = 0;
    while (s <= n - m) {
        int k = m - 1;
        while (k >= 0 && pat[k] == text[s + k]) --k;
        if (k < 0) {
            pos.push_back(s);
            s += shift[0];
        } else {
            int bc = k - bad[(unsigned char)text[s + k]];
            if (bc < 1) bc = 1;
            int gs = shift[k + 1];
            s += (bc > gs ? bc : gs);
        }
    }
    return pos;
}

bool samePositions(const vector<int>& a, const vector<int>& b) {
    if (a.size() != b.size()) return false;
    for (int i = 0; i < (int)a.size(); ++i)
        if (a[i] != b[i]) return false;
    return true;
}

void printPositions(const string& name, const vector<int>& pos) {
    cout << name << " позиции (" << pos.size() << "): ";
    if (pos.empty()) cout << "нет";
    else {
        for (int i = 0; i < (int)pos.size(); ++i) {
            if (i) cout << ", ";
            cout << pos[i];
        }
    }
    cout << endl;
}

string makeText(int len, char base) {
    string s;
    for (int i = 0; i < len; ++i)
        s += static_cast<char>(base + (i % 26));
    return s;
}

void compareSearchAlgorithms(const string& text, const string& pat) {
    cout << "Текст (длина " << text.length() << "), образец \"" << pat
         << "\" (длина " << pat.length() << ")" << endl;

    auto t0 = chrono::steady_clock::now();
    vector<int> r1 = searchNaive(text, pat);
    auto t1 = chrono::steady_clock::now();
    vector<int> r2 = searchKMP(text, pat);
    auto t2 = chrono::steady_clock::now();
    vector<int> r3 = searchBoyerMoore(text, pat);
    auto t3 = chrono::steady_clock::now();

    printPositions("Наивный", r1);
    printPositions("КМП    ", r2);
    printPositions("Бойер-Мур", r3);

    bool ok = samePositions(r1, r2) && samePositions(r2, r3);
    cout << "Результаты совпадают: " << (ok ? "да" : "НЕТ") << endl;

    auto us = [](chrono::steady_clock::time_point a, chrono::steady_clock::time_point b) {
        return chrono::duration_cast<chrono::microseconds>(b - a).count();
    };
    cout << "Время (мкс): наивный=" << us(t0, t1)
         << ", КМП=" << us(t1, t2)
         << ", Бойер-Мур=" << us(t2, t3) << endl;
}

void runSearchBenchmarks() {
    cout << "\n--- Сравнение на разной длине текста и образца ---\n";
    cout << "len_text\tlen_pat\tnaive_us\tkmp_us\tbm_us\tmatch\n";

    const int textLens[] = {1000, 5000, 20000, 100000};
    const int patLens[]  = {5, 20, 50, 100};

    for (int ti = 0; ti < 4; ++ti) {
        for (int pi = 0; pi < 4; ++pi) {
            string text = makeText(textLens[ti], 'a');
            string pat = makeText(patLens[pi], 'a');
            if (patLens[pi] > 1) pat[patLens[pi] - 1] = 'z';
            int step = textLens[ti] / 4;
            for (int p = 0; p + patLens[pi] <= textLens[ti]; p += step) {
                for (int k = 0; k < patLens[pi]; ++k)
                    text[p + k] = pat[k];
            }

            long long sumN = 0, sumK = 0, sumB = 0;
            vector<int> r1, r2, r3;
            for (int r = 0; r < BENCH_REPS; ++r) {
                auto a = chrono::steady_clock::now();
                r1 = searchNaive(text, pat);
                auto b = chrono::steady_clock::now();
                r2 = searchKMP(text, pat);
                auto c = chrono::steady_clock::now();
                r3 = searchBoyerMoore(text, pat);
                auto d = chrono::steady_clock::now();
                sumN += chrono::duration_cast<chrono::microseconds>(b - a).count();
                sumK += chrono::duration_cast<chrono::microseconds>(c - b).count();
                sumB += chrono::duration_cast<chrono::microseconds>(d - c).count();
            }
            bool ok = samePositions(r1, r2) && samePositions(r2, r3);
            cout << textLens[ti] << '\t' << patLens[pi] << '\t'
                 << (sumN / BENCH_REPS) << '\t' << (sumK / BENCH_REPS) << '\t'
                 << (sumB / BENCH_REPS) << '\t' << (ok ? "ok" : "FAIL") << endl;
        }
    }
    cout << "Вывод: наивный хуже на длинных текстах; КМП стабилен O(n+m);\n"
         << "Бойер-Мур быстрее при длинном образце за счёт больших сдвигов.\n";
}

void runSearchMenu(const string& text) {
    while (true) {
        cout << "\n--- Поиск подстроки ---\n"
             << "1. Поиск в текущем тексте (3 алгоритма)\n"
             << "2. Бенчмарк (таблица замеров)\n"
             << "0. Назад\nВыбор: ";
        string ch;
        getline(cin, ch);
        if (ch.empty() || ch[0] == '0') break;
        if (ch[0] == '1') {
            cout << "Введите подстроку: ";
            string pat;
            getline(cin, pat);
            if (pat.empty()) {
                cout << "Пустой образец.\n";
                continue;
            }
            compareSearchAlgorithms(text, pat);
        } else if (ch[0] == '2') {
            runSearchBenchmarks();
        }
    }
}

// ===================== Индивидуальное: палиндром =====================

bool isPalindromeIgnorePunct(const string& s) {
    string filtered;
    for (int i = 0; i < (int)s.length(); ++i) {
        char c = s[i];
        if (isLetter(c) || isDigit(c)) filtered += toLowerChar(c);
    }
    int L = 0;
    int R = (int)filtered.length() - 1;
    while (L < R) {
        if (filtered[L] != filtered[R]) return false;
        ++L;
        --R;
    }
    return true;
}

void runPalindromeScenario() {
    cout << "\n========== Индивидуальное задание ==========\n"
         << "Проверка палиндрома с игнорированием знаков и регистра.\n"
         << "Пример: \"A man, a plan, a canal: Panama\" → true\n";

    while (true) {
        cout << "\nВведите строку (пустая строка — пример, 0 — выход): ";
        string s;
        getline(cin, s);
        if (s == "0") break;
        if (s.empty()) s = "A man, a plan, a canal: Panama";
        bool ok = isPalindromeIgnorePunct(s);
        cout << "\"" << s << "\" → " << (ok ? "true" : "false") << endl;
    }
}

// ===================== Главное меню =====================

void showMainMenu() {
    cout << "\n========== ГЛАВНОЕ МЕНЮ ==========\n"
         << "1. Ввод последовательности\n"
         << "2. Редактирование текста\n"
         << "3. Выборка слов\n"
         << "4. Преобразование слов\n"
         << "5. Поиск подстроки (+ бенчмарк)\n"
         << "6. Индивидуальное задание (палиндром)\n"
         << "7. Показать текущие данные\n"
         << "0. Выход\n"
         << "Выбор: ";
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    cout << "=== Лабораторная: обработка строк (C++) ===\n";

    string raw;
    string edited;
    vector<string> words;
    bool hasInput = false;
    bool hasEdited = false;

    while (true) {
        showMainMenu();
        string ch;
        getline(cin, ch);
        if (ch.empty()) continue;

        if (ch[0] == '0') {
            cout << "Выход.\n";
            break;
        }

        if (ch[0] == '1') {
            raw = inputSequence();
            if (raw.empty()) {
                cout << "Пустой ввод.\n";
                hasInput = false;
                hasEdited = false;
                words.clear();
                continue;
            }
            hasInput = true;
            hasEdited = false;
            words.clear();
            edited.clear();
            cout << "Исходная строка:\n" << raw << endl;
            continue;
        }

        if (ch[0] == '2') {
            if (!hasInput) {
                cout << "Сначала выполните ввод (п.1).\n";
                continue;
            }
            edited = editText(raw);
            words = splitWords(edited);
            hasEdited = true;
            cout << "После редактирования:\n" << edited << endl;
            cout << "Слов: " << words.size() << endl;
            printWords(words, "Слова:");
            continue;
        }

        if (ch[0] == '3') {
            if (!hasEdited) {
                cout << "Сначала выполните редактирование (п.2).\n";
                continue;
            }
            runSelectionMenu(words);
            continue;
        }

        if (ch[0] == '4') {
            if (!hasEdited) {
                cout << "Сначала выполните редактирование (п.2).\n";
                continue;
            }
            runTransformMenu(words);
            continue;
        }

        if (ch[0] == '5') {
            if (!hasEdited) {
                cout << "Сначала выполните редактирование (п.2).\n";
                continue;
            }
            runSearchMenu(edited);
            continue;
        }

        if (ch[0] == '6') {
            runPalindromeScenario();
            continue;
        }

        if (ch[0] == '7') {
            if (!hasInput) cout << "Ввод ещё не выполнен.\n";
            else {
                cout << "Исходная:\n" << raw << endl;
                if (hasEdited) {
                    cout << "Отредактированная:\n" << edited << endl;
                    printWords(words, "Слова:");
                } else {
                    cout << "Редактирование ещё не выполнено.\n";
                }
            }
            continue;
        }

        cout << "Неизвестный пункт.\n";
    }

    return 0;
}
