#ifndef SJF_H
#define SJF_H

#include <vector>
#include <climits>
#include "SCHEDULER.h"

class SJF : public Scheduler {
private:
    bool preemptive;

public:
    SJF(bool preemptive) : preemptive(preemptive) {}

    void run(std::vector<PCB>& processes) override {
        if (preemptive) {
            runSRTF(processes);
        } else {
            runNonPreemptive(processes);
        }
    }

    std::string name() const override {
        return preemptive ? "SRTF" : "SJF";
    }

private:
    void runNonPreemptive(std::vector<PCB>& processes) {

        int completed = 0;
        int currentTime = 0;
        int n = processes.size();

        while (completed < n) {

            int idx = -1;
            int minBurst = INT_MAX;

            for (int i = 0; i < n; i++) {

                if (processes[i].state != State::TERMINATED &&
                    processes[i].arrivalTime <= currentTime &&
                    processes[i].burstTime < minBurst) {

                    minBurst = processes[i].burstTime;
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

            currentTime += p.burstTime;

            p.remainingTime = 0;
            p.completionTime = currentTime;
            p.state = State::TERMINATED;

            completed++;
        }
    }

    void runSRTF(std::vector<PCB>& processes) {

        int completed = 0;
        int currentTime = 0;
        int n = processes.size();

        for (auto& p : processes) {
            p.remainingTime = p.burstTime;
        }

        while (completed < n) {

            int idx = -1;
            int minRemaining = INT_MAX;

            for (int i = 0; i < n; i++) {

                if (processes[i].state != State::TERMINATED &&
                    processes[i].arrivalTime <= currentTime &&
                    processes[i].remainingTime > 0 &&
                    processes[i].remainingTime < minRemaining) {

                    minRemaining = processes[i].remainingTime;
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

            p.remainingTime--;
            currentTime++;

            if (p.remainingTime == 0) {
                p.completionTime = currentTime;
                p.state = State::TERMINATED;
                completed++;
            } else {
                p.state = State::READY;
            }
        }
    }
};

#endif
