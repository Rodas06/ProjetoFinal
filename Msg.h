#ifndef MSG_H
#define MSG_H
#include <string>
#include <iostream>

using namespace std;

class Msg {
protected:
    string info;
    bool enviada = false;
public:
    Msg(const string &info) : info(info) {}
    virtual ~Msg() = default;
    virtual string getType() const = 0;
    virtual void print(ostream& os) const = 0;  
    virtual string serialize() = 0;
    friend ostream& operator<<(ostream& os, const Msg& msg) {
        msg.print(os);
        return os;
    }
};

class EmailMsg : public Msg {
private:
    static int n;
    unsigned int ID;
    string srcAddr, dstAddr;
public:
    EmailMsg(const string &info, string s, string d);
    string getType() const override; 
    string getOrigem();
    string getDest();
    void print(ostream& os) const override; 
    string serialize() override; 
};


class MobileMsg : public Msg {
private:
    static int n;
    unsigned int ID;
    string srcPhoneNo, dstPhoneNo;
public:
    MobileMsg(const string &info, string src, string dst);
    string getType() const override; 
    string getNumOrigem();
    string getNumDest(); 
    
    void print(ostream& os) const override; 
    string serialize() override; 
};
#endif
