#ifndef SURGEON_H
#define SURGEON_H
#include "MedicalWorker.h"
class Surgeon : public MedicalWorker {
    int operations;
public:
    Surgeon(int, const std::string&, int, 
        const std::string&, const std::string&, 
        const std::string&, double, 
        double, int, const std::string&);
    std::string type() const override; 
    std::string extra() const override; 
    void editExtra() override;
    std::unique_ptr<MedicalWorker> clone() const override; 
    std::unique_ptr<WorkShift> createShift(const std::string&, double) const override;
    static std::unique_ptr<MedicalWorker> createSurgeon(int, const std::string&, int, 
        const std::string&, const std::string&, double, int);
};
#endif
