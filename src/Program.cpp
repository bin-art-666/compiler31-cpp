#include "Analyzer.hpp"
#include <windows.h>
#include <fstream>
#include <sstream>

using namespace compiler31;
static void help() {
    std::cout << "文法 3-1 词法与语法分析器\n"
              << "  Compiler31.exe lex <源文件>      输出单词表\n"
              << "  Compiler31.exe syntax <源文件>   输出单词表和归约顺序\n"
              << "  Compiler31.exe table [文件]      导出 SLR 分析表\n"
              << "  Compiler31.exe dfa <目录>        导出 DFA 图和状态转移表\n";
}
// 宽字符入口保留 Windows 中文路径。
int wmain(int argc, wchar_t* argv[]) {
    SetConsoleOutputCP(CP_UTF8);
    std::wstring mode = argc > 1 ? argv[1] : L"--help";
    try {
        if (mode == L"--help" || mode == L"-h") { help(); return 0; }
        if (mode == L"table" && argc <= 3) {
            SlrTable table;
            if (argc == 2) table.write(std::cout);
            else {
                std::ofstream file{fs::path(argv[2])};
                file.exceptions(std::ios::badbit | std::ios::failbit);
                table.write(file);
                file.close();
            }
            return 0;
        }
        if (mode == L"dfa" && argc == 3) { exportDfa(argv[2]); return 0; }
        if (argc != 3 || (mode != L"lex" && mode != L"syntax")) { help(); return 1; }
        std::ifstream file(fs::path(argv[2]),std::ios::binary);
        if (!file) throw std::runtime_error("文件错误：无法打开指定的源文件。");
        std::ostringstream contents;
        contents << file.rdbuf();
        if (file.bad()) throw std::runtime_error("文件读取失败。");
        auto tokens = scan(decode(contents.str()));
        std::cout << "单词表\n序号\t类别\t单词原文\t行\t列\n";
        int index = 0;
        for (const Token& t : tokens)
            std::cout << ++index << "\t" << t.kind << "\t" << (t.kind == "$" ? "<EOF>" : t.text)
                      << "\t" << t.line << "\t" << t.column << "\n";
        std::cout << "词法分析：通过。\n";
        if (mode == L"syntax" && !analyze(tokens,SlrTable{})) return 3;
        return 0;
    } catch (const LexicalError& error) {
        std::cerr << error.what() << "\n";
        return 2;
    } catch (const std::exception& error) {
        std::cerr << error.what() << "\n";
        return 1;
    }
}
