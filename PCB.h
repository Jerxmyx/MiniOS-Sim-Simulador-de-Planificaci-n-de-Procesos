#ifndef PCB_H
#define PCB_H

enum class State {
    NEW,
    READY,
    RUNNING,
    WAITING,
    TERMINATED
};

struct PCB {
    // Datos de entrada
    int pid;
    int arrivalTime;
    int burstTime;
    int priority;

    // Datos durante la simulacion
    int remainingTime;
    State state;

    // Datos de salida
    int waitingTime;
    int turnaroundTime;
    int responseTime;
    int completionTime;
};

#endif
