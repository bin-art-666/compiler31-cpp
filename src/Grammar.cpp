#include "Analyzer.hpp"
namespace compiler31 {
const vector<string> terminals = {"id",":=","if","then","else","while","do",";","+","-","*","/","(",")","num","rop","∨","∧","¬","True","False","$"};
const vector<Rule> rules = {
    {"S'", {"S"}},
    {"S", {"id", ":=", "E"}},
    {"S", {"if", "E", "then", "S"}},
    {"S", {"if", "E", "then", "S", "else", "S"}},
    {"S", {"while", "E", "do", "S"}},
    {"S", {"S", ";", "S"}},
    {"E", {"E", "+", "E"}},
    {"E", {"E", "-", "E"}},
    {"E", {"E", "*", "E"}},
    {"E", {"E", "/", "E"}},
    {"E", {"-", "E"}},
    {"E", {"(", "E", ")"}},
    {"E", {"id"}},
    {"E", {"num"}},
    {"E", {"E", "rop", "E"}},
    {"E", {"E", "∨", "E"}},
    {"E", {"E", "∧", "E"}},
    {"E", {"¬", "E"}},
    {"E", {"True"}},
    {"E", {"False"}}
};
}
