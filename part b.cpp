#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    // Arrays for process details
    int pid[n], bt[n], at[n], rt[n];   // process id, burst, arrival, remaining time
    int wt[n], tat[n], ct[n];          // waiting, turnaround, completion time
    bool done[n];                      // process completion status

    // Input process data
    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;
        cout << "\nProcess " << pid[i] << endl;
        cout << "Arrival time: ";
        cin >> at[i];
        cout << "Burst time: ";
        cin >> bt[i];

        rt[i] = bt[i];   // initially remaining time = burst time
        done[i] = false;
    }

    // Number of processes in first phase
    int k;
    cout << "\nEnter number of processes for first scheduling phase: ";
    cin >> k;

    int phase1, phase2;
    cout << "Select algorithm for first phase (1=FCFS, 2= SJF): ";
    cin >> phase1;
    cout << "Select algorithm for second phase (1=FCFS, 2= SJF): ";
    cin >> phase2;

    int completed = 0;      // number of completed processes
    int currentTime = 0;    // CPU time
    int total_wt = 0, total_tat = 0;

    // Main scheduling loop
    while (completed < n) {
        int idx = -1;
        int minRT = 100000; // large number

        // ---------------- Phase 1 Scheduling ----------------
        if (completed < k) {

            // FCFS (non-preemptive behavior)
            if (phase1 == 1) {
                for (int i = 0; i < k; i++) {
                    if (!done[i] && at[i] <= currentTime) {
                        idx = i;
                        break;
                    }
                }
            }

            // Preemptive SJF (Shortest Remaining Time First)
            else {
                for (int i = 0; i < k; i++) {
                    if (!done[i] && at[i] <= currentTime && rt[i] < minRT) {
                        minRT = rt[i];
                        idx = i;
                    }
                }
            }
        }

        // ---------------- Phase 2 Scheduling ----------------
        else {

            // FCFS
            if (phase2 == 1) {
                for (int i = k; i < n; i++) {
                    if (!done[i] && at[i] <= currentTime) {
                        idx = i;
                        break;
                    }
                }
            }

            // Preemptive SJF
            else {
                for (int i = k; i < n; i++) {
                    if (!done[i] && at[i] <= currentTime && rt[i] < minRT) {
                        minRT = rt[i];
                        idx = i;
                    }
                }
            }
        }

        // If no process is ready, CPU stays idle
        if (idx == -1) {
            currentTime++;
            continue;
        }

        // Execute selected process for ONE unit of time (preemption)
        rt[idx]--;
        currentTime++;

        // If process finishes execution
        if (rt[idx] == 0) {
            done[idx] = true;
            completed++;

            ct[idx] = currentTime;           // completion time
            tat[idx] = ct[idx] - at[idx];    // turnaround time
            wt[idx] = tat[idx] - bt[idx];    // waiting time

            total_wt += wt[idx];
            total_tat += tat[idx];
        }
    }

    // Display results
    cout << "\n=====================================================\n";
    cout << "PID\tAT\tBT\tWT\tTAT\tCT\n";
    cout << "=====================================================\n";
    for (int i = 0; i < n; i++) {
        cout << pid[i] << "\t" << at[i] << "\t" << bt[i]
             << "\t" << wt[i] << "\t" << tat[i] << "\t" << ct[i] << endl;
    }
    cout << "=====================================================\n";

    // Performance metrics
    double avg_wt = (double)total_wt / n;
    double avg_tat = (double)total_tat / n;
    double throughput = (double)n / currentTime;

    cout << "\nAverage Waiting Time: " << avg_wt;
    cout << "\nAverage Turnaround Time: " << avg_tat;
    cout << "\nThroughput: " << throughput << " processes/unit time\n";

    return 0;
}
