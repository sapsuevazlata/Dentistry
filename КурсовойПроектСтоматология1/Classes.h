#pragma once
#include <iostream>
#include <string>
#include <windows.h>
#include <cctype> 
#include <locale.h>
#include <cstdlib>
#include <vector>
#include <conio.h> 
#include <fstream>
#include <algorithm>
#include <sstream> 
#include <random>
#include "classes.h"
#include <cstdlib>  
#include <map>
#include <iomanip>

using namespace std;

class Card {
private:
	long long int number;
	int SVV;
	string Date;
	string cardName;
public:
	void setCard();//заполнение информации карты
	void setCard(long long int num, int svv); 
	void printCardInfo();//вывод информации о карте
	// Геттеры
	long long int getNumber() const { return number; }
	int getSVV() const { return SVV; }
	string getDate() const { return Date; }
	string getCardName() const { return cardName; }

	// Сеттеры
	void setNumber(long long int num) { number = num; }
	void setSVV(int svv) { SVV = svv; }
	void setDate(const string& date) { Date = date; }
	void setCardName(const string& name) { cardName = name; }
};

class Schedule {
public:
	int id; 
	string date; 
	string time; 

	Schedule() : id(0), date(""), time("") {}

	Schedule(int id, string date, string time)
		: id(id), date(date), time(time) {}

	friend std::ostream& operator<<(std::ostream& os, const Schedule& schedule) {
		os << "ID: " << schedule.id << ", Дата: " << schedule.date << ", Время: " << schedule.time;
		return os;
	}
};

class Doctor {
public:
	Doctor(int Number, string name, string surname, string specialization, int experience) {
		this->Number = Number;
		this->name = name;
		this->surname = surname;
		this->specialization = specialization;
		this->experience = experience;
	}
	Doctor() {}
	static int doctorCount;
	int Number;
	string name;
	string surname;
	string specialization;
	int experience;
	vector<Schedule> schedule;
	void setDoctor(vector<Doctor>& doctors);//инициализация сотрудника
};

class Appointment {
public:
	Doctor* doctor;
	Schedule schedule;
	string userLogin; // Логин пользователя
	string appointmentName; // Имя врача
	string appointmentSurname; // Фамилия врача
	string appointmentSpecialization;
	int appointmentExperience; // Изменено на int
	string date;
	string time;
	int num = 1; // Статус заявки
	int number; // Номер
	bool payed = false;

	Appointment() : appointmentName(""), appointmentSurname(""),
		appointmentSpecialization(""), appointmentExperience(0),
		number(0), date(""), time(""), num(0), payed(false) {}

	// Конструктор с параметрами
	Appointment(Doctor* doctor, const Schedule& schedule, int num = 0, bool payed = false)
		: appointmentName(doctor->name),
		appointmentSurname(doctor->surname),
		appointmentSpecialization(doctor->specialization),
		appointmentExperience(doctor->experience),
		number(schedule.id),
		date(schedule.date),
		time(schedule.time),
		num(num), // Инициализация статуса заявки
		payed(payed) {} // Инициализация статуса оплаты
	
	void setAppointment(Doctor* doctor, const Schedule& schedule, const string& userLogin);
	void printAppointment(int i, const std::vector<Appointment*>& appointments);
	void getData();
};


namespace role
{
	class Pacient;

	class User {
	protected:
		int role;
		int access;
		string login;
		string password;

		vector<Card> cards;
		Card card;
	public:
		User() : role(-1), access(-1) {}
		virtual ~User() {} // Виртуальный деструктор
		std::vector<Appointment*> appointments;
		void setData(const std::vector<std::shared_ptr<User>>& users);
		void saveCards(); // Метод для сохранения карты
		void loadCards(); // Метод для загрузки карты

		virtual void showAppointments(const std::vector<Appointment*>& appointments) = 0;
		virtual void addAppointment(std::vector<Doctor>& doctors, std::vector<Appointment*>& appointments, User& currentUser) = 0;
		virtual void deleteAppointment(const std::vector<std::shared_ptr<User>>& users, int userNumber, std::vector<Appointment*>& appointments) = 0;
		virtual void payOrder(std::vector<Appointment*>& appointments) = 0;
		virtual void payForAppointment(Appointment* appointment, std::vector<Appointment*>& appointments) = 0;

		void setLogin(const std::string& newLogin) { login = newLogin; }
		void setPassword(const std::string& newPassword) { password = newPassword; }
		void setRole(int newRole) { role = newRole; }
		void setAccess(int newAccess) { access = newAccess; }

		// Getter methods
		int getRole() const { return role; }
		int getAccess() const { return access; }
		const std::string& getLogin() const { return login; }
		const std::string& getPassword() const { return password; }
	};

	class Pacient : public User {
	public:
		
		void addAppointment(std::vector<Doctor>& doctors, std::vector<Appointment*>& appointments, User& currentUser) override;
		void deleteAppointment(const std::vector<std::shared_ptr<User>>& users, int userNumber, std::vector<Appointment*>& appointments) override;
		void payForAppointment(Appointment* appointment, std::vector<Appointment*>& appointments) override;
		void payOrder(std::vector<Appointment*>& appointments) override;
		void showAppointments(const std::vector<Appointment*>& appointments) override;
	};

	class Admin : public User
	{
	public:
		void showAppointments(const std::vector<Appointment*>& appointments) override;
		void changeAppointments(const std::vector<std::shared_ptr<User>>& users, int userNumber, std::vector<Appointment*> appointments);
		void addDoctor(vector<Doctor>& doctors);//добавление ветеринаров в список
		void deleteDoctor(vector<Doctor>& doctors);//удаление ветеринара
		void viewUsers(const std::vector<std::shared_ptr<User>>& users);//просмотр клиентов
		void deleteUser( std::vector<std::shared_ptr<role::User>>& users);//удалить клиента
		void viewAdmins(const std::vector<std::shared_ptr<User>>& users);//просмотр админов
		void changeDoctor(vector<Doctor>& doctors);//изменение информации о ветеринарах
		void workWithDoctor(const std::vector<std::shared_ptr<User>>& userss, vector<Doctor>& doctors); //информация про сотрудников
		void workWithUserAccounts( std::vector<std::shared_ptr<User>>& users, int userNumber, std::vector<Appointment*>& appointments); // информация про клиентов
		void generateReport(const std::vector<Appointment*>& appointments);
		void changeUsers(const std::vector<std::shared_ptr<User>>& users, int userNumber);
		void showSchedule(const vector<Doctor>& doctors);
		void editScheduleForDoctor(vector<Doctor>& doctors);
		void removeScheduleForDoctor(vector<Doctor>& doctors);
		void addScheduleForDoctor(Doctor& doctor, std::vector<Doctor>& doctors);
		void changeForDoctor(Doctor& doctor, std::vector<Doctor>& doctors);
		void addAppointment(std::vector<Doctor>& doctors, std::vector<Appointment*>& appointments, User& currentUser) override{}
		void deleteAppointment(const std::vector<std::shared_ptr<User>>& users, int userNumber, std::vector<Appointment*>& appointments) override{}
		void payForAppointment(Appointment* appointment, std::vector<Appointment*>& appointments) override{}
		void payOrder(std::vector<Appointment*>& appointments) override{}
	};

	class Check
	{
	public:
		Card userCard; // Объект Card для проверки
		static int checkCardLenth(long long int number);
		static bool isEmpty(const Card& card) ;//проверка карты на пустоту
		static bool checkPassword(string password);//проверка пароля
		static bool checkLogin(const std::vector<std::shared_ptr<User>>& users, string login);//проверка логина
		void checkNum(int& a);//проверка на содержание только цифр
		template <typename StringType>
		static void checkLetters(StringType& str);
	};

	class Authentication {
	public:
		Admin admin;
		void userMenu( std::vector<std::shared_ptr<User>>& users,int userNumber,std::vector<Doctor>& doctors,std::vector<Appointment*>& appointmentsvoid);//меню пользователя);//меню пользователя

		void viewDoctor(vector<Doctor>& doctors);//вывод списка заказов
		void viewDoctorRoof();//просмотр шапки каталога
		void displayAppointments(const std::vector<Appointment*>& appointments);
		void updatePaymentStatus(Appointment* updatedAppointment, std::vector<Appointment*>& appointments);
		
		void userInFile(const std::vector<std::shared_ptr<User>>& users);//сохранение пользователей в файл
		void userOutFile( std::vector<std::shared_ptr<User>>& users);//чтение пользователей из файла
		
		bool isDuplicateAppointment(const Appointment* newAppointment);
		

		void loadAppointments(std::vector<Appointment*>& appointments);
		void saveAppointments(const std::vector<Appointment*>& appointments);

		void saveReportToFile(const std::vector<Appointment*>& appointments);

		void saveScheduleToFile( std::vector<Doctor>& doctors);
		void  loadScheduleFromFile(std::vector<Doctor>& doctors);

		void doctorInFile(vector<Doctor>& doctors);
		void doctorOutFile(vector<Doctor>& doctors);
		
		
		
		void start_menu();
		void registration(std::vector<std::shared_ptr<User>>& users);//регистрация пользователя
		void adminMenu(std::vector<std::shared_ptr<User>>& users, int userNumber, std::vector<Doctor>& doctors, std::vector<Appointment*>& appointments);//меню администратора
		int enterSystem(const std::vector<std::shared_ptr<User>>& users);//вход в систему

		void find(const std::vector<std::shared_ptr<User>>& users,  vector<Doctor>& doctors);//меню поиска
		void findByName(const std::vector<std::shared_ptr<User>>& users,  vector<Doctor>& doctors);//поиск по типу изделия
		void findBySurname(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors);//поиск по бренду
		void findBySpecialization(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors);//поиск по материалу
		void findByExperience(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors);//поиск по цене

		void sortByNameAsc(vector<Doctor>& doctors, int left, int right);//сортировка по возрастанию по типу изделия
		void sortByNameDes(vector<Doctor>& doctors, int left, int right);//сортировка по уюыванию по типу изделия
		void sortBySurnameAsc(vector<Doctor>& doctorss, int left, int right);//сортировка по возрастанию по бренду
		void sortBySurnameDes(vector<Doctor>& doctors, int left, int right);//сортировка по убыванию по бренду
		void sortBySpecializationAsc(vector<Doctor>& doctorss, int left, int right);//сортировка по возрастанию по материалу
		void sortBySpecializationDes(vector<Doctor>& doctors, int left, int right);//сортировка по убыванию по материалу
		void sortByExperienceAsc(vector<Doctor>& doctors, int left, int right);//сортировка по возрастанию по цене
		void sortByExperienceDes(vector<Doctor>& doctorss, int left, int right);//сортировка по убыванию по цене
		void sortMenu(vector<Doctor>& doctors);//меню сортировки

		void filtrMenu1(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors);//меню фильтрации
		void filtrByName1(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors);//фильтрация по типу изделия
		void filtrBySurname1(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors);//фильтрация по бренду
		void filtrBySpecialization1(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors);//фильтрация по материалу
		void filtrByExperience1(const std::vector<std::shared_ptr<User>>& userss, vector<Doctor>& doctors);//фильтрация по цене

		void filtrMenu2(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors);//меню фильтрации
		void filtrByName2(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors);//фильтрация по типу изделия
		void filtrBySurname2(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors);//фильтрация по бренду
		void filtrBySpecialization2(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors);//фильтрация по материалу
		void filtrByExperience2(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors);//фильтрация по цене
	};
}



template <typename T>
class CaesarCipher {
private:
	T shift; // Количество позиций для сдвига в шифре Цезаря

public:
	CaesarCipher(T shiftValue) : shift(shiftValue) {}

	// Метод для шифрования пароля
	std::string encrypt(const std::string& password) const {
		std::string encryptedPassword = password;

		for (char& ch : encryptedPassword) {
			if (isalnum(ch)) { // Проверка, что символ является буквой или цифрой
				char base;
				if (isupper(ch)) {
					base = 'A';
					ch = (ch - base + shift) % 26 + base; // Для заглавных букв
				}
				else if (islower(ch)) {
					base = 'a';
					ch = (ch - base + shift) % 26 + base; // Для строчных букв
				}
				else if (isdigit(ch)) {
					base = '0';
					ch = (ch - base + shift) % 10 + base; // Для цифр
				}
			}
		}

		return encryptedPassword;
	}

	// Метод для дешифрования пароля
	std::string decrypt(const std::string& encryptedPassword) const {
		std::string decryptedPassword = encryptedPassword;

		for (char& ch : decryptedPassword) {
			if (isalnum(ch)) { // Проверка, что символ является буквой или цифрой
				char base;
				if (isupper(ch)) {
					base = 'A';
					ch = (ch - base - shift + 26) % 26 + base; // Для заглавных букв
				}
				else if (islower(ch)) {
					base = 'a';
					ch = (ch - base - shift + 26) % 26 + base; // Для строчных букв
				}
				else if (isdigit(ch)) {
					base = '0';
					ch = (ch - base - shift + 10) % 10 + base; // Для цифр
				}
			}
		}

		return decryptedPassword;
	}
};




