#include "Surgeon.h"
#include "Input.h"
using namespace std;
Surgeon::Surgeon(int i, const string& f, int b,
	const string& p, const string& d, 
	const string& hd, double r, double h,
	int s, const string& op) :
	MedicalWorker(i, f, b, p, d, hd, r, h, s), operations(stoi(op)) {}
string Surgeon::type() const { 
	return "хирург"; 
} 
string Surgeon::extra() const { 
	return to_string(operations) + " операций"; 
}
void Surgeon::editExtra() { 
	operations = readInt("новое количество операций-> ", 0, 100000); 
}
unique_ptr<MedicalWorker> Surgeon::clone() const {
	return make_unique<Surgeon>(*this); 
}
unique_ptr<WorkShift> Surgeon::createShift(const string& d, double h) const { 
	return make_unique<SurgeonShift>(id, d, h); 
}
unique_ptr<MedicalWorker> Surgeon::createSurgeon(int i, const string& f, 
	int b, const string& dep, 
	const string& hd, double rate, 
	int ops) { 
	return make_unique<Surgeon>(i, f, b, "хирург", dep,
		hd, rate, 0, 0, to_string(ops)); 
}
