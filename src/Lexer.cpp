#include "Analyzer.hpp"
#include <windows.h>
#include <fstream>
#include <iomanip>
#include <sstream>
namespace compiler31 {
static string utf8(const std::wstring& s) {
    if (s.empty()) return {};
    int size = static_cast<int>(s.size());
    int n = WideCharToMultiByte(CP_UTF8,0,s.data(),size,nullptr,0,nullptr,nullptr);
    string result(n,' ');
    WideCharToMultiByte(CP_UTF8,0,s.data(),size,result.data(),n,nullptr,nullptr);
    return result;
}
std::wstring decode(const string& bytes) {
    if (bytes.empty()) return {};
    if (bytes.size() > INT_MAX) throw std::runtime_error("源文件过大。");
    int size = static_cast<int>(bytes.size());
    int n = MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,bytes.data(),size,nullptr,0);
    if (!n) throw std::runtime_error("读文件错误：源文件必须使用 UTF-8。");
    std::wstring result(n,L' ');
    MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,bytes.data(),size,result.data(),n);
    if (result.front() == 0xfeff) result.erase(0,1);
    return result;
}
static const vector<string> labels = {"","id","num","空白","+","-","*","/","(",")","∨","∧","¬",";","rop","rop","","",":="};
static int nextState(int state, wchar_t c) {
    bool letter = (c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z');
    bool digit = c >= L'0' && c <= L'9';
    bool space = c == L' ' || c == L'\t' || c == L'\n' || c == L'\r';
    switch (state) {
    case 1: return letter || digit ? 1 : -1;
    case 2: return digit ? 2 : -1;
    case 3: return space ? 3 : -1;
    case 14: case 16: return c == L'=' ? 15 : -1;
    case 17: return c == L'=' ? 18 : -1;
    case 0: {
        if (letter) return 1;
        if (digit) return 2;
        if (space) return 3;
        static const std::wstring singles = L"+-*/()∨∧¬;";
        auto pos = singles.find(c);
        if (pos != singles.npos) return 4 + static_cast<int>(pos);
        if (c == L'<' || c == L'>') return 14;
        if (c == L'=' || c == L'!') return 16;
        if (c == L':') return 17;
    }
    }
    return -1;
}
vector<Token> scan(const std::wstring& source) {
    static const std::set<string> keywords = {"if","then","else","while","do","True","False"};
    vector<Token> tokens;
    int line = 1, column = 1;
    for (size_t start = 0; start < source.size();) {
        int state = 0, accepted = -1;
        size_t probe = start, end = start;
        while (probe < source.size()) {
            state = nextState(state, source[probe]);
            if (state < 0) break;
            ++probe;
            if (!labels[state].empty()) { accepted = state; end = probe; }
        }
        if (accepted < 0) {
            wchar_t c = source[start];
            string display = utf8(source.substr(start,1));
            WORD type = 0;
            GetStringTypeW(CT_CTYPE1,&c,1,&type);
            if ((type & C1_CNTRL) || (c >= 0xd800 && c <= 0xdfff) || c == 0xfeff) {
                std::ostringstream code;
                code << "U+" << std::hex << std::uppercase << std::setw(4) << std::setfill('0') << int(c);
                display = code.str();
            }
            string detail = probe > start ? "运算符 「"+display+"」 后缺少 '='。" : "非法字符 「"+display+"」。";
            throw LexicalError("词法错误：第 "+std::to_string(line)+" 行，第 "+std::to_string(column)+" 列："+detail);
        }
        if (accepted != 3) {
            string word = utf8(source.substr(start,end-start));
            string kind = accepted == 1 && keywords.count(word) ? word : labels[accepted];
            tokens.push_back({kind,word,line,column});
        }
        while (start < end) {
            wchar_t c = source[start++];
            if (c == L'\r' || c == L'\n') {
                if (c == L'\r' || start < 2 || source[start-2] != L'\r') ++line;
                column = 1;
            } else ++column;
        }
    }
    tokens.push_back({"$","",line,column});
    return tokens;
}
static string stateName(int s) { return s < 0 ? "qd" : "q"+std::to_string(s); }
void exportDfa(const fs::path& directory) {
    fs::create_directories(directory);
    std::ofstream table(directory/"DFA.md"), diagram(directory/"DFA.svg");
    table.exceptions(std::ios::badbit | std::ios::failbit);
    diagram.exceptions(std::ios::badbit | std::ios::failbit);
    diagram <<
#include "DfaDiagram.inc"
        ;
    const std::wstring representatives = L"a0 +-*/()∨∧¬;<=!:@";
    const vector<string> classes = {"字母","数字","空白","+","-","*","/","(",")","∨","∧","¬",";","< 或 >","=","!",":","其他"};
    table << "# 文法 3-1 的词法最小 DFA\n\n![最小 DFA 图](DFA.svg)\n\n"
          << "初态 q0，死状态 qd。最长匹配识别 id 后查询关键字表。\n\n| 状态 | 接受类别 |";
    for (const auto& name : classes) table << " " << name << " |";
    table << "\n|---|---|";
    for (size_t i=0; i<classes.size(); ++i) table << "---|";
    for (int state=-1; state<static_cast<int>(labels.size()); ++state) {
        table << "\n| " << stateName(state) << " | " << (state<0 ? "" : labels[state]) << " |";
        for (auto c : representatives) table << " " << stateName(nextState(state,c)) << " |";
    }
    table << "\n\n## 最小性\n\n不同输出类别可立即区分。q14 与 q15 可由后缀 = 区分。"
          << "非接受状态 q0 可接字母得到 id，q16、q17 接等号分别输出 rop、:=，qd 永不接受。"
          << "20 个状态均可达且两两可区分。\n";
    table.close();
    diagram.close();
}
}
