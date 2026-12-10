#include <iostream>
#include <algorithm>
#include "common.h"
using namespace std;
double calculateRemainingWork(int taskIndex){
    double remainingWork;
    remainingWork = max(0.0,tasks[taskIndex].adjustedHours - tasks[taskIndex].completedHours);//if remaining work is negitive then it give the 0
    //gives remaing hours.
    return remainingWork;
}
double calculateCapacity(int daysRemaining)
{
    double capacity = 0;

    if (daysRemaining < 0 || availabilityDays <= 0)
    {
        return 0;
    }

    int lastDay = min(daysRemaining, availabilityDays - 1);
    lastDay = min(lastDay, MAX_DAYS - 1);

    for (int i = 0; i <= lastDay; i++)
    {
        capacity += availableHours[i];
    }

    return capacity;
}
double calculateUrgency(int daysRemaining){
{
    double urgency;
    if (daysRemaining < 0)
    {
        return 100;
    }
    urgency = 100.0 / (daysRemaining + 1);

    if (urgency > 100)
    {
        urgency = 100;
    }
    return urgency;
}
}

double calculateCapacityPressure(int taskIndex)
{
    if (taskIndex < 0 || taskIndex >= taskCount)
    {
        return 0;
    }
    if (tasks[taskIndex].completed)
    {
        return 0;
    }
    double remainingWork = calculateRemainingWork(taskIndex);
    double capacity = calculateCapacity(tasks[taskIndex].daysRemaining);
    if (remainingWork <= 0)
    {
        return 0;
    }
    if (capacity <= 0)
    {
        return 100;
    }
    double pressure = (remainingWork / capacity) * 100;
    if (pressure > 100 ){
        pressure = 100;
    }
    return pressure;
}

double calculateWorkloadConflict(int taskIndex)
{
    if (taskIndex < 0 || taskIndex >= taskCount)
    {
        return 0;
    }

    if (tasks[taskIndex].completed)
    {
        return 0;
    }

    double otherWork = 0;
    int deadline = tasks[taskIndex].daysRemaining;
    if (deadline < 0)
    {
        return 0;
    }

    for (int i = 0; i < taskCount; i++)
    {
        if (i == taskIndex)
        {
            continue;
        }

        if (tasks[i].completed)
        {
            continue;
        }

        if (tasks[i].daysRemaining >= 0 &&
            tasks[i].daysRemaining <= deadline)
        {
            otherWork += calculateRemainingWork(i);
        }

    double capacity = calculateCapacity(deadline);
    if (otherWork <= 0)
    {
        return 0;
    }
    if (capacity <= 0)
    {
        return 100;
    }
    double conflict = (otherWork / capacity) * 100;
    if (conflict > 100){
        conflict = 100;
    }
    return conflict;
}
}
double calculateRiskScore(int taskIndex)
{
    if (taskIndex < 0 || taskIndex >= taskCount)
    {
        return 0;
    }
    if (tasks[taskIndex].completed)
    {
        return 0;
    }
    double pressure = calculateCapacityPressure(taskIndex);
    double urgency = calculateUrgency(
        tasks[taskIndex].daysRemaining
    );
    double conflict = calculateWorkloadConflict(taskIndex);
    double riskScore = (0.45 * pressure) + (0.25 * urgency) +(0.30 * conflict);
    if (riskScore < 0)
    {
        riskScore = 0;
    }
    if (riskScore > 100)
    {
        riskScore = 100;
    }
    return riskScore;
}
string classifyRisk(double score)
{
    if (score < 0)
    {
        score = 0;
    }
    if (score > 100)
    {
        score = 100;
    }
    if (score <= 30)
    {
        return "Low";
    }
    else if (score <= 60)
    {
        return "Moderate";
    }
    else if (score <= 80)
    {
        return "High";
    }
    else
    {
        return "Critical";
    }
}
void displayRiskReasons(int taskIndex)
{
    if (taskIndex < 0 || taskIndex >= taskCount)
    {
        cout << "Invalid task index!" << endl;
        return;
    }
    if (tasks[taskIndex].completed)
    {
        cout << "This task is already completed." << endl;
        return;
    }
    double pressure = calculateCapacityPressure(taskIndex);
    double urgency = calculateUrgency(
        tasks[taskIndex].daysRemaining
    );
    double conflict = calculateWorkloadConflict(taskIndex);
    double riskScore = calculateRiskScore(taskIndex);
    string riskLevel = classifyRisk(riskScore);
    double pressureContribution = 0.45 * pressure;
    double urgencyContribution = 0.25 * urgency;
    double conflictContribution = 0.30 * conflict;
    cout << "\n========== TASK RISK DETAILS ==========\n";
    cout << "Task ID: "<< tasks[taskIndex].id << endl;
    cout << "Task Name: "<< tasks[taskIndex].name << endl;
    cout << "Days Remaining: "<< tasks[taskIndex].daysRemaining << endl;
    cout << "\n---------- RISK COMPONENTS ----------\n";
    cout << "Capacity Pressure: " << pressure << "%" << endl;
    cout << "Urgency: "<< urgency << "%" << endl;
    cout << "Workload Conflict: "<< conflict << "%" << endl;
    cout << "\nWeighted Contributions:\n";
    cout << "Pressure Contribution: "<< pressureContribution << endl;
    cout << "Urgency Contribution: "<< urgencyContribution << endl;
    cout << "Conflict Contribution: "<< conflictContribution << endl;
    cout << "\nFinal Risk Score: "<< riskScore << "/100" << endl;
    cout << "Risk Classification: " << riskLevel << endl;
    cout << "\n---------- MAIN RISK REASON ----------\n";
    if (riskScore == 0)
    {
        cout << "No significant deadline risk detected." << endl;
    }
    else if (pressureContribution >= urgencyContribution &&
             pressureContribution >= conflictContribution)
    {
        cout << "Capacity pressure is the main risk factor." << endl;
    }
    else if (urgencyContribution >= pressureContribution &&
             urgencyContribution >= conflictContribution)
    {
        cout << "Deadline urgency is the main risk factor." << endl;
    }
    else
    {
        cout << "Workload conflict is the main risk factor." << endl;
    }
    cout << "=======================================\n";
}
void rankTasksByRisk()
{
    int order[MAX_TASKS];
    int count = 0;

    // Store indexes of active tasks
    for (int i = 0; i < taskCount; i++)
    {
        if (!tasks[i].completed)
        {
            order[count] = i;
            count++;
        }
    }
    if (count == 0)
    {
        cout << "No active tasks available." << endl;
        return;
    }
    // Sort tasks by highest risk first
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            double risk1 = calculateRiskScore(order[j]);

            double risk2 = calculateRiskScore(order[j + 1]);

            if (risk1 < risk2)
            {
                int temp = order[j];

                order[j] = order[j + 1];

                order[j + 1] = temp;
            }
        }
    }
    // Display ranked tasks
    cout << "\n========== TASK RISK RANKING ==========\n";

    for (int i = 0; i < count; i++)
    {
        int index = order[i];

        double score = calculateRiskScore(index);

        string level = classifyRisk(score);

        cout << "\nRank: " << i + 1 << endl;

        cout << "Task ID: "
             << tasks[index].id << endl;

        cout << "Task Name: "
             << tasks[index].name << endl;

        cout << "Days Remaining: "
             << tasks[index].daysRemaining << endl;

        cout << "Risk Score: "
             << score << "/100" << endl;

        cout << "Risk Level: "
             << level << endl;
    }
    cout << "\n=======================================\n";
}