#ifndef PRIORIDADESSCHEDULER_H
#define PRIORIDADESSCHEDULER_H

#include <climits>
#include <algorithm>
#include <vector>
#include "SCHEDULER.h"

class PriorityScheduler : public Scheduler {
private:
    bool agingEnabled;
    int agingInterval;

public:
    PriorityScheduler(bool agingEnabled, int agingInterval)
        : agingEnabled(agingEnabled), agingInterval(agingInterval) {}

    void run(std::vector<PCB>& processes) override {

        int n = processes.size();
        int currentTime = 0;
        int completed = 0;

        std::vector<int> waitCounter(n, 0);

        while (completed < n) {

            int idx = -1;
            int bestPriority = INT_MAX;

            for (int i = 0; i < n; i++) {

                if (processes[i].state != State::TERMINATED &&
                    processes[i].arrivalTime <= currentTime &&
                    processes[i].priority < bestPriority) {

                    bestPriority = processes[i].priority;
                    idx = i;
                }
            }

            if (idx == -1) {
                currentTime++;
                continue;
            }

            PCB& p = processes[idx];

            p.state = State::READY;
            p.state = State::RUNNING;

            if (p.responseTime == -1) {
                p.responseTime = currentTime - p.arrivalTime;
            }

            int executionTime = p.burstTime;

            currentTime += executionTime;

            p.remainingTime = 0;
            p.completionTime = currentTime;
            p.state = State::TERMINATED;

            completed++;

            if (agingEnabled && agingInterval > 0) {

                for (int i = 0; i < n; i++) {

                    if (i != idx &&
                        processes[i].state != State::TERMINATED &&
                        processes[i].arrivalTime <= currentTime) {

                        waitCounter[i] += executionTime;

                        while (waitCounter[i] >= agingInterval) {
                            processes[i].priority =
                                std::max(0, processes[i].priority - 1);

                            waitCounter[i] -= agingInterval;
                        }
                    }
                }
            }
        }
    }

    std::string name() const override {
        return agingEnabled ? "Prioridades con Aging" : "Prioridades";
    }
};

#endif
