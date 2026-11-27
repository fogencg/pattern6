#ifndef DUTYDOCTOR_H
#define DUTYDOCTOR_H
#include "MedicalWorker.h"
class DutyDoctor : public MedicalWorker {
    int night_duties;
public:
    DutyDoctor(int, const std::string&, int, 
        const std::string&, 
        const std::string&, 
        const std::string&, double, 
        double, int, const std::string&);
    std::string type() const override; 
    std::string extra() const override;
    void editExtra() override;
    std::unique_ptr<MedicalWorker> clone() const override; 
    std::unique_ptr<WorkShift> createShift(const std::string&, double) const override;
};
#endif
