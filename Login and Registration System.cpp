#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
using namespace std;

unordered_map<string, string> loadUsers(const string& filename) {
    unordered_map<string, string> users;
    ifstream file(filename);
    string username, password;
    while (file >> username >> password) {
        users[username] = password;
    }
    return users;
}

void saveUser(const string& filename, const string& username, const string& password) {
    ofstream file(filename, ios::app);
    file << username << " " << password << "\n";
}

bool registerUser(const string& filename) {
    auto users = loadUsers(filename);
    string username, password;
    cout << "Enter new username: ";
    cin >> username;
    if (users.find(username) != users.end()) {
        cout << "Username already exists!\n";
        return false;
    }
    cout << "Enter new password: ";
    cin >> password;
    saveUser(filename, username, password);
    cout << "Registration successful!\n";
    return true;
}

bool loginUser(const string& filename) {
    auto users = loadUsers(filename);
    string username, password;
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;
    if (users.find(username) != users.end() && users[username] == password) {
        cout << "Login successful!\n";
        return true;
    } else {
        cout << "Invalid username or password!\n";
        return false;
    }
}

int main() {
    const string filename = "users.txt";
    int choice;
    while (true) {
        cout << "\n1. Register\n2. Login\n3. Exit\nChoose: ";
        cin >> choice;
        if (choice == 1) {
            registerUser(filename);
        } else if (choice == 2) {
            loginUser(filename);
        } else if (choice == 3) {
            break;
        } else {
            cout << "Invalid choice!\n";
        }
    }
    return 0;
}

