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
    virtual void print() const = 0;  
    virtual string serialize() = 0;
    friend ostream& operator<<(ostream& os, const Msg& msg) {
        msg.print();
        return os;
    }
};

class EmailMsg : public Msg {
private:
    static int n;
    unsigned int ID;
    string srcAddr, dstAddr;
public:
    EmailMsg(const string &info, string s, string d): Msg(info), ID(++n), srcAddr(std::move(s)), dstAddr(std::move(d)){}
    string getType() const override {
        return "Email";
    }
    string getOrigem(){return srcAddr;}
    string getDest(){return dstAddr;}
    void print(ostream& os) const override {
        os << "ID: " << ID << endl << "Tipo:" << getType() << endl << "Origem:" << srcAddr 
        << "Destino: " << dstAddr << endl << "Conteudo: " << info << endl;
    }
    string serialize() override {
        return "email," + info + "," + srcAddr + "," + dstAddr;
    }
};


class MobileMsg : public Msg {
private:
    static int n;
    unsigned int ID;
    string srcPhoneNo, dstPhoneNo;
public:
    MobileMsg(const string &info, string src, string dst) : Msg(info), ID(++n), srcPhoneNo(std::move(src)), dstPhoneNo(std::move(dst)){}
    string getType() const override {
        return "SMS";
    }
    string getNumOrigem(){return srcPhoneNo;}
    string getNumDest(){return dstPhoneNo;}
    
    void print(ostream& os) const override {
        os << "ID: " << ID << endl << "Tipo:" << getType() << endl << "Origem:" << srcPhoneNo 
        << "Destino: " << dstPhoneNo << endl << "Conteudo: " << info << endl;
    }
    string serialize() override {
        return "sms," + info + "," + srcPhoneNo + "," + dstPhoneNo;
    }
};
#endif
