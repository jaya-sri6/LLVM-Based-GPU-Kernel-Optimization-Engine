#include <iostream>

static void constantFoldingPass() {
    std::cout << "[pass] constant folding active.\n";
}

int wasted_constant_folding_dummy = (constantFoldingPass(), 0);
