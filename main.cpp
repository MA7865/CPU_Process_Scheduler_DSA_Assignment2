
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include "Scheduler.h"

using namespace std;


// =====================================================
// 1. SAFE INTEGER INPUT
// =====================================================

bool readInteger(const string& prompt, int& value) {
    while (true) {
        cout << prompt;

        if (!(cin >> value)) {
            if (cin.eof() || cin.bad()) {
                return false;
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid input! Please enter an integer.\n";
            continue;
        }

        string remaining;
        getline(cin, remaining);

        if (remaining.find_first_not_of(" \t\r\v\f") != string::npos) {
            cout << "Invalid input! Please enter an integer.\n";
            continue;
        }

        return true;
    }
}


// =====================================================
// 2. DISPLAY MAIN MENU
// =====================================================

void displayMenu() {
    cout << "\n========================================\n";
    cout << "       CPU PROCESS SCHEDULER\n";
    cout << "========================================\n";
    cout << "1. Add Process\n";
    cout << "2. Execute Next Process\n";
    cout << "3. View Next Process\n";
    cout << "4. Display Ready Queue\n";
    cout << "5. Run All (Simulate)\n";
    cout << "6. Scheduler Status\n";
    cout << "7. Exit\n";
    cout << "========================================\n";
}


// =====================================================
// 3. DISPLAY INDIVIDUAL PROCESS
// =====================================================

void displayProcess(const Process& p) {
    cout << "Process ID : " << p.pid << "\n";
    cout << "Priority   : " << p.priority << "\n";
    cout << "Burst Time : " << p.burstTime << "\n";
}


// =====================================================
// 4. ADD PROCESS AND HANDLE RESULT CODES
// =====================================================

bool handleAddProcess(Scheduler& scheduler) {
    int pid, priority, burstTime;

    cout << "\n========== ADD PROCESS ==========\n";

    if (!readInteger("Enter Process ID (1-9999): ", pid))
        return false;

    if (!readInteger("Enter Priority (smaller = higher priority): ", priority))
        return false;

    if (!readInteger("Enter Burst Time: ", burstTime))
        return false;

    AddResult result = scheduler.addProcess(pid, priority, burstTime);

    switch (result) {
        case AddResult::OK:
            cout << "\nProcess " << pid << " added successfully.\n";
            break;

        case AddResult::INVALID_PID:
            cout << "\nError: Process ID must be between 1 and "
                 << MAX_PID << ".\n";
            break;

        case AddResult::INVALID_PRIORITY:
            cout << "\nError: Priority must be positive.\n";
            break;

        case AddResult::INVALID_BURST:
            cout << "\nError: Burst time must be positive.\n";
            break;

        case AddResult::DUPLICATE_PID:
            cout << "\nError: Process ID " << pid
                 << " is already waiting.\n";
            break;

        case AddResult::QUEUE_FULL:
            cout << "\nError: Ready queue is full.\n";
            break;
    }

    return true;
}


// =====================================================
// 5. EXECUTE NEXT PROCESS
// =====================================================

void handleExecuteNext(Scheduler& scheduler) {
    Process p;

    if (!scheduler.executeNext(p)) {
        cout << "\nError: Ready queue is empty.\n";
        return;
    }

    cout << "\n========== EXECUTED PROCESS ==========\n";
    displayProcess(p);
    cout << "Process completed successfully.\n";
}


// =====================================================
// 6. VIEW NEXT PROCESS
// =====================================================

void handleViewNext(const Scheduler& scheduler) {
    Process p;

    if (!scheduler.viewNext(p)) {
        cout << "\nError: Ready queue is empty.\n";
        return;
    }

    cout << "\n========== NEXT PROCESS ==========\n";
    displayProcess(p);
}


// =====================================================
// 7. DISPLAY READY QUEUE
// =====================================================

void displayReadyQueue(const Scheduler& scheduler) {
    if (scheduler.isEmpty()) {
        cout << "\nReady queue is empty.\n";
        return;
    }

    // Copy the heap to avoid modifying the original queue
    MinHeap temp = scheduler.getReadyQueue();

    Process p;
    int order = 1;

    cout << "\n========== READY QUEUE ==========\n\n";

    cout << left
         << setw(10) << "Order"
         << setw(12) << "PID"
         << setw(12) << "Priority"
         << setw(12) << "Burst Time"
         << "\n";

    cout << string(46, '-') << "\n";

    // Extract processes from the temporary heap
    while (temp.extractMin(p)) {
        cout << left
             << setw(10) << order++
             << setw(12) << p.pid
             << setw(12) << p.priority
             << setw(12) << p.burstTime
             << "\n";
    }

    cout << string(46, '-') << "\n";
    cout << "Total waiting processes: "
         << scheduler.waitingCount() << "\n";
}


// =====================================================
// 8. SCHEDULER STATUS
// =====================================================

void displayStatus(const Scheduler& scheduler) {
    cout << "\n========== SCHEDULER STATUS ==========\n";

    cout << "Waiting Processes : "
         << scheduler.waitingCount() << "\n";

    cout << "Maximum Capacity  : "
         << MAX_CAPACITY << "\n";

    cout << "Available Slots   : "
         << MAX_CAPACITY - scheduler.waitingCount() << "\n";

    cout << "Queue Status      : ";

    if (scheduler.isEmpty()) {
        cout << "EMPTY\n";
    }
    else if (scheduler.isFull()) {
        cout << "FULL\n";
    }
    else {
        cout << "PARTIALLY FILLED\n";
    }
}


// =====================================================
// 9. MAIN PROGRAM
// =====================================================

int main() {
    Scheduler scheduler;
    int choice;

    while (true) {
        displayMenu();

        if (!readInteger("Enter your choice: ", choice)) {
            cout << "\nInput closed. Exiting scheduler.\n";
            return 0;
        }

        switch (choice) {
            case 1:
                if (!handleAddProcess(scheduler)) {
                    cout << "\nInput closed. Exiting scheduler.\n";
                    return 0;
                }
                break;

            case 2:
                handleExecuteNext(scheduler);
                break;

            case 3:
                handleViewNext(scheduler);
                break;

            case 4:
                displayReadyQueue(scheduler);
                break;

            case 5:
                scheduler.runAll();
                break;

            case 6:
                displayStatus(scheduler);
                break;

            case 7:
                cout << "\nExiting CPU Process Scheduler.\n";
                return 0;

            default:
                cout << "\nInvalid choice! Please select 1-7.\n";
        }
    }
}
