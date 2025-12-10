
#include "classes.h"
#include <vector>
using namespace std;

void changeConsoleColor(int textColor, int bgColor) {
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(hConsole, (bgColor << 4) | textColor);
}

int main()
{
	changeConsoleColor(0, 14);
	SetConsoleOutputCP(1251);
	SetConsoleCP(1251);
	setlocale(LC_ALL, "rus");
	role ::Authentication authetication;
	authetication.start_menu();
}



