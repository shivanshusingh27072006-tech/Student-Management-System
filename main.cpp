#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
struct Student { string id, name, course; };
const string FILE_NAME = "students.csv";
vector<Student> load() {
    vector<Student> records; ifstream in(FILE_NAME); string line;
    while (getline(in, line)) {
        stringstream ss(line); Student s;
        if (getline(ss, s.id, ',') && getline(ss, s.name, ',') && getline(ss, s.course, ','))
            records.push_back(s);
    }
    return records;
}
bool save(const vector<Student>& records) {
    ofstream out(FILE_NAME); if (!out) return false;
    for (const auto& s : records) out << s.id << ',' << s.name << ',' << s.course << '\n';
    return true;
}
void list(const vector<Student>& records) {
    if (records.empty()) { cout << "No records found.\n"; return; }
    cout << "\nID\tName\tCourse\n";
    for (const auto& s : records) cout << s.id << '\t' << s.name << '\t' << s.course << '\n';
}
int main() {
    auto records = load();
    while (true) {
        cout << "\n=== Student Management ===\n1 Add\n2 List\n3 Search\n4 Delete\n5 Exit\nChoice: ";
        int choice; if (!(cin >> choice)) break; cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (choice == 1) {
            Student s; cout << "ID: "; getline(cin, s.id);
            cout << "Name: "; getline(cin, s.name); cout << "Course: "; getline(cin, s.course);
            if (s.id.empty() || s.name.empty() || s.course.empty()) { cout << "Fields cannot be empty.\n"; continue; }
            if (any_of(records.begin(), records.end(), [&](const Student& x){return x.id == s.id;})) { cout << "ID already exists.\n"; continue; }
            records.push_back(s); cout << (save(records) ? "Saved.\n" : "Could not save.\n");
        } else if (choice == 2) list(records);
        else if (choice == 3) {
            string id; cout << "ID to search: "; getline(cin, id);
            auto it = find_if(records.begin(), records.end(), [&](const Student& s){return s.id == id;});
            if (it == records.end()) cout << "Not found.\n";
            else cout << it->id << " | " << it->name << " | " << it->course << '\n';
        } else if (choice == 4) {
            string id; cout << "ID to delete: "; getline(cin, id);
            auto old = records.size();
            records.erase(remove_if(records.begin(), records.end(), [&](const Student& s){return s.id == id;}), records.end());
            if (records.size() != old) cout << (save(records) ? "Deleted.\n" : "Could not save.\n");
            else cout << "ID not found.\n";
        } else if (choice == 5) break;
        else cout << "Choose 1-5.\n";
    }
}
