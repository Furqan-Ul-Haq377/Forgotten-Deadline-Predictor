#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
#include "common.h"
using namespace std;
bool addTask(){
    int numberOfTasks;
    cout << "Enter number of tasks you want to enter : ";
    cin >> numberOfTasks;
    if(numberOfTasks <= 0 || numberOfTasks > MAX_TASKS - taskCount)
    {
        cout << "Invalid number of tasks!";
        return;
    }
    for (int i = 0 ; i < numberOfTasks ; i++)
    {
        int index = taskCount;
        tasks[index].id = nextTaskID;
        nextTaskID++;
        cout << "Task name : ";
        getline(cin , tasks[index].name);
        cout << "Days remaining for this task(untill deadline) : ";
        cin >> tasks[index].daysRemaining;
        cout << "Estimated hours to complete this task : ";
        cin >> tasks[index].estimatedHours;
        cout <<"Priority level for this task (1-5) : ";
        cin >> tasks[index].priority;
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
    }
    return true;
}
void displayTasks()
{
    if (taskCount == 0)
    {
        cout << "No tasks available "<< endl;
    }
    cout << left << setw(6) << "No."
        << setw(8) << "ID"
        << setw(25) << "Task Name"
        << setw(12) << "Days Left"
        << setw(13) << "Est. Hours"
        << setw(10) << "Priority"
        << setw(15) << "Completed" << endl;
    cout << "-----------------------------------"<<endl;
   for (int i = 0 ; i < taskCount ; i++)
   {
    cout << left << setw(6) << i + 1 ;
    cout << setw(8) << tasks[i].id<<endl;
    cout << setw(25) << tasks[i].name<<endl;
    cout << setw(12) << tasks[i].daysRemaining<<endl;
    cout << setw(13) << tasks[i].estimatedHours<<endl;
    cout << setw(13) << tasks[i].adjustedHours<<endl;
    cout << setw(10) << tasks[i].priority<<endl;
    cout << setw(15) <<(tasks[i].completed ? "Yes":"No")<<endl;
   }
   cout << "-----------------------------------------"<<endl;
}
int findTaskIndex(int id)
{
    for (int i = 0 ; i < taskCount ; i++)
    {
        if (tasks[i].id==id)
        {
            return i;
        }
    }
    return -1;
}
int selectTask(){
    if (taskCount == 0){
        cout << "No Tasks available!" <<endl;
        return -1;
    }
    for (int i = 0 ; i < taskCount ; i++){
        cout << i + 1 <<". " << tasks[i].name << endl;
    }
    int choice;
    cout << "Select task number: ";
    cin >> choice;
    while (choice < 1 || choice > taskCount){
        cout << "Invalid selection! Try again : ";
        cin >> choice;
    }
    return choice - 1 ;
}
void displayTaskDetails(){
    int idx = selectTask();
    if (idx == -1){
        cout << "Task does not exist!";
        return ;
    }
    cout << left << setw(6) << "No."
        << setw(8) << "ID"
        << setw(25) << "Task Name"
        << setw(12) << "Days Left"
        << setw(13) << "Est. Hours"
        << setw(10) << "Priority"
        << setw(15) << "Completed" << endl;
    cout << "-----------------------------------"<<endl;
    cout << left << setw(6) << idx + 1 ;
    cout << setw(8) << tasks[idx].id<<endl;
    cout << setw(25) << tasks[idx].name<<endl;
    cout << setw(12) << tasks[idx].daysRemaining<<endl;
    cout << setw(13) << tasks[idx].estimatedHours<<endl;
    cout << setw(13) << tasks[idx].adjustedHours<<endl;
    cout << setw(10) << tasks[idx].priority<<endl;
    cout << setw(15) <<(tasks[idx].completed ? "Yes":"No")<<endl;
   cout << "-----------------------------------------"<<endl;

}
bool editTask(){
    int idx = selectTask();
    if (idx == -1){
        return false;
    }
    cout << "=====Task Edit Menu======"<<endl;
    cout << "---What would you like to edit---"<<endl;
    cout << "1. Task Name "<<endl;
    cout << "2. Days Remaining "<< endl;
    cout << "3. Esimated hours "<< endl;
    cout << "4. Priority Level "<< endl;
    int choice ;
    cout << "Enter your choice : "<<endl;
    cin >> choice;
    switch (choice)
    {
        case 1 : 
        cout << "---Edit Task Name---"<<endl;
        cout << "Enter new task name : ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin,tasks[idx].name);
        break;
        case 2:
        do{
        cout << "---Edit Remaining Days---"<<endl;
        cout << "Enter new days remaining : ";
        cin >> tasks[idx].daysRemaining;
        if (tasks[idx].daysRemaining < 0 )
        {
            cout << "Invalid value! Try Again"<<endl;
        }
        }while (tasks[idx].daysRemaining < 0);
        break;
        case 3:
        do {
        cout << "---Edit estimated hours---"<<endl;
        cout << "Enter new estimated hours : ";
        cin >> tasks[idx].estimatedHours;
        if (tasks[idx].estimatedHours < 0)
        {
            cout << "Invalid value! Try Again"<<endl;
        }
    } 
        while (tasks[idx].estimatedHours< 0);
        break;
        case 4:
        do{
        cout << "---Edit Priority number---"<<endl;
        cout << "Enter new priority (1-5): ";
        cin >> tasks[idx].priority;
        if (tasks[idx].priority < 1 || tasks[idx].priority > 5)
        {
            cout << "Invalid value! Try Again"<<endl;
        }
    }
    while (tasks[idx].priority < 1 || tasks[idx].priority > 5);
        break;
        default: 
        cout << "Invalid choice!";
    }
    return true;
}
bool deleteTask()
{   int id;
    cout << "Enter the task id : ";
    cin >> id;
    int idx = findTaskIndex(id);
    if (idx == -1)
    {
        cout << "Task not found!";
        return false;
    }
}
bool enterAvailability()
{
    int days;
    cout << "Enter your available days :";
    cin >> days;
    if (days < 0 || days > MAX_DAYS)
    {
        cout << "Invalid value! Try Again";
        return false;
    }
    
    for (int i = 0; i < days ; i++)
    {
    do{
        cout << "Enter your availability hours for day "
             << i+1 <<" : " << endl;
        cin >> availableHours[i];
        if (availableHours[i] < 0 || availableHours[i] > 24)
        {
            cout << "Invalid Value! Try again"<<endl;
        }
    }while (availableHours[i] < 0 || availableHours[i] > 24);
}
   availabilityDays = days;
   return true;
}
bool updateTaskProgress(){
    double additionalHours=0;
    int idx = selectTask();
    if (idx == -1){
        cout << "Task not found!"<<endl;
        return false;
    }
    if (tasks[idx].completed){
        cout << "This task is already completed"<<endl;
        return false;
    }
    do
    {
    cout << "Enter hours spent on this task : ";
    cin >> additionalHours;
    if (additionalHours <= 0 ){
        cout << "Invalid Value!! Try Again "<<endl;
    }
    }while (additionalHours <= 0 );
    tasks[idx].completedHours += additionalHours;
    return true;
}
bool recordCompletedTask()
{
    double actualHours;
    int idx = selectTask();
    if (idx == -1){
        cout << "Task not found!"<<endl;
        return false;
    }
    if(tasks[idx].completed) {
        cout << "Task already completed!"<<endl;
        return false;
    }if (historyCount >= MAX_HISTORY) {
        cout << "History storage is full!" << endl;
        return false;
    }
    do {
    cout << "Enter actual hours spent on this task : ";
    cin >> actualHours;
    if (actualHours < 0){
        cout << "Invalid value!"<<endl;
        return false;
    }
}while (actualHours < 0);

    tasks[idx].completedHours = actualHours;
    tasks[idx].completed = true;

    if (historyCount < MAX_HISTORY)
    {
        history[historyCount].estimatedHours = tasks[idx].estimatedHours;
        history[historyCount].actualHours = actualHours;
        historyCount++;
    }
    else{
        cout << "Warning : History storage is full. "
        << "Task completed , but history was not saved ."<<endl;
    }
    return true;
}
bool deleteTask(){
    int idx = selectTask();
    if (idx == -1){
        return false;
    }
    char choice;
    do {
        cout << "Do you want to delete the selected task (y/n): ";
        cin >> choice;
        if (choice != 'y' && choice != 'Y' &&
            choice != 'n' && choice != 'N')
        {
            cout << "Invalid choice! Try again." << endl;
        }

    } while (choice != 'y' && choice != 'Y' &&
             choice != 'n' && choice != 'N');
    if (choice == 'y' || choice == 'Y'){
        for (int i = idx ; i < taskCount - 1 ; i++){
            tasks[i] = tasks[i+1];
        }
        taskCount--;
        cout << "Task deleted successfully!!"<<endl;
        return true;
    }
    cout << "Deletion cancelled! "<<endl;
    return false;
}
bool saveData(){
    ofstream taskFile("data/tasks.csv");
    
    for (int i = 0; i < taskCount; i++){
    taskFile<< tasks[i].id << ","
            << tasks[i].name << ","
            << tasks[i].daysRemaining << ","
            << tasks[i].estimatedHours << ","
            << tasks[i].adjustedHours << ","
            << tasks[i].completedHours << ","
            << tasks[i].priority << ","
            << tasks[i].completed << endl;    
}
if (!taskFile){
        cout << "Unable to open tasks file! "<<endl;
        return false;
    }
taskFile.close();
ofstream historyFile("data/history.csv");
if (!historyFile){
    cout << "Unable to open history file!" << endl;
    return false;
}
for (int i = 0; i < historyCount; i++){
    historyFile << history[i].estimatedHours << ","
                << history[i].actualHours << endl;
}
historyFile.close();
ofstream availabilityFile("data/availability.csv");
availabilityFile << availabilityDays << endl;
for (int i = 0; i < availabilityDays; i++){
    availabilityFile << availableHours[i] << endl;
}
if (!availabilityFile){
    cout << "Unable to open availability file!" << endl;
    return false;
}
availabilityFile.close();
ofstream settingsFile("data/settings.csv");
settingsFile << nextTaskID << endl;
if (!settingsFile){
    cout << "Unable to open settings file!" << endl;
    return false;
}
settingsFile.close();
return true;
}    
bool loadData()
{  
    ifstream taskFile("data/tasks.csv");
    if (taskFile)
    {
        string line;
        while (getline(taskFile, line) && taskCount < MAX_TASKS)
        {
            if (line.empty())
                continue;
            stringstream ss(line);
            string id, name, days, estimated, adjusted;
            string completedHours, priority, completed;
            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, days, ',');
            getline(ss, estimated, ',');
            getline(ss, adjusted, ',');
            getline(ss, completedHours, ',');
            getline(ss, priority, ',');
            getline(ss, completed);
            tasks[taskCount].id = stoi(id);
            tasks[taskCount].name = name;
            tasks[taskCount].daysRemaining = stoi(days);
            tasks[taskCount].estimatedHours = stod(estimated);
            tasks[taskCount].adjustedHours = stod(adjusted);
            tasks[taskCount].completedHours = stod(completedHours);
            tasks[taskCount].priority = stoi(priority);
            tasks[taskCount].completed = (completed == "1");

            taskCount++;
        }
        taskFile.close();
    }
    ifstream historyFile("data/history.csv");
    if (historyFile)
    {
        string line;
        while (getline(historyFile, line) && historyCount < MAX_HISTORY)
        {
            if (line.empty())
                continue;
            stringstream ss(line);

            string estimated, actual;
            getline(ss, estimated, ',');
            getline(ss, actual);
            history[historyCount].estimatedHours = stod(estimated);
            history[historyCount].actualHours = stod(actual);
            historyCount++;
        }
        historyFile.close();
    }
    ifstream availabilityFile("data/availability.csv");
    if (availabilityFile)
    {
        availabilityFile >> availabilityDays;

        if (availabilityDays < 0 || availabilityDays > MAX_DAYS)
        {
            availabilityDays = 0;
        }
        else
        {
            for (int i = 0; i < availabilityDays; i++)
            {
                availabilityFile >> availableHours[i];
            }
        }
        availabilityFile.close();
    }
    ifstream settingsFile("data/settings.csv");
    if (settingsFile)
    {
        settingsFile >> nextTaskID;
        settingsFile.close();
    }
    cout << "Data loaded successfully!" << endl;
    return true;
}
