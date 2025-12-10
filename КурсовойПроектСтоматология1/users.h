#pragma once
#include <iostream>
#include <string>
//#include <windows.h>
//#include <cctype> // проверки на ввод цифр, букв
//#include <locale.h>
//#include <cstdlib>
//#include <vector>
//#include <conio.h> /// для _getch
//#include <iomanip> /// для setw
//#include <fstream>
//#include <algorithm>
//#include <sstream> // преобразование строк
//#include <random>
//#include "appointment.h"
//#include "doctor.h"
//#include <map>
//using namespace std;

//class User {
//public:
//	int role = -1;
//	int access = -1;
//	string login;
//	string password;
//	vector<Appointment*> appointments;
//	virtual void setData(vector<User>& users);
//	virtual void changeAppointments(vector<User>& users, int userNumber);
//	virtual void addAppointment(vector<Doctor>& doctors);
//	virtual void getAppointments();
//	 virtual void changeUsers(vector<User>& users, int userNumber);
//	virtual void deleteAppointment(vector<User>& users, int userNumber);
//	virtual ~User() {} // Виртуальный деструктор
//};
//
//
//class Pacient : public User {
//public:
//	void setData(vector<User>& users) override;
//	void getAppointments() override;
//	void addAppointment(vector<Doctor>& doctors) override;
//	void deleteAppointment(vector<User>& users, int userNumber) override;
//};
//
//class Admin : public User
//{
//	void setData(vector<User>& users) override;
//	void getAppointments() override;
//	void changeAppointments(vector<User>& users, int userNumber) override;
//	void changeUsers(vector<User>& users, int userNumber) override;
//};



//void registration(vector <User>& users);//регистрация пользователя
//int enterSystem(vector <User>& users);//вход в систему
//void adminMenu(vector <User>& users, int userNumber, class vector<Doctor>& doctors);//меню администратора
//void workWithVets(vector<Doctor>& doctors); //информация про сотрудников
//void workWithUserAccounts(vector<User>& users, int userNumber); // информация про клиентов
//void userMenu(vector <User>& users, int userNumber, class vector<Doctor>& doctors);//меню пользователя

//bool checkLogin(vector <User>& users, string login);//проверка логина
//bool checkPassword(string password);//проверка пароля


//void userInFile(vector <User>& users);//сохранение пользователей в файл
//void userOutFile(vector <User>& users);//чтение пользователей из файла
//
//void appointmentsInFile(vector <User>& users);//сохранение записей в файл
//void appointmentsOutFile(vector <User>& users);//чтение записей из файла

//void viewAppointments(vector<User>& users);//просмотр записей
//void viewUsers(vector<User>& users);//просмотр клиентов
//void deleteUser(vector<User>& users);//удалить клиента
//void viewAdmins(vector<User>& users);//просмотр админов

//void changeVet(vector<Doctor>& doctors);//изменение информации о ветеринарах
//void checkNum(int& a);//проверка на содержание только цифр
//void checkLetters(string& str);//проверка на содержание только букв
