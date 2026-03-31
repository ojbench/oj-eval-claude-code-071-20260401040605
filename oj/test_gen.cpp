#include <iostream>
#include <cmath>
#include "interface.h"
#include "definition.h"

int main() {
    oj::Description desc = oj::small;

    std::cout << "Testing small testcase:" << std::endl;
    std::cout << "cpu_count: " << desc.cpu_count << std::endl;
    std::cout << "task_count: " << desc.task_count << std::endl;
    std::cout << "deadline_time: [" << desc.deadline_time.min << ", " << desc.deadline_time.max << "]" << std::endl;
    std::cout << "execution_time_single: [" << desc.execution_time_single.min << ", " << desc.execution_time_single.max << "]" << std::endl;
    std::cout << "execution_time_sum: [" << desc.execution_time_sum.min << ", " << desc.execution_time_sum.max << "]" << std::endl;

    // Test one task
    oj::Task task;
    task.launch_time = 0;
    task.execution_time = 1; // minimum
    task.priority = 10;

    double work_time = (double)task.execution_time / std::pow(desc.cpu_count, oj::PublicInformation::kAccel);
    double min_time = task.launch_time + oj::PublicInformation::kStartUp +
                      oj::PublicInformation::kSaving + work_time;

    std::cout << "\nTest task with exec_time=1:" << std::endl;
    std::cout << "work_time: " << work_time << std::endl;
    std::cout << "min_time: " << min_time << std::endl;
    std::cout << "ceil(min_time) + 1: " << (size_t)std::ceil(min_time) + 1 << std::endl;

    task.deadline = (size_t)std::ceil(min_time) + 1;

    double check = task.launch_time +
                   oj::PublicInformation::kStartUp +
                   oj::PublicInformation::kSaving +
                   (double)task.execution_time / std::pow(desc.cpu_count, oj::PublicInformation::kAccel);

    std::cout << "task.deadline: " << task.deadline << std::endl;
    std::cout << "check value: " << check << std::endl;
    std::cout << "check >= deadline: " << (check >= task.deadline ? "YES (FAIL)" : "NO (PASS)") << std::endl;

    return 0;
}
