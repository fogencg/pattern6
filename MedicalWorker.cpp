#include "MedicalWorker.h"
#include "Input.h"
#include "Doctor.h"
#include "Nurse.h"
#include "Surgeon.h"
#include "DutyDoctor.h"
#include "LaboratoryAssistant.h"
#include <iomanip>
#include <sstream>

using namespace std;

WorkShift::WorkShift(int id, const string& d, double h, const string& k)
    : worker_id(id), date(d), hours(h), kind(k) {}

void WorkShift::print(ostream& out) const {
    out << left
        << "| " << setw(14) << worker_id << " "
        << "| " << setw(14) << date << " "
        << "| " << setw(8) << hours << " "
        << "| " << setw(24) << kind << " "
        << "|\n";
}

void WorkShift::save(ostream& out) const {
    out << worker_id << ' '
        << quoted(date) << ' '
        << hours << ' '
        << quoted(kind) << '\n';
}

DoctorShift::DoctorShift(int id, const string& d, double h)
    : WorkShift(id, d, h, "прием пациентов") {}

NurseShift::NurseShift(int id, const string& d, double h)
    : WorkShift(id, d, h, "сестринская смена") {}

SurgeonShift::SurgeonShift(int id, const string& d, double h)
    : WorkShift(id, d, h, "операционная смена") {}

DutyShift::DutyShift(int id, const string& d, double h)
    : WorkShift(id, d, h, "ночное дежурство") {}

LaboratoryShift::LaboratoryShift(int id, const string& d, double h)
    : WorkShift(id, d, h, "лабораторная смена") {}

MedicalWorker::MedicalWorker(int i, const string& f, int b, const string& p,
    const string& d, const string& hd, double r, double h, int c)
    : id(i), fio(f), birth_year(b), position(p),
    department(d), hire_date(hd), rate(r),
    total_hours(h), shifts(c) {}

int MedicalWorker::getId() const {
    return id;
}

void MedicalWorker::setId(int value) {
    id = value;
}

string MedicalWorker::getFio() const {
    return fio;
}

void MedicalWorker::editCommon() {
    while (true) {
        cout << "\nредактирование общих полей\n"
            << "1. фио\n"
            << "2. год рождения\n"
            << "3. должность\n"
            << "4. отделение\n"
            << "5. дата приема\n"
            << "6. ставка\n"
            << "7. общее количество часов\n"
            << "8. количество смен\n"
            << "0. назад\n";

        int c = readInt("выберите поле-> ", 0, 8);

        if (!c) break;

        switch (c) {
        case 1:
            fio = readText("новое фио-> ");
            break;
        case 2:
            birth_year = readInt("год рождения-> ", 1900, 2026);
            break;
        case 3:
            position = readText("новая должность-> ");
            break;
        case 4:
            department = readText("новое отделение-> ");
            break;
        case 5:
            hire_date = readText("новая дата приема (дд.мм.гггг)-> ");
            break;
        case 6:
            rate = readDouble("новая ставка (0.1-2.0)-> ", 0.1, 2.0);
            break;
        case 7:
            total_hours = readDouble("новое количество часов-> ", 0, 10000);
            break;
        case 8:
            shifts = readInt("новое количество смен-> ", 0, 10000);
            break;
        }

        cout << "поле обновлено\n";
    }
}

void MedicalWorker::addHours(double value) {
    total_hours += value;
    ++shifts;
}



void MedicalWorker::print(ostream& out) const {
ostringstream hours;
hours << fixed << setprecision(2) << total_hours;


out << left
<< "|" << " " << setw(6) << id << " "
<< "|" << " " << setw(42) << fio << " "
<< "|" << " " << setw(20) << position << " "
<< "|" << " " << setw(20) << department << " "
<< "|" << " " << setw(11) << hours.str() << " "
<< "|" << " " << setw(11) << shifts << " "
<< "|" << " " << setw(22) << extra() << " "
<< "|\n";
}

void MedicalWorker::save(ostream& out) const {
    out << quoted(type()) << ' '
        << id << ' '
        << quoted(fio) << ' '
        << birth_year << ' '
        << quoted(position) << ' '
        << quoted(department) << ' '
        << quoted(hire_date) << ' '
        << rate << ' '
        << total_hours << ' '
        << shifts << ' '
        << quoted(extra()) << '\n';
}

unique_ptr<MedicalWorker> MedicalWorker::load(istream& in) {
    string t, f, p, d, hd, ex;
    int i, b, s;
    double r, h;

    if (!(in >> quoted(t) >> i >> quoted(f) >> b
        >> quoted(p) >> quoted(d) >> quoted(hd)
        >> r >> h >> s >> quoted(ex))) {
        return nullptr;
    }

    if (t == "врач")
        return make_unique<Doctor>(i, f, b, p, d, hd, r, h, s, ex);

    if (t == "медсестра")
        return make_unique<Nurse>(i, f, b, p, d, hd, r, h, s, ex);

    if (t == "хирург")
        return make_unique<Surgeon>(i, f, b, p, d, hd, r, h, s, ex);

    if (t == "дежурный врач")
        return make_unique<DutyDoctor>(i, f, b, p, d, hd, r, h, s, ex);

    if (t == "лаборант")
        return make_unique<LaboratoryAssistant>(i, f, b, p, d, hd, r, h, s, ex);

    return nullptr;
}

/*void MedicalWorker::print(ostream& out) const {
    ostringstream hours;
    hours << fixed << setprecision(2) << total_hours;

    out << left
        << "|" << " " << setw(6) << id << " "
        << "|" << " " << setw(42) << fio << " "
        << "|" << " " << setw(20) << position << " "
        << "|" << " " << setw(20) << department << " "
        << "|" << " " << setw(11) << hours.str() << " "
        << "|" << " " << setw(11) << shifts << " "
        << "|" << " " << setw(22) << extra() << " "
        << "|\n";
}*/