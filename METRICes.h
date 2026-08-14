#ifndef METRICS_H
#define METRICS_H

#include <vector>
#include <iostream>
#include <iomanip>
#include <string>
#include "PCB.h"

class Metrics {
public:

    static void calculate(std::vector<PCB>& processes) {

        for (auto& p : processes) {
            p.turnaroundTime = p.completionTime - p.arrivalTime;
            p.waitingTime = p.turnaroundTime - p.burstTime;
        }
    }

    static double avgTurnaround(const std::vector<PCB>& processes) {

        if (processes.empty()) return 0;

        double sum = 0;

        for (const auto& p : processes) {
            sum += p.turnaroundTime;
        }

        return sum / processes.size();
    }

    static double avgWaiting(const std::vector<PCB>& processes) {

        if (processes.empty()) return 0;

        double sum = 0;

        for (const auto& p : processes) {
            sum += p.waitingTime;
        }

        return sum / processes.size();
    }

    static double avgResponse(const std::vector<PCB>& processes) {

        if (processes.empty()) return 0;

        double sum = 0;

        for (const auto& p : processes) {
            sum += p.responseTime;
        }

        return sum / processes.size();
    }

    static int totalTime(const std::vector<PCB>& processes) {

        int maxCompletion = 0;

        for (const auto& p : processes) {

            if (p.completionTime > maxCompletion) {
                maxCompletion = p.completionTime;
            }
        }

        return maxCompletion;
    }

    static double throughput(const std::vector<PCB>& processes) {

        int time = totalTime(processes);

        if (time == 0) return 0;

        return static_cast<double>(processes.size()) / time;
    }

    static void printTable(
        const std::vector<PCB>& processes,
        const std::string& algName
    ) {

        std::cout << "\n=== Resultados: " << algName << " ===\n";

        std::cout << std::left
                  << std::setw(6) << "PID"
                  << std::setw(10) << "Llegada"
                  << std::setw(10) << "Rafaga"
                  << std::setw(10) << "Espera"
                  << std::setw(10) << "Retorno"
                  << std::setw(12) << "Respuesta"
                  << std::setw(10) << "Final"
                  << "\n";

        for (const auto& p : processes) {

            std::cout << std::left
                      << std::setw(6) << p.pid
                      << std::setw(10) << p.arrivalTime
                      << std::setw(10) << p.burstTime
                      << std::setw(10) << p.waitingTime
                      << std::setw(10) << p.turnaroundTime
                      << std::setw(12) << p.responseTime
                      << std::setw(10) << p.completionTime
                      << "\n";
        }

        std::cout << std::fixed << std::setprecision(2);

        std::cout << "\nPromedio Espera: " << avgWaiting(processes)
                  << "\nPromedio Retorno: " << avgTurnaround(processes)
                  << "\nPromedio Respuesta: " << avgResponse(processes)
                  << "\nThroughput: " << throughput(processes)
                  << " procesos/unidad de tiempo\n";
    }
};

#endif
