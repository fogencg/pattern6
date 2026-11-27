#include "Nurse.h"
#include "Input.h"
using namespace std;
Nurse::Nurse(int i, const string& f, 
	int b, const string& p, 
	const string& d, const string& hd, 
	double r, double h, int s, const string& c) :
	MedicalWorker(i, f, b, p, d, hd, r, h, s), category(c) {}
string Nurse::type() const { 
	return "медсестра"; 
} 
string Nurse::extra() const { 
	return category; 
}
void Nurse::editExtra() { 
	category = readText("новая категория-> "); 
}
unique_ptr<MedicalWorker> Nurse::clone() const { 
	return make_unique<Nurse>(*this); 
}
unique_ptr<WorkShift> Nurse::createShift(const string& d, double h) const {
	return make_unique<NurseShift>(id, d, h); 
}
unique_ptr<MedicalWorker> NurseFactory::create(int i, const string& f,
	int b, const string& dep, const string& hd, 
	double rate, const string& cat) {
	return make_unique<Nurse>(i, f, b, "медсестра", dep, hd, rate, 0, 0, cat); 
}
