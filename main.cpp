#include "WorkerManager.h"
#include "Input.h"
#include <iostream>
#include "Windows.h"
using namespace std;
int main() { 
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
WorkerManager manager;
manager.load(); 
while (true) { 
	cout << "\n----- учет рабочего времени медицинских работников -----"
	<< "\n1.добавить сотрудника" 
	<<"\n2.вывести всех сотрудников"
	<<"\n3.редактировать сотрудника"<<
	"\n4.удалить сотрудника"
	<<"\n5.добавить рабочую смену"
	<<"\n6.полиморфное копирование сотрудника"
	<<"\n7.вывести журнал смен\n0.выйти\n"; 
	int c = readInt("выберите действие-> ", 0, 7); 
switch (c) { 
case 1:
manager.add(); break; 
case 2:
manager.show(); break;
case 3:
manager.edit(); break; 
case 4:
manager.remove(); break; 
case 5:manager.addShift(); break; 
case 6:manager.copyWorker(); break; 
case 7:manager.showShifts(); break; 
case 0:
	if (readYesNo("сохранить данные и выйти ? (да / нет)-> ")) manager.save(); return 0; 
} 
 } 
}
