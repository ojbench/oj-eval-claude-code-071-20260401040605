#include <iostream>
#include <vector>
#include <cmath>
#include "interface.h"
#include "definition.h"
#include "src.hpp"

int main() {
    oj::Description desc = oj::small;

    std::cout << "Generating tasks for small testcase..." << std::endl;
    auto tasks = oj::generate_tasks(desc);

    std::cout << "Generated " << tasks.size() << " tasks" << std::endl;

    // Check each task
    for (size_t i = 0; i < std::min(tasks.size(), 10UL); ++i) {
        auto& task = tasks[i];
        double check = task.launch_time +
                       oj::PublicInformation::kStartUp +
                       oj::PublicInformation::kSaving +
                       (double)task.execution_time / std::pow(desc.cpu_count, oj::PublicInformation::kAccel);

        std::cout << "Task " << i << ": "
                  << "launch=" << task.launch_time
                  << ", exec=" << task.execution_time
                  << ", deadline=" << task.deadline
                  << ", priority=" << task.priority
                  << ", check=" << check
                  << ", valid=" << (check < task.deadline ? "YES" : "NO")
                  << std::endl;

        if (check >= task.deadline) {
            std::cout << "  FAIL: check >= deadline" << std::endl;
            break;
        }
    }

    return 0;
}
