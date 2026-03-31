#pragma once
#include <vector>
#include <algorithm>
#include <random>
#include <cmath>

namespace oj {

auto generate_tasks(const Description &desc) -> std::vector <Task> {
    std::vector<Task> tasks;
    tasks.reserve(desc.task_count);

    // Use min values to ensure constraints are met
    double avg_exec = (double)desc.execution_time_sum.min / desc.task_count;
    double avg_pri = (double)desc.priority_sum.min / desc.task_count;

    // Clamp averages to single ranges
    avg_exec = std::max((double)desc.execution_time_single.min, std::min((double)desc.execution_time_single.max, avg_exec));
    avg_pri = std::max((double)desc.priority_single.min, std::min((double)desc.priority_single.max, avg_pri));

    time_t total_exec = 0;
    priority_t total_pri = 0;

    for (task_id_t i = 0; i < desc.task_count; ++i) {
        Task task;

        // Assign execution time close to average
        if (i < desc.task_count - 1) {
            task.execution_time = (time_t)avg_exec;
        } else {
            // Last task: adjust to hit the target exactly
            time_t remaining = desc.execution_time_sum.min > total_exec ?
                              (desc.execution_time_sum.min - total_exec) : desc.execution_time_single.min;
            task.execution_time = std::max(desc.execution_time_single.min,
                                          std::min(desc.execution_time_single.max, remaining));
        }
        total_exec += task.execution_time;

        // Assign priority close to average
        if (i < desc.task_count - 1) {
            task.priority = (priority_t)avg_pri;
        } else {
            // Last task: adjust to hit the target exactly
            priority_t remaining = desc.priority_sum.min > total_pri ?
                                  (desc.priority_sum.min - total_pri) : desc.priority_single.min;
            task.priority = std::max(desc.priority_single.min,
                                    std::min(desc.priority_single.max, remaining));
        }
        total_pri += task.priority;

        // Set launch time to 0
        task.launch_time = 0;

        // Calculate minimum deadline
        double work_time = (double)task.execution_time / std::pow(desc.cpu_count, PublicInformation::kAccel);
        double min_time = PublicInformation::kStartUp + PublicInformation::kSaving + work_time;

        task.deadline = std::max(desc.deadline_time.min, (time_t)std::ceil(min_time) + 1);
        task.deadline = std::min(task.deadline, desc.deadline_time.max);

        tasks.push_back(task);
    }

    return tasks;
}

} // namespace oj

namespace oj {

auto schedule_tasks(time_t time, std::vector <Task> list, const Description &desc) -> std::vector<Policy> {
    static task_id_t task_id = 0;
    const task_id_t first_id = task_id;
    const task_id_t last_id = task_id + list.size();
    task_id += list.size();

    // Simple greedy: Launch all new tasks with all available CPUs
    std::vector<Policy> policies;

    // Give each task equal share of CPUs
    if (list.size() > 0) {
        cpu_id_t cpu_per_task = desc.cpu_count / list.size();
        if (cpu_per_task == 0) cpu_per_task = 1;

        for (task_id_t id = first_id; id < last_id; ++id) {
            policies.push_back(Launch{cpu_per_task, id});
        }
    }

    return policies;
}

} // namespace oj
