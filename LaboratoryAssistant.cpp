#include "LaboratoryAssistant.h"
#include "Input.h"
using namespace std;
LaboratoryAssistant::LaboratoryAssistant(int i, const string& f, int b, 
	const string& p, const string& d, 
	const string& hd, double r, 
	double h, int s, const string& l) :
	MedicalWorker(i, f, b, p, d, hd, r, h, s), laboratory(l) {}
string LaboratoryAssistant::type() const { 
	return "лаборант";
} 
string LaboratoryAssistant::extra() const { 
	return laboratory;
}
void LaboratoryAssistant::editExtra() { 
	laboratory = readText("новое название лаборатории-> "); 
}
unique_ptr<MedicalWorker> LaboratoryAssistant::clone() const { 
	return make_unique<LaboratoryAssistant>(*this);
}
unique_ptr<WorkShift> LaboratoryAssistant::createShift(const string& d, double h) const {
	return make_unique<LaboratoryShift>(id, d, h); 
}
