#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <vector>
#include <string>
#include "PCB.h"

class Scheduler {
public:
    virtual void run(std::vector<PCB>& processes) = 0;
    virtual std::string name() const = 0;
    virtual ~Scheduler() = default;
};

#endif
