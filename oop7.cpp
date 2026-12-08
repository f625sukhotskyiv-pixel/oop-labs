#include <iostream>
#include <map>
#include <set>
#include <string>
#include <sstream>
#include <cctype>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

using namespace std;

class AlphabetIndex {
private:
    multimap<string, int> index;

    static string normalizeWord(const string& raw) {
        string cleaned;
        const string punctuation = ".,!?;:\"'()[]{}<>-/\\|@#$%^&*_+=~`";
        for (size_t i = 0; i < raw.size(); ++i) {
            unsigned char ch = static_cast<unsigned char>(raw[i]);
            if (ch < 128) {
                if (punctuation.find(raw[i]) == string::npos) {
                    cleaned.push_back(static_cast<char>(tolower(ch)));
                }
            } else if (i + 1 < raw.size()) {
                unsigned char next = static_cast<unsigned char>(raw[i + 1]);
                if (ch == 0xD0 && next >= 0x90 && next <= 0x9F) {
                    cleaned.push_back(static_cast<char>(0xD0));
                    cleaned.push_back(static_cast<char>(next + 0x20));
                    ++i;
                } else if (ch == 0xD0 && next >= 0xA0 && next <= 0xAF) {
                    cleaned.push_back(static_cast<char>(0xD1));
                    cleaned.push_back(static_cast<char>(next - 0x20));
                    ++i;
                } else if (ch == 0xD0 && (next == 0x81 || next == 0x84 || next == 0x86 || next == 0x87)) {
                    cleaned.push_back(static_cast<char>(0xD1));
                    cleaned.push_back(static_cast<char>(next + 0x10));
                    ++i;
                } else if (ch == 0xD2 && next == 0x90) {
                    cleaned.push_back(static_cast<char>(0xD2));
                    cleaned.push_back(static_cast<char>(0x91));
                    ++i;
                } else {
                    cleaned.push_back(raw[i]);
                }
            } else {
                cleaned.push_back(raw[i]);
            }
        }
        return cleaned;
    }

public:
    void addLine(const string& line, int lineNumber) {
        istringstream iss(line);
        string token;
        set<string> uniqueWordsInLine;

        while (iss >> token) {
            string word = normalizeWord(token);
            if (!word.empty()) {
                uniqueWordsInLine.insert(word);
            }
        }

        for (set<string>::const_iterator it = uniqueWordsInLine.begin(); it != uniqueWordsInLine.end(); ++it) {
            index.insert(make_pair(*it, lineNumber));
        }
    }

    void printAll() const {
        if (index.empty()) {
            cout << "Покажчик порожній." << endl;
            return;
        }

        cout << "\nАлфавітний покажчик (слово -> номери рядків):" << endl;
        multimap<string, int>::const_iterator it = index.begin();
        while (it != index.end()) {
            string currentWord = it->first;
            cout << currentWord << ": ";
            pair<multimap<string, int>::const_iterator, multimap<string, int>::const_iterator> range = index.equal_range(currentWord);
            for (multimap<string, int>::const_iterator rIt = range.first; rIt != range.second; ++rIt) {
                if (rIt != range.first) {
                    cout << ", ";
                }
                cout << rIt->second;
            }
            cout << endl;
            it = range.second;
        }
    }

    void findWord(const string& query) const {
        string target = normalizeWord(query);
        if (target.empty()) {
            cout << "Некоректне слово для пошуку." << endl;
            return;
        }

        size_t occurrences = index.count(target);
        if (occurrences == 0) {
            cout << "Слово \"" << target << "\" не знайдено у тексті." << endl;
            return;
        }

        cout << "Слово \"" << target << "\" зустрічається у рядках (" << occurrences << "): ";
        multimap<string, int>::const_iterator low = index.lower_bound(target);
        multimap<string, int>::const_iterator up = index.upper_bound(target);
        for (multimap<string, int>::const_iterator it = low; it != up; ++it) {
            if (it != low) {
                cout << ", ";
            }
            cout << it->second;
        }
        cout << endl;
    }

    size_t size() const {
        return index.size();
    }
};

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    AlphabetIndex catalog;
    string line;
    int lineNumber = 1;

    cout << "Введіть текст построково (для завершення введіть порожній рядок):" << endl;
    while (getline(cin, line)) {
        if (line.empty()) {
            break;
        }
        catalog.addLine(line, lineNumber);
        ++lineNumber;
    }

    cout << "\nЗагальна кількість записів у multimap: " << catalog.size() << endl;
    catalog.printAll();

    cout << "\nПошук слова у покажчику (введіть 0 для виходу):" << endl;
    string searchWord;
    while (true) {
        cout << "Введіть слово: ";
        if (!(cin >> searchWord) || searchWord == "0") {
            break;
        }
        catalog.findWord(searchWord);
    }

    return 0;
}
