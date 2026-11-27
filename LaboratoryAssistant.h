#ifndef LABASSISTANT_H
#define LABASSISTANT_H
#include "MedicalWorker.h"
class LaboratoryAssistant : public MedicalWorker {
    std::string laboratory;
public:
    LaboratoryAssistant(int, const std::string&, int, 
        const std::string&, const std::string&, 
        const std::string&, double, 
        double, int, const std::string&);
    std::string type() const override; 
    std::string extra() const override;
    void editExtra() override;
    std::unique_ptr<MedicalWorker> clone() const override; 
    std::unique_ptr<WorkShift> createShift(const std::string&, double) const override;
};
#endif
