#include <iostream>
#include <vector>
#include <cmath>
#include "interface.h"
#include "definition.h"
#include "src.hpp"
#include "runtime.h"

int main() {
    oj::Description desc = oj::small;

    std::cout << "Generating tasks for small testcase..." << std::endl;
    try {
        auto tasks = oj::detail::runtime::generate_work(desc);
        std::cout << "SUCCESS: Generated " << tasks.size() << " valid tasks" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "FAILED: " << e.what() << std::endl;
    }

    return 0;
}
