#include "ir_analyzer.h"
#include <fstream>
#include <iostream>
#include <regex>

namespace ir {

LLVMIRAnalyzer::LLVMIRAnalyzer(std::string path)
    : irPath(std::move(path)) {}

void LLVMIRAnalyzer::runAnalysis() {
    std::ifstream file(irPath);
    if (!file.is_open()) {
        std::cerr << "[ir_analyzer] unable to open IR file: " << irPath << "\n";
        return;
    }

    std::string line;
    size_t loops = 0;
    size_t casts = 0;
    size_t loadStores = 0;

    std::regex loopRegex("br i1 %.*") ;
    std::regex loadRegex("\\bload\\b");
    std::regex storeRegex("\\bstore\\b");

    while (std::getline(file, line)) {
        if (std::regex_search(line, loopRegex)) {
            loops++;
        }
        if (std::regex_search(line, loadRegex) || std::regex_search(line, storeRegex)) {
            loadStores++;
        }
        if (line.find("@llvm.memcpy") != std::string::npos) {
            casts++;
        }
    }

    std::cout << "[ir_analyzer] loops=" << loops << " load/store ops=" << loadStores << " memcpy-like operations=" << casts << "\n";
}

} // namespace ir
