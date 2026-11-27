#ifndef DOCTOR_H
#define DOCTOR_H
#include "MedicalWorker.h"
class Doctor : public MedicalWorker {
    std::string specialty;
public:
    Doctor(int id, const std::string& fio, int birth, 
        const std::string& pos, const std::string& dep, 
        const std::string& hire, double rate, 
        double hours, int shifts, const std::string& specialty);
    std::string type() const override; 
    std::string extra() const override; 
    void editExtra() override;
    std::unique_ptr<MedicalWorker> clone() const override;
    std::unique_ptr<WorkShift> createShift(const std::string& date, double hours) const override;
};
class WorkerCreator {
public:
    virtual ~WorkerCreator() = default;
    virtual std::unique_ptr<MedicalWorker> create(int id, const std::string& fio, int birth,
        const std::string& dep, const std::string& hire, 
        double rate, const std::string& extra) const = 0;
};
class DoctorCreator : public WorkerCreator {
public:
    std::unique_ptr<MedicalWorker> create(int id, const std::string& fio, int birth,
        const std::string& dep, const std::string& hire,
        double rate, const std::string& specialty) const override;
};
#endif
