#ifndef MEDICALWORKER_H
#define MEDICALWORKER_H
#include <iostream>
#include <memory>
#include <string>

class WorkShift {
protected:
    int worker_id;
    std::string date;
    double hours;
    std::string kind;
public:
    WorkShift(int id, const std::string& d, double h, const std::string& k);
    virtual ~WorkShift() = default;
    virtual void print(std::ostream& out) const;
    virtual void save(std::ostream& out) const;
};

class DoctorShift : public WorkShift { public: DoctorShift(int id, const std::string& d, double h); };
class NurseShift : public WorkShift { public: NurseShift(int id, const std::string& d, double h); };
class SurgeonShift : public WorkShift { public: SurgeonShift(int id, const std::string& d, double h); };
class DutyShift : public WorkShift { public: DutyShift(int id, const std::string& d, double h); };
class LaboratoryShift : public WorkShift { public: LaboratoryShift(int id, const std::string& d, double h); };

class MedicalWorker {
protected:
    int id;
    std::string fio;
    int birth_year;
    std::string position;
    std::string department;
    std::string hire_date;
    double rate;
    double total_hours;
    int shifts;
public:
    MedicalWorker(int id, const std::string& fio, int birth, const std::string& pos,
        const std::string& dep, const std::string& hire, double r, double hours, int count);
    virtual ~MedicalWorker() = default;
    int getId() const;
    void setId(int value);
    std::string getFio() const;
    virtual std::string type() const = 0;
    virtual std::string extra() const = 0;
    virtual void editExtra() = 0;
    virtual std::unique_ptr<MedicalWorker> clone() const = 0;
    virtual std::unique_ptr<WorkShift> createShift(const std::string& date, double hours) const = 0;
    void editCommon();
    void addHours(double value);
    virtual void print(std::ostream& out) const;
    virtual void save(std::ostream& out) const;
    static std::unique_ptr<MedicalWorker> load(std::istream& in);
};
#endif
