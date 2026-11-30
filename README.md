## User Instructions

### Running the Program

After compiling and launching the CPU Process Scheduler, the main menu displays seven available operations. Enter the corresponding option number to perform an operation.

### Menu Operations

| Option | Operation | Description |
|---|---|---|
| 1 | Add Process | Add a new process by entering its ID, priority and burst time. |
| 2 | Execute Next Process | Execute and remove the highest-priority waiting process. |
| 3 | View Next Process | View the next scheduled process without removing it. |
| 4 | Display Ready Queue | Display all waiting processes in scheduling order without modifying the queue. |
| 5 | Run All (Simulate) | Execute all waiting processes and display their scheduling metrics. |
| 6 | Scheduler Status | Display the number of waiting processes, maximum capacity, available slots and queue status. |
| 7 | Exit | Terminate the program. |

### Input Requirements

- Process ID must be an integer between 1 and 9999.
- Process IDs must be unique among waiting processes.
- Priority must be a positive integer.
- A smaller priority number represents a higher scheduling priority.
- Burst time must be a positive integer.
- Processes with equal priorities execute in their insertion order.
- The ready queue supports a maximum of 100 processes.
- Menu choices must be integers between 1 and 7.

Invalid numeric inputs are rejected, and the user is prompted again. Invalid process values, duplicate IDs, full queues and empty queues are handled with appropriate messages.

### Example Usage

Add the following processes using menu option 1:

| Process ID | Priority | Burst Time |
|---|---|---|
| 1 | 3 | 5 |
| 2 | 1 | 4 |
| 3 | 2 | 7 |
| 4 | 1 | 2 |

Select option 4 to display the ready queue.

Expected execution order: P2 → P4 → P3 → P1.

Select option 5 to execute all processes and view the scheduling simulation.

| PID | Start | Finish | Waiting Time | Turnaround Time |
|---|---|---|---|---|
| 2 | 0 | 4 | 0 | 4 |
| 4 | 4 | 6 | 4 | 6 |
| 3 | 6 | 13 | 6 | 13 |
| 1 | 13 | 18 | 13 | 18 |

- Average Waiting Time: 5.75 time units
- Average Turnaround Time: 10.25 time units

All processes are assumed to arrive at time zero. Scheduling is non-preemptive, meaning each process completes its entire burst time before the next process executes.

After the simulation, select option 6 to confirm that the ready queue is empty. Select option 7 to exit the program.