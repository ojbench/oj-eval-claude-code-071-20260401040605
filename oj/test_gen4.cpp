#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include "interface.h"
#include "definition.h"
#include "src.hpp"

int main() {
    oj::Description desc = oj::small;

    std::cout << "Generating tasks for small testcase..." << std::endl;
    auto tasks = oj::generate_tasks(desc);

    std::cout << "Generated " << tasks.size() << " tasks" << std::endl;

    // Sort by launch time
    std::sort(tasks.begin(), tasks.end(), [](const oj::Task& a, const oj::Task& b) {
        return a.launch_time < b.launch_time;
    });

    // Check each task
    size_t total_exec = 0;
    size_t total_pri = 0;
    for (size_t i = 0; i < tasks.size(); ++i) {
        auto& task = tasks[i];
        total_exec += task.execution_time;
        total_pri += task.priority;

        double check = task.launch_time +
                       oj::PublicInformation::kStartUp +
                       oj::PublicInformation::kSaving +
                       (double)task.execution_time / std::pow(desc.cpu_count, oj::PublicInformation::kAccel);

        if (check >= task.deadline) {
            std::cout << "Task " << i << " FAILS: "
                      << "launch=" << task.launch_time
                      << ", exec=" << task.execution_time
                      << ", deadline=" << task.deadline
                      << ", check=" << check
                      << std::endl;
            return 1;
        }

        if (task.deadline < desc.deadline_time.min || task.deadline > desc.deadline_time.max) {
            std::cout << "Task " << i << " FAILS deadline range check: deadline=" << task.deadline
                      << " not in [" << desc.deadline_time.min << ", " << desc.deadline_time.max << "]" << std::endl;
            return 1;
        }

        if (task.execution_time < desc.execution_time_single.min || task.execution_time > desc.execution_time_single.max) {
            std::cout << "Task " << i << " FAILS exec range check: exec=" << task.execution_time
                      << " not in [" << desc.execution_time_single.min << ", " << desc.execution_time_single.max << "]" << std::endl;
            return 1;
        }

        if (task.priority < desc.priority_single.min || task.priority > desc.priority_single.max) {
            std::cout << "Task " << i << " FAILS priority range check: priority=" << task.priority
                      << " not in [" << desc.priority_single.min << ", " << desc.priority_single.max << "]" << std::endl;
            return 1;
        }

        if (task.launch_time >= task.deadline) {
            std::cout << "Task " << i << " FAILS: launch_time >= deadline" << std::endl;
            return 1;
        }
    }

    std::cout << "All tasks pass individual checks" << std::endl;
    std::cout << "Total execution time: " << total_exec << " (range: [" << desc.execution_time_sum.min << ", " << desc.execution_time_sum.max << "])" << std::endl;
    std::cout << "Total priority: " << total_pri << " (range: [" << desc.priority_sum.min << ", " << desc.priority_sum.max << "])" << std::endl;

    if (total_exec < desc.execution_time_sum.min || total_exec > desc.execution_time_sum.max) {
        std::cout << "FAILS: Total execution time out of range" << std::endl;
        return 1;
    }

    if (total_pri < desc.priority_sum.min || total_pri > desc.priority_sum.max) {
        std::cout << "FAILS: Total priority out of range" << std::endl;
        return 1;
    }

    std::cout << "SUCCESS: All checks pass" << std::endl;
    return 0;
}
