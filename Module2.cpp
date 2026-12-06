#include <iostream>
#include "common.h"
using namespace std;
double calculateEstimationFactor(){
    double totalEstimatedHours = 0;
    double totalActualHours = 0;
    int validRecords = 0;
    if (historyCount < 3){
        return 1.0;
    }else {
    for (int i =0 ; i < historyCount ; i++)
    {
        if (history[i].estimatedHours > 0 && history[i].actualHours > 0){
        totalEstimatedHours += history[i].estimatedHours;
        totalActualHours += history[i].actualHours;
        validRecords++;
    }
}
}
if (totalEstimatedHours <= 0 || validRecords < 3){
    return 1.0;
}
return  totalActualHours/totalEstimatedHours;
}
double getAdjustedEstimate(double originalHours){
    double factor = calculateEstimationFactor();
    double adjustedHours = factor * originalHours;
    return adjustedHours;
}
void updateAdjustedEstimates(){
    for (int i = 0 ; i < taskCount ; i++){
        tasks[i].adjustedHours = getAdjustedEstimate(tasks[i].estimatedHours);
    }
}
void showEstimationSummary(){
    double factor = calculateEstimationFactor();
    double totalEstimatedHours = 0;
    double totalActualHours = 0;
    int validRecords = 0;

    for (int i =0 ; i < historyCount ; i++)
    {
        if (history[i].estimatedHours > 0 && history[i].actualHours > 0){
        totalEstimatedHours += history[i].estimatedHours;
        totalActualHours += history[i].actualHours;
        validRecords ++;
    }
}
    cout << "=====Estimation Summary====="<<endl;
    cout << "Completed tasks recorded : " << validRecords<< endl;
    cout << "Your Estimation factor is :  "<< factor << endl;
    cout << "Your total estimated hours are : " << totalEstimatedHours <<endl;
    cout << "Your total actual hours are : " << totalActualHours << endl;
     if (validRecords < 3)
    {
        cout << "Not enough history to personalize estimates." << endl;
        cout << "Default factor (1.0) is being used." << endl;
    }
    else if (factor > 1.0)
    {
        cout << "You generally take more time than estimated." << endl;
    }
    else if (factor < 1.0)
    {
        cout << "You generally take less time than estimated." << endl;
    }
    else
    {
        cout << "Your time estimates are accurate overall." << endl;
    }
}
