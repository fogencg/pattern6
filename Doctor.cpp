#include "Doctor.h"
#include "Input.h"
using namespace std;
Doctor::Doctor(int i, const string& f, 
	int b, const string& p, const string& d, 
	const string& hd, double r, double h, 
	int s, const string& sp) :
	MedicalWorker(i, f, b, p, d, hd, r, h, s), 
	specialty(sp) {}
string Doctor::type() const { 
	return "врач"; 
} 
string Doctor::extra() const { 
	return specialty; 
}
void Doctor::editExtra() { 
	specialty = readText("новая специальность-> ");
}
unique_ptr<MedicalWorker> Doctor::clone() const { 
	return make_unique<Doctor>(*this); 
}
unique_ptr<WorkShift> Doctor::createShift(const string& d, double h) const { 
	return make_unique<DoctorShift>(id, d, h); 
}
unique_ptr<MedicalWorker> DoctorCreator::create(int id, const string& fio,
	int birth, const string& dep, const string& hire,
	double rate, const string& sp) const { 
	return make_unique<Doctor>(id, fio, birth, "врач", dep, hire, rate, 0, 0, sp); 
}
