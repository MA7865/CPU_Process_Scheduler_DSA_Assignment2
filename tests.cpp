
#include <iostream>
#include <string>
#include "Scheduler.h"

using namespace std;

int passed = 0;
int failed = 0;

// Check whether a test passes or fails
void check(bool condition, string testName) {
    if (condition) {
        cout << "[PASS] " << testName << endl;
        passed++;
    }
    else {
        cout << "[FAIL] " << testName << endl;
        failed++;
    }
}

// Check whether the internal MinHeap is valid
void checkHeap(const Scheduler& scheduler, string testName) {
    if (!scheduler.getReadyQueue().isValidHeap()) {
        check(false, testName);
    }
}
// Display final results
void printSummary() {
    cout << "\n========== TEST SUMMARY ==========\n";
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;
    cout << "Total:  " << passed + failed << endl;
    cout << "==================================\n";
}

// TEST 1: Add a valid process
void testValidProcess() {
    Scheduler scheduler;

    AddResult result = scheduler.addProcess(1, 3, 10);
    checkHeap(scheduler, "Heap valid after insertion");

    check(result == AddResult::OK, "Adding a valid process");
}

// TEST 2: Reject invalid PIDs
void testInvalidPID() {
    Scheduler scheduler;

    AddResult result = scheduler.addProcess(0, 3, 10);
    checkHeap(scheduler, "Heap valid after rejecting PID 0");
    check(result == AddResult::INVALID_PID, "Rejecting PID 0");

    AddResult resultGreater = scheduler.addProcess(10000, 5, 90);
    checkHeap(scheduler, "Heap valid after rejecting PID 10000");
    check(resultGreater == AddResult::INVALID_PID,
          "Rejecting PID greater than 9999");
}

// TEST 3: Reject invalid priority
void testInvalidPriority() {
    Scheduler scheduler;

    AddResult result = scheduler.addProcess(1, 0, 10);
    checkHeap(scheduler, "Heap valid after invalid priority");

    check(result == AddResult::INVALID_PRIORITY,
          "Rejecting priority 0");
}

// TEST 4: Reject invalid burst time
void testInvalidBurst() {
    Scheduler scheduler;

    AddResult result = scheduler.addProcess(1, 3, 0);
    checkHeap(scheduler, "Heap valid after invalid burst time");

    check(result == AddResult::INVALID_BURST,
          "Rejecting burst time 0");
}

// TEST 5: Reject process with duplicate ID
void testDuplicateID() {
    Scheduler scheduler;

    scheduler.addProcess(1, 7, 90);
    checkHeap(scheduler, "Heap valid after first insertion");

    AddResult result = scheduler.addProcess(1, 2, 3);
    checkHeap(scheduler, "Heap valid after duplicate rejection");

    check(result == AddResult::DUPLICATE_PID,
          "Rejecting duplicate PID");
}

// TEST 6: Reject process if queue is full
void testFullQueue() {
    Scheduler scheduler;

    // Insert 100 processes and check heap after every insertion
    for (int i = 1; i <= 100; i++) {
        scheduler.addProcess(i, i, 1);
        checkHeap(scheduler, "Heap valid after insertion " + to_string(i));
    }

    AddResult result = scheduler.addProcess(101, 101, 1);
    checkHeap(scheduler, "Heap valid after full queue rejection");

    check(result == AddResult::QUEUE_FULL,
          "Rejecting a process if the queue is full");
}

// TEST 7: Higher-priority process executes first
void testPriorityScheduling() {
    Scheduler scheduler;

    scheduler.addProcess(1, 5, 10);
    checkHeap(scheduler, "Heap valid after inserting P1");

    scheduler.addProcess(2, 1, 20);
    checkHeap(scheduler, "Heap valid after inserting P2");

    scheduler.addProcess(3, 3, 15);
    checkHeap(scheduler, "Heap valid after inserting P3");

    Process nextProcess;
    bool executed = scheduler.executeNext(nextProcess);
    checkHeap(scheduler, "Heap valid after extraction");

    check(executed && nextProcess.pid == 2,
          "Highest-priority process executes first");
}

// TEST 8: Equal priorities follow FCFS
void testFIFOTieBreaking() {
    Scheduler scheduler;

    scheduler.addProcess(1, 2, 10);
    checkHeap(scheduler, "Heap valid after inserting P1");

    scheduler.addProcess(2, 2, 15);
    checkHeap(scheduler, "Heap valid after inserting P2");

    Process nextProcess;
    bool executed = scheduler.executeNext(nextProcess);
    checkHeap(scheduler, "Heap valid after first extraction");

    check(executed && nextProcess.pid == 1,
          "FCFS order for equal priorities");
}

// TEST 9: Viewing next process does not remove it
void testViewNext() {
    Scheduler scheduler;

    scheduler.addProcess(1, 3, 10);
    checkHeap(scheduler, "Heap valid after inserting P1");

    scheduler.addProcess(2, 1, 20);
    checkHeap(scheduler, "Heap valid after inserting P2");

    Process nextProcess;
    bool viewed = scheduler.viewNext(nextProcess);
    checkHeap(scheduler, "Heap valid after viewing next process");

    check(viewed && nextProcess.pid == 2 &&
          scheduler.waitingCount() == 2,
          "Viewing next process does not remove it");
}

// TEST 10: Reject execution from an empty queue
void testEmptyQueueExecution() {
    Scheduler scheduler;
    Process nextProcess;

    bool executed = scheduler.executeNext(nextProcess);
    checkHeap(scheduler, "Heap valid after empty queue extraction attempt");

    check(!executed, "Cannot execute from an empty queue");
}

// TEST 11: Reusing PID after execution
void testPIDReuseAfterExecution() {
    Scheduler scheduler;

    scheduler.addProcess(7, 2, 10);
    checkHeap(scheduler, "Heap valid after inserting PID 7");

    Process executedProcess;
    scheduler.executeNext(executedProcess);
    checkHeap(scheduler, "Heap valid after executing PID 7");

    AddResult result = scheduler.addProcess(7, 3, 20);
    checkHeap(scheduler, "Heap valid after reusing PID 7");

    check(result == AddResult::OK,
          "Reusing PID after previous process executes");
}

// TEST 12: Queue becomes empty after executing all processes
void testQueueEmptyAfterExecution() {
    Scheduler scheduler;

    scheduler.addProcess(1, 3, 10);
    checkHeap(scheduler, "Heap valid after inserting P1");

    scheduler.addProcess(2, 1, 20);
    checkHeap(scheduler, "Heap valid after inserting P2");

    Process p;

    scheduler.executeNext(p);
    checkHeap(scheduler, "Heap valid after first execution");

    scheduler.executeNext(p);
    checkHeap(scheduler, "Heap valid after second execution");

    check(scheduler.isEmpty() && scheduler.waitingCount() == 0,
          "Queue becomes empty after executing all processes");
}

// TEST 13: Run All simulation
void testRunAllSimulation() {
    Scheduler scheduler;

    scheduler.addProcess(1, 3, 5);
    checkHeap(scheduler, "Heap valid after inserting P1");

    scheduler.addProcess(2, 1, 4);
    checkHeap(scheduler, "Heap valid after inserting P2");

    scheduler.addProcess(3, 2, 7);
    checkHeap(scheduler, "Heap valid after inserting P3");

    scheduler.addProcess(4, 1, 2);
    checkHeap(scheduler, "Heap valid after inserting P4");

    scheduler.runAll();

    checkHeap(scheduler, "Heap valid after Run All");

    check(scheduler.isEmpty() && scheduler.waitingCount() == 0,
          "Run All executes every process and empties queue");
}

int main() {
    cout << "\nCPU SCHEDULER TEST SUITE\n\n";

    testValidProcess();
    testInvalidPID();
    testInvalidPriority();
    testInvalidBurst();
    testDuplicateID();
    testFullQueue();
    testPriorityScheduling();
    testFIFOTieBreaking();
    testViewNext();
    testEmptyQueueExecution();
    testPIDReuseAfterExecution();
    testQueueEmptyAfterExecution();
    testRunAllSimulation();

    printSummary();

    return 0;
}
