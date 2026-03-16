#pragma once

namespace opt {

class Optimizer {
public:
    void runDeadCodeElimination();
    void runConstantFolding();
    void runLoopUnrolling();
};

} // namespace opt
