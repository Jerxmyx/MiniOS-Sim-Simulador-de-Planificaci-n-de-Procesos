#include <iostream>
#include <vector>

#include "PCB.h"
#include "SCHEDULER.h"
#include "Fcfs.h"
#include "SJF.h"
#include "ROUNDROBIN.h"
#include "Prioridades.h"
#include "METRICes.h"

using namespace std;

vector<PCB> ingresarProcesos() {

    vector<PCB> processes;
    int n;

    do {
        cout << "Cuantos procesos desea ingresar? ";
        cin >> n;

        if (n <= 0) {
            cout << "Ingrese una cantidad mayor que 0.\n";
        }

    } while (n <= 0);

    for (int i = 0; i < n; i++) {

        PCB p;

        p.pid = i + 1;

        cout << "\n--- Proceso " << p.pid << " ---\n";

        do {
            cout << "Tiempo de llegada: ";
            cin >> p.arrivalTime;

            if (p.arrivalTime < 0) {
                cout << "El tiempo de llegada no puede ser negativo.\n";
            }

        } while (p.arrivalTime < 0);

        do {
            cout << "Tiempo de rafaga: ";
            cin >> p.burstTime;

            if (p.burstTime <= 0) {
                cout << "La rafaga debe ser mayor que 0.\n";
            }

        } while (p.burstTime <= 0);

        do {
            cout << "Prioridad (menor numero = mayor prioridad): ";
            cin >> p.priority;

            if (p.priority < 0) {
                cout << "La prioridad no puede ser negativa.\n";
            }

        } while (p.priority < 0);

        p.remainingTime = p.burstTime;
        p.state = State::NEW;
        p.waitingTime = 0;
        p.turnaroundTime = 0;
        p.responseTime = -1;
        p.completionTime = 0;

        processes.push_back(p);
    }

    return processes;
}

int main() {

    cout << "==========================\n";
    cout << "       MiniOS-Sim\n";
    cout << "==========================\n\n";

    vector<PCB> procesosOriginales = ingresarProcesos();

    int opcion;

    do {

        cout << "\n===== PLANIFICACION DE CPU =====\n";
        cout << "1. FCFS\n";
        cout << "2. SJF (no apropiativo)\n";
        cout << "3. SRTF (apropiativo)\n";
        cout << "4. Round Robin\n";
        cout << "5. Prioridades\n";
        cout << "0. Salir\n";
        cout << "Elige una opcion: ";

        cin >> opcion;

        if (opcion == 0) {
            break;
        }

        vector<PCB> processes = procesosOriginales;

        Scheduler* sched = nullptr;

        switch (opcion) {

            case 1:
                sched = new FCFS();
                break;

            case 2:
                sched = new SJF(false);
                break;

            case 3:
                sched = new SJF(true);
                break;

            case 4: {

                int quantum;

                do {
                    cout << "Ingrese el quantum: ";
                    cin >> quantum;

                    if (quantum <= 0) {
                        cout << "El quantum debe ser mayor que 0.\n";
                    }

                } while (quantum <= 0);

                sched = new RoundRobin(quantum);

                break;
            }

            case 5: {

                char aging;
                int interval = 0;

                cout << "Activar aging? (s/n): ";
                cin >> aging;

                bool useAging = (aging == 's' || aging == 'S');

                if (useAging) {

                    do {
                        cout << "Cada cuantas unidades de tiempo mejora la prioridad: ";
                        cin >> interval;

                        if (interval <= 0) {
                            cout << "El intervalo debe ser mayor que 0.\n";
                        }

                    } while (interval <= 0);
                }

                sched = new PriorityScheduler(useAging, interval);

                break;
            }

            default:
                cout << "Opcion invalida.\n";
                continue;
        }

        sched->run(processes);

        Metrics::calculate(processes);

        Metrics::printTable(
            processes,
            sched->name()
        );

        delete sched;

    } while (opcion != 0);

    cout << "\nSaliendo de MiniOS-Sim...\n";

    return 0;
}
