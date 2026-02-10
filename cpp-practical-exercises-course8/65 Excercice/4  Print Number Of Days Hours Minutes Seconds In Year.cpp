#include <iostream>
#include <string>
#include <vector>

using namespace std;

void ReadYear(int &Year)
{
	cout << "Please  enter Year?\t";
	cin >> Year;
}

bool isLeapYear(int Year)
{
	return ((Year % 400 == 0) || (Year % 4 == 0 && Year % 100 != 0));
}
short NumberOfDaysInAYear(short Year)
{
	return isLeapYear(Year) ? 366 : 365;
}
short NumberOfHoursInAYear(short Year)
{
	return NumberOfDaysInAYear(Year) * 24;
}
int NumberOfMinutesInAYear(short Year)
{
	return NumberOfHoursInAYear(Year) * 60;
}
int NumberOfSecondsInAYear(short Year)
{
	return NumberOfMinutesInAYear(Year) * 60;
}
void PrintNumberOfDaysHoursMinutesSecondsInYear(int Year)
{
	cout << "Number of Days in year ["<< Year <<"] is:" << NumberOfDaysInAYear(Year) << endl;
	cout << "Number of Hours in year [" << Year << "] is:" << NumberOfHoursInAYear(Year) << endl;
	cout << "Number of Minutes in year [" << Year << "] is:" << NumberOfMinutesInAYear(Year) << endl;
	cout << "Number of Seconds in year [" << Year << "] is:" << NumberOfSecondsInAYear(Year) << endl;
}

int main()
{
	int Year;
	do
	{
		ReadYear(Year);
		PrintNumberOfDaysHoursMinutesSecondsInYear(Year);
		cout << endl << endl;
	} while (true);
	
	
	system("pause>0");
	return 0;
}