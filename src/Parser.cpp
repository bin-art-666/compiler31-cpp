#include "Analyzer.hpp"
#include <iomanip>
#include <stack>

namespace compiler31 {
static void reduce(std::stack<int>& states, const SlrTable& table, int number) {
    const Rule& rule = rules.at(number);
    for (size_t n=0; n<rule.right.size(); ++n) states.pop();
    states.push(table.transitions.at(states.top()).at(rule.left));
}
// 在栈副本上尝试归约，过滤掉最终无法移进的候选符号。
static bool canRead(std::stack<int> states, const SlrTable& table, const string& kind) {
    while (true) {
        const auto& row = table.actions.at(states.top());
        auto found = row.find(kind);
        if (found == row.end()) return false;
        if (found->second.kind != 'r') return true;
        reduce(states,table,found->second.argument);
    }
}
bool analyze(const vector<Token>& tokens, const SlrTable& table) {
    std::stack<int> states;
    states.push(0);
    size_t cursor = 0;
    int count = 0;
    std::cout << "归约顺序（依次列出所用产生式）：\n";
    while (true) {
        const Token& token = tokens.at(cursor);
        const auto& row = table.actions.at(states.top());
        auto found = row.find(token.kind);
        if (found == row.end()) {
            string expected;
            for (const auto& symbol : terminals) {
                if (!canRead(states,table,symbol)) continue;
                if (!expected.empty()) expected += "、";
                expected += symbol == "$" ? "文件结束" : symbol;
            }
            string actual = token.kind == "$" ? "文件结束" : "「"+token.text+"」";
            std::cerr << "语法错误：第 " << token.line << " 行，第 " << token.column << " 列：遇到 "
                      << actual << "；此处可接受：" << expected << "。\n";
            std::cout << "语法分析：拒绝。\n";
            return false;
        }
        Action action = found->second;
        if (action.kind == 'a') {
            std::cout << "语法分析：接受（共 " << count << " 次归约）。\n";
            return true;
        }
        if (action.kind == 's') {
            states.push(action.argument);
            ++cursor;
        } else {
            reduce(states,table,action.argument);
            const auto& rule = rules.at(action.argument);
            std::cout << std::setw(3) << ++count << ". r" << std::left << std::setw(2)
                      << action.argument << std::right << " " << rule.left << " →";
            for (const auto& symbol : rule.right) std::cout << " " << symbol;
            std::cout << "\n";
        }
    }
}
}
