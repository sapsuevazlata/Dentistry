//#pragma once
//#include <vector>
//#include "users.h"
//#include "appointment.h"
//#include <map>
//using namespace std;

//class Schedule {
//public:
//	int id; // »дентификатор записи
//	string date; // ƒата
//	string time; // ¬рем€
//
//	Schedule(int id, string date, string time)
//		: id(id), date(date), time(time) {}
//};
//
//class Doctor{
//public:
//	Doctor(int Number, string name, string surname, string specialization, int experience) {
//		this->Number = Number;
//		this->name = name;
//		this->surname = surname;
//		this->specialization = specialization;
//		this->experience = experience;
//	}
//	Doctor() {}
//	int Number;
//	string name;
//	string surname;
//	string specialization;
//	int experience;
//	vector<Schedule> schedule; 
//	void setVet(vector<Doctor>& doctors);//инициализаци€ сотрудника
//};

//void showSchedule(vector <Doctor>& doctors);
//void addScheduleForDoctor(Doctor& doctor);
//void changeForDoctor(Doctor& doctor);
//void editScheduleForDoctor(vector<Doctor>& doctors);
//void removeScheduleForDoctor(vector<Doctor>& doctors);

//void viewVetRoof();//просмотр шапки каталога
//void viewVet(vector<Doctor>& doctors);//вывод списка заказов
//void addVet(vector<Doctor>& doctors);//добавление ветеринаров в список
//void deleteVet(vector<Doctor>& doctors);//удаление ветеринара


//void find(vector<Doctor>& doctors);//меню поиска
//void findByName(vector<Doctor>& doctors);//поиск по типу издели€
//void findBySurname(vector<Doctor>& doctors);//поиск по бренду
//void findBySpecialization(vector<Doctor>& doctors);//поиск по материалу
//void findByExperience(vector<Doctor>& doctors);//поиск по цене

void vetInFile(vector<Doctor>& doctors);//сохранение ветеринаров в файл
void vetOutFile(vector<Doctor>& doctors);//чтение ветеринаров из файла

//void sortByNameAsc(vector<Doctor>& doctors, int left, int right);//сортировка по возрастанию по типу издели€
//void sortByNameDes(vector<Doctor>& doctors, int left, int right);//сортировка по уюыванию по типу издели€
//void sortBySurnameAsc(vector<Doctor>& doctorss, int left, int right);//сортировка по возрастанию по бренду
//void sortBySurnameDes(vector<Doctor>& doctors, int left, int right);//сортировка по убыванию по бренду
//void sortBySpecializationAsc(vector<Doctor>& doctorss, int left, int right);//сортировка по возрастанию по материалу
//void sortBySpecializationDes(vector<Doctor>& doctors, int left, int right);//сортировка по убыванию по материалу
//void sortByExperienceAsc(vector<Doctor>& doctors, int left, int right);//сортировка по возрастанию по цене
//void sortByExperienceDes(vector<Doctor>& doctorss, int left, int right);//сортировка по убыванию по цене
//void sortMenu(vector<Doctor>& doctors);//меню сортировки
//
//void filtrMenu1(vector<Doctor>& doctors);//меню фильтрации
//void filtrByName1(vector<Doctor>& doctors);//фильтраци€ по типу издели€
//void filtrBySurname1(vector<Doctor>& doctors);//фильтраци€ по бренду
//void filtrBySpecialization1(vector<Doctor>& doctors);//фильтраци€ по материалу
//void filtrByExperience1(vector<Doctor>& doctors);//фильтраци€ по цене
//
//void filtrMenu2(vector<Doctor>& doctors);//меню фильтрации
//void filtrByName2(vector<Doctor>& doctors);//фильтраци€ по типу издели€
//void filtrBySurname2(vector<Doctor>& doctors);//фильтраци€ по бренду
//void filtrBySpecialization2(vector<Doctor>& doctors);//фильтраци€ по материалу
//void filtrByExperience2(vector<Doctor>& doctors);//фильтраци€ по цене