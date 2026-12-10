#include <iostream>
#include <map>
#include <sstream>
#include <fstream>
#include <vector>
#include "L.hpp"
#include <string.h>

using namespace std;

void debug(vector<string> s) {

    for (auto e : s) {
        cout << e << "++";
    }
    cout << "\n";

}

int32_t main(int32_t argc, char* argv[]) {

    // guardado as entradas da forma Xi
    map<string, int> X;
    string funcao = argv[argc-1];
    string path = "../commands/" + funcao + ".txt";
    fstream arquivo(path);

    if (!arquivo.is_open()) {
        cerr << "falha: arquivo não encontrado\n";
        return 0;
    }

    // tratamento da entrada
    // -------------------------------------------------

    bool v = 0;

    int i = 1;
    if (strcmp(argv[1], "-v") == 0) {
        v = 1;
        i++;
    }

    for (int j = 1; i < argc - 1; i++, j++) {
        string id = "X" + to_string(j);
        X[id] = stoi(argv[i]);
    }

    string line;
    vector<string> instructions;
    instructions.push_back(" ");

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

        if (parts[0][0] == '[') {
            string L = parts[0];
            P.register_label(L, i);

            if (parts[1] == "IF" && (parts[2][0] == 'Z' || parts[2][0] == 'X')) {
                P.register_var(parts[2]);
            }
            else if (parts[1][0] == 'Z' || parts[1][0] == 'X') {
                P.register_var(parts[1]);
            }
        }

        if (parts[0][0] == 'Z' || parts[0][0] == 'X') {
            P.register_var(parts[0]);
        }

        if (parts[0] == "IF" && (parts[1][0] == 'Z' || parts[1][0] == 'X')) {
            P.register_var(parts[1]);
        }

    }

    if (v) cout << P.var_states() << "\n";

    while(P.get_n_instruction() <= P.get_size()) {

        stringstream ss {instructions[P.get_n_instruction()]};

        string temp;
        vector<string> parts;

        while(ss >> temp) {
            parts.push_back(temp);
        }

        P.process_ins(parts);

        if (v) cout << P.var_states() << "\n";
    }

    cout << "Y = " << P.y << "\n";

    return 0;
}