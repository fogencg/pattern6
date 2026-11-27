#include "WorkerManager.h"
#include "Doctor.h"
#include "Nurse.h"
#include "Surgeon.h"
#include "DutyDoctor.h"
#include "LaboratoryAssistant.h"
#include "Input.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <vector>
#include <string>

using namespace std;

const vector<int> WORKER_WIDTHS = { 4, 30, 18, 30, 8, 6, 22 };
const vector<int> SHIFT_WIDTHS = { 14, 14, 8, 24 };

string fitCell(const string& value, int width) {
    string result;
    int chars = 0;
    size_t i = 0;

    while (i < value.size()) {
        unsigned char c = static_cast<unsigned char>(value[i]);

        int len = 1;

        if ((c & 0xE0) == 0xC0) len = 2;
        else if ((c & 0xF0) == 0xE0) len = 3;
        else if ((c & 0xF8) == 0xF0) len = 4;

        if (chars >= width) break;

        result.append(value, i, len);
        i += len;
        chars++;
    }

    while (chars < width) {
        result += ' ';
        chars++;
    }

    return result;
}

// вывод одной строки таблицы
void printRow(const vector<string>& cells, const vector<int>& widths) {
    cout << "|";

    for (size_t i = 0; i < widths.size(); i++) {
        cout << " " << fitCell(cells[i], widths[i]) << " |";
    }

    cout << "\n";
}

// вывод горизонтальной линии таблицы
void printLine(const vector<int>& widths) {
    cout << "+";

    for (size_t i = 0; i < widths.size(); i++) {
        cout << string(widths[i] + 2, '-');

        if (i + 1 < widths.size()) {
            cout << "+";
        }
    }

    cout << "+\n";
}

WorkerManager::WorkerManager() : nextId(1) {}

void WorkerManager::load() {
    workers.clear();

    const char* files[] = {
        "doctors.txt",
        "nurses.txt",
        "surgeons.txt",
        "duty_doctors.txt",
        "laboratory_assistants.txt"
    };

    for (const char* name : files) {
        ifstream in(name);

        while (in) {
            auto p = MedicalWorker::load(in);

            if (p) {
                nextId = max(nextId, p->getId() + 1);
                workers.push_back(move(p));
            }
        }
    }
}

void WorkerManager::save() const {
    const char* files[] = {
    "doctors.txt",
    "nurses.txt",
    "surgeons.txt",
    "duty_doctors.txt",
    "laboratory_assistants.txt"
    };

    const char* types[] = {
        "врач",
        "медсестра",
        "хирург",
        "дежурный врач",
        "лаборант"
    };

    for (int i = 0; i < 5; ++i) {
        ofstream out(files[i]);

        for (const auto& w : workers) {
            if (w->type() == types[i]) {
                w->save(out);
            }
        }
    }
}


void WorkerManager::add() {
    cout << "\nтип сотрудника:\n";
    cout << "1. врач\n";
    cout << "2. медсестра\n";
    cout << "3. хирург\n";
    cout << "4. дежурный врач\n";
    cout << "5. лаборант\n";

    int t = readInt("выберите тип-> ", 1, 5);

    string f = readText("фио-> ");
    int b = readInt("год рождения-> ", 1900, 2026);
    string dep = readText("отделение-> ");
    string hd = readDate("дата приема (дд.мм.гггг)-> ");
    double rate = readDouble("ставка (0.1-2.0)-> ", 0.1, 2.0);

    unique_ptr<MedicalWorker> p;

    if (t == 1) {
        DoctorCreator creator;
        p = creator.create(
            nextId++, f, b, dep, hd, rate,
            readText("специальность-> ")
        );
    }
    else if (t == 2) {
        string cat = readText("категория медсестры-> ");
        p = NurseFactory::create(nextId++, f, b, dep, hd, rate, cat);
    }
    else if (t == 3) {
        int ops = readInt("количество операций-> ", 0, 100000);
        p = Surgeon::createSurgeon(nextId++, f, b, dep, hd, rate, ops);
    }
    else if (t == 4) {
        int n = readInt("количество ночных дежурств-> ", 0, 100000);

        p = make_unique<DutyDoctor>(
            nextId++, f, b, "дежурный врач",
            dep, hd, rate, 0, 0, to_string(n)
        );
    }
    else {
        string lab = readText("название лаборатории-> ");

        p = make_unique<LaboratoryAssistant>(
            nextId++, f, b, "лаборант",
            dep, hd, rate, 0, 0, lab
        );
    }

    workers.push_back(move(p));
    save();

    cout << "сотрудник добавлен\n";
}


void WorkerManager::show() const {
    if (workers.empty()) {
        cout << "записей пока нет\n";
        return;
    }

    cout << "\nсписок медицинских работников\n";

    printLine(WORKER_WIDTHS);

    printRow(
        { "id", "фио", "должность", "отделение",
          "часы", "смены", "дополнительные данные" },
        WORKER_WIDTHS
    );

    printLine(WORKER_WIDTHS);

    for (const auto& w : workers) {
        w->print(cout);
    }

    printLine(WORKER_WIDTHS);
}


void WorkerManager::edit() {
    if (workers.empty()) {
        cout << "список пуст\n";
        return;
    }

    show();

    int id;

    while (true) {
        cout << "введите id сотрудника для редактирования-> ";
        cin >> id;

        if (cin.good() && id > 0) {
            cin.ignore(100, '\n');
            break;
        }

        cin.clear();
        cout << "\nнеправильный ввод данных\n";
        cin.ignore(100, '\n');
    }

    for (auto& w : workers) {
        if (w->getId() == id) {
            int choice;

            while (true) {
                cout << "\nредактирование сотрудника: "
                    << w->getFio() << "\n";

                cout << "1. изменить общее поле\n";
                cout << "2. изменить специфическое поле\n";
                cout << "0. завершить редактирование\n";

                cout << "выберите действие-> ";
                cin >> choice;

                if (cin.good() && choice >= 0 && choice <= 2) {
                    cin.ignore(100, '\n');
                    break;
                }

                cin.clear();
                cout << "\nнеправильный ввод данных\n";
                cin.ignore(100, '\n');
            }

            while (choice != 0) {
                switch (choice) {
                case 1:
                    w->editCommon();
                    break;

                case 2:
                    w->editExtra();
                    cout << "поле успешно изменено\n";
                    break;
                }

                save();

                while (true) {
                    cout << "\nредактировать еще одно поле?\n";
                    cout << "1. да\n";
                    cout << "0. нет\n";
                    cout << "выберите действие-> ";

                    cin >> choice;

                    if (cin.good() && (choice == 0 || choice == 1)) {
                        cin.ignore(100, '\n');
                        break;
                    }

                    cin.clear();
                    cout << "\nнеправильный ввод данных\n";
                    cin.ignore(100, '\n');
                }

                if (choice == 0) {
                    break;
                }

                while (true) {
                    cout << "\n1. изменить общее поле\n";
                    cout << "2. изменить специфическое поле\n";
                    cout << "0. завершить редактирование\n";

                    cout << "выберите действие-> ";
                    cin >> choice;

                    if (cin.good() && choice >= 0 && choice <= 2) {
                        cin.ignore(100, '\n');
                        break;
                    }

                    cin.clear();
                    cout << "\nнеправильный ввод данных\n";
                    cin.ignore(100, '\n');
                }
            }

            save();
            cout << "изменения сохранены\n";
            return;
        }
    }

    cout << "сотрудник не найден\n";
}


void WorkerManager::remove() {
    if (workers.empty()) {
        cout << "список пуст\n";
        return;
    }

    show();

    int id = readInt("id сотрудника для удаления-> ", 1, 100000000);

    auto it = find_if(
        workers.begin(),
        workers.end(),
        [&](const auto& p) {
            return p->getId() == id;
        }
    );

    if (it == workers.end()) {
        cout << "сотрудник не найден\n";
        return;
    }

    if (readYesNo("удалить выбранную запись? (да/нет)-> ")) {
        workers.erase(it);
        save();

        cout << "запись удалена\n";
    }
}

void WorkerManager::addShift() {
    if (workers.empty()) {
        cout << "список пуст\n";
        return;
    }

    show();

    int id = readInt("id сотрудника-> ", 1, 100000000);

    for (auto& w : workers) {
        if (w->getId() == id) {
            string date = readDate("дата смены (дд.мм.гггг)-> ");
            double h = readDouble("количество часов (0.1-24)-> ", 0.1, 24);

            auto shift = w->createShift(date, h);
            w->addHours(h);

            ofstream log("work_shifts.txt", ios::app);
            shift->save(log);

            cout << "рабочая смена добавлена и сохранена в work_shifts.txt\n";

            save();
            return;
        }
    }

    cout << "сотрудник не найден\n";
}


void WorkerManager::copyWorker() {
    if (workers.empty()) {
        cout << "список пуст\n";
        return;
    }

    show();

    int id = readInt("id сотрудника для копирования-> ", 1, 100000000);

    for (const auto& w : workers) {
        if (w->getId() == id) {
            auto copy = w->clone();

            copy->setId(nextId++);

            cout << "полиморфная копия создана. исходный тип: "
                << copy->type() << "\n";

            copy->editCommon();
            copy->editExtra();

            workers.push_back(move(copy));

            workers.back()->print(cout);
            save();

            return;
        }
    }

    cout << "сотрудник не найден\n";
}


void WorkerManager::showShifts() const {
    ifstream in("work_shifts.txt");

    if (!in) {
        cout << "записей о сменах пока нет\n";
        return;
    }

    cout << "\nжурнал рабочих смен\n";

    printLine(SHIFT_WIDTHS);

    printRow(
        { "id сотрудника", "дата", "часы", "тип смены" },
        SHIFT_WIDTHS
    );

    printLine(SHIFT_WIDTHS);

    int id;
    double hours;
    string date, kind;
    bool found = false;

    while (in >> id >> quoted(date) >> hours >> quoted(kind)) {
        found = true;

        ostringstream hoursText;
        hoursText << fixed << setprecision(2) << hours;

        printRow(
            { to_string(id), date, hoursText.str(), kind },
            SHIFT_WIDTHS
        );
    }

    if (!found) {
        printRow(
            { "нет записей", "", "", "" },
            SHIFT_WIDTHS
        );
    }

    printLine(SHIFT_WIDTHS);
}