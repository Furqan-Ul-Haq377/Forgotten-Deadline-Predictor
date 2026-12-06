#ifndef COMMON_H
#define COMMON_H
#include <string>
using namespace std;

const int MAX_TASKS = 50;
const int MAX_DAYS = 30;
const int MAX_HISTORY = 100;
const int MAX_ASSIGNMENTS = MAX_TASKS * MAX_DAYS;

struct Task{
    int id;
    string name;
    int daysRemaining; //0 = deadline is Today
    double estimatedHours;// original user estimate
    double adjustedHours;// estimate after personal factor
    double completedHours;// hours already spent
    int priority;// 1 to 5 ; 5 is highest
    bool completed;
};
struct HistoryRecord{
    double estimatedHours; //store Original estimate taken from the user
    double actualHours;
};
struct DailyAssignment{
    int taskID;
    int dayIndex;
    double hoursAssigned;
};
//Shared data declarations . Definitions will be in main.cpp
extern Task tasks[MAX_TASKS];
extern HistoryRecord history[MAX_HISTORY];
extern double availableHours[MAX_DAYS];
extern int historyCount;
extern int taskCount;
extern int nextTaskID;
extern int availabilityDays;
// MODULE 1: TASK INPUT & STORAGE
bool addTask();
void displayTasks();
void displayTaskDetails();
int findTaskIndex(int id);
bool editTask();
bool deleteTask();
bool enterAvailability();
bool updateTaskProgress();
bool recordCompletedTask();
bool saveData();
bool loadData();
int selectTask();


// MODULE 2: PERSONAL TIME ESTIMATION
double calculateEstimationFactor();
double getAdjustedEstimate(double originalHours);
void updateAdjustedEstimates();
void showEstimationSummary();


// MODULE 3: DEADLINE RISK PREDICTION
double calculateRemainingWork(int taskIndex);
double calculateCapacity(int daysRemaining);
double calculateUrgency(int daysRemaining);
double calculateCapacityPressure(int taskIndex);
double calculateWorkloadConflict(int taskIndex);
double calculateRiskScore(int taskIndex);
string classifyRisk(double score);
void displayRiskReasons(int taskIndex);
void rankTasksByRisk();


// MODULE 4: WORKLOAD SCHEDULER
void sortTasksForSchedule(int order[], int count);
int generateSchedule(DailyAssignment schedule[]);
void displaySchedule(const DailyAssignment schedule[], int scheduleCount);
void reportUnscheduledWork(const DailyAssignment schedule[], int scheduleCount);


// MODULE 5: WHAT-IF SCENARIOS
void runScenario();
void compareScenarioResults();

#endif