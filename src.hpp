#ifndef _SJTU_CPP_FINAL_CPU_HPP_
#define _SJTU_CPP_FINAL_CPU_HPP_

#include <vector>
#include "task.hpp"

using namespace std;

typedef unsigned int uint;

namespace sjtu {
    // CPU base class, modifications is not allowed.
    class CPU {
    protected:
        CPUState state;
        vector<Task> tasks;

    public:
        CPU() : tasks() {
            state = idle;
        }

        // Add a new task.
        int addTask(const Task &t) {
            tasks.push_back(t);
            return 1;
        }

        // Change the priority of one process, return 1 if success and return 0 if fail.
        int changePriority(uint task_id, uint priority) {
            for (auto &task: tasks)
                if (task.task_id == task_id) {
                    task.priority = priority;
                    return 1;
                }
            return 0;
        }

        virtual pair<CPUState, uint> run() = 0;

        virtual ~CPU() = default;
    };

    // FCFS method based CPU.
    class CPU_FCFS : public CPU {
    public:
        pair<CPUState, uint> run() override {
            for (auto &task : tasks) {
                if (task.time > 0) {
                    task.time--;
                    return {busy, task.task_id};
                }
            }
            return {idle, 0};
        }
    };

    // SRTF method based CPU.
    class CPU_SRTF : public CPU {
    public:
        pair<CPUState, uint> run() override {
            Task* best_task = nullptr;
            for (auto &task : tasks) {
                if (task.time > 0) {
                    if (best_task == nullptr || task.time < best_task->time) {
                        best_task = &task;
                    }
                }
            }
            if (best_task != nullptr) {
                best_task->time--;
                return {busy, best_task->task_id};
            }
            return {idle, 0};
        }
    };

    // priority method based CPU.
    class CPU_PRIORITY : public CPU {
    public:
        pair<CPUState, uint> run() override {
            Task* best_task = nullptr;
            for (auto &task : tasks) {
                if (task.time > 0) {
                    if (best_task == nullptr || task.priority < best_task->priority) {
                        best_task = &task;
                    }
                }
            }
            if (best_task != nullptr) {
                best_task->time--;
                return {busy, best_task->task_id};
            }
            return {idle, 0};
        }
    };
}

#endif