#include <iostream>
#include <cstring>
#include <iomanip>
#include <fstream>
#include <cstdlib>

using namespace std;

const int MAX_TRAVELS = 100;

struct SeaTravel
{
	char idn[10];
	char route[20];
	char shipName[20];
	char capitanName[20];
	double price1;
	double price2;
	int passenger1;
	int passenger2;
	int startDate;
	int endDate;
	char status[30];
};

void create_mas(SeaTravel travels[], int& count);
void print_mas(SeaTravel travels[], int count);
void search_travel(SeaTravel travels[], int count);
void search_price(SeaTravel travels[], int count);
void search_destination(SeaTravel travels[], int count);
void sort_destination(SeaTravel travels[], int count);
void submenu(SeaTravel travels[], int count);
void destination_completed_sort(SeaTravel travels[], int count);
void captain_period_descending_destination(SeaTravel travels[], int count);
void update_travel(SeaTravel travels[], int count);
void update_status(SeaTravel travels[], int count);
void load_file(SeaTravel travels[], int& count);
void save_file(SeaTravel travels[], int count);

fstream fp;

int main()
{
	system("chcp 1251>0");
	SeaTravel travels[MAX_TRAVELS];
	int count = 0;

	load_file(travels, count);

	int choice(0);

	do {
		cout << "Морска гара Варна" << endl;
		cout << "1. Добавяне на морски пътувания" << endl;
		cout << "2. Извеждане на всички морски пътувания на екрана" << endl;
		cout << "3. Търсене и извеждане на пътувания" << endl;
		cout << "4. Подреждане на основния масив, без да се извежда на екрана" << endl;
		cout << "5. Извеждане на масива с морски пътувания във файл (двоичен)" << endl;
		cout << "6. Въвеждане на масива с морски пътувания от файл (двоичен)" << endl;
		cout << "7. Допълнителни функции" << endl;
		cout << "8. Изход от програмата" << endl;

		cout << endl << "Избери опция: " << endl;
		cin >> choice;

		switch (choice)
		{
		case 1:
			create_mas(travels, count);
			break;
		case 2:
			print_mas(travels, count);
			break;
		case 3:
			search_travel(travels, count);
			break;
		case 4:
			sort_destination(travels, count);
			break;
		case 5:
			save_file(travels, count);
			break;
		case 6:
			load_file(travels, count);
			break;
		case 7:
			submenu(travels, count);
		case 8:
			cout << "Изход" << endl;
			break;
		default:
			cout << "Невалиден избор. Въведи от 1 до 8." << endl;
			break;
		}
	} while (choice != 8);

	save_file(travels, count);
}

void create_mas(SeaTravel travels[], int& count)
{
	int n = 0;
	do {
		cout << "Въведи броя пътувания: ";
		cin >> n;

		if (n + count > MAX_TRAVELS)
			cout << "Превишили сте максимума на броя пътувания. Въведете отново." << endl;
	} while (n + count > MAX_TRAVELS);
	cin.ignore();

	for (int i = 0; i < n; i++)
	{
		cout << endl << "Пътуване " << i + 1 << ":" << endl;

		cout << "Идентификационен номер на пътуването: ";
		cin.getline(travels[count].idn, 10);

		cout << "Маршрут: ";
		cin.getline(travels[count].route, 20);

		cout << "Име на кораб: ";
		cin.getline(travels[count].shipName, 20);

		cout << "Име на капитан: ";
		cin.getline(travels[count].capitanName, 20);

		cout << "Цена на билет I класа: ";
		cin >> travels[count].price1;

		cout << "Цена на билет II класа: ";
		cin >> travels[count].price2;

		cout << "Брой пасажери I класа: ";
		cin >> travels[count].passenger1;

		cout << "Брой пасажери II класа: ";
		cin >> travels[count].passenger2;

		cout << "Ден от месеца на тръгване: ";
		cin >> travels[count].startDate;

		cout << "Ден от месеца на пристигане: ";
		cin >> travels[count].endDate;
		cin.ignore();

		cout << "Статус: ";
		cin.getline(travels[count].status, 30);

		count++;
	}
	cout << endl;
}

void print_mas(SeaTravel travels[], int count)
{
	cout << endl << "--- Всички пътувания - морска гара Варна ---" << endl;
	cout << setw(10) << "ID"
		<< setw(20) << "Маршрут"
		<< setw(15) << "Кораб"
		<< setw(20) << "Капитан"
		<< setw(10) << "Цена I"
		<< setw(10) << "Цена II"
		<< setw(12) << "Пасажери I"
		<< setw(12) << "Пасажери II"
		<< setw(12) << "Отпътуване"
		<< setw(12) << "Пристигане"
		<< setw(30) << "Статус" << endl;

	for (int i = 0; i < 163; i++)
	{
		cout << "-";
	}
	cout << endl;

	for (int i = 0; i < count; i++)
	{
		cout << setw(10) << travels[i].idn
			<< setw(20) << travels[i].route
			<< setw(15) << travels[i].shipName
			<< setw(20) << travels[i].capitanName
			<< setw(10) << fixed << setprecision(2) << travels[i].price1
			<< setw(10) << fixed << setprecision(2) << travels[i].price2
			<< setw(12) << travels[i].passenger1
			<< setw(12) << travels[i].passenger2
			<< setw(12) << travels[i].startDate
			<< setw(12) << travels[i].endDate
			<< setw(30) << travels[i].status << endl;
	}

	for (int i = 0; i < 163; i++)
	{
		cout << "-";
	}
	cout << endl;
}

void search_travel(SeaTravel travels[], int count)
{
	int choice(0);
	do {
		cout << endl << "Търсене и извеждане на пътувания" << endl;
		cout << "1. Търсене и извеждане на пътувания в определен ценови интервал [min – max]" << endl;
		cout << "2. Търсене и извеждане на пътувания до определена дестинация" << endl;
		cout << "3. Връщане към главното меню" << endl;

		cout << endl << "Избери опция: " << endl;
		cin >> choice;

		switch (choice)
		{
		case 1:
			search_price(travels, count);
			break;
		case 2:
			search_destination(travels, count);
			break;
		case 3:
			cout << "Връщане към главното меню" << endl;
			break;
		default:
			cout << "Невалиден избор. Въведи от 1 до 3." << endl;
			break;
		}
	} while (choice != 3);
}

void search_price(SeaTravel travels[], int count)
{
	double min(0), max(0);
	cout << "Въведете минимална цена: ";
	cin >> min;
	cout << "Въведете максимална цена: ";
	cin >> max;

	bool found = false;
	int br(0);
	SeaTravel filteredTravels[MAX_TRAVELS];

	for (int i = 0; i < count; i++)
	{
		if (travels[i].price1 >= min && travels[i].price1 <= max && travels[i].price2 >= min && travels[i].price2 <= max)
		{
			filteredTravels[br] = travels[i];
			br++;
			found = true;
		}
	}
	if (found)
	{
		cout << endl << "Намерени пътувания" << endl;
		print_mas(filteredTravels, br);
	}
	else
	{
		cout << endl << "Няма пътувания в този ценови интервал" << endl;
	}
}

void search_destination(SeaTravel travels[], int count)
{
	char destination[20];
	cout << "Въведи дестинация" << endl;
	cin.ignore();
	cin.getline(destination, 20);

	bool found = false;
	int br(0);
	SeaTravel filteredTravels[MAX_TRAVELS];

	for (int i = 0; i < count; i++)
	{
		if (!strcmp(travels[i].route, destination))
		{
			filteredTravels[br] = travels[i];
			br++;
			found = true;
		}
	}
	if (found)
	{
		cout << endl << "Намерени пътувания" << endl;
		print_mas(filteredTravels, br);
	}
	else
	{
		cout << endl << "Няма пътувания до тази дестинация" << endl;
	}
}

void sort_destination(SeaTravel travels[], int count)
{
	cin.ignore();
	bool flag = true;
	for (int k = count; k > 1; k--)
	{
		if (flag == false) break;
		else flag = false;
		for (int i = 0; i < k - 1; i++)
		{
			if (strcmp(travels[i].route, travels[i + 1].route) > 0)
			{
				SeaTravel temp = travels[i];
				travels[i] = travels[i + 1];
				travels[i + 1] = temp;
				flag = true;
			}
		}
	}
	//print_mas(travels, count);
}

void submenu(SeaTravel travels[], int count)
{
	int choice(0);
	do
	{
		cout << endl << "Подменю за допълнителни функции" << endl;
		cout << "1. Отделяне на пътуванията до определена дестинация, които са завършили" << endl;
		cout << "2. Извеждане на пътувания по капитан в определен период" << endl;
		cout << "3. Въвеждане/Актуализация на пътуване" << endl;
		cout << "4. Автоматична смяна на статуса на пътуването" << endl;
		cout << "5. Връщане към главното меню" << endl;

		cout << "Избери опция: ";
		cin >> choice;

		switch (choice)
		{
		case 1:
			destination_completed_sort(travels, count);
			break;
		case 2:
			captain_period_descending_destination(travels, count);
			break;
		case 3:
			update_travel(travels, count);
			break;
		case 4:
			update_status(travels, count);
		case 5:
			cout << "Връщане към главното меню" << endl;
			break;
		default:
			cout << "Невалиден избор. Моля, въведете от 1 до 5." << endl;
		}
	} while (choice != 5);
}

void destination_completed_sort(SeaTravel travels[], int count)
{
	char destination[20];
	cout << "Въведете дестинация: ";
	cin.ignore();
	cin.getline(destination, 20);

	SeaTravel filtered[MAX_TRAVELS];
	int filteredCount = 0;

	for (int i = 0; i < count; i++)
	{
		if (!strcmp(travels[i].route, destination) && !strcmp(travels[i].status, "завършено"))
		{
			filtered[filteredCount] = travels[i];
			filteredCount++;
		}
	}

	bool flag = true;
	for (int k = filteredCount; k > 1; k--)
	{
		if (flag == false) break;
		else flag = false;
		for (int i = 0; i < k - 1; i++)
		{
			if (filtered[i].startDate > filtered[i + 1].startDate)
			{
				SeaTravel temp = filtered[i];
				filtered[i] = filtered[i + 1];
				filtered[i + 1] = temp;
				flag = true;
			}
		}
	}
	if (filteredCount > 0)
	{
		cout << endl << "Пътувания до дестинация, които са завършени:" << endl;
		print_mas(filtered, filteredCount);
	}
	else
	{
		cout << endl << "Няма завършени пътувания до тази дестинация." << endl;
	}
}

void captain_period_descending_destination(SeaTravel travels[], int count)
{
	char captain[20];
	int startPeriod, endPeriod;

	cout << "Въведете име на капитан: ";
	cin.ignore();
	cin.getline(captain, 20);

	cout << "Въведете начален ден: ";
	cin >> startPeriod;

	cout << "Въведете краен ден: ";
	cin >> endPeriod;

	SeaTravel filtered[MAX_TRAVELS];
	int filteredCount = 0;

	for (int i = 0; i < count; i++)
	{
		if (!strcmp(travels[i].capitanName, captain) && travels[i].startDate >= startPeriod && travels[i].endDate <= endPeriod)
		{
			filtered[filteredCount] = travels[i];
			filteredCount++;
		}
	}

	bool flag = true;
	for (int k = filteredCount; k > 1; k--)
	{
		if (flag == false) break;
		else flag = false;
		for (int i = 0; i < k - 1; i++)
		{
			if (strcmp(filtered[i].route, filtered[i + 1].route) < 0)
			{
				SeaTravel temp = filtered[i];
				filtered[i] = filtered[i + 1];
				filtered[i + 1] = temp;
				flag = true;
			}
		}
	}
	if (filteredCount > 0)
	{
		cout << endl << "Пътувания на капитан " << captain << " в периода " << startPeriod << " - " << endPeriod << ":" << endl;
		print_mas(filtered, filteredCount);
	}
	else
	{
		cout << endl << "Няма пътувания за този капитан в зададения период." << endl;
	}
}

void update_travel(SeaTravel travels[], int count)
{
	char idn[10];
	cout << "Въведете идентификационен номер на пътуването: ";
	cin.ignore();
	cin.getline(idn, 10);

	int index = -1;

	for (int i = 0; i < count; i++)
	{
		if (strcmp(travels[i].idn, idn) == 0)
		{
			index = i;
			break;
		}
	}

	if (index != -1)
	{
		cout << "Пътуването е намерено." << endl;

		if (strcmp(travels[index].status, "в очакване") == 0)
		{
			cout << "Статус: в очакване. Можете да редактирате пътуването." << endl;

			int daysToDeparture = travels[index].startDate - 3;

			if (daysToDeparture > 0)
			{
				cout << "Въведете ново име на капитан: ";
				cin.getline(travels[index].capitanName, 20);

				cout << "Въведете нов брой пасажери за I класа: ";
				cin >> travels[index].passenger1;

				cout << "Въведете нов брой пасажери за II класа: ";
				cin >> travels[index].passenger2;

				cout << "Въведете нова цена за I класа: ";
				cin >> travels[index].price1;

				cout << "Въведете нова цена за II класа: ";
				cin >> travels[index].price2;

				int newEndDate;
				cout << "Въведете нова крайна дата: ";
				cin >> newEndDate;

				if (newEndDate >= travels[index].startDate)
					travels[index].endDate = newEndDate;
				else
					cout << "Крайната дата не може да е преди началната." << endl;
			}
			else
				cout << "Не можете да редактирате данни по-малко от 3 дни преди отпътуването." << endl;
		}
		else if (!strcmp(travels[index].status, "в процес на изпълнение") || !strcmp(travels[index].status, "отминало"))
		{
			cout << "Пътуването е в процес на изпълнение или е отминало. Не могат да се извършват промени." << endl;
		}
	}
	else
	{
		cout << "Пътуването не е намерено. Добавяне на ново пътуване." << endl;

		char newShipName[20];
		char newCaptainName[20];
		int newStartDate, newEndDate;

		cout << "Въведете име на кораб: ";
		cin.getline(newShipName, 20);

		cout << "Въведете име на капитан: ";
		cin.getline(newCaptainName, 20);

		cout << "Въведете дата на тръгване: ";
		cin >> newStartDate;

		cout << "Въведете дата на пристигане: ";
		cin >> newEndDate;

		bool conflict = false;

		for (int i = 0; i < count; i++)
		{
			if ((strcmp(travels[i].shipName, newShipName) == 0 || strcmp(travels[i].capitanName, newCaptainName) == 0) &&
				((newStartDate >= travels[i].startDate && newStartDate <= travels[i].endDate) ||
					(newEndDate >= travels[i].startDate && newEndDate <= travels[i].endDate)))
			{
				conflict = true;
				break;
			}
		}
		if (conflict)
		{
			cout << "Грешка: Корабът или капитанът вече са заети в този период." << endl;
		}
		else
		{
			strcpy_s(travels[count].idn, idn);
			strcpy_s(travels[count].shipName, newShipName);
			strcpy_s(travels[count].capitanName, newCaptainName);
			travels[count].startDate = newStartDate;
			travels[count].endDate = newEndDate;

			cout << "Въведете маршрут: ";
			cin.ignore();
			cin.getline(travels[count].route, 20);

			cout << "Въведете цена на билет I класа: ";
			cin >> travels[count].price1;

			cout << "Въведете цена на билет II класа: ";
			cin >> travels[count].price2;

			cout << "Въведете брой пасажери за I класа: ";
			cin >> travels[count].passenger1;

			cout << "Въведете брой пасажери за II класа: ";
			cin >> travels[count].passenger2;

			strcpy_s(travels[count].status, "в очакване");

			count++;
			cout << "Пътуването е добавено успешно!" << endl;
		}
	}
}

void update_status(SeaTravel travels[], int count)
{
	int currentDay;
	cout << "Въведете текущия ден: ";
	cin >> currentDay;

	for (int i = 0; i < count; i++)
	{
		if (!strcmp(travels[i].status, "в очакване") && travels[i].startDate <= currentDay)
			strcpy_s(travels[i].status, "в процес на изпълнение");
		else if (!strcmp(travels[i].status, "в процес на изпълнение") && travels[i].endDate < currentDay)
			strcpy_s(travels[i].status, "отминало");
	}
	cout << "Статусите на пътуванията са актуализирани." << endl;
}

void load_file(SeaTravel travels[], int& count)
{
	long pos;
	fp.open("travels.dat", ios::binary | ios::in | ios::ate);
	if (fp.fail())
	{
		cout << "Грешка при отваряне на файла!" << endl;
		exit(1);
	}

	pos = fp.tellg();
	fp.close();
	count = pos / sizeof(SeaTravel);
	fp.open("travels.dat", ios::binary | ios::in);
	for (int i = 0; i < (pos / sizeof(SeaTravel)); i++)
		fp.read((char*)&travels[i], sizeof(SeaTravel));
	fp.close();
}

void save_file(SeaTravel travels[], int count)
{
	fp.open("travels.dat", ios::binary | ios::out);
	if (fp.fail())
	{
		cout << "Грешка при отваряне на файла!" << endl;
		exit(1);
	}

	fp.write((char*)travels, count * sizeof(SeaTravel));
	fp.close();
}