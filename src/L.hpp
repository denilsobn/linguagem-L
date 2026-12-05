#ifndef L_HPP
#define L_HPP

#include <tuple>
#include <vector>
#include <unordered_map>

using namespace std;

const int INF = 1e6;

// next_instruction -> instrucao atual
// Label -> relacionar o Label a um numero da instrução

// tratar caso onde vai para um label que não existe

class LanguageL {
    public:

    int curr_instruction;
    int y;
    int size;
    unordered_map<string, int> Z;
    unordered_map<string, int> Label;
    unordered_map<string, int> X;

    LanguageL(unordered_map<string, int> X, int size) {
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
            return go_to(ins_parts[1], ins_parts.back(), ins_parts[3]);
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
            X[V]--;
        }
        else if (V[0] == 'Z') {
            Z[V]--;
        }
        else if (V == "V"){
            y = max(y, y-1);
        }
        curr_instruction++;
        return 1;
    }

    void register_label(string L, int i) {
        Label[L] = i;
    }

    bool go_to(string V, string L, string v) {
        int value = stoi(v);

        if (V[0] == 'X' && X[V] != 0) {

            if (Label[L] == 0) {
                curr_instruction = size + 1;
            }
            else curr_instruction = Label[L];
            
            return 1;
        }
        else if (V[0] == 'Z' && Z[V] != 0) {

            if (Label[L] == 0) {
                curr_instruction = size + 1;
            }
            else curr_instruction = Label[L];

            return 1;
        }

        curr_instruction++;

        return 0;

    }


};

#endif

