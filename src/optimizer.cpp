#include "optimizer.h"
#include <iostream>

namespace opt {

void Optimizer::runDeadCodeElimination() {
    std::cout << "[optimizer] Dead Code Elimination pass completed (demo).\n";
}

void Optimizer::runConstantFolding() {
    std::cout << "[optimizer] Constant Folding pass completed (demo).\n";
}

void Optimizer::runLoopUnrolling() {
    std::cout << "[optimizer] Loop Unrolling pass completed (demo).\n";
}

} // namespace opt
