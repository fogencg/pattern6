#ifndef WORKERMANAGER_H
#define WORKERMANAGER_H
#include "MedicalWorker.h"
#include <vector>
#include <memory>
class WorkerManager {
    std::vector<std::unique_ptr<MedicalWorker>> workers;
    int nextId;
public:
    WorkerManager(); 
    void load(); 
    void save() const; 
    void add(); 
    void show() const; 
    void edit(); 
    void remove(); 
    void addShift(); 
    void showShifts() const; 
    void copyWorker();
};
#endif
