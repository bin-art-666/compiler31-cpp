#pragma once
#include <filesystem>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>
namespace compiler31 {
namespace fs = std::filesystem;
using std::string;
using std::vector;
struct Token { string kind, text; int line, column; };
struct LexicalError : std::runtime_error { using runtime_error::runtime_error; };
vector<Token> scan(const std::wstring& source);
std::wstring decode(const string& bytes);
void exportDfa(const fs::path& directory);
struct Rule { string left; vector<string> right; };
extern const vector<Rule> rules;
extern const vector<string> terminals;
struct Action { char kind; int argument; };
using Item = std::pair<int,int>; // 产生式编号和圆点位置
using ItemSet = std::set<Item>;
using SymbolSets = std::map<string,std::set<string>>;
struct SlrTable {
    vector<ItemSet> states;
    vector<std::map<string,int>> transitions;
    vector<std::map<string,Action>> actions;
    SymbolSets first, follow;
    vector<string> conflicts;
    SlrTable();
    void write(std::ostream& out) const;
};
bool analyze(const vector<Token>& tokens, const SlrTable& table);
}
