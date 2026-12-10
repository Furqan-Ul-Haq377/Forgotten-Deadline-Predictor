#include <iostream>
#include <algorithm>
#include <iomanip>
#include "common.h"
using namespace std;
void sortTasksForSchedule(int order[], int count){
    for(int i = 0 ; i < count-1 ; i++){
        for (int j = 0 ; j < count -1-i;j++){
            if(tasks[order[j]].daysRemaining > tasks[order[j+1]].daysRemaining || 
            (tasks[order[j]].daysRemaining == tasks[order[j+1]].daysRemaining && 
                tasks[order[j]].priority < tasks[order[j+1]].priority)){
                swap(order[j],order[j+1]);
                }

        }
    }
}
int generateSchedule(DailyAssignment schedule[]){
    int order[MAX_TASKS];// Stores the indices of incomplete tasks in the order in which they should be scheduled
    int count = 0;
    for (int i = 0 ; i < taskCount ; i++){
        if (!tasks[i].completed){
            order[count]=i;
            count++;
            }
    }
    sortTasksForSchedule(order,count);
    double remainingCapacity[MAX_DAYS];// Stores how many hours are still available on each day after assigning work
    for (int i = 0 ; i < availabilityDays && i < MAX_DAYS ; i++){
        remainingCapacity[i] = availableHours[i];
    }
    int scheduleCount = 0;
    for (int i = 0 ; i < count ; i++){
        int taskIndex = order[i];
        double remainingWork = calculateRemainingWork(taskIndex);
        int deadline = tasks[taskIndex].daysRemaining;
        for (int day = 0 ; day <= deadline && day < availabilityDays && day < MAX_DAYS; day++){
            double hoursToAssign = min(remainingWork,remainingCapacity[day]);
            if (hoursToAssign > 0 && remainingWork > 0 && scheduleCount < MAX_ASSIGNMENTS)
{
    schedule[scheduleCount].taskID = tasks[taskIndex].id;
    schedule[scheduleCount].dayIndex = day;
    schedule[scheduleCount].hoursAssigned = hoursToAssign;

    scheduleCount++;

    remainingWork -= hoursToAssign;
    remainingCapacity[day] -= hoursToAssign;
}
if (remainingWork <= 0)
    break;
        }
    }
    return scheduleCount;
}
void displaySchedule(const DailyAssignment schedule[], int scheduleCount){
    if (scheduleCount == 0){
        cout << "No schedule available " << endl;
        return;
    }
    cout << left
         << setw(12) << "Task ID"
         << setw(25) << "Task Name"
         << setw(12) << "Day"
         << setw(15) << "Hours" << endl;
    cout << "--------------------------------------------"<<endl;
    for (int i = 0 ; i < scheduleCount ; i ++){
        int index = findTaskIndex(schedule[i].taskID);
       if (index != -1){
        cout << left
             << setw(12) << schedule[i].taskID
             << setw(25) << tasks[index].name
             << setw(12) << schedule[i].dayIndex
             << setw(15) << schedule[i].hoursAssigned << endl;
       }
    }
}
void reportUnscheduledWork(const DailyAssignment schedule[], int scheduleCount){
    double totalUnscheduled = 0;
    for (int i = 0 ; i < taskCount ; i++){
        if (tasks[i].completed){
            continue;
        }
        double schdeuledHours = 0;
        for (int j = 0 ; j < scheduleCount ; j++){
            if (schedule[j].taskID== tasks[i].id){
                schdeuledHours += schedule[j].hoursAssigned;
            }
        }
        double remainingWork = calculateRemainingWork(i);
        double unscheduledHours = remainingWork - schdeuledHours;
        if (unscheduledHours < 0)
        unscheduledHours = 0;
         if (unscheduledHours > 0)
{
    cout << tasks[i].name << " : "
         << unscheduledHours << " hours unscheduled" << endl;
}       
     totalUnscheduled += unscheduledHours;
    }
    cout << "\n Total Uncheduled Hours: "
         << totalUnscheduled <<endl;
   
}
