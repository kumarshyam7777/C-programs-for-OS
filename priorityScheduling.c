#include <stdio.h>

struct Process {
    int pid;
    int arrival;
    int burst;
    int priority;
    int completion;
    int turnaround;
    int waiting;
    int isCompleted;
};

int main() {
    int n;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

    for(int i = 0; i < n; i++) {
        p[i].pid = i + 1;

        printf("\nProcess P%d\n", p[i].pid);

        printf("Arrival Time: ");
        scanf("%d", &p[i].arrival);

        printf("Burst Time: ");
        scanf("%d", &p[i].burst);

        printf("Priority (Lower number = Higher priority): ");
        scanf("%d", &p[i].priority);

        p[i].isCompleted = 0;
    }

    int completed = 0, currentTime = 0;
    float totalTAT = 0, totalWT = 0;

    printf("\nGantt Chart:\n| ");

    while(completed < n) {

        int idx = -1;
        int highestPriority = 9999;

        for(int i = 0; i < n; i++) {

            if(p[i].arrival <= currentTime && p[i].isCompleted == 0) {

                if(p[i].priority < highestPriority) {
                    highestPriority = p[i].priority;
                    idx = i;
                }

                else if(p[i].priority == highestPriority) {
                    if(p[i].arrival < p[idx].arrival) {
                        idx = i;
                    }
                }
            }
        }

        if(idx != -1) {
            printf("P%d | ", p[idx].pid);

            currentTime += p[idx].burst;
            p[idx].completion = currentTime;
            p[idx].turnaround = p[idx].completion - p[idx].arrival;
            p[idx].waiting = p[idx].turnaround - p[idx].burst;

            totalTAT += p[idx].turnaround;
            totalWT += p[idx].waiting;

            p[idx].isCompleted = 1;
            completed++;
        } 
        else {
            currentTime++;
        }
    }

    printf("\n\nProcess\tAT\tBT\tPriority\tCT\tTAT\tWT\n");

    for(int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t\t%d\t%d\t%d\n",
            p[i].pid,
            p[i].arrival,
            p[i].burst,
            p[i].priority,
            p[i].completion,
            p[i].turnaround,
            p[i].waiting
        );
    }

    printf("\nAverage Turnaround Time: %.2f", totalTAT/n);
    printf("\nAverage Waiting Time: %.2f\n", totalWT/n);

    return 0;
}