#include "DutyDoctor.h"
#include "Input.h"
using namespace std;
DutyDoctor::DutyDoctor(int i, const string& f, int b, 
	const string& p, const string& d, const string& hd, 
	double r, double h, int s, const string& n) : 
	MedicalWorker(i, f, b, p, d, hd, r, h, s), 
	night_duties(stoi(n)) {}
string DutyDoctor::type() const {
	return "дежурный врач";
} 
string DutyDoctor::extra() const {
	return to_string(night_duties) + " ночных дежурств"; 
}
void DutyDoctor::editExtra() { 
	night_duties = readInt("новое количество ночных дежурств-> ", 0, 100000); 
}
unique_ptr<MedicalWorker> DutyDoctor::clone() const { 
	return make_unique<DutyDoctor>(*this);
}
unique_ptr<WorkShift> DutyDoctor::createShift(const string& d, double h) const { 
	return make_unique<DutyShift>(id, d, h); 
}
