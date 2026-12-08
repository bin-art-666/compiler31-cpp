#include "Analyzer.hpp"
#include <algorithm>
#include <queue>

namespace compiler31 {
static bool nonterminal(const string& symbol) {
    return symbol == "S'" || symbol == "S" || symbol == "E";
}
// 文法 3-1 没有空产生式，因此 FIRST 只需查看右部第一个符号。
static void computeSets(SymbolSets& first, SymbolSets& follow) {
    SymbolSets previous;
    do {
        previous = first;
        for (const auto& rule : rules) {
            const string& symbol = rule.right.front();
            if (nonterminal(symbol)) first[rule.left].insert(first[symbol].begin(),first[symbol].end());
            else first[rule.left].insert(symbol);
        }
    } while (first != previous);
    follow["S'"].insert("$");
    do {
        previous = follow;
        for (const auto& rule : rules) {
            for (size_t i=0; i<rule.right.size(); ++i) {
                const auto& symbol = rule.right[i];
                if (!nonterminal(symbol)) continue;
                auto& result = follow[symbol];
                if (i+1 == rule.right.size()) {
                    result.insert(follow[rule.left].begin(),follow[rule.left].end());
                } else {
                    const string& next = rule.right[i+1];
                    if (nonterminal(next)) result.insert(first[next].begin(),first[next].end());
                    else result.insert(next);
                }
            }
        }
    } while (follow != previous);
}
static ItemSet closure(ItemSet items) {
    std::queue<Item> pending;
    for (auto item : items) pending.push(item);
    while (!pending.empty()) {
        auto [rule,dot] = pending.front();
        pending.pop();
        const auto& right = rules[rule].right;
        if (dot == static_cast<int>(right.size())) continue;
        for (int i=0; i<static_cast<int>(rules.size()); ++i) {
            Item added{i,0};
            if (rules[i].left == right[dot] && items.insert(added).second) pending.push(added);
        }
    }
    return items;
}
static string actionName(Action action) {
    return action.kind == 'a' ? "acc" : string(1,action.kind)+std::to_string(action.argument);
}
SlrTable::SlrTable() {
    computeSets(first,follow);
    vector<string> symbols = terminals;
    symbols.pop_back(); // EOF 没有出边
    symbols.push_back("S");
    symbols.push_back("E");
    states.push_back(closure({{0,0}}));
    for (size_t i=0; i<states.size(); ++i) {
        transitions.emplace_back();
        for (const auto& symbol : symbols) {
            ItemSet moved;
            for (auto [rule,dot] : states[i]) {
                const auto& right = rules[rule].right;
                if (dot < static_cast<int>(right.size()) && right[dot] == symbol) moved.insert({rule,dot+1});
            }
            if (moved.empty()) continue;
            ItemSet target = closure(moved);
            auto found = std::find(states.begin(),states.end(),target);
            int index = static_cast<int>(found-states.begin());
            if (found == states.end()) states.push_back(target);
            transitions[i][symbol] = index;
        }
    }
    const std::map<string,int> shiftPriority = {{";",3},{"else",4},{"∨",10},{"∧",20},{"rop",40},{"+",50},{"-",50},{"*",60},{"/",60}};
    const std::map<int,int> reducePriority = {{2,2},{3,2},{4,2},{5,3},{6,50},{7,50},{8,60},{9,60},{10,70},{14,40},{15,10},{16,20},{17,30}};
    actions.resize(states.size());
    for (size_t i=0; i<states.size(); ++i) {
        auto& row = actions[i];
        for (const auto& [symbol,target] : transitions[i])
            if (!nonterminal(symbol)) row[symbol] = {'s',target};
        for (auto [rule,dot] : states[i]) {
            if (dot != static_cast<int>(rules[rule].right.size())) continue;
            if (rule == 0) { row["$"] = {'a',0}; continue; }
            for (const string& symbol : terminals) {
                if (!follow[rules[rule].left].count(symbol)) continue;
                Action reduce{'r',rule};
                auto [it,inserted] = row.emplace(symbol,reduce);
                if (inserted) continue;
                Action shift = it->second;
                if (shift.kind != 's') throw std::logic_error("未处理的归约/归约冲突");
                int sp = shiftPriority.at(symbol), rp = reducePriority.at(rule);
                if (sp <= rp) it->second = reduce;
                string reason;
                if (symbol == "else") reason = "else 匹配最近的未配对 if";
                else if (symbol == ";" && rule != 5) reason = "顺序语句先组成分支或循环体";
                else if (sp == rp) reason = "同级左结合";
                else reason = sp > rp ? "后续运算符优先" : "当前产生式优先";
                conflicts.push_back("| I"+std::to_string(i)+" | "+symbol+" | "+actionName(shift)+" / "+
                    actionName(reduce)+" | "+actionName(it->second)+" | "+reason+" |");
            }
        }
    }
}
void SlrTable::write(std::ostream& out) const {
    out << "# 文法 3-1 的 SLR(1) 分析表\n\n共有 " << states.size() << " 个 LR(0) 项目集，原始 ACTION 有 "
        << conflicts.size() << " 个移进／归约冲突。\n\n## 产生式\n\n";
    for (size_t i=0; i<rules.size(); ++i) {
        out << "- r" << i << "　" << rules[i].left << " →";
        for (const auto& s : rules[i].right) out << " " << s;
        out << "\n";
    }
    out << "\n## FIRST 与 FOLLOW\n\n";
    for (const auto& [name,values] : first) {
        out << "- " << name << "　FIRST = { ";
        for (const auto& s : values) out << s << " ";
        out << "}，FOLLOW = { ";
        for (const auto& s : follow.at(name)) out << s << " ";
        out << "}\n";
    }
    out << "\n## 冲突处理\n\n| 状态 | 符号 | 原动作 | 采用 | 原因 |\n|---|---|---|---|---|\n";
    for (const auto& entry : conflicts) out << entry << "\n";
    out << "\n## ACTION 和 GOTO\n\n| 状态 |";
    for (const auto& s : terminals) out << s << "|";
    out << "S|E|\n|---|";
    for (size_t i=0; i<terminals.size()+2; ++i) out << "---|";
    for (size_t i=0; i<states.size(); ++i) {
        out << "\n| " << i << " |";
        for (const auto& s : terminals) {
            auto found = actions[i].find(s);
            if (found != actions[i].end()) out << actionName(found->second);
            out << "|";
        }
        for (const auto& s : {"S","E"}) {
            auto found = transitions[i].find(s);
            if (found != transitions[i].end()) out << found->second;
            out << "|";
        }
    }
    out << "\n\n## LR(0) 项目集与状态转移\n";
    for (size_t i=0; i<states.size(); ++i) {
        out << "\n### I" << i << "\n\n";
        for (auto [rule,dot] : states[i]) {
            out << "- [" << rule << "] " << rules[rule].left << " →";
            const auto& right = rules[rule].right;
            for (int j=0; j<=static_cast<int>(right.size()); ++j) {
                if (j == dot) out << " ·";
                if (j < static_cast<int>(right.size())) out << " " << right[j];
            }
            out << "\n";
        }
        for (const auto& [symbol,target] : transitions[i]) out << "- " << symbol << " → I" << target << "\n";
    }
}
}
