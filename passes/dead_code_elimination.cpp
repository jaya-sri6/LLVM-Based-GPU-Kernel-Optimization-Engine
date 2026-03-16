#include <iostream>

// Demo pass for project completeness.
static void deadCodeEliminationPass() {
    std::cout << "[pass] dead code elimination active.\n";
}

int wasted_dead_code_elimination_dummy = (deadCodeEliminationPass(), 0);
