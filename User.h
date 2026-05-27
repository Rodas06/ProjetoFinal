#ifndef USER_H
#define USER_H
#include <string>
#include <iostream>

using namespace std;

class User {
private:
    string nome, email, telemovel;
public:
    User(const string &n, const string &e, const string &t);
    string getNome() const;
    string getEmail() const;
    string getTelemovel() const;
    friend ostream& operator<<(ostream& os, const User& user);
};
#endif