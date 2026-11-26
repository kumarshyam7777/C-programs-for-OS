#include <stdio.h>

int main() {
    int n, tq;
    
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int pid[n], arrival[n], burst[n], remaining[n];
    int waiting[n], turnaround[n], completion[n];
    
    printf("Enter Arrival Time and Burst Time:\n");
    for(int i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("P%d Arrival Time: ", pid[i]);
        scanf("%d", &arrival[i]);
        printf("P%d Burst Time: ", pid[i]);
        scanf("%d", &burst[i]);
        remaining[i] = burst[i];
    }

    printf("Enter Time Quantum: ");
    scanf("%d", &tq);

    int time = 0, completed = 0;

    printf("\nGantt Chart:\n");

    while(completed < n) {
        int done = 1;

        for(int i = 0; i < n; i++) {

            if(arrival[i] <= time && remaining[i] > 0) {
                done = 0;

                printf("| P%d ", pid[i]);

                if(remaining[i] > tq) {
                    time += tq;
                    remaining[i] -= tq;
                }
                else {
                    time += remaining[i];
                    completion[i] = time;
                    remaining[i] = 0;
                    completed++;
                }
            }
        }

        if(done == 1)
            time++;
    }

    printf("|\n\n");

    float totalWT = 0, totalTAT = 0;

    printf("PID\tAT\tBT\tCT\tTAT\tWT\n");

    for(int i = 0; i < n; i++) {
        turnaround[i] = completion[i] - arrival[i];
        waiting[i] = turnaround[i] - burst[i];

        totalWT += waiting[i];
        totalTAT += turnaround[i];

        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               pid[i], arrival[i], burst[i],
               completion[i], turnaround[i], waiting[i]);
    }

    printf("\nAverage Waiting Time = %.2f", totalWT/n);
    printf("\nAverage Turnaround Time = %.2f\n", totalTAT/n);

    return 0;
}