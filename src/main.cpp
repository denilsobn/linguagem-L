#include <iostream>
#include <unordered_map>
#include <sstream>
#include <fstream>
#include <vector>
#include "L.hpp"

using namespace std;

void debug(vector<string> s) {

    for (auto e : s) {
        cout << e << "++";
    }
    cout << "\n";

}

int main(int argc, char* argv[]) {

    // guardado as entradas da forma Xi
    unordered_map<string, int> X;
    string funcao = argv[argc-1];
    string path = "../commands/" + funcao + ".txt";
    fstream arquivo(path);

    if (!arquivo.is_open()) {
        cerr << "falha: arquivo não encontrado\n";
        return 0;
    }

    // tratamento da entrada
    // -------------------------------------------------

    for (int i = 1; i < argc - 1; i++) {
        string id = "X" + to_string(i);
        X[id] = stoi(argv[i]);
    }

    string line;
    vector<string> instructions;
    instructions.push_back(" "); // primeira instrucao comecar em 1

    while(getline(arquivo, line)) {
        if (line.size() < 2) continue;
        instructions.push_back(line);
    }

    // -----------------------------------------------

    LanguageL P = LanguageL(X, instructions.size() - 1);

    for (int i = 1; i < (int) instructions.size(); i++) {
        stringstream ss {instructions[i]};

        string temp;
        vector<string> parts;

        while(ss >> temp) {
            parts.push_back(temp);
        }

        // registrar labels
        if (parts[0][0] == '[') {
            string L(1, parts[0][1]);
            P.register_label(L, i);
        }

    }

    while(P.get_n_instruction() <= P.get_size()) {

        stringstream ss {instructions[P.get_n_instruction()]};

        string temp;
        vector<string> parts;

        while(ss >> temp) {
            parts.push_back(temp);
        }

        P.process_ins(parts);
    }

    cout << P.y << "\n";

    return 0;
}