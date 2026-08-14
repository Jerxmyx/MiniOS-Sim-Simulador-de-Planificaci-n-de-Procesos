#ifndef FCFS_H
#define FCFS_H

#include <algorithm>
#include "SCHEDULER.h"

class FCFS : public Scheduler {
public:
    void run(std::vector<PCB>& processes) override {

        std::stable_sort(
            processes.begin(),
            processes.end(),
            [](const PCB& a, const PCB& b) {
                if (a.arrivalTime == b.arrivalTime) {
                    return a.pid < b.pid;
                }
                return a.arrivalTime < b.arrivalTime;
            }
        );

        int currentTime = 0;

        for (auto& p : processes) {

            if (currentTime < p.arrivalTime) {
                currentTime = p.arrivalTime;
            }

            p.state = State::READY;
            p.state = State::RUNNING;

            if (p.responseTime == -1) {
                p.responseTime = currentTime - p.arrivalTime;
            }

            currentTime += p.burstTime;

            p.remainingTime = 0;
            p.completionTime = currentTime;
            p.state = State::TERMINATED;
        }
    }

    std::string name() const override {
        return "FCFS";
    }
};

#endif
