//#include "users.h"
#include "classes.h"
#include <vector>
using namespace std;

void role:: User::setData(const std::vector<std::shared_ptr<User>>& users) {
	role::Check check; // Создайте объект класса Check
	system("cls");
	cout << "Введите логин: " << endl;
	cin >> login;
	while (!Check::checkLogin(users, login)) {
		cout << "Введите логин: " << endl;
		cin >> login;
	}
	char c;
	cout << "Введите пароль: " << endl;
	while ((c = _getch()) != '\r')
	{
		if (c == '\b')
			if (!password.empty())
			{
				password.pop_back();
				cout << "\b \b";
			}
			else {}
		else
		{
			password += c;
			cout << "*";
		}
	}
	while (!check.checkPassword(password)) {
		cout << "Введите пароль: " << endl;
		cin >> password;
	}

	if (users.size() == 0) {
		role = 1;
	}
	else if (users.size() > 0) {
		role = 0;
	}
	cout << endl;
	system("pause");

}


void role::Authentication::registration( std::vector<std::shared_ptr<User>>& users) {
	cout << "1-Регистрация пользователь\n2-Регистрация администратора" << endl;
	cout << "Для того, чтобы вернуться к предыдущему меню, нажмите любую другую клавишу.\n\n";
	int num = _getch() - 48;

	switch (num) {
	case 1: {
		auto pacient = std::make_shared<Pacient>(); // Создаем shared_ptr для Pacient
		pacient->setAccess(0);  // Устанавливаем уровень доступа
		pacient->setData(users); // Устанавливаем данные
		users.push_back(pacient); // Добавляем указатель в вектор
		break;
	}
	case 2: {
		auto admin = std::make_shared<Admin>(); // Создаем shared_ptr для Admin
		admin->setAccess(1); // Устанавливаем уровень доступа
		admin->setData(users); // Устанавливаем данные
		users.push_back(admin); // Добавляем указатель в вектор
		break;
	}
	default:
		return; // Возврат в предыдущее меню
	}
	userInFile(users);
	system("cls");
}

int role::Authentication::enterSystem(const std::vector<std::shared_ptr<User>>& users) {
	string inputLogin, inputPassword;

	cout << "Введите логин: " << endl;
	cin >> inputLogin;

	// Очистка потока ввода после ввода логина
	cin.ignore(10000, '\n'); // Игнорируем до 10,000 символов или до новой строки

	char c;
	cout << "Введите пароль: ";
	inputPassword.clear(); // Очищаем пароль перед вводом
	while ((c = _getch()) != '\r') {
		if (c == '\b') {
			if (!inputPassword.empty()) {
				inputPassword.pop_back();
				cout << "\b \b"; // Удаляем символ из вывода
			}
		}
		else {
			inputPassword += c;
			cout << "*"; // Показываем звездочку вместо символа пароля
		}
	}
	cout << endl;

	// Проверка логина и пароля
	for (int i = 0; i < users.size(); i++) {
		if (inputLogin == users[i]->getLogin() && inputPassword == users[i]->getPassword()) {
			cout << "Авторизация прошла успешно!" << endl;
			system("pause");
			return i;
		}
	}

	system("cls");
	cout << "Введен неверный логин или пароль!" << endl;
	system("pause");
	return -1;
}


bool role:: Check:: checkLogin(const std::vector<std::shared_ptr<User>>& users, string login) {
	bool loginExist = false;
	int lat = 1, flag = 1;
	for (int i = 0; i < users.size(); i++) {
		if (users[i]->getLogin() == login) {
			loginExist = true;
			break;
		}
	}
	if (loginExist) {
		cin.clear();
		cout << "Пользователь с таким логином уже существует!" << endl;
		return false;
	}
	for (char c : login) {
		if (!isalnum(c)) { lat = 0; flag = 0; }
	}
	if (lat == 0) { cout << "Пароль должен содержать только цифры и латинские буквы!" << endl; }
	if (flag == 0) { return false; }
	return true;
}

bool role:: Check:: checkPassword(string password) {
	int flag = 1, lat = 1;
	if (password.size() < 8) { cout << "Пароль должен быть 8 символов и больше!" << endl; flag = 0; }
	for (char c : password) {
		if (!isalnum(c)) { lat = 0; flag = 0; }
	}
	if (lat == 0) { cout << "Пароль должен содержать только цифры и латинские буквы!" << endl; }
	if (flag == 1) { return true; }
	else { return false; }
}

int role::Check:: checkCardLenth(long long int number) {
	long long int temp = number;
	int lenth = 0;
	while (temp != 0) {
		lenth++;
		temp /= 10;
	}
	return lenth;
}

string replaceSpacingOnStar(string str) {
	replace(str.begin(), str.end(), ' ', '*');
	return str;
}

string replaceStarOnSpacing(string str) {
	replace(str.begin(), str.end(), '*', ' ');
	return str;
}

bool role:: Check::isEmpty(const Card& card) {
	return card.getCardName().empty() && card.getNumber() <= 0 &&
		card.getSVV() <= 0 && card.getDate().empty();
}

void Card::printCardInfo() {
	cout << "Номер карты: " << number << endl;
	cout << "Имя на карте: " << cardName << endl;
	cout << "Срок действия: " << Date << endl;
	cout << "SVV-код: " << SVV << endl;
}


void Card::setCard() {
	std::string input;

	std::cout << "Введите номер карты: ";
	cin >> number;
	int lenth = role::Check::checkCardLenth(number);
	while (lenth != 16) {
		cout << "Номер карты должен содержать 16 цифр! Введите еще раз: " << endl;
		cin >> number;
		lenth = role::Check::checkCardLenth(number);
	}
	cout << "Номер карты: " << number << std::endl; // Проверка

	cout << "Введите имя на карте: ";
	cin.ignore(); // Очищаем буфер перед вводом строки
	getline(std::cin, cardName);
	cout << "Имя на карте: " << cardName << std::endl; // Проверка

	while (true) {
		std::cout << "Введите срок действия (ММ/ГГ): ";
		std::cin >> Date;

		// Проверка формата
		if (Date.length() == 5 && Date[2] == '/') {
			// Проверка, что ММ и ГГ - это цифры
			if (isdigit(Date[0]) && isdigit(Date[1]) && isdigit(Date[3]) && isdigit(Date[4])) {
				// Проверка на корректность месяца
				int month = (Date[0] - '0') * 10 + (Date[1] - '0'); // Преобразование символов в число
				if (month >= 1 && month <= 12) {
					break; // Формат правильный, выходим из цикла
				}
			}
		}
	}
	cout << "Срок действия: " << Date << std::endl; // Проверка



	cout << "Введите SVV-код: ";
	cin >> SVV; // Считываем как int
	cout << "SVV-код: " << SVV << std::endl; // Проверка
}

void Card::setCard(long long int num, int svv) {
	number = num;
	SVV = svv;

	int length = role::Check::checkCardLenth(number);
	while (length != 16) {
		std::cout << "Номер карты должен содержать 16 цифр! Введите еще раз: " << std::endl;
		std::cin >> number;
		length = role::Check::checkCardLenth(number);
	}

	std::cout << "Номер карты: " << number << std::endl; // Проверка
	std::cout << "SVV-код: " << SVV << std::endl; // Проверка

	// Можно оставить пустое значение для других полей или добавить их позже
	Date = "";
	cardName = "";
}

void role::Authentication::userInFile(const std::vector<std::shared_ptr<User>>& users) {
	ofstream file;
	file.open("Users_info.txt", ios::out | ios::trunc | ios::binary);
	if (!file.is_open()) {
		cout << "Ошибка открытия файла!" << endl;
		return;
	}

	// Создаем экземпляр шифратора с сдвигом (например, 3)
	CaesarCipher<int> cipher(3);

	int usersCount = static_cast<int>(users.size());
	file.write(reinterpret_cast<const char*>(&usersCount), sizeof(int));
	for (const auto& user : users) {
		file.write(user->getLogin().c_str(), user->getLogin().length() + 1);

		// Шифруем пароль перед записью
		std::string encryptedPassword = cipher.encrypt(user->getPassword());
		file.write(encryptedPassword.c_str(), encryptedPassword.length() + 1);

		int newRole = user->getRole();
		int newAccess = user->getAccess();
		file.write(reinterpret_cast<const char*>(&newRole), sizeof(int));
		file.write(reinterpret_cast<const char*>(&newAccess), sizeof(int));
	}

	file.close();
}

void role::Authentication::userOutFile(std::vector<std::shared_ptr<User>>& users) {
	ifstream file("Users_info.txt", ios::in | ios::binary);
	if (!file.is_open()) {
		cout << "Ошибка открытия файла!" << endl;
		return;
	}

	CaesarCipher<int> cipher(3); // Сдвиг должен совпадать с шифрованием
	int usersCount;
	file.read(reinterpret_cast<char*>(&usersCount), sizeof(int));

	for (int j = 0; j < usersCount; j++) {
		string newLogin;
		string newPassword;

		getline(file, newLogin, '\0'); // Чтение логина
		getline(file, newPassword, '\0'); // Чтение зашифрованного пароля

		int newRole;
		file.read(reinterpret_cast<char*>(&newRole), sizeof(int));

		int newAccess;
		file.read(reinterpret_cast<char*>(&newAccess), sizeof(int));

		// Дешифруем пароль после чтения
		newPassword = cipher.decrypt(newPassword);

		// Создаем объект производного класса на основе роли
		shared_ptr<User> user;
		if (newRole == 1) {
			user = make_shared<Admin>();
		}
		else if (newRole == 0) {
			user = make_shared<Pacient>();
		}

		if (user) {
			user->setLogin(newLogin);
			user->setPassword(newPassword); // Дешифрованный пароль
			user->setRole(newRole);
			user->setAccess(newAccess);

			users.push_back(user);
		}
	}

	file.close();
}

bool role::Authentication::isDuplicateAppointment(const Appointment* newAppointment) {
	std::ifstream inFile("appointments.txt");
	if (!inFile.is_open()) {
		std::cerr << "Ошибка открытия файла для проверки дубликатов!" << std::endl;
		return false; // Лучше вернуть false, если файл не открыт
	}

	std::string appointmentName, appointmentSurname, appointmentSpecialization;
	int appointmentExperience; // Исправлено на int
	int number;
	std::string date, time, userLogin;

	while (inFile >> appointmentName >> appointmentSurname >> appointmentSpecialization
		>> appointmentExperience >> number >> date >> time >> userLogin) {
		// Проверка на совпадение всех полей
		if (appointmentName == newAppointment->appointmentName &&
			appointmentSurname == newAppointment->appointmentSurname &&
			appointmentSpecialization == newAppointment->appointmentSpecialization &&
			appointmentExperience == newAppointment->appointmentExperience && // Сравнение int
			number == newAppointment->number &&
			date == newAppointment->date &&
			time == newAppointment->time &&
			userLogin == newAppointment->userLogin) {
			inFile.close();
			return true; // Найден дубликат
		}
	}

	inFile.close();
	return false; // Дубликатов не найдено
}


void role::Authentication::saveAppointments(const std::vector<Appointment*>& appointments) {
	std::ofstream outFile("appointments.txt", std::ios::out | std::ios::trunc); // Открытие в режиме перезаписи
	if (outFile.is_open()) {
		for (const auto& appointment : appointments) {
			outFile << appointment->appointmentName << " "
				<< appointment->appointmentSurname << " "
				<< appointment->appointmentSpecialization << " "
				<< appointment->appointmentExperience << " "
				<< appointment->number << " "
				<< appointment->date << " "
				<< appointment->time << " "
				<< appointment->userLogin << " "
				<< appointment->num << " "
				<< appointment->payed << "\n"; // Сохранение статуса оплаты
		}
		outFile.close();
		/*std::cout << "Записи успешно сохранены!" << std::endl;*/
	}
	else {
		std::cerr << "Ошибка открытия файла для записи!" << std::endl;
	}
}

void role::Authentication::loadAppointments(std::vector<Appointment*>& appointments) {
	std::ifstream inFile("appointments.txt");

	if (!inFile.is_open()) {
		std::cerr << "Ошибка открытия файла для чтения!" << std::endl;
		return;
	}

	// Проверка, что файл не пустой
	if (inFile.peek() == std::ifstream::traits_type::eof()) {
		std::cout << "Файл пустой. Нет записей для загрузки." << std::endl;
		inFile.close();
		return;
	}

	std::string appointmentName, appointmentSurname, appointmentSpecialization;
	int appointmentExperience; // Изменено на int
	int number, num;
	bool payed;
	std::string date, time, userLogin;

	// Обработка каждой строки файла
	while (inFile >> appointmentName >> appointmentSurname >> appointmentSpecialization
		>> appointmentExperience >> number >> date >> time >> userLogin >> num >> payed) {
		// Создание новой записи
		Appointment* appointment = new Appointment(); // Убедитесь, что у вас есть конструктор по умолчанию
		appointment->appointmentName = appointmentName;
		appointment->appointmentSurname = appointmentSurname;
		appointment->appointmentSpecialization = appointmentSpecialization;
		appointment->appointmentExperience = appointmentExperience;
		appointment->number = number;
		appointment->date = date;
		appointment->time = time;
		appointment->userLogin = userLogin; // Считываем логин
		appointment->num = num; // Считываем статус записи
		appointment->payed = payed; // Считываем статус оплаты

		appointments.push_back(appointment);
		
	}

	inFile.close();
	/*std::cout << "Записи успешно загружены! Всего записей: " << appointments.size() << std::endl;*/
}

const string filename = "schedules.txt";

void role::Authentication::loadScheduleFromFile(std::vector<Doctor>& doctors) {
	std::ifstream inFile("schedule.txt");
	if (inFile.is_open()) {
		int doctorNumber, id;
		std::string date, time;

		// Очищаем расписания перед загрузкой
		for (auto& doctor : doctors) {
			doctor.schedule.clear();
		}

		while (inFile >> doctorNumber >> id >> date >> time) {
			// Поиск стоматолога по номеру
			for (auto& doctor : doctors) {
				if (doctor.Number == doctorNumber) {
					// Проверка на уникальность
					bool exists = false;
					for (const auto& appointment : doctor.schedule) {
						if (appointment.id == id && appointment.date == date && appointment.time == time) {
							exists = true;
							break;
						}
					}
					if (!exists) {
						doctor.schedule.push_back(Schedule(id, date, time));
					}
					break; // Выход из цикла после нахождения стоматолога
				}
			}
		}
		inFile.close();
	}
}

void role::Authentication::saveScheduleToFile( std::vector<Doctor>& doctors) {
	std::ofstream outFile("schedule.txt", std::ios::trunc); // Открытие в режиме записи с очисткой
	if (outFile.is_open()) {
		// Сохраняем расписания всех врачей
		for (const auto& doctor : doctors) {
			for (const auto& appointment : doctor.schedule) {
				outFile << doctor.Number << " " << appointment.id << " " << appointment.date << " " << appointment.time << "\n";
			}
		}
		outFile.close();
	}
	else {
		std::cerr << "Ошибка открытия файла для записи.\n";
	}
}


void role::Authentication::updatePaymentStatus(Appointment* updatedAppointment, std::vector<Appointment*>& appointments) {
	for (auto& appointment : appointments) {
		if (appointment == updatedAppointment) {
			appointment->payed = true; // Обновляем статус оплаты
			break;
		}
	}

	// Сохранение всех записей обратно в файл
	saveAppointments(appointments); // Используем уже существующую функцию
}

void role:: User::saveCards() {
	std::ofstream cardFile("cards.txt", std::ios::app); // Открываем файл для добавления
	if (cardFile.is_open()) {
		for (const auto& card : cards) { // Проходим по всем картам в векторе
			cardFile << login << ";"
				<< card.getNumber() << ";"       // Используем геттер
				<< card.getCardName() << ";"     // Используем геттер
				<< card.getDate() << ";"          // Используем геттер
				<< card.getSVV() << "\n";
		}
		cardFile.close();
		/*std::cout << "Все карты успешно сохранены в текстовый файл!" << std::endl;*/
	}
	else {
		std::cerr << "Ошибка открытия файла для записи карт!" << std::endl;
	}
}
void role:: User::loadCards() {
	std::ifstream cardFile("cards.txt"); // Открываем файл для чтения
	if (cardFile.is_open()) {
		std::string line;
		while (std::getline(cardFile, line)) { // Читаем построчно
			std::istringstream ss(line);
			std::string token;
			Card card;

			std::getline(ss, token, ';'); // Логин
			if (token != login) { // Проверяем, соответствует ли логин
				continue; // Пропускаем строки с другим логином
			}

			std::getline(ss, token, ';'); // Номер карты
            card.setNumber(std::stoll(token)); // Используем сеттер

            std::getline(ss, token, ';'); // Имя карты
            card.setCardName(token); // Используем сеттер

            std::getline(ss, token, ';'); // Срок действия
            card.setDate(token); // Используем сеттер

            std::getline(ss, token, ';'); // SVV-код
            card.setSVV(std::stoi(token)); // Используем сеттер

			cards.push_back(card); // Добавляем карту в вектор
		}
		cardFile.close();
		/*std::cout << "Карты успешно загружены из файла для пользователя: " << login << std::endl;*/
	}
	
}