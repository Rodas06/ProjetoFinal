#ifndef MSG_H
#define MSG_H
#include <string>
#include <iostream>
#include <utility>
using namespace std;
class Msg {
protected:
    string info;
    bool enviada = false;
public:
    Msg(const string &info);
    virtual ~Msg() = default;
    virtual void getType() const = 0;
    virtual void print() const = 0;  
    virtual string serialize() = 0;
};

class EmailMsg : public Msg {
private:
    static int n;
    unsigned int ID;
    string srcAddr, dstAddr;
public:
    EmailMsg(const string &info, string s, string d): Msg(info), ID(++n), srcAddr(std::move(s)), dstAddr(std::move(d)){}
    void getType() const override {
        cout << "Mensagem enviada por email." << endl;
    }
    string getOrigem(){return srcAddr;}
    string getDest(){return dstAddr;}
    void print() const override {
        cout << "ID: " << ID << ", Tipo: Email, Origem: " << srcAddr << ", Destino: " << dstAddr << ", Conteudo: " << info << endl;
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
    void getType() const override {
        cout << "Mensagem enviada por SMS." << endl;
    }
    string getNumOrigem(){return srcPhoneNo;}
    string getNumDest(){return dstPhoneNo;}
};

#endif
