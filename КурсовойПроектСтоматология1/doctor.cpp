#include "classes.h"

using namespace std;

void role::Check::checkNum(int& a) {
	while (cin.fail() || a < 0) {
		cin.clear();
		cin.ignore(32767, '\n');
		cout << "Нужно ввести положительное число. Попробуйте еще раз: ";
		cin >> a;
	}
}


template <typename StringType>
void role::Check::checkLetters(StringType& str)
{
	int p = 0;
	while (p != 3)
	{
		p = 0;
		for (size_t i = 0; i < str.length(); i++)
		{
			if (isdigit(str[i])) {
				p++;
			}
		}
		if (p != 0) {
			std::cout << "Не должно быть цифр! Попробуйте еще раз: " << std::endl;
			std::cin >> str; // Можно использовать getline для ввода с пробелами
		}
		else {
			p = 3; // Условие выхода из цикла
		}
	}
}


void checkCharLetters(char& str) {
	int p = 0;
	while (p != 3) {
		p = 0;
		if (isdigit(str)) {
			p++;
		}
		if (p != 0) {
			cout << "Не должно быть цифр! Попробуйте еще раз: " << endl;
			cin >> str;
		}
		else if (p == 0) { p = 3; }
	}
}

void role::Authentication::start_menu() {
	
	vector<Appointment*> appointments; // Вектор для хранения записей
	
	vector<std::shared_ptr<User>> users;
	
	
	userOutFile(users);
	loadAppointments(appointments); // Загружаем записи
	vector<Doctor> doctors;
	doctorOutFile(doctors);
	loadScheduleFromFile(doctors);
	

	while (true) {
		system("cls");
		cout << "Добро пожаловать в систему!" << endl;
		cout << "Что вы хотите сделать? Выберите соответствующее число.\n";
		cout << "1 - Войти в систему;\n2 - Зарегистрироваться в системе;\n";
		cout << "Для того, чтобы выйти из системы, нажмите любую другую клавишу.\n\n";

		int ch = _getch() - 48;
		switch (ch) {
		case 1: {
			system("cls");
			int userNumber = enterSystem(users);
			if (userNumber != -1) {
				system("cls");
				if (users[userNumber]->getRole() == 1 && users[userNumber]->getAccess() == 1) {
					cout << "Добрый день, " << users[userNumber]->getLogin() << "!" << endl;
					adminMenu(users, userNumber, doctors,appointments);
				}
				else if (users[userNumber]->getRole() == 0 && users[userNumber]->getAccess() == 0) {
					
					userMenu(users, userNumber, doctors, appointments); // Передаем auth
				}
				else {
					system("cls");
					cout << "Вам отказано в доступе! Требуется разрешение администратора.\n";
					system("pause");
				}
			}
		} break;
		case 2: {
			system("cls");
			registration(users);
		} break;
		default: {
			userInFile(users);
			return;
		}
		}
	}
}

void role::Authentication::userMenu(std::vector<std::shared_ptr<User>>& users,int userNumber,std::vector<Doctor>& doctors,std::vector<Appointment*>& appointments) {
	role::User& currentUser = *users[userNumber];
	
	while (true) {
		system("cls");
		cout << "=============================" << setw(20) << "Меню пользователя" << setw(30) << "=============================" << endl;
		cout << endl;
		cout << "1. Посмотреть список стоматологов" << endl;
		cout << "2. Отсортировать стоматологов" << endl;
		cout << "3. Найти нужного стоматолога" << endl;
		cout << "4. Отфильтровать стоматологов (диапазонный поиск)" << endl;
		cout << "5. Записаться на приём" << endl;
		cout << "6. Посмотреть свои записи" << endl;
		cout << "7. Отменить запись" << endl;
		cout << "8. Отфильтровать стоматологов (автоподстановка)" << endl;
		cout << "9. Оплатить запись" << endl;
		cout << "Нажмите любую клавишу для выхода." << endl;

		int ch = _getch() - 48;
		switch (ch) {
		case 1:
			system("cls");
			viewDoctor(doctors);
			system("pause");
			break;
		case 2:
			system("cls");
			sortMenu(doctors);
			break;
		case 3:
			system("cls");
			
			find(users,doctors);
			break;
		case 4:
			system("cls");
			
			filtrMenu1(users, doctors);
			break;
		case 5: {
			system("cls");
			viewDoctor(doctors);
			currentUser.addAppointment(doctors, appointments, currentUser);
			system("pause");
			break;
		}
		case 6: {
			system("cls");
			currentUser.showAppointments(appointments); // Показываем записи для текущего пользователя
			system("pause");
			break;
		}
		case 7: {
			system("cls");
			currentUser.showAppointments(appointments);
			currentUser.deleteAppointment(users, userNumber, appointments); // Удаление записи
			//saveAppointments(appointments); // Сохраняем изменения после удаления
			system("pause");
			break;
		}
		case 8:
			system("cls");
			filtrMenu2(users,doctors);
			break;
		case 9:
			system("cls");
			currentUser.payOrder(appointments);
			break;
		default:
			system("cls");
			return;
		}
	}
}

void role::Admin:: workWithDoctor(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors) {
	Authentication  authentication;
	while (true) {
		system("cls");
		cout << "======= Работа с записями о сотрудниках стоматологической клиники =======\n";
		cout << "1 - Просмотреть данные о сотрудниках;\n";
		cout << "2 - Добавить нового сотрудника;\n";
		cout << "3 - Редактировать данные о сотруднике;\n";
		cout << "4 - Удалить информацию о сотруднике;\n";
		cout << "5 - Искать информацию о сотруднике;\n";
		cout << "6 - Отсортировать данные о сотрудниках;\n";
		cout << "7 - Отфильтровать данные о сотрудниках(диапазонный поиск);\n";
		cout << "8 - Отфильтровать данные о сотрудниках(автоподстановка);\n";
		cout << "9 - Просмотр расписания стоматологов;\n";
		cout << "10 - Редактирование расписания стоматологов;\n";
		cout << "11 - Удаление расписания стоматологов;\n";
		cout << "Для того, чтобы выйти из режима работы с данными о сотрудниках, нажмите любую другую клавишу.\n\n";

		int choice;
		cout << "Введите ваш выбор: ";
		cin >> choice; // Читаем целое число

		switch (choice) {
		case 1:
			system("cls");
			authentication.viewDoctor(doctors);
			system("pause");
			break;
		case 2:
			system("cls");
			addDoctor(doctors);
			authentication.doctorInFile(doctors);
			authentication.viewDoctor(doctors);
			system("pause");
			break;
		case 3:
			system("cls");
			changeDoctor(doctors);
			authentication.doctorInFile(doctors);
			break;
		case 4:
			system("cls");
			deleteDoctor(doctors);
			authentication.doctorInFile(doctors);
			authentication.viewDoctor(doctors);
			system("pause");
			break;
		case 5:
			system("cls");
			authentication.find(users,doctors);
			break;
		case 6:
			system("cls");
			authentication.sortMenu(doctors);
			break;
		case 7:
			system("cls");
			authentication.filtrMenu1(users, doctors);
			break;
		case 8:
			system("cls");
			authentication.filtrMenu2(users, doctors);
			break;
		case 9:
			system("cls");
			authentication.viewDoctor(doctors);
			showSchedule(doctors);
			system("pause");
			break;
		case 10:
			system("cls");
			authentication.viewDoctor(doctors);
			editScheduleForDoctor(doctors);
			
			system("pause");
			break;
		case 11:
			system("cls");
			authentication.viewDoctor(doctors);
			showSchedule(doctors);
			removeScheduleForDoctor(doctors);
			system("pause");
			break;
		default: {
			cin.clear(); // Очищаем состояние потока
			system("cls");
			return; // Выход из функции
		}
		}
	}
}

void role::Admin::showAppointments(const std::vector<Appointment*>& appointments) {
	
	if (appointments.empty()) {
		std::cout << "У вас нет записей!" << std::endl;
		return;
	}

		std::cout << "Ваши записи:" << std::endl;
	for (size_t i = 0; i < appointments.size(); ++i) {
		appointments[i]->printAppointment(i, appointments); // Отображаем каждую запись с индексом
	}
}

void role::Pacient::showAppointments(const std::vector<Appointment*>& appointments) {
	// Проверяем, есть ли у пользователя записи
	std::vector<Appointment*> userAppointments; // Вектор для хранения записей пользователя

	// Предполагается, что у User есть поле login
	std::string userLogin = this->login; // Логин текущего пользователя

	// Фильтруем записи по логину
	for (const auto& appointment : appointments) {
		if (appointment->userLogin == userLogin) {
			userAppointments.push_back(appointment);
		}
	}

	// Если у пользователя нет записей
	if (userAppointments.empty()) {
		std::cout << "У вас нет записей!" << std::endl;
		return;
	}

	std::cout << "Ваши записи:" << std::endl;
	for (size_t i = 0; i < userAppointments.size(); ++i) {
		userAppointments[i]->printAppointment(i, userAppointments); // Отображаем каждую запись
	}
}

void role::Admin::removeScheduleForDoctor(vector<Doctor>& doctors) {
	Authentication authentication;
	int doctorNumber;
	cout << "Введите номер стоматолога: ";
	cin >> doctorNumber;

	// Поиск стоматолога по номеру
	for (auto& doctor : doctors) {
		if (doctor.Number == doctorNumber) {
			int id;
			cout << "Введите ID записи для удаления: ";
			cin >> id;

			// Поиск записи по ID и удаление
			for (auto it = doctor.schedule.begin(); it != doctor.schedule.end(); ++it) {
				if (it->id == id) {
					doctor.schedule.erase(it);
					cout << "Запись с ID " << id << " удалена.\n";
					authentication.saveScheduleToFile(doctors);
					return; // Завершить функцию после удаления
				}
			}
			cout << "Запись с ID " << id << " не найдена.\n";
			return; // Завершить функцию, если запись не найдена
		}
	}

	cout << "Стоматолог с номером " << doctorNumber << " не найден.\n";
	return;
}

void role::Admin::showSchedule(const std::vector<Doctor>& doctors) {
	int doctorNumber;
	std::cout << "Введите номер стоматолога: ";
	std::cin >> doctorNumber;

	// Поиск стоматолога по номеру
	for (const auto& doctor : doctors) {
		if (doctor.Number == doctorNumber) {
			std::cout << "Расписание стоматолога " << doctor.name << " " << doctor.surname << ":\n";
			if (doctor.schedule.empty()) {
				std::cout << "Расписание пусто.\n";
			}
			else {
				for (const auto& appointment : doctor.schedule) {
					std::cout << appointment; // Используем перегруженный оператор <<
				}
			}
			return; // Завершить функцию после отображения расписания
		}
	}

	std::cout << "Стоматолог с номером " << doctorNumber << " не найден.\n";
}


 void role::Admin::addScheduleForDoctor(Doctor & doctor, std::vector<Doctor>&doctors) {
	Authentication authentication;
	int id;
	string date, time;

	cout << "Введите ID записи: ";
	cin >> id;

	// Проверка на уникальность
	for (const auto& appointment : doctor.schedule) {
		if (appointment.id == id) {
			std::cout << "Запись с таким ID уже существует.\n";
			return;
		}
	}

	cout << "Введите дату (YYYY-MM-DD): ";
	cin >> date;
	cout << "Введите время (HH:MM): ";
	cin >> time;

	// Проверка на уникальность по дате и времени
	for (const auto& appointment : doctor.schedule) {
		if (appointment.date == date && appointment.time == time) {
			std::cout << "Запись с такой датой и временем уже существует.\n";
			return;
		}
	}

	// Добавляем новое расписание
	doctor.schedule.push_back(Schedule(id, date, time));
	std::cout << "Расписание добавлено.\n";

	// Сохраняем расписание всех врачей
	authentication.saveScheduleToFile(doctors);
}
// Функция для изменения существующего расписания
void role::Admin::changeForDoctor(Doctor& doctor, std::vector<Doctor>& doctors) {
	Authentication  authentication;
	int id;
	cout << "Введите ID записи для изменения: ";
	cin >> id;

	// Поиск записи по ID
	for (auto& appointment : doctor.schedule) {
		if (appointment.id == id) {
			cout << "Текущая дата: " << appointment.date << ", текущее время: " << appointment.time << endl;
			cout << "Введите новую дату (YYYY-MM-DD): ";
			cin >> appointment.date;
			cout << "Введите новое время (HH:MM): ";
			cin >> appointment.time;
			cout << "Расписание изменено.\n";
			authentication.saveScheduleToFile(doctors);
			return; // Завершить функцию после изменения

		}
	}
	cout << "Запись с ID " << id << " не найдена.\n";
}

void role::Admin::editScheduleForDoctor(std::vector<Doctor>& doctors) {
	int doctorNumber;
	cout << "Введите номер стоматолога: ";
	std::cin >> doctorNumber;

	// Поиск стоматолога по номеру
	bool doctorFound = false; // Флаг для проверки, найден ли стоматолог
	for (auto& doctor : doctors) {
		if (doctor.Number == doctorNumber) {
			doctorFound = true; // Стоматолог найден
			int choice;
			std::cout << "Выберите действие:\n1. Добавить новое расписание\n2. Изменить существующее расписание\n";
			std::cin >> choice;
			switch (choice) {
			case 1:
				system("cls");
				addScheduleForDoctor(doctor, doctors);
				system("pause");
				break;
			case 2:
				system("cls");
				changeForDoctor(doctor, doctors);
				system("pause");
				break;
			default:
				std::cout << "Неправильный ввод.\n";
			}
			break; // Выйти из цикла после обработки
		}
	}

	if (!doctorFound) {
		std::cout << "Стоматолог с номером " << doctorNumber << " не найден.\n";
	}
}
	

void role::Admin::deleteDoctor(vector <Doctor>& doctors)
{
	Authentication  authentication;
	role::Check check;
	int inputNumber;
	int ch, flag = 0;
	if (doctors.size() == 0)
	{
		cout << "Список пуст" << endl;
	}
	else
	{
		authentication.viewDoctorRoof();
		cout << endl;
		for (int i = 0; i < doctors.size(); i++) {
			cout << "\n| " << setw(10) << left << doctors[i].Number;
			cout << "|" << setw(9) << left << doctors[i].name << "|";
			cout << setw(18) << left << doctors[i].surname << "|";
			cout << setw(19) << left << doctors[i].specialization << "|";
			cout << setw(15) << left << doctors[i].experience << "|";
			cout << "\n|----------------------------------------------------------------------------| " << endl;
		}
		cout << "Введите номер сотрудника, которого хотите удалить: " << endl;
		cin >> inputNumber;
		check.checkNum(inputNumber);
		for (int i = 0; i < doctors.size(); i++) {
			if (doctors[i].Number == inputNumber) {
				cout << "Вы точно хотите удалить сотрудника " << inputNumber << "?" << endl;
				cout << "1. Да\t2. Нет" << endl;
				cin >> ch;
				check.checkNum(ch);
				while (ch != 1 && ch != 2) { cout << "Неверное значение! Требуется 1 или 2: " << endl; cin >> ch; }
				if (ch == 1) {
					doctors.erase(doctors.begin() + i);
					cout << "Сотрудник удалён! " << endl;
					flag = 1;
				}
				else return;
			}
		}
		if (flag == 0) { cout << "Сотрудника с таким номером не существует!" << endl; }
	}
}



void role::Admin:: workWithUserAccounts( std::vector<std::shared_ptr<User>>& users, int userNumber, std::vector<Appointment*>& appointments)
{

	role::User& currentUser = *users[userNumber];
	role::Authentication authentication;
	
	role::Check check;
	int sw;
	system("cls");
	while (true)
	{
		system("cls");
		cout << "======= Работа с учетными записями системы =======\n";
		cout << "1 - Просмотреть учетные записи;\n";
		cout << "2 - Изменить учетную запись;\n";
		cout << "3 - Удалить учетную запись;\n";
		cout << "4 - Просмотреть заявки на запись;\n";
		cout << "5 - Подтвердить заявки на запись;\n";
		cout << "6 - Генерация отчётов;\n";
		cout << "Для того, чтобы выйти из режима работы с учетными записями, нажмите любую другую клавишу.\n\n";

		int choice = _getch() - 48;

		switch (choice)
		{
		case 1: system("cls"); cout << "Выберите действие: " << endl;
			cout << "1. Посмотреть список клиентов\t2. Посмотреть список администраторов и их доступ" << endl;
			cin >> sw;
			check.checkNum(sw);
			while (sw != 1 && sw != 2) { cout << "Неверное значение! Требуется ввести 1 или 2: " << endl; cin >> sw; }
			if (sw == 1) {
				system("cls");
				viewUsers(users); system("pause");
			}
			else { system("cls"); viewAdmins(users);  system("pause"); }  break;
		case 2: system("cls");  changeUsers(users, userNumber); system("pause"); break;
		case 3: system("cls");  deleteUser(users); system("pause"); authentication.userInFile(users); break; ////////////////
		case 4:
			system("cls");
			/*viewAppointments(users);*/
			currentUser.showAppointments(appointments); // Показываем записи для текущего пользователя
			system("pause");
			break;
		case 5:
			system("cls");
			changeAppointments(users, userNumber,appointments);
			system("pause");

			break;
		case 6:
			system("cls");
			generateReport(appointments);
			system("pause");
			break;
		default:
		{
			cin.clear();
			system("cls");
			return;
		}
		}
	}
}


void role::Authentication::adminMenu( std::vector<std::shared_ptr<User>>& users, int userNumber, std::vector<Doctor>& doctors, std::vector<Appointment*>& appointments)
{
	
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	int choice;
	while (true)
	{

		cout << "======= Режим администратора =======\n\n";
		cout << "1 - Режим работы с данными о сотрудниках стоматологической клиники;\n";
		cout << "2 - Режим работы с данными об учетных записях системы;\n";
		cout << "Для того, чтобы выйти из системы, нажмите любую клавишу.\n";

		choice = _getch() - 48;

		switch (choice)
		{
		case 1: system("cls"); admin.workWithDoctor(users, doctors); break;
		case 2: system("cls"); admin.workWithUserAccounts(users, userNumber, appointments); break;

		default:return;  break;
		}
	}

}


bool containsOnlyLatinLetters(const std::string& str) {
	for (char c : str) {
		if (!((c >= 'а' && c <= 'я') || (c >= 'А' && c <= 'Я'))) {
			return false;
		}
	}
	return true;
}

void convertToLowercase(std::string& str) {
	for (char& c : str) {
		if (c >= 'А' && c <= 'Я') {
			c = c - 'А' + 'а';
		}
	}
}

void Doctor::setDoctor(vector<Doctor>& doctors) {
	role::Authentication authentication;
	role::Check check;
	cout << "------------------------------------------" << endl;
	do
	{
		srand(time(NULL));
		Number = 1 + rand() % 9999;
		cout << "Введите имя врача: " << endl;
		cin.ignore(32767, '\n');
		cin >> name;
		convertToLowercase(name);
		check.checkLetters(name);
		if (!containsOnlyLatinLetters(name)) {
			cout << "Некорректный ввод имени. Имя должно содержать только русские буквы." << endl;
			continue;
		}

		cout << "Введите фамилию врача: " << endl;
		cin >> surname;
		convertToLowercase(surname);
		check.checkLetters(surname);
		if (!containsOnlyLatinLetters(surname)) {
			cout << "Некорректный ввод имени. Имя должно содержать только русские буквы." << endl;
			continue;
		}

		cout << "Введите стаж работы: " << endl;
		cin >> experience;
		check.checkNum(experience);
		if (experience < 1 || experience > 50)
		{
			cout << "Такой стаж невозможен" << endl;
			continue;
		}

		cout << "Введите специализацию: " << endl;
		cin >> specialization;
		check.checkLetters(specialization);
		convertToLowercase(specialization);
		if (!containsOnlyLatinLetters(specialization)) {
			cout << "Некорректный ввод специализации. Специализация должно содержать только русские буквы." << endl;
			continue;
		}
		break;

	} while (1);
	cout << "------------------------------------------" << endl;
}


//void User::addAppointment(vector<Doctor>& doctors) {
//	int myAppointment = 0;
//	int Number;
//	string Specialization;
//	cout << "Введите номер врача: " << endl;
//	cin >> Number;
//	cout << "Введите специализацию: " << endl;
//	cin >> Specialization;
//	for (int i = 0; i < doctors.size(); i++) {
//		if (Number == doctors[i].Number && Specialization == doctors[i].specialization) {
//			Appointment* appointment = new Appointment();
//			appointment->setAppointment(&doctors[i], i);
//			appointments.push_back(appointment);
//			myAppointment++;
//			appointment->num = 1;
//		}
//	}
//
//	if (myAppointment > 0) { cout << "Заявка на запись оформлена" << endl; }
//	else { cout << "Заявка не оформлена! Врача с таким номером или специализацией не существует!" << endl; }
//
//}

void role::Pacient::addAppointment(std::vector<Doctor>& doctors,
	std::vector<Appointment*>& appointments,
	User& currentUser) {
	Authentication authentication;
	int doctorNumber;
	std::cout << "Введите номер врача: ";
	std::cin >> doctorNumber;

	Doctor* selectedDoctor = nullptr;
	for (auto& doctor : doctors) {
		if (doctor.Number == doctorNumber) {
			selectedDoctor = &doctor;
			break;
		}
	}

	if (selectedDoctor == nullptr) {
		std::cout << "Врача с таким номером не существует!" << std::endl;
		return;
	}

	std::cout << "Расписание врача " << selectedDoctor->name << " " << selectedDoctor->surname << ":" << std::endl;
	for (const auto& schedule : selectedDoctor->schedule) {
		std::cout << "ID: " << schedule.id << ", Дата: " << schedule.date << ", Время: " << schedule.time << std::endl;
	}

	int appointmentId;
	std::cout << "Введите ID записи, на которую хотите записаться: ";
	std::cin >> appointmentId;

	for (auto it = selectedDoctor->schedule.begin(); it != selectedDoctor->schedule.end(); ++it) {
		if (it->id == appointmentId) {
			// Проверка на уникальность записи
			bool exists = false;
			for (const auto& appointment : appointments) {
				if (appointment->number == appointmentId &&
					appointment->date == it->date &&
					appointment->time == it->time &&
					appointment->userLogin == currentUser.getLogin()) {
					exists = true;
					break;
				}
			}

			if (exists) {
				std::cout << "Вы уже записаны на эту запись!" << std::endl;
				return;
			}

			// Создаем новое назначение
			Appointment* newAppointment = new Appointment();
			newAppointment->setAppointment(selectedDoctor, *it, currentUser.getLogin()); // Use the getter method

			// Добавление назначения в вектор
			appointments.push_back(newAppointment);
			currentUser.appointments.push_back(newAppointment);
			std::cout << "Вы успешно записались на запись с ID: " << appointmentId << std::endl;

			// Удаляем запись из расписания врача
			selectedDoctor->schedule.erase(it);

			// Сохраняем обновлённое расписание всех врачей
			authentication.saveScheduleToFile(doctors);

			// Обработка оплаты
			Pacient* pacient = dynamic_cast<Pacient*>(&currentUser);
			if (pacient) {
				pacient->payForAppointment(newAppointment, appointments);
			}
			else {
				std::cout << "Ошибка: текущий пользователь не является пациентом." << std::endl;
			}

			authentication.saveAppointments(appointments);
			return;
		}
	}

	std::cout << "Запись с таким ID не существует!" << std::endl;
}
void role::Pacient::deleteAppointment(const std::vector<std::shared_ptr<User>>& users, int userNumber, std::vector<Appointment*>& appointments) {
	const User& currentUser = *users[userNumber];

	// Фильтруем записи, принадлежащие текущему пользователю
	std::vector<Appointment*> userAppointments;
	for (const auto& appointment : appointments) {
		if (appointment->userLogin == currentUser.getLogin()) { // Use the getter method
			userAppointments.push_back(appointment);
		}

	}

	if (userAppointments.empty()) {
		std::cout << "Список пуст" << std::endl;
		return;
	}

	int inputNumber;
	std::cout << "Введите номер записи, которую хотите удалить: ";
	std::cin >> inputNumber;

	for (size_t j = 0; j < userAppointments.size(); j++) {
		if (userAppointments[j]->number == inputNumber) {
			std::cout << "Вы точно хотите отменить запись " << inputNumber << "?" << std::endl;
			std::cout << "1. Да\t2. Нет" << std::endl;

			int ch;
			std::cin >> ch;
			if (ch == 1) {
				delete userAppointments[j]; // Освобождаем память
				userAppointments.erase(userAppointments.begin() + j);
				std::cout << "Запись отменена!" << std::endl;

				// Обновляем основной вектор appointments
				appointments.erase(std::remove_if(appointments.begin(), appointments.end(),
					[inputNumber](Appointment* appointment) {
						return appointment->number == inputNumber;
					}), appointments.end());

				// Сохраняем изменения в файл
				role::Authentication auth; // Создаем объект класса Authentication
				auth.saveAppointments(appointments); // передаем актуальный вектор
			}
			return;
		}
	}

	std::cout << "Записи с таким номером не существует!" << std::endl;
}



void role::Pacient::payForAppointment(Appointment* appointment, std::vector<Appointment*>& appointments) {
	if (!appointment) {
		cout << "Запись не существует!" << endl;
		return;
	}

	if (appointment->payed) {
		cout << "Запись уже оплачена!" << endl;
		return;
	}

	loadCards();
	// Проверка наличия привязанной карты
	
	 // Загрузка информации о карте пользователя
	if (Check::isEmpty(card)) {
		int choice;
		cout << "У вас нет привязанной карты для оплаты!" << endl;
		cout << "Привязать карту?" << endl;
		cout << "1. Да\t2. Нет" << endl;
		cin >> choice;

		while (choice != 1 && choice != 2) {
			cout << "Неверное значение! Требуется 1 или 2: " << endl;
			cin >> choice;
		}
		if (choice == 1) {
			card.setCard(); // Привязка карты
			
			cards.push_back(card);
			saveCards(); // Сохранение данных карты в файл
		}
		else {
			return; // Пользователь выбрал не привязывать карту
		}
	}

	// Генерация случайной стоимости приема
	srand(static_cast<unsigned int>(time(0))); // Инициализация генератора случайных чисел
	const int appointmentFee = rand() % 191 + 10; // Случайное число от 10 до 200
	cout << "Стоимость записи: " << appointmentFee << " рублей. Желаете оплатить?" << endl;
	cout << "1. Да\n2. Нет" << endl;

	int paymentChoice;
	cin >> paymentChoice;
	if (paymentChoice == 1) {
		cout << "Оплата прошла успешно!" << endl;
		appointment->payed = true; // Обновление статуса оплаты

		role::Authentication auth; // Создание объекта аутентификации
		auth.updatePaymentStatus(appointment, appointments); // Обновляем статус оплаты
	}
	else {
		cout << "Запись была создана, но не оплачена." << endl;
		return;
	}
}

void role::Pacient::payOrder(std::vector<Appointment*>& appointments) {
	if (appointments.empty()) {
		cout << "Записей нет!" << endl;
		return;
	}

	std::vector<Appointment*> userAppointments; // Вектор для хранения записей пользователя

	// Предполагается, что у User есть поле login
	std::string userLogin = this->login; // Логин текущего пользователя

	// Фильтруем записи по логину
	for (const auto& appointment : appointments) {
		if (appointment->userLogin == userLogin) {
			userAppointments.push_back(appointment);
		}
	}

	std::cout << "Ваши записи:" << std::endl;
	for (size_t i = 0; i < userAppointments.size(); ++i) {
		userAppointments[i]->printAppointment(i, userAppointments); // Отображаем каждую запись
	}

	int choice = 0;
	bool validInput = false;

	while (!validInput) {
		cout << "Введите номер записи, которую вы хотите оплатить: ";
		cin >> choice;

		// Проверяем корректность ввода номера записи
		bool found = false;
		for (const auto& appointment : appointments) {
			if (appointment->number == choice) {
				found = true;
				break;
			}
		}

		if (cin.fail() || !found) {
			cin.clear(); // Сброс состояния ошибок
			cout << "Некорректный ввод! Пожалуйста, введите существующий номер записи." << endl;
			cin.ignore(10000, '\n'); // Очистка буфера
		}
		else {
			validInput = true; // Ввод корректен
		}
	}

	// Вызов функции оплаты для выбранной записи
	for (auto& appointment : appointments) {
		if (appointment->number == choice) {
			payForAppointment(appointment, appointments);
			break; // Выход из цикла после оплаты
		}
	}
}


void role::Admin::changeAppointments(const std::vector<std::shared_ptr<User>>& users, int userNumber, std::vector<Appointment*> appointments) {
	std::string viewLogin;
	int viewNumber;
	int sw;
	int newNuM;
	role::Authentication auth;
	role::Check check;

	std::cout << "Введите логин пользователя, информацию о котором вы хотите изменить: " << std::endl;
	std::cin >> viewLogin;

	// Проверка, является ли текущий пользователь администратором
	if (viewLogin == users[userNumber]->getLogin()) {
		std::cout << "У вас не может быть заявок на запись, вы администратор!" << std::endl;
		return;
	}

	// Поиск пользователя по логину
	for (auto& user : users) {
		if (viewLogin == user->getLogin()) {
			// Проверка наличия записей
			if (user->getRole() == 0 && user->getAccess() == 1) {
				std::cout << "Нет заявок на запись" << std::endl;
				return;
			}

			
			std::cout << "Записи:" << std::endl;
			for (const auto& appointment : appointments) {
				if (appointment->userLogin == user->getLogin()) { // Проверяем, принадлежит ли запись пользователю
					std::string Role; // Переменная для хранения текстового статуса

					// Присваиваем текстовый статус в зависимости от значения num
					switch (appointment->num) {
					case 1: Role = "Запись в обработке"; break;
					case 0: Role = "Запись подтверждена"; break;
					case 2: Role = "Запись отклонена"; break;
					default: Role = "Неизвестный статус"; // На всякий случай
					}

					// Выводим номер записи и текстовый статус
					std::cout << "Номер: " << appointment->number << ", Статус: " << Role << std::endl;
				}
			}

			std::cout << "Введите номер записи, которую хотите изменить: " << std::endl;
			std::cin >> viewNumber;

			// Проверка существования записи
			bool appointmentFound = false;
			for (auto& appointment : appointments) {
				if (viewNumber == appointment->number && appointment->userLogin == user->getLogin()) {
					appointmentFound = true;

					// Запрос на изменение статуса
					std::cout << "Выберите статус заявки на запись (1-Подтверждена, 0-Не подтверждена): " << std::endl;
					std::cin >> newNuM;
					check.checkNum(newNuM); // Проверка на корректность ввода
					while (newNuM != 1 && newNuM != 0) {
						std::cout << "Неверное значение! Нужно ввести 1 - для Подтверждения или 0 - для Не подтверждения" << std::endl;
						std::cin >> newNuM;
						check.checkNum(newNuM);
					}

					// Установка статуса
					appointment->num = (newNuM == 1) ? 0 : 2; // 0 - подтверждено, 2 - не подтверждено

					// Подтверждение изменения
					std::cout << "Вы точно хотите изменить статус записи?" << std::endl;
					std::cout << "1. Да\t2. Нет" << std::endl;
					std::cin >> sw;
					check.checkNum(sw);

					if (sw == 1) {
						// Сохранение всех назначений в файл
						 // Создаем объект класса Authentication
						auth.saveAppointments(appointments);
						 // Сохраняем все записи
						std::cout << "Статус изменён!" << std::endl;
					}
					else {
						std::cout << "Изменение статуса отменено." << std::endl;
					}
					return; // Выходим после изменения статуса
				}
			}

			// Если запись с указанным номером не найдена
			if (!appointmentFound) {
				std::cout << "Запись с таким номером не найдена!" << std::endl;
			}
			return; // Выходим, если достигли конца цикла
		}
	}

	// Если пользователь с указанным логином не найден
	std::cout << "Пользователь с таким логином не найден!" << std::endl;
}

void role::Admin::changeUsers(const std::vector<std::shared_ptr<User>>& users, int userNumber)
{
	Authentication authentication;
	role::Check check;
	string viewRole;
	string viewLogin;
	int ch, sw, flag = 1, choice;

	cout << "Введите логин пользователя, информацию о котором вы хотите изменить: " << endl;
	cin >> viewLogin;

	if (viewLogin == users[userNumber]->getLogin()) {
		cout << "Нельзя менять информацию о себе!" << endl;
	}
	else {
		for (int i = 0; i < users.size(); i++) {
			if (viewLogin == users[i]->getLogin() && users[i]->getAccess() == 0) {
				cout << "Нельзя менять информацию о клиенте" << endl;
			}
			else if (viewLogin == users[i]->getLogin()) {
				flag = 0;
				cout << "Логин: " << users[i]->getLogin() << endl;
				cout << "Пароль: " << users[i]->getPassword() << endl;
				cout << "Роль в системе: ";
				if (users[i]->getRole() == 1 && users[i]->getAccess() == 1) {
					viewRole = "Администратор";
				}
				else if (users[i]->getRole() == 0 && users[i]->getAccess() == 0) {
					viewRole = "Пользователь";
				}
				else if (users[i]->getRole() == 0 && users[i]->getAccess() == 1) {
					viewRole = "Администратор без доступа";
				}
				cout << viewRole << endl;

				while (true) {
					cout << "Что вы хотите изменить?" << endl;
					cout << "1. Логин" << endl;
					cout << "2. Пароль" << endl;
					cout << "3. Роль в системе" << endl;
					cout << "Нажмите любую клавишу, чтобы выйти " << endl;
					ch = _getch() - 48;
					switch (ch) {
					case 1: {
						string newLogin;
						cout << "Введите новый логин: " << endl;
						cin >> newLogin;
						while (!check.checkLogin(users, newLogin)) {
							cout << "Введите логин: " << endl;
							cin >> newLogin;
						}
						cout << "Вы точно хотите изменить логин?" << endl;
						cout << "1. Да\t2.Нет" << endl;
						cin >> sw;
						check.checkNum(sw);
						if (sw == 1) {
							users[i]->setLogin(newLogin);
							cout << "Логин изменён!" << endl;
						}
						else if (sw == 2) { return; }
					} break;
					case 2: {
						string newPassword;
						cout << "Введите новый пароль: " << endl;
						cin >> newPassword;
						while (!check.checkPassword(newPassword)) {
							cout << "Введите пароль: " << endl;
							cin >> newPassword;
						}
						cout << "Вы точно хотите изменить пароль?" << endl;
						cout << "1. Да\t2.Нет" << endl;
						cin >> sw;
						check.checkNum(sw);
						if (sw == 1) {
							users[i]->setPassword(newPassword); // Use the setter method
							cout << "Пароль изменён!" << endl;
						}
						else if (sw == 2) { return; }
					} break;
					case 3: {
						int newRole;
						int newAccess;
						cout << "Введите новую роль(1-Администратор  0-Пользователь): " << endl;
						cin >> newRole;
						check.checkNum(newRole);
						while (newRole != 1 && newRole != 0) {
							cout << "Неверное значение! Нужно ввести 1 - для Администратора или 0 - для Пользователя" << endl;
							cin >> newRole;
							check.checkNum(newRole);
						}
						newAccess = (newRole == 1) ? 1 : 0; // Упрощенная запись
						cout << "Вы точно хотите изменить роль?" << endl;
						cout << "1. Да\t2.Нет" << endl;
						cin >> sw;
						check.checkNum(sw);
						if (sw == 1) {
							users[i]->setRole(newRole); // Use the setter method for role
							users[i]->setAccess(newAccess); // Assuming you also add a setter for access
							cout << "Роль в системе изменена!" << endl;
						}
						else if (sw == 2) { return; }
					} break;
					default: return; break;
					}
					authentication.userInFile(users);
				}
			}
		}

		if (flag == 1) {
			cout << "Нет пользователя с таким логином!" << endl;
		}
	}
}



void Appointment::setAppointment(Doctor* doctor, const Schedule& schedule, const string& userLogin) {
	appointmentName = doctor->name;
	appointmentSurname = doctor->surname;
	appointmentSpecialization = doctor->specialization;
	date = schedule.date;
	time = schedule.time;
	number = schedule.id; // Генерация уникального номера
	this->userLogin = userLogin; // Установка логина пользователя

	// Установка статуса заявки и оплаты по умолчанию
	num = 1; // Например, 0 может означать "Запись подтверждена"
	payed = false; // По умолчанию "Не оплачено"
}


void Appointment::printAppointment(int i, const std::vector<Appointment*>& appointments) {
	string Role = "Неизвестный статус"; // Значение по умолчанию
	string paymentStatus = "Не оплачено"; // Значение по умолчанию

	// Проверяем, корректен ли индекс
	if (i < 0 || i >= appointments.size()) {
		cout << "Записи с таким номером нет!\n" << endl;
		return;
	}

	// Вывод информации о записи
	cout << "Номер записи: " << appointments[i]->number << endl;
	cout << "Имя врача: " << appointments[i]->appointmentName << endl;
	cout << "Фамилия врача: " << appointments[i]->appointmentSurname << endl;
	cout << "Специализация: " << appointments[i]->appointmentSpecialization << endl;

	// Вызываем метод getData для вывода даты и времени
	appointments[i]->getData();

	// Выводим логин пользователя
	cout << "Логин пользователя: " << appointments[i]->userLogin << endl;

	// Устанавливаем статус на основе num
	switch (appointments[i]->num) {
	case 1: Role = "Запись в обработке"; break;
	case 0: Role = "Запись подтверждена"; break;
	case 2: Role = "Запись отклонена"; break;
	default: Role = "Неизвестный статус"; // На всякий случай
	}

	// Устанавливаем статус оплаты
	if (appointments[i]->payed) {
		paymentStatus = "Оплачено";
	}
	else {
		paymentStatus = "Не оплачено";
	}

	// Выводим статус записи и оплаты
	cout << "Статус: " << Role << endl;
	cout << "Статус оплаты: " << paymentStatus << endl; // Вывод статуса оплаты
	cout << endl << "-------------------------" << endl;
}

void Appointment::getData() 
{
	
		cout << "Дата записи: " << date << endl; // Выводим дату
		cout << "Время записи: " << time << endl; // Выводим время
	
}



void role::Admin::deleteUser( std::vector<std::shared_ptr<role::User>>& users) {
	role::Check check;
	string inputLogin;
	int ch, flag = 0;
	cout << "Введите логин пользователя, которого хотите удалить: " << endl;
	cin >> inputLogin;
	for (int i = 0; i < users.size(); i++) {
		if (users[i]->getLogin() == inputLogin) {
			cout << "Вы точно хотите удалить пользователя " << inputLogin << "?" << endl;
			cout << "1. Да\t2. Нет" << endl;
			cin >> ch;
			check.checkNum(ch);
			while (ch != 1 && ch != 2) { cout << "Неверное значение! Требуется 1 или 2: " << endl; cin >> ch; }
			if (ch == 1) {
				users.erase(users.begin() + i);
				cout << "Пользователь удалён! " << endl;
				flag = 1;
			}
			else return;
		}
	}
	if (flag == 0) { cout << "Пользователя с таким логином не существует!" << endl; }
}

void role::Authentication::displayAppointments(const std::vector<Appointment*>& appointments) {
	if (appointments.empty()) {
		std::cout << "Нет записей для отображения." << std::endl;
		return;
	}

	std::cout << "Список записей:" << std::endl;
	for (size_t i = 0; i < appointments.size(); ++i) {
		appointments[i]->printAppointment(i, appointments);
	}
}

void role::Admin::viewUsers(const std::vector<std::shared_ptr<User>>& users) {
	string viewRole;
	for (int i = 0; i < users.size(); i++) {
		if (users[i]->getRole() == 0 && users[i]->getAccess() == 0) {
			cout << "Логин: " << users[i]->getLogin() << endl;
			cout << "Пароль: " << users[i]->getPassword() << endl;
			cout << "Роль в системе: ";
			if (users[i]->getRole() == 0 && users[i]->getAccess() == 0) { viewRole = "Пользователь"; }
			cout << viewRole << endl;
			cout << "---------------------------" << endl;
		}
	}
}

void role::Admin::viewAdmins(const std::vector<std::shared_ptr<User>>& users) {
	string viewRole;
	for (int i = 0; i < users.size(); i++) {
		if ((users[i]->getRole() == 1 || users[i]->getRole() == 0) && users[i]->getAccess() == 1) {
			cout << "Логин: " << users[i]->getLogin() << endl;
			cout << "Пароль: " << users[i]->getPassword() << endl;
			cout << "Роль в системе: ";
			if (users[i]->getRole() == 1 && users[i]->getAccess() == 1) {
				viewRole = "Администратор с разрешённым доступом";
			}
			else if (users[i]->getRole() == 0 && users[i]->getAccess() == 1) {
				viewRole = "Администратор с запрещённым доступом";
			}
			cout << viewRole << endl;
			cout << "---------------------------" << endl;
		}
	}
}

void role::Admin::changeDoctor(vector<Doctor>& doctors) { 
	Authentication  authentication;
	role::Check check;
	int flag = 0;
	int number;
	if (doctors.size() == 0)
	{
		cout << "Список пуст" << endl;
	}
	else
	{
		authentication.viewDoctorRoof();
		cout << endl;
		for (int i = 0; i < doctors.size(); i++) {
			cout << "\n| " << setw(10) << left << doctors[i].Number;
			cout << "|" << setw(9) << left << doctors[i].name << "|";
			cout << setw(18) << left << doctors[i].surname << "|";
			cout << setw(19) << left << doctors[i].specialization << "|";
			cout << setw(15) << left << doctors[i].experience << "|";
			cout << "\n|----------------------------------------------------------------------------| " << endl;
		}
		cout << "Введите номер стоматолога, информацию о котором вы хотите изменить: " << endl;
		cin >> number;
		check.checkNum(number);
		system("cls");
		for (int i = 0; i < doctors.size(); i++) {
			if (number == doctors[i].Number) {
				authentication.viewDoctorRoof();
				cout << "\n| " << setw(10) << left << doctors[i].Number;
				cout << "|" << setw(9) << left << doctors[i].name << "|";
				cout << setw(18) << left << doctors[i].surname << "|";
				cout << setw(19) << left << doctors[i].specialization << "|";
				cout << setw(15) << left << doctors[i].experience << "|";
				cout << "\n|----------------------------------------------------------------------------| " << endl;
				while (1) {
					cout << "Что вы хотите изменить?" << endl;
					cout << "1. Имя стоматолога" << endl;
					cout << "2. Фамилию стоматолога" << endl;
					cout << "3. Специализацию" << endl;
					cout << "4. Стаж работы" << endl;
					cout << "5. Управление расписанием" << endl;
					cout << "Нажмите любую клавишу для выхода." << endl;
					int ch = _getch() - 48;
					/*	system("cls");*/
					switch (ch) {
					case 1: {
						system("cls");
						string newName;
						int sw;

						cout << "Введите новое имя: " << endl;
						cin >> newName;
						convertToLowercase(newName);
						check.checkLetters(newName);
						cout << "Вы точно хотите внести изменения?" << endl;
						cout << "1. Да 2. Нет" << endl;
						cin >> sw;
						check.checkNum(sw);
						if (sw == 1) {
							doctors[i].name = newName;
							cout << "Данные успешно изменены!" << endl;
							flag = 1;
							system("pause");
							system("cls");
						}
						else { flag = 1; return; }
					}break;
					case 2: {
						system("cls");
						string newSurname;
						int sw;
						cout << "Введите новую фамилию: " << endl;
						cin >> newSurname;
						convertToLowercase(newSurname);
						check.checkLetters(newSurname);
						cout << "Вы точно хотите внести изменения?" << endl;
						cout << "1. Да 2. Нет" << endl;
						cin >> sw;
						check.checkNum(sw);
						if (sw == 1) {
							doctors[i].surname = newSurname;
							cout << "Данные успешно изменены!" << endl;
							flag = 1;
							system("pause");
							system("cls");
						}
						else { flag = 1; return; }
					}break;
					case 3: {
						system("cls");
						string newSpecialization;
						int sw;
						cout << "Введите новую специализацию: " << endl;
						cin >> newSpecialization;
						convertToLowercase(newSpecialization);
						check.checkLetters(newSpecialization);
						cout << "Вы точно хотите внести изменения?" << endl;
						cout << "1. Да 2. Нет" << endl;
						cin >> sw;
						check.checkNum(sw);
						if (sw == 1) {
							doctors[i].specialization = newSpecialization;
							cout << "Данные успешно изменены!" << endl;
							flag = 1;
							system("pause");
							system("cls");
						}
						else { flag = 1; return; }
					}break;
					case 4:
					{
						system("cls");
						int newExperience;
						int sw;
						cout << "Введите новый стаж работы: " << endl;
						cin >> newExperience;
						check.checkNum(newExperience);
						cout << "Вы точно хотите внести изменения?" << endl;
						cout << "1. Да 2. Нет" << endl;
						cin >> sw;
						check.checkNum(sw);
						if (sw == 1) {
							doctors[i].experience = newExperience;
							cout << "Данные успешно изменены!" << endl;
							flag = 1;
							system("pause");
							system("cls");
						}
						else { flag = 1; return; }
					}break;
					case 5: {
						cout << "1. Добавить новое расписание" << endl;
						cout << "2. Изменить существующее расписание" << endl;
						cout << "3. Удалить запись расписания" << endl; // Новая опция
						cout << "Выберите действие: ";
						int action;
						cin >> action;

						if (action == 1) {
							// Добавление новой записи
							string newDate, newTime;
							int newId = doctors[i].schedule.size() + 1; // Генерация нового ID
							cout << "Введите дату (ГГГГ-ММ-ДД): ";
							cin >> newDate;
							cout << "Введите время (ЧЧ:ММ): ";
							cin >> newTime;
							doctors[i].schedule.emplace_back(newId, newDate, newTime);
							cout << "Новая запись успешно добавлена!" << endl;
						}
						else if (action == 2) {
							// Изменение существующей записи
							cout << "Записи расписания:" << endl;
							for (const auto& schedule : doctors[i].schedule) {
								cout << "ID: " << schedule.id << ", Дата: " << schedule.date << ", Время: " << schedule.time << endl;
							}

							cout << "Введите ID записи, которую хотите изменить: ";
							int appointmentId;
							cin >> appointmentId;

							bool found = false;
							for (auto& schedule : doctors[i].schedule) {
								if (schedule.id == appointmentId) {
									found = true;
									cout << "Введите новую дату (ГГГГ-ММ-ДД): ";
									cin >> schedule.date;
									cout << "Введите новое время (ЧЧ:ММ): ";
									cin >> schedule.time;
									cout << "Запись успешно изменена!" << endl;
									break;
								}
							}
							if (!found) {
								cout << "Запись с таким ID не найдена." << endl;
							}
						}
						else if (action == 3) { // Удаление записи
							cout << "Записи расписания:" << endl;
							for (const auto& schedule : doctors[i].schedule) {
								cout << "ID: " << schedule.id << ", Дата: " << schedule.date << ", Время: " << schedule.time << endl;
							}

							cout << "Введите ID записи, которую хотите удалить: ";
							int appointmentId;
							cin >> appointmentId;

							auto it = std::remove_if(doctors[i].schedule.begin(), doctors[i].schedule.end(),
								[appointmentId](const Schedule& schedule) {
									return schedule.id == appointmentId;
								});

							if (it != doctors[i].schedule.end()) {
								doctors[i].schedule.erase(it, doctors[i].schedule.end());
								cout << "Запись успешно удалена!" << endl;
							}
							else {
								cout << "Запись с таким ID не найдена." << endl;
							}
						}
						else {
							cout << "Некорректный выбор." << endl;
						}
					} break;
					default: system("cls"); return; 
					}
				}
			}
		}
		if (flag == 0) { cout << "Нет стоматолога с таким номером! " << endl; system("pause"); }
	}
}


	void role:: Admin::generateReport(const std::vector<Appointment*>& appointments) 
	{
		Authentication  authentication;
		std::vector<std::string> doctorNames; // Список уникальных врачей
		std::vector<int> totalAppointments; // Общее количество записей по врачам
		std::vector<int> paidAppointments; // Количество оплаченных записей по врачам
		std::vector<int> unpaidAppointments; // Количество неоплаченных записей по врачам

		// Обрабатываем каждую запись
		for (const auto& appointment : appointments) {
			std::string doctorName = appointment->appointmentName + " " + appointment->appointmentSurname;

			// Ищем, есть ли уже запись для этого врача
			auto it = std::find(doctorNames.begin(), doctorNames.end(), doctorName);
			if (it != doctorNames.end()) {
				// Врач уже есть в списке, обновляем данные
				size_t index = std::distance(doctorNames.begin(), it);
				totalAppointments[index]++;
				if (appointment->payed) {
					paidAppointments[index]++;
				}
				else {
					unpaidAppointments[index]++;
				}
			}
			else {
				// Врача нет в списке, добавляем нового
				doctorNames.push_back(doctorName);
				totalAppointments.push_back(1);
				paidAppointments.push_back(appointment->payed ? 1 : 0);
				unpaidAppointments.push_back(appointment->payed ? 0 : 1);
			}
		}

		// Выводим отчет
		std::cout << "Отчет по записям:\n";
		std::cout << "-------------------------------------------------------------------\n";
		std::cout << "Врач\t\tОбщее количество\tОплачено\tНе оплачено\n";
		std::cout << "-------------------------------------------------------------------\n";

		for (size_t i = 0; i < doctorNames.size(); ++i) {
			std::cout << doctorNames[i] << "\t"
				<< totalAppointments[i] << "\t\t\t"
				<< paidAppointments[i] << "\t\t\t"
				<< unpaidAppointments[i] << "\n";
		}

		std::cout << "-------------------------------------------------------------------\n";

		// Сохранение отчета в файл
		authentication.saveReportToFile(appointments);
	}

	void role:: Authentication::saveReportToFile(const std::vector<Appointment*>& appointments) 
{
		std::ofstream outFile("doctor_report.txt");
		if (outFile.is_open()) {
			outFile << "Отчет по записям:\n";
			outFile << "-----------------------------------\n";
			outFile << "Имя врача\tОбщее количество\tОплачено\tНе оплачено\n";
			outFile << "-----------------------------------\n";

			std::vector<std::string> doctorNames; // Список уникальных врачей
			std::vector<int> totalAppointments; // Общее количество записей по врачам
			std::vector<int> paidAppointments; // Количество оплаченных записей по врачам
			std::vector<int> unpaidAppointments; // Количество неоплаченных записей по врачам

			// Обрабатываем каждую запись для сохранения в файл
			for (const auto& appointment : appointments) {
				std::string doctorName = appointment->appointmentName + " " + appointment->appointmentSurname;

				// Ищем, есть ли уже запись для этого врача
				auto it = std::find(doctorNames.begin(), doctorNames.end(), doctorName);
				if (it != doctorNames.end()) {
					// Врач уже есть в списке, обновляем данные
					size_t index = std::distance(doctorNames.begin(), it);
					totalAppointments[index]++;
					if (appointment->payed) {
						paidAppointments[index]++;
					}
					else {
						unpaidAppointments[index]++;
					}
				}
				else {
					// Врача нет в списке, добавляем нового
					doctorNames.push_back(doctorName);
					totalAppointments.push_back(1);
					paidAppointments.push_back(appointment->payed ? 1 : 0);
					unpaidAppointments.push_back(appointment->payed ? 0 : 1);
				}
			}

			for (size_t i = 0; i < doctorNames.size(); ++i) {
				outFile << doctorNames[i] << "\t"
					<< totalAppointments[i] << "\t\t"
					<< paidAppointments[i] << "\t\t"
					<< unpaidAppointments[i] << "\n";
			}

			outFile << "-----------------------------------\n";
			outFile.close();
			
		}
		else {
			std::cerr << "Ошибка открытия файла для записи!" << std::endl;
		}
	}




void role::Admin:: addDoctor(vector<Doctor>& doctors) {
	role::Check check;
	int amount;
	cout << "Сколько стоматологов вы хотите добавить?" << endl;
	cin >> amount;
	check.checkNum(amount);
	for (int i = 0; i < amount; i++) {
		Doctor doctor;
		doctor.setDoctor(doctors);
		doctors.push_back(doctor);
	}
}

void role::Authentication:: viewDoctorRoof() {
	cout << " ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"
		<< "\n|                            СПИСОК СТОМАТОЛОГОВ                             |"
		<< "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"
		<< "\n|    №      |   ИМЯ   |     ФАМИЛИЯ      |   СПЕЦИАЛИЗАЦИЯ   |   СТАЖ РАБОТЫ |"
		<< "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~";
}

void role::Authentication:: viewDoctor(vector<Doctor>& doctors) {
	if (doctors.size() == 0)
	{
		cout << "Список пуст" << endl;
	}
	else
	{
		viewDoctorRoof();
		cout << endl;
		for (int i = 0; i < doctors.size(); i++) {
			cout << "\n| " << setw(10) << left << doctors[i].Number;
			cout << "|" << setw(9) << left << doctors[i].name << "|";
			cout << setw(18) << left << doctors[i].surname << "|";
			cout << setw(19) << left << doctors[i].specialization << "|";
			cout << setw(15) << left << doctors[i].experience << "|";
			cout << "\n|----------------------------------------------------------------------------| " << endl;
		}
	}
}

void role::Authentication:: doctorInFile(vector<Doctor>& doctors) {
	ofstream file;
	file.open("doctor.txt", ios::out | ios::trunc | ios::binary);
	if (!file.is_open()) {
		cout << "Ошибка открытия файла!" << endl;
		return;
	}
	int vetCount = static_cast<int>(doctors.size());
	file.write(reinterpret_cast<const char*>(&vetCount), sizeof(int));
	for (int i = 0; i < doctors.size(); i++) {
		int newNumber = doctors[i].Number;
		file.write(reinterpret_cast<const char*>(&newNumber), sizeof(int));
		file.write(doctors[i].name.c_str(), doctors[i].name.length() + 1);
		file.write(doctors[i].surname.c_str(), doctors[i].surname.length() + 1);
		file.write(doctors[i].specialization.c_str(), doctors[i].specialization.length() + 1);
		int newExperience = doctors[i].experience;
		file.write(reinterpret_cast<const char*>(&newExperience), sizeof(int));
	}

	file.close();
}

void role::Authentication::doctorOutFile(vector<Doctor>& doctors) {
	ifstream file;
	file.open("doctor.txt", fstream::in | fstream::app);
	if (!file.is_open()) {
		cout << "Ошибка открытия файла!" << endl;
		return;
	}
	int vetCount;
	file.read(reinterpret_cast<char*>(&vetCount), sizeof(int));
	for (int j = 0; j < vetCount; j++) {
		int newNumber;
		string newName;
		string newSurname;
		string newSpecialization;
		int newExperience;
		file.read(reinterpret_cast<char*>(&newNumber), sizeof(int));
		getline(file, newName, '\0');
		getline(file, newSurname, '\0');
		getline(file, newSpecialization, '\0');
		file.read(reinterpret_cast<char*>(&newExperience), sizeof(int));

		Doctor doctor(newNumber, newName, newSurname, newSpecialization, newExperience);
		doctors.push_back(doctor);
	}
	/*cout << "Данные считаны из файла!" << endl;*/
	file.close();
}


void role::Authentication:: find(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors) {
	while (true) {
		system("cls");
		cout << "=============================" << setw(15) << "Меню поиска" << setw(35) << "=============================" << endl;
		cout << endl;
		cout << "Выберите параметр для поиска: " << endl;
		cout << "1. По имени стоматолога" << endl;
		cout << "2. По фамилии стоматолога" << endl;
		cout << "3. По специализации" << endl;
		cout << "4. По стажу работы" << endl;
		cout << "Нажмите любую клавишу для выхода." << endl;
		int ch = _getch() - 48;
		system("cls");
		switch (ch) {
		case 1: findByName(users,doctors); system("pause"); break;
		case 2: findBySurname(users,doctors); system("pause"); break;
		case 3: findBySpecialization(users, doctors); system("pause"); break;
		case 4: findByExperience(users, doctors); system("pause"); break;
		default: system("cls");  return;
		}
	}
}

void role::Authentication::findByName(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors) {
	role::Check check;
	string newName;
	int flag = 0;
	cout << "Введите имя стоматолога, которого вы хотите найти: " << endl;
	cin >> newName;
	convertToLowercase(newName);
	check.checkLetters(newName);
	cout << endl;
	system("cls");
	viewDoctorRoof();
	for (int i = 0; i < doctors.size(); i++) {
		if (newName == doctors[i].name) {
			cout << "\n| " << setw(10) << left << doctors[i].Number;
			cout << "|" << setw(9) << left << doctors[i].name << "|";
			cout << setw(18) << left << doctors[i].surname << "|";
			cout << setw(19) << left << doctors[i].specialization << "|";
			cout << setw(15) << left << doctors[i].experience << "|";
			cout << "\n|----------------------------------------------------------------------------| " << endl;
			flag = 1;
		}
	}
	if (flag == 0) { cout << endl << "Такого имени в списке не существует! " << endl; }
}



void role::Authentication::findBySurname(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors) {
	role::Check check;
	string newSurname;
	int flag = 0;
	cout << "Введите фамилию стоматолога, которого вы хотите найти " << endl;
	cin >> newSurname;
	convertToLowercase(newSurname);
	check.checkLetters(newSurname);
	cout << endl;
	system("cls");
	viewDoctorRoof();
	for (int i = 0; i < doctors.size(); i++) {
		if (newSurname == doctors[i].surname) {
			cout << "\n| " << setw(10) << left << doctors[i].Number;
			cout << "|" << setw(9) << left << doctors[i].name << "|";
			cout << setw(18) << left << doctors[i].surname << "|";
			cout << setw(19) << left << doctors[i].specialization << "|";
			cout << setw(15) << left << doctors[i].experience << "|";
			cout << "\n|----------------------------------------------------------------------------| " << endl;
			flag = 1;
		}
	}
	if (flag == 0) { cout << endl << "Такой фамилии в списке не существует! " << endl; }
}

void role::Authentication::findBySpecialization(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors) {
	role::Check check;
	string newSpecialization;
	int flag = 0;
	cout << "Введите специализацию, которую вы хотите найти: " << endl;
	cin >> newSpecialization;
	convertToLowercase(newSpecialization);
	check.checkLetters(newSpecialization);
	cout << endl;
	system("cls");
	viewDoctorRoof();
	for (int i = 0; i < doctors.size(); i++) {
		if (newSpecialization == doctors[i].specialization) {
			cout << "\n| " << setw(10) << left << doctors[i].Number;
			cout << "|" << setw(9) << left << doctors[i].name << "|";
			cout << setw(18) << left << doctors[i].surname << "|";
			cout << setw(19) << left << doctors[i].specialization << "|";
			cout << setw(15) << left << doctors[i].experience << "|";
			cout << "\n|----------------------------------------------------------------------------| " << endl;
			flag = 1;
		}
	}
	if (flag == 0) { cout << endl << "Такой специализации в списке не существует! " << endl; }
}

void role::Authentication::findByExperience(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors) {
	role::Check check;
	int newExperience;
	int flag = 0;
	cout << "Введите стаж работы, который вы хотите найти: " << endl;
	cin >> newExperience;
	check.checkNum(newExperience);
	cout << endl;
	system("cls");
	viewDoctorRoof();
	for (int i = 0; i < doctors.size(); i++) {
		if (newExperience <= doctors[i].experience) {
			cout << "\n| " << setw(10) << left << doctors[i].Number;
			cout << "|" << setw(9) << left << doctors[i].name << "|";
			cout << setw(18) << left << doctors[i].surname << "|";
			cout << setw(19) << left << doctors[i].specialization << "|";
			cout << setw(15) << left << doctors[i].experience << "|";
			cout << "\n|----------------------------------------------------------------------------| " << endl;
			flag = 1;
		}
	}
	if (flag == 0) { cout << endl << "Такого стажа в списке не существует! " << endl; }
}


void role::Authentication::sortMenu(vector<Doctor>& doctors) {
	role::Check check;
	int ch, sw;
	while (1) {
		system("cls");
		cout << "Выберите параметр для сортировки товаров:" << endl;
		cout << "1. По именам стоматологов" << endl;
		cout << "2. По фамилиям стоматологов" << endl;
		cout << "3. По специализации" << endl;
		cout << "4. По стажу работы" << endl;
		cout << "Нажмите любую клавишу для выхода." << endl;
		int ch = _getch() - 48;
		system("cls");
		if (ch >= 1 && ch <= 4) {
			cout << "Выберите вид сортировки: " << endl;
			if (ch >= 1 && ch <= 3) {
				cout << "1. По возрастанию(от А до Я)" << endl;
				cout << "2. По убыванию(от Я до А)" << endl;
			}
			else if (ch == 4) {
				cout << "1. По возрастанию стажа" << endl;
				cout << "2. По убыванию стажа" << endl;
			}
			cin >> sw;
			check.checkNum(sw);
			switch (ch) {
			case 1:
				if (sw == 1) {
					sortByNameAsc(doctors, 0, doctors.size() - 1);}
				else { sortByNameDes(doctors, 0, doctors.size() - 1); }
				system("cls");
				viewDoctor(doctors);
				system("pause");
				break;
			case 2:
				if (sw == 1) { sortBySurnameAsc(doctors, 0, doctors.size() - 1); }
				else { sortBySurnameDes(doctors, 0, doctors.size() - 1); }
				system("cls");
				viewDoctor(doctors);
				system("pause");
				break;
			case 3:
				if (sw == 1) {
					sortBySpecializationAsc(doctors, 0, doctors.size() - 1);}
				else { sortBySpecializationDes(doctors, 0, doctors.size() - 1); }
				system("cls");
				viewDoctor(doctors);
				system("pause");
				break;
			case 4:
				if (sw == 1) { sortByExperienceAsc(doctors, 0, doctors.size() - 1); }
				else { sortByExperienceDes(doctors, 0, doctors.size() - 1); }
				system("cls");
				viewDoctor(doctors);
				system("pause");
				break;

			}
		}
		else { system("cls");  return; }

	}
}

void role::Authentication::sortByNameAsc(vector<Doctor>& doctors, int begin, int end) {
	string p = doctors[(begin + end) / 2].name;
	int left = begin, right = end;
	Doctor ptr;
	do {
		while (doctors[left].name < p) left++;
		while (doctors[right].name > p) right--;
		if (left <= right) {
			ptr = doctors[left]; doctors[left] = doctors[right]; doctors[right] = ptr;
			left++; right--;
		}
	} while (left <= right);

	if (begin < right) { sortByNameAsc(doctors, begin, right); }
	if (left < end) { sortByNameAsc(doctors, left, end); }
}

void role::Authentication::sortByNameDes(vector<Doctor>& doctors, int begin, int end) {
	string p = doctors[(begin + end) / 2].name;
	int left = begin, right = end;
	Doctor ptr;
	do {
		while (doctors[left].name > p) left++;
		while (doctors[right].name < p) right--;
		if (left <= right) {
			ptr = doctors[left]; doctors[left] = doctors[right]; doctors[right] = ptr;
			left++; right--;
		}
	} while (left <= right);

	if (begin > right) { sortByNameAsc(doctors, begin, right); }
	if (left > end) { sortByNameAsc(doctors, left, end); }
}

void role::Authentication::sortBySurnameAsc(vector<Doctor>& doctors, int begin, int end) {
	string p = doctors[(begin + end) / 2].surname;
	int left = begin, right = end;
	Doctor ptr;
	do {
		while (doctors[left].surname < p) left++;
		while (doctors[right].surname > p) right--;
		if (left <= right) {
			ptr = doctors[left]; doctors[left] = doctors[right]; doctors[right] = ptr;
			left++; right--;
		}
	} while (left <= right);

	if (begin < right) { sortByNameAsc(doctors, begin, right); }
	if (left < end) { sortByNameAsc(doctors, left, end); }
}

void role::Authentication::sortBySurnameDes(vector<Doctor>& doctors, int begin, int end) {
	string p = doctors[(begin + end) / 2].surname;
	int left = begin, right = end;
	Doctor ptr;
	do {
		while (doctors[left].surname > p) left++;
		while (doctors[right].surname < p) right--;
		if (left <= right) {
			ptr = doctors[left]; doctors[left] = doctors[right]; doctors[right] = ptr;
			left++; right--;
		}
	} while (left <= right);

	if (begin > right) { sortByNameAsc(doctors, begin, right); }
	if (left > end) { sortByNameAsc(doctors, left, end); }
}

void role::Authentication::sortBySpecializationAsc(vector<Doctor>& doctors, int begin, int end) {
	string p = doctors[(begin + end) / 2].specialization;
	int left = begin, right = end;
	Doctor ptr;
	do {
		while (doctors[left].specialization < p) left++;
		while (doctors[right].specialization > p) right--;
		if (left <= right) {
			ptr = doctors[left]; doctors[left] = doctors[right]; doctors[right] = ptr;
			left++; right--;
		}
	} while (left <= right);

	if (begin < right) { sortByNameAsc(doctors, begin, right); }
	if (left < end) { sortByNameAsc(doctors, left, end); }
}

//void shellSort(vector <Vet>& vets)
//{
//	int n = vets.size();
//	for (int p = n / 2; p > 0; p /= 2)
//	{
//		for(int i=p;i<n;i++)
// {
// Vet temp=vets[i];
// int j;
// for(j=i;j>=p;vets[j-p].surname=temp.surname;j-=p)
// {
// vets[j]=vets[j-p];
// }
// vets[j]=temp;
//	}
//}

void role::Authentication::sortBySpecializationDes(vector<Doctor>& doctors, int begin, int end) {
	string p = doctors[(begin + end) / 2].specialization;
	int left = begin, right = end;
	Doctor ptr;
	do {
		while (doctors[left].specialization > p) left++;
		while (doctors[right].specialization < p) right--;
		if (left <= right) {
			ptr = doctors[left]; doctors[left] = doctors[right]; doctors[right] = ptr;
			left++; right--;
		}
	} while (left <= right);

	if (begin > right) { sortByNameAsc(doctors, begin, right); }
	if (left > end) { sortByNameAsc(doctors, left, end); }
}

void role::Authentication::sortByExperienceAsc(vector<Doctor>& doctors, int begin, int end) {
	int p = doctors[(begin + end) / 2].experience;
	int left = begin, right = end;
	Doctor ptr;
	do {
		while (doctors[left].experience < p) left++;
		while (doctors[right].experience > p) right--;
		if (left <= right) {
			ptr = doctors[left]; doctors[left] = doctors[right]; doctors[right] = ptr;
			left++; right--;
		}
	} while (left <= right);

	if (begin < right) { sortByExperienceAsc(doctors, begin, right); }
	if (left < end) { sortByExperienceAsc(doctors, left, end); }
}

void role::Authentication::sortByExperienceDes(vector<Doctor>& doctors, int begin, int end) {
	int p = doctors[(begin + end) / 2].experience;
	int left = begin, right = end;
	Doctor ptr;
	do {
		while (doctors[left].experience > p) left++;
		while (doctors[right].experience < p) right--;
		if (left <= right) {
			ptr = doctors[left]; doctors[left] = doctors[right]; doctors[right] = ptr;
			left++; right--;
		}
	} while (left <= right);

	if (begin > right) { sortByExperienceAsc(doctors, begin, right); }
	if (left > end) { sortByExperienceAsc(doctors, left, end); }
}

void role::Authentication::filtrMenu1(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors) {
	while (true) {
		system("cls");
		cout << "=============================" << setw(20) << "Меню фильтрации" << setw(35) << "=============================" << endl;
		cout << endl;
		cout << "Выберите параметр для фильтрация: " << endl;
		cout << "1. По имени" << endl;
		cout << "2. По фамилии" << endl;
		cout << "3. По специализации" << endl;
		cout << "4. По стажу работы" << endl;
		cout << "Нажмите любую клавишу для выхода." << endl;
		int ch = _getch() - 48;
		switch (ch) {
		case 1:system("cls"); filtrByName1(users,doctors); system("pause"); break;
		case 2:system("cls"); filtrBySurname1(users,doctors); system("pause"); break;
		case 3: system("cls"); filtrBySpecialization1(users,doctors); system("pause"); break;
		case 4: system("cls"); filtrByExperience1(users,doctors); system("pause"); break;
		default: system("cls"); return;
		}
	}
}

void role::Authentication::filtrByName1(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors) {
	char newNameFirst, newNameLast;
	int flag = 0;
	cout << "Введите от какой буквы будет выведена информация: " << endl;
	cin >> newNameFirst;
	
	while (isalnum(newNameFirst) || cin.peek() != '\n') {
		cout << "Нужно ввести одну русскую букву! Попробуйте еще раз: " << endl;
		cin.ignore(32767, '\n');
		cin >> newNameFirst;
	}
	newNameFirst = tolower(newNameFirst);
	checkCharLetters(newNameFirst);
	cout << "Введите до какой буквы будет выведена информация: " << endl;
	cin >> newNameLast;
	
	while (isalnum(newNameLast) || cin.peek() != '\n') {
		cout << "Нужно ввести одну русскую букву! Попробуйте еще раз: " << endl;
		cin.ignore(32767, '\n');
		cin >> newNameLast;
	}
	newNameLast = tolower(newNameLast);
	checkCharLetters(newNameLast);
	cout << endl;
	system("cls");
	viewDoctorRoof();
	for (int i = 0; i < doctors.size(); i++) {
		if (doctors[i].name[0] >= newNameFirst && doctors[i].name[0] <= newNameLast) {
			cout << "\n| " << setw(10) << left << doctors[i].Number;
			cout << "|" << setw(9) << left << doctors[i].name << "|";
			cout << setw(18) << left << doctors[i].surname << "|";
			cout << setw(19) << left << doctors[i].specialization << "|";
			cout << setw(15) << left << doctors[i].experience << "|";
			cout << "\n|----------------------------------------------------------------------------| " << endl;
			flag = 1;
		}
	}
	if (flag == 0) { cout << endl << "Такого стоматолога не существует! " << endl; }

}

void role::Authentication::filtrBySurname1(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors) {
	char newSurnameFirst, newSurnameLast;
	int flag = 0;
	cout << "Введите от какой буквы будет выведена информация: " << endl;
	cin >> newSurnameFirst;
	while (isalnum(newSurnameFirst) || cin.peek() != '\n') {
		cout << "Нужно ввести одну русскую букву! Попробуйте еще раз: " << endl;
		cin.ignore(32767, '\n');
		cin >> newSurnameFirst;
	}
	newSurnameFirst = tolower(newSurnameFirst);
	checkCharLetters(newSurnameFirst);
	cout << "Введите до какой буквы будет выведена информация: " << endl;
	cin >> newSurnameLast;
	while (isalnum(newSurnameLast) || cin.peek() != '\n') {
		cout << "Нужно ввести одну русскую букву! Попробуйте еще раз: " << endl;
		cin.ignore(32767, '\n');
		cin >> newSurnameLast;
	}
	newSurnameLast = tolower(newSurnameLast);
	checkCharLetters(newSurnameLast);
	cout << endl;
	system("cls");
	viewDoctorRoof();
	for (int i = 0; i < doctors.size(); i++) {
		int j = 0;
		while (isdigit(doctors[i].surname[j]) || doctors[i].surname[j] == ' ') { j++; }
		if (doctors[i].surname[j] >= newSurnameFirst && doctors[i].surname[j] <= newSurnameLast) {
			cout << "\n| " << setw(10) << left << doctors[i].Number;
			cout << "|" << setw(9) << left << doctors[i].name << "|";
			cout << setw(18) << left << doctors[i].surname << "|";
			cout << setw(19) << left << doctors[i].specialization << "|";
			cout << setw(15) << left << doctors[i].experience << "|";
			cout << "\n|----------------------------------------------------------------------------| " << endl;
			flag = 1;
		}
	}
	if (flag == 0) { cout << endl << "Такого стоматолога не существует! " << endl; }
}

void role::Authentication::filtrBySpecialization1(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors) {
	char newSpecializationFirst, newSpecializationLast;
	int flag = 0;
	cout << "Введите от какой буквы будет выведена информация: " << endl;
	cin >> newSpecializationFirst;
	while (isalnum(newSpecializationFirst) || cin.peek() != '\n') {
		cout << "Нужно ввести одну русскую букву! Попробуйте еще раз: " << endl;
		cin.ignore(32767, '\n');
		cin >> newSpecializationFirst;
	}
	newSpecializationFirst = tolower(newSpecializationFirst);
	checkCharLetters(newSpecializationFirst);
	cout << "Введите до какой буквы будет выведена информация: " << endl;
	cin >> newSpecializationLast;
	while (isalnum(newSpecializationLast) || cin.peek() != '\n') {
		cout << "Нужно ввести одну русскую букву! Попробуйте еще раз: " << endl;
		cin.ignore(32767, '\n');
		cin >> newSpecializationLast;
	}
	newSpecializationLast = tolower(newSpecializationLast);
	checkCharLetters(newSpecializationLast);
	cout << endl;
	system("cls");
	viewDoctorRoof();
	for (int i = 0; i < doctors.size(); i++) {
		if (doctors[i].specialization[0] >= newSpecializationFirst && doctors[i].specialization[0] <= newSpecializationLast) {
			cout << "\n| " << setw(10) << left << doctors[i].Number;
			cout << "|" << setw(9) << left << doctors[i].name << "|";
			cout << setw(18) << left << doctors[i].surname << "|";
			cout << setw(19) << left << doctors[i].specialization << "|";
			cout << setw(15) << left << doctors[i].experience << "|";
			cout << "\n|----------------------------------------------------------------------------| " << endl;
			flag = 1;
		}
	}
	if (flag == 0) { cout << endl << "Такого стоматолога не существует! " << endl; }
}

void role::Authentication::filtrByExperience1(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors) {
	role::Check check;
	int newExperienceFirst, newExperienceLast;
	int flag = 0;
	cout << "Введите от какой цифры будет выведена информация: " << endl;
	cin >> newExperienceFirst;
	check.checkNum(newExperienceFirst);
	cout << "Введите до какой цифры будет выведена информация: " << endl;
	cin >> newExperienceLast;
	check.checkNum(newExperienceLast);
	cout << endl;
	system("cls");
	viewDoctorRoof();
	for (int i = 0; i < doctors.size(); i++) {
		if (doctors[i].experience >= newExperienceFirst && doctors[i].experience <= newExperienceLast) {
			cout << "\n| " << setw(10) << left << doctors[i].Number;
			cout << "|" << setw(9) << left << doctors[i].name << "|";
			cout << setw(18) << left << doctors[i].surname << "|";
			cout << setw(19) << left << doctors[i].specialization << "|";
			cout << setw(15) << left << doctors[i].experience << "|";
			cout << "\n|----------------------------------------------------------------------------| " << endl;
			flag = 1;
		}
	}
	if (flag == 0) { cout << endl << "Такого стоматолога не существует! " << endl; }
}

void role::Authentication::filtrMenu2(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors) {
	while (true) {
		system("cls");
		cout << "=============================" << setw(20) << "Меню фильтрации" << setw(35) << "=============================" << endl;
		cout << endl;
		cout << "Выберите параметр для фильтрация: " << endl;
		cout << "1. По имени" << endl;
		cout << "2. По фамилии" << endl;
		cout << "3. По специализации" << endl;
		cout << "4. По стажу работы" << endl;
		cout << "Нажмите любую клавишу для выхода." << endl;
		int ch = _getch() - 48;
		switch (ch) {
		case 1:system("cls"); filtrByName2(users,doctors); system("pause"); break;
		case 2:system("cls"); filtrBySurname2(users,doctors); system("pause"); break;
		case 3: system("cls"); filtrBySpecialization2(users, doctors); system("pause"); break;
		case 4: system("cls"); filtrByExperience2(users, doctors); system("pause"); break;
		default: system("cls"); return;
		}
	}
}

vector<Doctor> filterName(const vector<Doctor>& doctors, const string& name) {
	role::Check check;
	role::Authentication authentication;
	vector<Doctor> result;
	string lowercaseName = name;
	convertToLowercase(lowercaseName);
	check.checkLetters(lowercaseName);

	for (const auto& vet : doctors) {
		string lowercaseVetName = vet.name;
		convertToLowercase(lowercaseVetName);
		if (lowercaseVetName.find(lowercaseName) != string::npos) {
			result.push_back(vet);
		}
	}

	return result;
}

void role::Authentication::filtrByName2(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors) {
	string newName;
	cout << "Введите имя стоматолога, которого вы хотите найти: " << endl;
	cin >> newName;

	vector<Doctor> matches = filterName(doctors, newName);

	if (matches.empty()) {
		cout << endl << "Такого имени в списке не существует!" << endl;
	}
	else {
		cout << endl;
		viewDoctorRoof();
		for (const auto& vet : matches) {
			cout << "\n| " << setw(10) << left << vet.Number;
			cout << "|" << setw(9) << left << vet.name << "|";
			cout << setw(18) << left << vet.surname << "|";
			cout << setw(19) << left << vet.specialization << "|";
			cout << setw(15) << left << vet.experience << "|";
			cout << "\n|----------------------------------------------------------------------------| " << endl;
		}
	}
}

vector<Doctor> filterSurname(const vector<Doctor>& doctors, const string& surname) {
	role::Check check;
	role::Authentication authentication;
	vector<Doctor> result;
	string lowercaseSurname = surname;
	convertToLowercase(lowercaseSurname);
	check.checkLetters(lowercaseSurname);

	for (const auto& vet : doctors) {
		string lowercaseVetName = vet.surname;
		convertToLowercase(lowercaseVetName);
		if (lowercaseVetName.find(lowercaseSurname) != string::npos) {
			result.push_back(vet);
		}
	}

	return result;
}

void role::Authentication::filtrBySurname2(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors) {

	string newSurname;
	cout << "Введите фамилию стоматолога, которого вы хотите найти: " << endl;
	cin >> newSurname;

	vector<Doctor> matches = filterSurname(doctors, newSurname);

	if (matches.empty()) {
		cout << endl << "Такой фамилии в списке не существует!" << endl;
	}
	else {
		cout << endl;
		viewDoctorRoof();
		for (const auto& vet : matches) {
			cout << "\n| " << setw(10) << left << vet.Number;
			cout << "|" << setw(9) << left << vet.name << "|";
			cout << setw(18) << left << vet.surname << "|";
			cout << setw(19) << left << vet.specialization << "|";
			cout << setw(15) << left << vet.experience << "|";
			cout << "\n|----------------------------------------------------------------------------| " << endl;
		}
	}
}

vector<Doctor> filterSpecialization(const vector<Doctor>& doctors, const string& specialization) {
	role::Check check;
	role::Authentication authentication;
	vector<Doctor> result;
	string lowercaseSpecialization = specialization;
	convertToLowercase(lowercaseSpecialization);
	check.checkLetters(lowercaseSpecialization);

	for (const auto& vet : doctors) {
		string lowercaseVetSpecialization = vet.specialization;
		convertToLowercase(lowercaseVetSpecialization);
		if (lowercaseVetSpecialization.find(lowercaseSpecialization) != string::npos) {
			result.push_back(vet);
		}
	}

	return result;
}

void role::Authentication::filtrBySpecialization2(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& doctors) {
	string newSpecialization;
	cout << "Введите специализацию стоматолога, которого вы хотите найти: " << endl;
	cin >> newSpecialization;

	vector<Doctor> matches = filterSpecialization(doctors, newSpecialization);

	if (matches.empty()) {
		cout << endl << "Такой специализации в списке не существует!" << endl;
	}
	else {
		cout << endl;
		viewDoctorRoof();
		for (const auto& vet : matches) {
			cout << "\n| " << setw(10) << left << vet.Number;
			cout << "|" << setw(9) << left << vet.name << "|";
			cout << setw(18) << left << vet.surname << "|";
			cout << setw(19) << left << vet.specialization << "|";
			cout << setw(15) << left << vet.experience << "|";
			cout << "\n|----------------------------------------------------------------------------| " << endl;
		}
	}
}

vector<Doctor> filterExperience(const vector<Doctor>& doctors, int experience) {
	vector<Doctor> result;

	for (const auto& vet : doctors) {
		int vetExp = vet.experience;
		while (vetExp > 0) {
			if (vetExp % 10 == experience) {
				result.push_back(vet);
				break;
			}
			vetExp /= 10;
		}
	}

	return result;
}

void role::Authentication::filtrByExperience2(const std::vector<std::shared_ptr<User>>& users, vector<Doctor>& vets) {
	role::Check check;
	int newExperience;
	cout << "Введите стаж работы, который вы хотите найти: " << endl;
	cin >> newExperience;
	check.checkNum(newExperience);

	vector<Doctor> matches = filterExperience(vets, newExperience);

	if (matches.empty()) {
		cout << endl << "Такого стажа в списке не существует!" << endl;
	}
	else {
		cout << endl;
		viewDoctorRoof();
		for (const auto& vet : matches) {
			cout << "\n| " << setw(10) << left << vet.Number;
			cout << "|" << setw(9) << left << vet.name << "|";
			cout << setw(18) << left << vet.surname << "|";
			cout << setw(19) << left << vet.specialization << "|";
			cout << setw(15) << left << vet.experience << "|";
			cout << "\n|----------------------------------------------------------------------------| " << endl;
		}
	}
}