#include <cstddef>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>
#include <stdexcept>
#include <fstream>
#include <sstream>
using namespace std;

enum class TipoInst {
    INC,     
    DEC,      
    IF_GOTO   
};

struct Inst{
    TipoInst tipo;
    string var;
    string dest;
    string instbase;
    };
struct Prog{
    vector<Inst> instrucoes;
    unordered_map<string, size_t> rotulos;
    map<string, long long> memoria;
};
bool LerArgs(int argc, char* argv[],string& camArqv, bool& funcV, Prog& progm){
    int indX = 1;

    for (int i = 1; i < argc; ++i){
        string arg = argv[i];

        if (arg == "-v"){
            funcV = true;
            continue;
        }

        if (camArqv.empty()){
            camArqv = arg;
            continue;
        }
        long long valor = 0;
        try {
            size_t pos = 0;
            valor = stoll(arg, &pos);

            if(pos != arg.size()) {
                cerr<< "Erro: argumento invalido '" << arg << "' era esperado um numero inteiro.\n";
                return false;
            }
            
        } catch (const invalid_argument&) {
            cerr << "Erro: '" << arg << "' nao e um numero valido.\n";
            return false;
        } catch (const out_of_range&) {
            cerr << "Erro: numero '" << arg << "' fora do limite suportado.\n";
            return false;
        }

        if (valor < 0) {
            cerr << "Erro: valor negativo (" << valor
                      << ") nao e permitido na linguagem L.\n";
            return false;
        }
        
        progm.memoria["X" + to_string(indX)] = valor;
        indX++;
    }

    if(camArqv.empty()){
        cerr << "Formato esperado" << argv[0] << "'-v'(opcional) arquivo.l [x1 x2 ...(cada xi sendo apenas o numero)]\n";
    }
    progm.memoria["Y"] = 0;
    return true;
};

bool crgProg(const string& camArqv, Prog& progm){
    ifstream arqv(camArqv);
    if(!arqv.is_open()){
        cerr << "Erro ao abrir arquivo: " << camArqv << "\n";
        return false;
    }

    string linha;
    int numLinha = 0;

    while (getline(arqv,linha)){
        numLinha++;

        if (!linha.empty() && linha.back() == '\r') {
            linha.pop_back();
        }
        size_t inicio = linha.find_first_not_of("\t");
        if (inicio == std::string::npos) {
            continue;
        }
        size_t fim = linha.find_last_not_of(" \t");
        string linhaLimpa = linha.substr(inicio, fim - inicio + 1);

        istringstream iss(linha);
        string token;

        if(!(iss >> token)){
            continue;
        }

        if(token.front() == '[' && token.back() == ']') {
            string nomeRot = token.substr(1, token.size() - 2);
            if(nomeRot.empty()){
                cerr << "Erro na linha" << numLinha << ": rotulo vazio '[]'. \n";
                return false;
            }
            if(progm.rotulos.find(nomeRot) != progm.rotulos.end()) {
                std::cerr << "Erro na linha " << numLinha << ": rotulo duplicado '["
                          << nomeRot << "]'.\n";
                return false;
            }
            progm.rotulos[nomeRot] = progm.instrucoes.size();

            if(!(iss >> token)){
                continue;
            }
        }
        if(token == "IF"){
            string var, op, zero, pGoto, dest, ext;

            if(!(iss >> var >> op >> zero >> pGoto >> dest) || op != "!=" || zero != "0" || pGoto != "GOTO" || (iss >> ext)){
                cerr << "Erro de sintaxe linha n: "<< numLinha << " esperado 'IF <V> != 0 GOTO <L>'.\n";
                return false;
            }
            progm.memoria.emplace(var, 0);
            progm.instrucoes.push_back({TipoInst::IF_GOTO, var, dest, linhaLimpa});
        } else {
            string var = token;
            string seta, varD, sinal, cnstt, ext;

            if(!(iss >> seta >> varD >> sinal >> cnstt)|| seta != "<-" || varD != var || cnstt != "1" || (sinal != "+" && sinal != "-") || (iss >> ext)){
                std::cerr << "Erro de sintaxe linha n: " << numLinha
                          << " esperado '<V> <- <V> + 1' ou '<V> <- <V> - 1'.\n";
                return false;
            }
            TipoInst tipo = (sinal == "+") ? TipoInst::INC : TipoInst::DEC;
            progm.memoria.emplace(var, 0);
            progm.instrucoes.push_back({tipo, var, "", linhaLimpa});
        }
    }
    return true;
};

void imprimVar(const Prog& progm){
    bool primeiro = true;
    for (const auto& par : progm.memoria){
        if(!primeiro) {
            cout << ", ";
        }
        cout << par.first << "=" << par.second;
        primeiro = false;
    }
}

void imprimSnap(const Prog& progm, int passo, const Inst& instr){
    cout << "Passo " << passo << ": " << instr.instbase << "|";
    imprimVar(progm);
    cout << "\n";
}

void execProg(Prog& progm, bool funcV){
    size_t pc = 0;
    int passo = 0;

    if(funcV){
        cout << "Inicio |";
        imprimVar(progm);
        cout << "\n";
    }

    while(pc < progm.instrucoes.size()){
        const Inst& instr = progm.instrucoes[pc];
        passo++;

        switch(instr.tipo){
            case TipoInst::INC:
                progm.memoria[instr.var]++;
                pc++;
                break;

            case TipoInst::DEC:
                if(progm.memoria[instr.var] > 0){
                    progm.memoria[instr.var]--;
                }
                pc++;
                break;
            case TipoInst::IF_GOTO:
                if(progm.memoria[instr.var] != 0){
                    auto it = progm.rotulos.find(instr.dest);
                    if(it != progm.rotulos.end()){
                        pc = it->second;
                    } else {
                        pc = progm.instrucoes.size();
                    }
                } else {
                    pc++;
                }
                break;
        }
        if(funcV){
            imprimSnap(progm, passo, instr);
        }

    }

}


int main(int argc, char* argv[]) {
    Prog progm;
    string camArqv;
    bool funcV = false;
    if(!LerArgs(argc, argv, camArqv, funcV, progm)){
        return 1;
    }

    if(!crgProg(camArqv, progm)){
        return 1;
    }

    execProg(progm, funcV);

    cout << "Resultado (Y): " << progm.memoria["Y"] << "\n";
    return 0;
}
