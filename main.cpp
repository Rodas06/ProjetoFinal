// Programa de teste incremental — PPO Projeto Final
//
// Instruções:
//   1. Implemente as classes pedidas nos seus próprios ficheiros .h / .cpp.
//   2. Vá activando cada passo (mude #if 0  para  #if 1) à medida que
//      tiver o código correspondente a compilar e a funcionar.
//   3. Adicione os novos .cpp ao CMakeLists.txt conforme indicado aí.
//
// Ordem sugerida: Passo 1 → 2 → 3 → 4 → 5 → 6

#include <iostream>
#include <string>
#include "User.h"
#include "Msg.h"
#include "NetworkSocket.h"
#include <fstream>
#include <vector>
#include <memory>
using namespace std;
   // necessário a partir do Passo 5

// Descomente quando criar os ficheiros:
// #include "User.h"
// #include "Msg.h"

using namespace std;
void InfoUser(vector<User> &utilizadores){
    string nome, email, telemovel;
    cout << "Introduza o nome do utilizador: ";
    getline(cin, nome);

    cout << "Introduza o email do utilizador: ";
    getline(cin,email);

    cout << "Introduza o telemóvel do utilizador: ";
    getline(cin, telemovel);

    User user(nome, email, telemovel);
    utilizadores.push_back(user);
    cout << "Utilizador adicionado com sucesso!" << endl;
}
void FileInput(vector<User> &utilizadores){
    string file;
    cout << "Nome do ficheiro de utilizadores CSV: ";
    getline(cin, file);
    /*cin.clear();
    cin.ignore();*/
    

    ifstream ficheiro(file);
    string linha;

    if (ficheiro.is_open()) {
        int cont = 0;
        while (getline(ficheiro, linha)) {
            if(linha.empty()) continue; // Ignorar linhas vazias
            size_t pos1 = linha.find(',');
            size_t pos2 = linha.find(',', pos1 + 1);
        
        if(pos1 != string::npos && pos2 != string::npos) {
            string nome = linha.substr(0, pos1);
            string email = linha.substr(pos1 + 1, pos2 - pos1 - 1);
            string telemovel = linha.substr(pos2 + 1);

            utilizadores.emplace_back(nome, email, telemovel);
            cont++;
        }
    }
        cout << cont << " Utilizadores carregados com sucesso" << endl;
        ficheiro.close();
    } else {
        cout << "Erro ao abrir o ficheiro." << endl;
    }
}
void printInfo(vector <User> &utilizadores) {
    for (const auto &u : utilizadores) {
        cout << "Nome: " << u.getNome() << ", Email: " << u.getEmail() << ", Telemóvel: " << u.getTelemovel() << endl;
    }
}
void criarMensagem(vector<Msg*> &mensagens) {
    int tipo;
    cout << "Tipo de mensagem (1-Email, 2-SMS): ";
    cin >> tipo;
    cin.ignore();
    string texto, rem, dest;
    cout << "Mensagem:";
    getline(cin, texto);
    if (tipo == 1) {
        cout << "Email do/a remetente: ";
        getline(cin, rem);
        cout << "Email do/a destinatario/a:";
        getline(cin, dest);
        mensagens.push_back(new EmailMsg(texto, rem, dest));
    } else if (tipo == 2) {
        cout << "Telemovel do/a remetente: ";
        getline(cin, rem);
        cout << "Telemovel do/a destinatario/a: ";
        getline(cin, dest);
        mensagens.push_back(new MobileMsg(texto, rem, dest));
    }
    else {
        cout << "Erro. Tipo de mensagem invalido" << endl;
    }
}
void FileMsgInput(vector<Msg*> &mensagens) {
    string file;
    cout << "Nome do ficheiro de mensagens CSV: ";
    getline(cin, file);

    ifstream ficheiro(file);
    string linha;
    if (ficheiro.is_open()) {
        int cont = 0;
        while (getline(ficheiro, linha)) {
            if(linha.empty()) continue;
            size_t p1 = linha.find(',');
            size_t p2 = linha.find(',', p1 + 1);
            size_t p3 = linha.find(',', p2 + 1);

            if (p1 != string::npos && p2 != string::npos && p3 != string::npos) {
                string tipo = linha.substr(0, p1);
                string info = linha.substr(p1 + 1, p2 - p1 - 1);
                string src = linha.substr(p2 + 1, p3 - p2 - 1);
                string dst = linha.substr(p3 + 1);
                if (tipo == "email") {
                    mensagens.push_back(new EmailMsg(info, src, dst));
                    cont ++;
                }
                else if (tipo == "sms") {
                    mensagens.push_back(new MobileMsg(info, src, dst));
                    cont ++;
                }
            }
        }
        ficheiro.close();
        cout << cont << " Mensagens carregadas com sucesso" << endl;
        
    }
    else{
        cout << "Erro ao abrir o ficheiro." << endl;
    }
}

int main() {
#if 1
#endif
    // =========================================================
    // PASSO 2 — Classes EmailMsg e MobileMsg
    // Descomente o #include "Msg.h" no topo e active este bloco
    // quando tiver as duas classes a compilar.
    // =========================================================
#if 1
    cout << "\n--- Emails ---\n";
    cout << m1 << "\n" << m2 << "\n" << m3 << "\n";
    // IDs esperados: #1, #2, #3

    cout << "\n--- SMS ---\n";
    cout << s1 << "\n" << s2 << "\n" << s3 << "\n";
    // IDs esperados: #1000, #1001, #1002
#endif
    // =========================================================
    // PASSO 3 — Polimorfismo: vector<Msg*>
    // Active quando o Passo 2 estiver a funcionar.
    //
    // ATENÇÃO: use sempre 'new' para criar os objectos — ficam
    // guardados no heap e o ponteiro mantém-se válido dentro do
    // vector. No final, liberta a memória com 'delete'.
    // =========================================================
#if 0
    vector<Msg*> mensagens;
    mensagens.push_back(new EmailMsg("aa@ua.pt",   "bb@ua.pt",   "Email na lista"));
    mensagens.push_back(new MobileMsg("912345678", "987654321",  "SMS na lista"));
    mensagens.push_back(new EmailMsg("cc@ua.pt",   "dd@ua.pt",   "Outro email"));
    mensagens.push_back(new MobileMsg("933333333", "944444444",  "Outro SMS"));

    cout << "\n--- Todas as mensagens (polimorfismo) ---\n";
    for (Msg* m : mensagens) {
        cout << *m << "\n";     // chama printMsg() do tipo correcto
    }

    // Verifique também getType():
    for (Msg* m : mensagens) {
        cout << "Tipo: " << m->getType() << "\n";
    }

    for (Msg* m : mensagens) delete m;
    mensagens.clear();
#endif


    // =========================================================
    // PASSO 4 — Menu interactivo e gestão de utilizadores/mensagens
    // (Parte B — introdução pelo teclado)
    // Active quando iniciar a Parte B.
    // =========================================================
#if 0
    vector<User>  utilizadores;
    vector<Msg*>  pendentes;    // mensagens ainda não enviadas
    vector<Msg*>  enviadas;     // mensagens já enviadas (Parte C)

    int opcao = -1;
    while (opcao != 0) {
        cout << "\n=== Menu ===\n"
             << "1. Adicionar utilizador (teclado)\n"
             << "2. Carregar utilizadores de ficheiro CSV\n"
             << "3. Listar utilizadores\n"
             << "4. Adicionar mensagem (teclado)\n"
             << "5. Carregar mensagens de ficheiro CSV\n"
             << "6. Listar mensagens pendentes\n"
             << "7. Enviar mensagens pendentes\n"   // activar no Passo 6
             << "8. Listar mensagens enviadas\n"    // activar no Passo 6
             << "0. Sair\n"
             << "Opcao: ";
        cin >> opcao;
        cin.ignore();

        if (opcao == 1) {
            InfoUser(utilizadores);
            // TODO: ler nome, email, telefone e fazer push_back em 'utilizadores'

        } else if (opcao == 2) {
            FileInput(utilizadores);
            // TODO: pedir nome do ficheiro e carregar utilizadores (Passo 5)

        } else if (opcao == 3) {
            for (const User& u : utilizadores)
                cout << u << "\n";

        } else if (opcao == 4) {
            criarMensagem(pendentes);
            // TODO: perguntar tipo (Email/SMS), ler campos e push_back em 'pendentes'
            // Lembre-se de usar 'new EmailMsg(...)' ou 'new MobileMsg(...)'

        } else if (opcao == 5) {
            FileMsgInput(pendentes);
            // TODO: pedir nome do ficheiro e carregar mensagens (Passo 5)

        } else if (opcao == 6) {
            if (pendentes.empty())
                cout << "Nao ha mensagens pendentes.\n";
            for (Msg* m : pendentes)
                cout << *m << "\n";

        } else if (opcao == 7) {
                if(pendentes.empty()){
                    cout << "Nenhuma mensagem para enviar." << endl;
                    continue;
                }
                NetworkSocket cliente(0);     // porta 0 = SO escolhe uma porta livre
                if (!cliente.isValid()) {
                    cerr << "Erro ao criar socket.\n";
                    continue;
                }
                if(!cliente.setRemoteAddress("127.0.0.1", 5000)) {
                    cerr << "Erro ao definir endereco remoto.\n";
                    continue;
                }
                ofstream logFile("mensagens.log", ios::app);
                for(Msg* m : pendentes) {
                    string texto = m->serialize();
                    if(cliente.send(texto)) {
                        cout << "Enviada: " << *m << "\n";
                        logFile << texto << "\n";
                        enviadas.push_back(m); 
                    }
                    else {
                        cout << "Erro ao enviar mensagem" << endl;
                    }
                }
                pendentes.clear(); // Limpa a lista de mensagens pendentes, mas não apaga
                logFile.close();
            // TODO: enviar via sockets (Passo 6)

        } else if (opcao == 8) {
            if (enviadas.empty())
                cout << "Nenhuma mensagem enviada ainda.\n";
            for (Msg* m : enviadas)
                cout << *m << "\n";
        }
    }

    for (Msg* m : pendentes) delete m;
    for (Msg* m : enviadas)  delete m;
#endif


    // =========================================================
    // PASSO 5 — Leitura de ficheiros CSV
    // (Parte B — carregamento a partir de ficheiro)
    //
    // O formato dos ficheiros CSV (separador, colunas, como distinguir
    // EmailMsg de MobileMsg, ...) é uma decisão de projecto sua.
    // Defina o formato, documente-o e crie ficheiros de teste.
    // =========================================================
#if 0
    // Exemplo de esqueleto para leitura de utilizadores:
    //
    // ifstream f("users.csv");
    // string linha;
    // while (getline(f, linha)) {
    //     // partir 'linha' nos campos (use stringstream ou find/substr)
    //     // criar User e push_back em 'utilizadores'
    // }

    // Exemplo de esqueleto para leitura de mensagens:
    //
    // ifstream f("mensagens.csv");
    // string linha;
    // while (getline(f, linha)) {
    //     // 1.º campo indica o tipo ("email" ou "sms")
    //     // criar EmailMsg ou MobileMsg com 'new' e push_back em 'pendentes'
    // }
#endif


    // =========================================================
    // PASSO 6 — Envio via sockets e registo em log
    // (Parte C)
    //
    // Antes de activar este bloco:
    //   1. Adicione ao CMakeLists.txt (ver instruções lá dentro):
    //        ../Codigo\ Sockets\ II/Linux/NetworkSocket.cpp
    //   2. Inclua o header no topo deste ficheiro:
    //        #include "NetworkSocket.h"
    //   3. Corra o servidor numa janela separada:
    //        ./servidor   (compilado de 'Codigo Sockets II')
    // =========================================================
#if 0
    NetworkSocket cliente(0);   // porta 0 = SO escolhe uma porta livre
    if (!cliente.isValid()) {
        cerr << "Erro ao criar socket.\n";
        return 1;
    }
    if (!cliente.setRemoteAddress("127.0.0.1", 5000)) {
        cerr << "Erro ao definir endereco remoto.\n";
        return 1;
    }

    ofstream logFile("mensagens.log", ios::app);

    // Percorre 'pendentes' e envia cada mensagem uma única vez
    for (Msg* m : pendentes) {
        // TODO: converter *m para string (ou JSON)
        string texto = "...";   // substitua pela conversão real

        if (cliente.send(texto)) {
            cout << "Enviada: " << *m << "\n";
            logFile << texto << "\n";

            // TODO: mover m de 'pendentes' para 'enviadas'
            //       (ou marcar com um flag na própria mensagem)
        }
    }
#endif

    return 0;
}
