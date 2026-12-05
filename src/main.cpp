#include <iostream>
#include <unordered_map>
#include <sstream>
#include <fstream>
#include <vector>
#include "L.hpp"

using namespace std;

int main(int argc, char* argv[]) {

    // guardado as entradas da forma Xi
    unordered_map<string, int> X;
    fstream arquivo("../commands/soma.txt");

    if (!arquivo.is_open()) {
        cerr << "falha: arquivo não encontrado\n";
        return 0;
    }

    // tratamento da entrada
    // -------------------------------------------------

    for (int i = 1; i < argc; i++) {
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
            string L = to_string(parts[0][1]);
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