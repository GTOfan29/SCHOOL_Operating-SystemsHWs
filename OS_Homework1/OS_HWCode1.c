#include <stdio.h>
#include <string.h>

#define MAX_PROCESSES 10

struct Process{
    int process_id;
    int arrival_time;
    int priority;
    int burst_time;
};

int read_file(const char *filename,struct Process *processes);
void arrival_sort(struct Process processes[],int  n);
///////////////////////////////////////
void sjf(struct Process processes[],int n,int c_times[]);
void prio(struct Process processes[],int n,int c_times[] );
///önce üsttekilerden biri ile array sırası güncellendi
void arrivals(struct Process processes[],int n,int c_times[]);////completion time'lar
void calc_averages(struct  Process processes[],int n,const int c_times[]);///avg turnaround ve avg waiting



int main(int argc, char *argv[]){
    if (argc != 3) {
        printf("Usage: %s <Scheduling Algorithm> <Process File>\n", argv[0]);
        return 1;
    }
    const char *algorithm = argv[1];
    const char *filename = argv[2];

    struct Process processes[MAX_PROCESSES];
    int process_count = read_file(filename,processes);
    if (process_count < 0) {
       return 1;
    }
    int comp_times[process_count];
    arrival_sort(processes,process_count);
    if (strcmp(algorithm, "FCFS") == 0) {
        arrivals(processes,process_count,comp_times);
    } else if (strcmp(algorithm, "SJF") == 0) {
        sjf(processes,process_count,comp_times);
    } else if (strcmp(algorithm, "PRIO") == 0) {
        prio(processes,process_count,comp_times);
    } else {
        printf("Unknown scheduling algorithm: %s\n", algorithm);
        return 1;
    }

    calc_averages(processes,process_count,comp_times);
    return 0;

}
int read_file(const char *filename, struct Process *processes) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return -1;
    }

    int count = 0;
    while (fscanf(file, "%d %d %d %d",
                  &processes[count].process_id,
                  &processes[count].arrival_time,
                  &processes[count].priority,
                  &processes[count].burst_time) == 4) {
        count++;
        if (count >= MAX_PROCESSES) {
            printf("Maximum number of processes (%d) reached.\n", MAX_PROCESSES);
            break;
        }
    }

    fclose(file);
    return count;
}
void arrivals(struct Process processes[],int n,int c_times[]){
    int current_time = 0;
    for (int i = 0; i < n; i++) {
        if (current_time < processes[i].arrival_time) {
            current_time = processes[i].arrival_time;
        }
        current_time += processes[i].burst_time;
        c_times[i]=current_time;
        printf("Process %d Completion Time: %d\n", processes[i].process_id, current_time);
    }
}
void sjf(struct Process processes[],int n,int c_times[]){


       int time = 0;
       int completed = 0;
       int isCompleted[n];
        for (int i = 0; i < n; i++) {
            isCompleted[i] = 0;
        }

       while (completed < n) {
           int idx = -1;
           int minBurst = 9999;
           for (int i = 0; i < n; i++) {
               if (processes[i].arrival_time <= time && isCompleted[i] == 0 && processes[i].burst_time < minBurst) {
                   minBurst = processes[i].burst_time;
                   idx = i;
               }
           }

           if (idx == -1) {
               time++;
               continue;
           }
           c_times[idx] = time + processes[idx].burst_time;
           printf("Process %d Completion Time: %d\n", processes[idx].process_id, c_times[idx]);
           isCompleted[idx] = 1;
           completed++;
           time = c_times[idx];
       }


}
void prio(struct Process processes[],int n,int c_times[]){


    int time = 0;
    int completed = 0;
    int isCompleted[n];
    for (int i = 0; i < n; i++) {
        isCompleted[i] = 0;
    }

    while (completed < n) {
        int idx = -1;
        int minBurst = 9999;
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival_time <= time && isCompleted[i] == 0 && processes[i].priority < minBurst) {
                minBurst = processes[i].priority;
                idx = i;
            }
        }

        if (idx == -1) {
            time++;
            continue;
        }
        c_times[idx] = time + processes[idx].burst_time;
        printf("Process %d Completion Time: %d\n", processes[idx].process_id, c_times[idx]);
        isCompleted[idx] = 1;
        completed++;
        time = c_times[idx];
    }


}
//void prio(struct Process processes[],int n){
//    for (int i = 0; i < n - 1; i++) {
//        for (int j = i + 1; j < n; j++) {
//            if (processes[i].priority > processes[j].priority) {
//                struct Process temp = processes[i];
//                processes[i] = processes[j];
//                processes[j] = temp;
//            }
//        }
//    }
//
//}
void arrival_sort(struct Process processes[],int  n){
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (processes[i].arrival_time > processes[j].arrival_time) {
                struct Process temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
    }
}
void calc_averages(struct  Process processes[],int n,const int c_times[]){
    double total_turnaround_time = 0, total_waiting_time = 0;
    for (int i = 0; i < n; i++) {
        int turnaround_time = c_times[i] - processes[i].arrival_time;
        int waiting_time = turnaround_time - processes[i].burst_time;
        total_turnaround_time += turnaround_time;
        total_waiting_time += waiting_time;
    }
    printf("Average Turnaround Time: %.2f\n", total_turnaround_time / n);
    printf("Average Waiting Time: %.2f\n", total_waiting_time / n);

}
