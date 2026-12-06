// School Work Log (C++)
// Compile: g++ -std=c++17 portfolio.cpp -o portfolio
// Run:     ./portfolio
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

struct Work {
    string title, type, subject, date, score;
};

vector<Work> works = {
    {"Chapter 3 Exam",   "Exam",     "Math",    "2026-03-12", "92/100"},
    {"Essay: My Hero",   "Homework", "English", "2026-03-05", "48/50"},
    {"Plant Cell Model", "Project",  "Science", "2026-02-18", "Excellent"},
    {"Vocabulary Quiz",  "Quiz",     "Filipino","2026-02-02", "18/20"},
    {"Periodical Exam",  "Exam",     "Science", "2025-12-10", "88/100"},
};

string lower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

void show(const Work& w, int n) {
    cout << n << ". " << w.title << " [" << w.type << " - " << w.subject << "] "
         << w.date;
    if (!w.score.empty()) cout << " | Score: " << w.score;
    cout << "\n";
}

void listAll() {
    for (size_t i = 0; i < works.size(); i++) show(works[i], i + 1);
}

// Matches either the type (Homework, Exam...) or the subject (Math, Science...)
void filterBy(const string& key) {
    int n = 0;
    for (const auto& w : works)
        if (lower(w.type) == lower(key) || lower(w.subject) == lower(key))
            show(w, ++n);
    if (n == 0) cout << "Nothing found for '" << key << "'.\n";
}

void addWork() {
    Work w;
    cout << "Title: ";                                   getline(cin, w.title);
    cout << "Type (Homework/Exam/Quiz/Project/Seatwork/Report): "; getline(cin, w.type);
    cout << "Subject: ";                                 getline(cin, w.subject);
    cout << "Date (YYYY-MM-DD): ";                       getline(cin, w.date);
    cout << "Score (optional): ";                        getline(cin, w.score);
    works.push_back(w);
    cout << "Added!\n";
}

int main() {
    cout << "=== My Schoolwork ===\n"
         << "Commands: list, filter <type or subject>, add, quit\n";
    string line;
    while (true) {
        cout << "\n> ";
        if (!getline(cin, line)) break;
        string cmd = lower(line);
        if (cmd == "quit") break;
        else if (cmd == "list") listAll();
        else if (cmd == "add") addWork();
        else if (cmd.rfind("filter ", 0) == 0) filterBy(line.substr(7));
        else if (!cmd.empty()) cout << "Unknown command. Try: list, filter <type or subject>, add, quit\n";
    }
    cout << "Goodbye!\n";
}
