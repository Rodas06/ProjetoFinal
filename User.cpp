#include "User.h"
using namespace std;
User :: User(const string &n, const string &e, const string &t) 
        : nome(std::move(n)), email(std::move(e)), telemovel(std::move(t)) {}

    string User :: getNome() const { return nome; }
    string User :: getEmail() const { return email; }
    string User :: getTelemovel() const { return telemovel;}

     ostream& operator<<(ostream& os, const User& user){
        os << "Nome:" << user.getNome() << endl << "Email:" << user.getEmail() << endl << "Telemovel:" << user.getTelemovel() << endl;
    return os;
    }