// portfolio.cpp - tiny school portfolio for the terminal
// Compile:  g++ -std=c++11 portfolio.cpp -o portfolio
// Run:      ./portfolio
//
// Commands:  list | filter <type or subject> | add | quit
//
// EDIT THE SAMPLE WORK in loadSamples() below.

#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Work {
    string type;     // Homework, Exam, Quiz, Project, Seatwork, Report
    string subject;
    string date;     // YYYY-MM-DD
    string title;
    string notes;
    string score;    // like 45/50 (can be empty)
};

const vector<string> TYPES = {"Homework", "Exam", "Quiz", "Project", "Seatwork", "Report"};

string lower(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = (char)tolower((unsigned char)s[i]);
    return s;
}

string trim(const string &s) {
    size_t a = 0, b = s.size();
    while (a < b && isspace((unsigned char)s[a])) a++;
    while (b > a && isspace((unsigned char)s[b - 1])) b--;
    return s.substr(a, b - a);
}

bool contains(const string &hay, const string &needle) {
    return lower(hay).find(lower(needle)) != string::npos;
}

// Returns the proper type name (like "Quiz") or "" if not valid
string findType(const string &input) {
    for (size_t i = 0; i < TYPES.size(); i++)
        if (lower(TYPES[i]) == lower(trim(input))) return TYPES[i];
    return "";
}

bool validDate(const string &d) {
    if (d.size() != 10 || d[4] != '-' || d[7] != '-') return false;
    for (size_t i = 0; i < d.size(); i++)
        if (i != 4 && i != 7 && !isdigit((unsigned char)d[i])) return false;
    return true;
}

bool newer(const Work &a, const Work &b) { return a.date > b.date; }

void loadSamples(vector<Work> &v) {
    v.push_back({"Exam",     "Mathematics", "2026-11-28", "First Quarter Exam", "Algebra and geometry.", "88/100"});
    v.push_back({"Quiz",     "Science",     "2026-11-20", "Chapter 3 Quiz: Cells", "Parts of the cell.", "18/20"});
    v.push_back({"Project",  "English",     "2026-11-12", "Book Review Presentation", "Presented a novel.", "47/50"});
    v.push_back({"Homework", "Filipino",    "2026-11-05", "Sanaysay Assignment", "Essay about family.", "10/10"});
    v.push_back({"Seatwork", "Mathematics", "2026-10-29", "Fractions Practice Set", "In-class exercises.", "23/25"});
    v.push_back({"Report",   "History",     "2026-10-15", "Report on Ancient Civilizations", "Group report.", "45/50"});
    v.push_back({"Homework", "Science",     "2026-10-03", "Water Cycle Worksheet", "Labeled the diagram.", "9/10"});
}

void printWork(const Work &w, int n) {
    cout << n << ". [" << w.type << "] " << w.title << "\n"
         << "   Subject: " << w.subject << "  |  Date: " << w.date;
    if (!w.score.empty()) cout << "  |  Score: " << w.score;
    cout << "\n";
    if (!w.notes.empty()) cout << "   Notes: " << w.notes << "\n";
    cout << "\n";
}

void listAll(vector<Work> &v) {
    if (v.empty()) { cout << "No work yet. Type 'add' to add some.\n"; return; }
    stable_sort(v.begin(), v.end(), newer);
    cout << "\nAll work (newest first):\n\n";
    for (size_t i = 0; i < v.size(); i++) printWork(v[i], (int)i + 1);
}

void filterWork(vector<Work> &v, const string &q) {
    if (q.empty()) { cout << "Usage: filter <type or subject>   e.g. filter quiz\n"; return; }
    stable_sort(v.begin(), v.end(), newer);
    int count = 0;
    cout << "\nResults for \"" << q << "\":\n\n";
    for (size_t i = 0; i < v.size(); i++) {
        if (contains(v[i].type, q) || contains(v[i].subject, q)) printWork(v[i], ++count);
    }
    if (count == 0) cout << "Nothing found.\n";
}

void addWork(vector<Work> &v) {
    Work w;
    string line;

    while (true) {
        cout << "Type (Homework/Exam/Quiz/Project/Seatwork/Report): ";
        getline(cin, line);
        if (!cin) return;
        w.type = findType(line);
        if (!w.type.empty()) break;
        cout << "Please choose one of the six types.\n";
    }
    do {
        cout << "Title: ";
        getline(cin, line);
        if (!cin) return;
        w.title = trim(line);
    } while (w.title.empty());
    do {
        cout << "Subject: ";
        getline(cin, line);
        if (!cin) return;
        w.subject = trim(line);
    } while (w.subject.empty());
    while (true) {
        cout << "Date (YYYY-MM-DD): ";
        getline(cin, line);
        if (!cin) return;
        w.date = trim(line);
        if (validDate(w.date)) break;
        cout << "Use the format YYYY-MM-DD, like 2026-12-07.\n";
    }
    cout << "Score (like 45/50, or press Enter to skip): ";
    getline(cin, line);
    w.score = trim(line);
    cout << "Notes (or press Enter to skip): ";
    getline(cin, line);
    w.notes = trim(line);

    v.push_back(w);
    cout << "Added!\n";
}

void showHelp() {
    cout << "\nCommands:\n"
         << "  list                    show all work, newest first\n"
         << "  filter <type|subject>   e.g. filter exam, filter math\n"
         << "  add                     add a new item\n"
         << "  quit                    exit\n\n";
}

int main() {
    vector<Work> work;
    loadSamples(work);

    cout << "=== My School Portfolio ===\n";
    showHelp();

    string line;
    while (true) {
        cout << "> ";
        if (!getline(cin, line)) break;
        line = trim(line);
        if (line.empty()) continue;

        size_t sp = line.find(' ');
        string cmd = lower(sp == string::npos ? line : line.substr(0, sp));
        string arg = sp == string::npos ? "" : trim(line.substr(sp + 1));

        if (cmd == "list") listAll(work);
        else if (cmd == "filter") filterWork(work, arg);
        else if (cmd == "add") addWork(work);
        else if (cmd == "quit" || cmd == "exit") { cout << "Bye!\n"; break; }
        else if (cmd == "help" || cmd == "commands") showHelp();
        else cout << "Unknown command. Type 'help' to see the commands.\n";
    }
    return 0;
}
