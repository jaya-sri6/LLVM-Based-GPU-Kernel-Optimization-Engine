#pragma once
#include <string>

namespace ir {

class LLVMIRAnalyzer {
public:
    explicit LLVMIRAnalyzer(std::string irPath);
    void runAnalysis();

private:
    std::string irPath;
};

} // namespace ir
