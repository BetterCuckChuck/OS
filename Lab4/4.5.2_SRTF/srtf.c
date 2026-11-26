#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SORT_BY_ARRIVAL 0
#define SORT_BY_PID     1
#define SORT_BY_REMAIN  2

typedef struct {
    int iPID;
    int iArrival, iBurst, iRemain;
    int iStart, iFinish, iWaiting, iResponse, iTaT;
} PCB;

void inputProcess(int n, PCB P[]) {
    printf("\nGenerated Processes (Arrival in [0, 20], Burst in [2, 12]):\n");
    printf("PID   Arrival   Burst\n");
    for (int i = 0; i < n; i++) {
        int burst = 2 + rand() % 11;
        P[i] = (PCB){.iPID = i + 1, .iArrival = rand() % 21, .iBurst = burst, .iRemain = burst, .iStart = -1};
        printf("P%-4d %-9d %d\n", P[i].iPID, P[i].iArrival, P[i].iBurst);
    }
}

void printProcess(int n, PCB P[]) {
    printf("\nPID   Arr   Burst  Start  Finish  Resp  Wait  TaT\n");
    for (int i = 0; i < n; i++)
        printf("P%-4d %-5d %-6d %-6d %-7d %-5d %-5d %d\n",
               P[i].iPID, P[i].iArrival, P[i].iBurst, P[i].iStart,
               P[i].iFinish, P[i].iResponse, P[i].iWaiting, P[i].iTaT);
}

void exportGanttChart(int n, PCB P[]) {
    printf("\nGantt Chart:\n|");
    for (int i = 0; i < n; i++)
        if (P[i].iPID == 0) printf(" IDLE |");
        else printf(" P%d |", P[i].iPID);
    printf("\n");
    for (int i = 0; i < n; i++)
        printf("%-*d", (P[i].iPID == 0) ? 7 : (P[i].iPID >= 10 ? 6 : 5), P[i].iStart);
    printf("%d\n", P[n - 1].iFinish);
}

void pushProcess(int *n, PCB P[], PCB Q) { P[(*n)++] = Q; }

void removeProcess(int *n, int index, PCB P[]) {
    for (int i = index; i < *n - 1; i++) P[i] = P[i + 1];
    (*n)--;
}

int swapProcess(PCB *P, PCB *Q) {
    PCB tmp = *P; *P = *Q; *Q = tmp;
    return 1;
}

int compareProcess(PCB A, PCB B, int iCriteria) {
    if (iCriteria == SORT_BY_ARRIVAL)
        return (A.iArrival != B.iArrival) ? A.iArrival - B.iArrival : A.iPID - B.iPID;
    if (iCriteria == SORT_BY_REMAIN) {
        if (A.iRemain != B.iRemain) return A.iRemain - B.iRemain;
        return (A.iArrival != B.iArrival) ? A.iArrival - B.iArrival : A.iPID - B.iPID;
    }
    return A.iPID - B.iPID;
}

int partition(PCB P[], int low, int high, int iCriteria) {
    PCB pivot = P[high];
    int i = low - 1;
    for (int j = low; j < high; j++)
        if (compareProcess(P[j], pivot, iCriteria) <= 0)
            swapProcess(&P[++i], &P[j]);
    swapProcess(&P[i + 1], &P[high]);
    return i + 1;
}

void quickSort(PCB P[], int low, int high, int iCriteria) {
    if (low < high) {
        int pi = partition(P, low, high, iCriteria);
        quickSort(P, low, pi - 1, iCriteria);
        quickSort(P, pi + 1, high, iCriteria);
    }
}

void calculateAWT(int n, PCB P[]) {
    double sum = 0;
    for (int i = 0; i < n; i++) sum += P[i].iWaiting;
    printf("\nAverage Waiting Time (AWT)   : %.2f\n", sum / n);
}

void calculateATaT(int n, PCB P[]) {
    double sum = 0;
    for (int i = 0; i < n; i++) sum += P[i].iTaT;
    printf("Average Turnaround Time (ATaT): %.2f\n", sum / n);
}

int main(void) {
    PCB Input[100], ReadyQueue[100], TerminatedArray[100], GanttChart[500];
    int n;
    printf("Please input number of Process: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > 100) return 1;

    srand((unsigned int)time(NULL));
    int iRemain = n, iReady = 0, iTerminated = 0, iGantt = 0;

    inputProcess(n, Input);
    quickSort(Input, 0, n - 1, SORT_BY_ARRIVAL);

    int t = Input[0].iArrival;
    while (iTerminated < n) {
        while (iRemain > 0 && Input[0].iArrival <= t) {
            pushProcess(&iReady, ReadyQueue, Input[0]);
            removeProcess(&iRemain, 0, Input);
        }
        if (iReady == 0) {
            pushProcess(&iGantt, GanttChart, (PCB){.iPID = 0, .iStart = t, .iFinish = Input[0].iArrival});
            t = Input[0].iArrival;
            continue;
        }
        quickSort(ReadyQueue, 0, iReady - 1, SORT_BY_REMAIN);

        PCB *cur = &ReadyQueue[0];
        if (cur->iStart == -1) cur->iStart = t;

        if (iGantt > 0 && GanttChart[iGantt - 1].iPID == cur->iPID && GanttChart[iGantt - 1].iFinish == t)
            GanttChart[iGantt - 1].iFinish = t + 1;
        else
            pushProcess(&iGantt, GanttChart, (PCB){.iPID = cur->iPID, .iStart = t, .iFinish = t + 1});

        cur->iRemain--;
        t++;

        if (cur->iRemain == 0) {
            cur->iFinish = t;
            cur->iResponse = cur->iStart - cur->iArrival;
            cur->iTaT = cur->iFinish - cur->iArrival;
            cur->iWaiting = cur->iTaT - cur->iBurst;
            pushProcess(&iTerminated, TerminatedArray, *cur);
            removeProcess(&iReady, 0, ReadyQueue);
        }
    }

    printf("\n===== SRTF Scheduling =====");
    exportGanttChart(iGantt, GanttChart);
    quickSort(TerminatedArray, 0, iTerminated - 1, SORT_BY_PID);
    printProcess(iTerminated, TerminatedArray);
    calculateAWT(iTerminated, TerminatedArray);
    calculateATaT(iTerminated, TerminatedArray);
    return 0;
}
