#ifndef NURSE_H
#define NURSE_H
#include "MedicalWorker.h"
class Nurse : public MedicalWorker {
    std::string category;
public:
    Nurse(int, const std::string&, int, 
        const std::string&, const std::string&, 
        const std::string&, double, 
        double, int, const std::string&);
    std::string type() const override; 
    std::string extra() const override; 
    void editExtra() override;
    std::unique_ptr<MedicalWorker> clone() const override; 
    std::unique_ptr<WorkShift> createShift(const std::string&, double) const override;
};
class NurseFactory { 
public: static std::unique_ptr<MedicalWorker> create(int, const std::string&,
    int, const std::string&, const std::string&,
    double, const std::string&); 
};
#endif
