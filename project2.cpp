#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
// Structure to represent a process control block
struct PCB {
    string id;
    int priority;
    int burst_time;
    int arrival_time;
    int remaining_time;
    // feel free to add more variables here
    int last_run_time;
    int remaining_quantum;
    string state;

    bool operator==(const PCB& other) const {
        return id == other.id; // Compare by ID (unique)
    }
};

bool compareByPriority(const PCB &a, const PCB &b) {
    if (a.priority == b.priority)
        return a.arrival_time < b.arrival_time;
    return a.priority > b.priority;
}

PCB getHighestPriority(vector<PCB>& readyQueue) {
    return *max_element(readyQueue.begin(), readyQueue.end(),
                        [](const PCB& a, const PCB& b) {
                            return a.priority < b.priority;
                        });
}

// convert P# -> #
auto idNumber = [](const PCB& p) {
    return stoi(p.id.substr(1));
};



void cpuScheduler(vector<PCB> processes, int time_quantum) {

    vector<PCB> readyQueue; // queue for all processes that are ready
    vector<PCB> finished;
    PCB currentProcess; 
    // cpuIdle == true means no current process is running
    bool cpuIdle = true;
    int currentTime = 0;
    int cpuBusyTime = 0;

    string lastProcessId = "Idle";
    int lastPriority = 0;
    int blockStartTime = 0;


    // sort all processes based on priority
    sort(processes.begin(), processes.end(), compareByPriority);
    
    while (finished.size() < processes.size()) {

        // check the list again for processes that have arrived at current time
        for (auto &p: processes) {
            if (p.arrival_time == currentTime) {
                readyQueue.push_back(p);
            }
        }

        // check if there is newest processes in q with higher priority
        if (!cpuIdle && !readyQueue.empty()){
            PCB top = getHighestPriority(readyQueue);
            if (top.priority > currentProcess.priority) {
                // put the currently running process back into ready queue
                readyQueue.push_back(currentProcess);
                // take the top from readyQueue as the new current process
                currentProcess = top;
                // remove one instance of top from readyQueue
                auto it = find(readyQueue.begin(), readyQueue.end(), top);
                if (it != readyQueue.end()) readyQueue.erase(it);
            }
        }

         // check if there is no current process (CPU IDLE)
        if (cpuIdle && !readyQueue.empty()) {
            PCB top = getHighestPriority(readyQueue);
            currentProcess = top;
            // remove the selected process from readyQueue
            auto it = find(readyQueue.begin(), readyQueue.end(), top);
            if (it != readyQueue.end()) readyQueue.erase(it);
            currentProcess.remaining_quantum = time_quantum;
            cpuIdle = false;
        }

        
        // if process finished
        if (!cpuIdle && currentProcess.remaining_time == 0) {
            currentProcess.last_run_time = currentTime;
            // update original process record (by id) so final stats reflect completion
            for (auto &orig : processes) {
                if (orig.id == currentProcess.id) {
                    orig.last_run_time = currentProcess.last_run_time;
                    break;
                }
            }
            finished.push_back(currentProcess);
            cpuIdle = true;
            if (!readyQueue.empty()) {
                PCB top = getHighestPriority(readyQueue);
                currentProcess = top;
                auto it = find(readyQueue.begin(), readyQueue.end(), top);
                if (it != readyQueue.end()) readyQueue.erase(it);
                currentProcess.remaining_quantum = time_quantum;
                cpuIdle = false;
            } else {
                cpuIdle = true;
            }
        }

        // did not finish but quantum expired
        else if (!cpuIdle && currentProcess.remaining_quantum == 0) {
            readyQueue.push_back(currentProcess);
            cpuIdle = true;
            // Immediately schedule next if available
            if (!readyQueue.empty()) {
                PCB top = getHighestPriority(readyQueue);
                currentProcess = top;
                auto it = find(readyQueue.begin(), readyQueue.end(), top);
                if (it != readyQueue.end()) readyQueue.erase(it);
                currentProcess.remaining_quantum = time_quantum;
                cpuIdle = false;
            } else {
                cpuIdle = true;
            }
        }

        // store the current process info at the start of the tick
        string currentId = (cpuIdle ? "Idle" : currentProcess.id);
        int currentPriority = (cpuIdle ? -1 : currentProcess.priority);

        // check if the process (or idle) has changed since last tick
        if (currentId != lastProcessId) {
            // only print if we have a valid block
            if (currentTime > blockStartTime) {
                cout << "Time " << blockStartTime << "-" << currentTime<< ": "
                    << lastProcessId;
                if (lastProcessId != "Idle")
                    cout << " (Priority " << lastPriority << ")";
                cout << endl;
            }
            // start new block
            blockStartTime = currentTime;
            lastProcessId = currentId;
            lastPriority = currentPriority;
        }
        // run the process
        if (!cpuIdle) {
            currentProcess.remaining_time--;
            currentProcess.remaining_quantum--;
            cpuBusyTime++;
        }
        // increment time at the end of the loop
        currentTime++;

    }

    // need to sort proccesses first by p1 - p6
    sort(processes.begin(), processes.end(),
     [&](const PCB& a, const PCB& b) {
         return idNumber(a) < idNumber(b);
     });

    cout << "\nTurnaround Time" << endl;
    for (const auto& p : processes) {
        cout << p.id << " = " << p.last_run_time - p.arrival_time << endl;
    }
    cout << endl;

    cout << "Waiting Time" << endl;
    for (const auto& p : processes) {
        cout << p.id << " = " << p.last_run_time - p.arrival_time - p.burst_time << endl;
    }
    cout << endl;

    cout << "CPU Utilization Time" << endl;
    cout << cpuBusyTime << "/" << currentTime - 1 << endl;

}


int main() {
    string line;
    char dummy;
    int time_quantum;
    vector<PCB> processes;

    // Read time quantum from standard input
    cin >> dummy >> time_quantum;

    // Read processes from standard input
    while (cin >> line) {
        PCB p;
        p.id = line;
        cin >> p.priority >> p.burst_time >> p.arrival_time;
        p.remaining_time = p.burst_time;
        p.last_run_time = -1;
        p.remaining_quantum = time_quantum;
        processes.push_back(p);
    }

    // TODO: Create CPU scheduler simulator
    // You can create any data structures, classes, functions helpers as you wish
    // Do not forget to include comments describing how your simulator works.

    cpuScheduler(processes, time_quantum);

    return 0;
}
