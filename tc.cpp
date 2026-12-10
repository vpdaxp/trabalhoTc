#include <cstddef>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>
#include <stdexcept>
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
                      << ") nao e permitido na Linguagem L.\n";
            return false;
        }
        
        progm.memoria["X" + to_string(indX)] = valor;
        indX++;
    }

    if(camArqv.empty()){
        cerr << "Formato esperado" << argv[0] << "'-V'(opcional) arquivo.l [x1 x2 ...(cada xi sendo apenas o numero)]\n";
    }
    progm.memoria["Y"] = 0;
    return true;
};

int main(int argc, char* argv[]) {
    return 0;
}
