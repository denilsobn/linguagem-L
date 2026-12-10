#ifndef L_HPP
#define L_HPP

#include <tuple>
#include <vector>
#include <map>

using namespace std;

class LanguageL {
    public:

    int curr_instruction;
    int y;
    int size;
    map<string, int> Z;
    map<string, int> Label;
    map<string, int> X;

    LanguageL(map<string, int> X, int size) {
        this->curr_instruction = 1;
        this->y = 0;
        this->size = size;
        this->X = X;
    }

    int get_n_instruction() { return curr_instruction; }

    int get_size() { return size; }

    bool process_ins(vector<string> ins_parts) {
        
        if (ins_parts[0][0] == '[') {
            ins_parts.erase(ins_parts.begin());
        }

        if (ins_parts[3] == "+") {
            return sum(ins_parts[0]);
        }
        else if (ins_parts[3] == "-") {
            return sub(ins_parts[0]);
        }
        else if (ins_parts[0] == "IF") {
            return go_to(ins_parts[1], ins_parts.back());
        }

        return 0;
    }

    bool sum(string V) {
        if (V[0] == 'X') {
            X[V]++;
        }
        else if (V[0] == 'Z') {
            Z[V]++;
        }
        else if (V == "Y") {
            y++;
        }
        curr_instruction++;
        return 1;
    }

    bool sub(string V) {
        if (V[0] == 'X') {
            X[V] = max(0, X[V] - 1);
        }
        else if (V[0] == 'Z') {
            Z[V] = max(0, Z[V] - 1);
        }
        else if (V == "Y"){
            y = max(0, y-1);
        }

        curr_instruction++;

        return 1;
    }

    void register_label(string L, int i) {
        L.erase(L.begin());
        L.pop_back();
        if (Label[L] == 0) Label[L] = i;
    }

    void register_var(string V) {
        if (V[0] == 'X') X[V];
        else if(V[0] == 'Z') Z[V];
    }

    bool go_to(string V, string L) {

        if (V[0] == 'X' && X[V] != 0) {

            if (Label[L] == 0) Label[L] = size + 1;
            curr_instruction = Label[L];
            
            return 1;
        }
        else if (V[0] == 'Z' && Z[V] != 0) {

            if (Label[L] == 0) Label[L] = size + 1;
            curr_instruction = Label[L];

            return 1;
        }
        else if (V == "Y" && y != 0) {
            
            if (Label[L] == 0) Label[L] = size + 1;
            curr_instruction = Label[L];

            return 1;
        }

        curr_instruction++;

        return 0;

    }

    string var_states() {
        string s = "(" + to_string(curr_instruction) + ", {";
        for (const auto& e : X) {
            s += e.first + " = " + to_string(e.second) + ", ";
        }
        for (const auto& e : Z) {
            s += e.first + " = " + to_string(e.second) + ", ";
        }
        s += "Y = " + to_string(y) + "})";

        return s;
    }

};

#endif

