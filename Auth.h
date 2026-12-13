#pragma once
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
using namespace std;

class Auth {
    unordered_map<string, string> passwords;    // username -> password
    unordered_map<string, string> roles;        // username -> "admin" or "customer"

    // Adds the user in memory and at the end of users.txt
    void addUser(string username, string password, string role) {
        passwords[username] = password;
        roles[username] = role;
        ofstream file("users.txt", ios::app);
        file << username << "," << password << "," << role << endl;
    }

    void loadUsers() {
        ifstream file("users.txt");
        string line;
        while (getline(file, line)) {
            stringstream parts(line);
            string username, password, role;
            getline(parts, username, ',');
            getline(parts, password, ',');
            getline(parts, role, ',');
            if (username != "") {
                passwords[username] = password;
                roles[username] = role;
            }
        }
    }

public:
    Auth() {
        loadUsers();
        if (passwords.count("admin") == 0) {
            addUser("admin", "admin123", "admin");
        }
    }

    bool registerUser(string username, string password) {
        if (username == "" || password == "") return false;
        if (username.find(',') != string::npos) return false;
        if (password.find(',') != string::npos) return false;
        if (passwords.count(username) == 1) return false;   // name taken

        addUser(username, password, "customer");
        return true;
    }

    // Returns "admin", "customer", or "" if the login is wrong
    string login(string username, string password) {
        if (passwords.count(username) == 0) return "";
        if (passwords[username] != password) return "";
        return roles[username];
    }
};
