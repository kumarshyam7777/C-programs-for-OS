#include <stdio.h>

struct Process {
    int pid;
    int arrival;
    int burst;
    int completion;
    int turnaround;
    int waiting;
    int isCompleted;
};

int main() {
    int n, time = 0, completed = 0;
    float totalTAT = 0, totalWT = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

    for(int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("\nProcess %d\n", i + 1);
        printf("Arrival Time: ");
        scanf("%d", &p[i].arrival);
        printf("Burst Time: ");
        scanf("%d", &p[i].burst);
        p[i].isCompleted = 0;
    }

    while(completed != n) {
        int shortest = -1;
        int minBurst = 9999;

        for(int i = 0; i < n; i++) {
            if(p[i].arrival <= time && p[i].isCompleted == 0) {
                if(p[i].burst < minBurst) {
                    minBurst = p[i].burst;
                    shortest = i;
                }
            }
        }

        if(shortest == -1) {
            time++;
        } else {
            time += p[shortest].burst;
            p[shortest].completion = time;
            p[shortest].turnaround = p[shortest].completion - p[shortest].arrival;
            p[shortest].waiting = p[shortest].turnaround - p[shortest].burst;
            totalTAT += p[shortest].turnaround;
            totalWT += p[shortest].waiting;
            p[shortest].isCompleted = 1;
            completed++;
        }
    }

    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");

    for(int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n",
            p[i].pid,
            p[i].arrival,
            p[i].burst,
            p[i].completion,
            p[i].turnaround,
            p[i].waiting);
    }

    printf("\nAverage Turnaround Time = %.2f", totalTAT/n);
    printf("\nAverage Waiting Time = %.2f\n", totalWT/n);

    return 0;
}