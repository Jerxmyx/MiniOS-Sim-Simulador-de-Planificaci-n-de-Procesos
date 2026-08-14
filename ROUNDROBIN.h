#ifndef ROUNDROBIN_H
#define ROUNDROBIN_H

#include <queue>
#include <vector>
#include <algorithm>
#include "SCHEDULER.h"

class RoundRobin : public Scheduler {
private:
    int quantum;

public:
    RoundRobin(int quantum) : quantum(quantum) {}

    void run(std::vector<PCB>& processes) override {

        int n = processes.size();

        for (auto& p : processes) {
            p.remainingTime = p.burstTime;
        }

        std::queue<int> readyQueue;
        std::vector<bool> inQueue(n, false);

        int currentTime = 0;
        int completed = 0;

        while (completed < n) {

            for (int i = 0; i < n; i++) {

                if (!inQueue[i] &&
                    processes[i].state != State::TERMINATED &&
                    processes[i].arrivalTime <= currentTime) {

                    readyQueue.push(i);
                    inQueue[i] = true;
                    processes[i].state = State::READY;
                }
            }

            if (readyQueue.empty()) {
                currentTime++;
                continue;
            }

            int idx = readyQueue.front();
            readyQueue.pop();
            inQueue[idx] = false;

            PCB& p = processes[idx];
            p.state = State::RUNNING;

            if (p.responseTime == -1) {
                p.responseTime = currentTime - p.arrivalTime;
            }

            int execTime = std::min(quantum, p.remainingTime);

            for (int t = 0; t < execTime; t++) {

                currentTime++;
                p.remainingTime--;

                for (int i = 0; i < n; i++) {

                    if (i != idx &&
                        !inQueue[i] &&
                        processes[i].state != State::TERMINATED &&
                        processes[i].arrivalTime <= currentTime) {

                        readyQueue.push(i);
                        inQueue[i] = true;
                        processes[i].state = State::READY;
                    }
                }
            }

            if (p.remainingTime == 0) {

                p.completionTime = currentTime;
                p.state = State::TERMINATED;
                completed++;

            } else {

                p.state = State::READY;
                readyQueue.push(idx);
                inQueue[idx] = true;
            }
        }
    }

    std::string name() const override {
        return "Round Robin";
    }
};

#endif
