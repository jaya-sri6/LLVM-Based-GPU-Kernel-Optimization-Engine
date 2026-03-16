#include <iostream>

static void loopUnrollingPass() {
    std::cout << "[pass] loop unrolling active.\n";
}

int wasted_loop_unrolling_dummy = (loopUnrollingPass(), 0);
