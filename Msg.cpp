#include "Msg.h"

int EmailMsg :: n = 1;
int MobileMsg :: n = 1000;

EmailMsg::EmailMsg(const string &info, string s, string d): Msg(info), ID(n++), srcAddr(std::move(s)), dstAddr(std::move(d)){}
    
string EmailMsg :: getType() const  {
        return "Email";
    }
    
string EmailMsg ::getOrigem(){return srcAddr;}
string EmailMsg ::getDest(){return dstAddr;}

void EmailMsg :: print(ostream& os) const{
        os << "ID: " << ID << endl << "Tipo:" << getType() << endl << "Origem:" << srcAddr
        << endl << "Destino: " << dstAddr << endl << "Conteudo: " << info << endl;
    }
string EmailMsg :: serialize()  {
    return "{\"ID\": " + to_string(ID) + ", \"info\": \"" + info + "\", \"srcAddr\": \"" + srcAddr + "\", \"dstAddr\": \"" + dstAddr + "\"}";
}

MobileMsg::MobileMsg(const string &info, string src, string dst) : Msg(info), ID(n++), srcPhoneNo(std::move(src)), dstPhoneNo(std::move(dst)){}
    
string MobileMsg :: getType() const {
        return "SMS";
    }

string MobileMsg :: getNumOrigem(){return srcPhoneNo;}
string MobileMsg :: getNumDest(){return dstPhoneNo;}
    
void MobileMsg :: print(ostream& os) const {
        os << "ID: " << ID << endl << "Tipo:" << getType() << endl << "Origem:" << srcPhoneNo 
        << endl << "Destino: " << dstPhoneNo << endl << "Conteudo: " << info << endl;
    }
string MobileMsg :: serialize() {
    return "{\"ID\": " + to_string(ID) + ", \"info\": \"" + info + "\", \"srcPhoneNo\": \"" + srcPhoneNo + "\", \"dstPhoneNo\": \"" + dstPhoneNo + "\"}";
}