#include <iostream>
#include <string>

using namespace std;
short DaysOfMonthLeapYear[12] = {31,29,31,30,31,30,31,31,30,31,30,31};
short DaysOfMonthNotLeapYear[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
void ReadYear(int &Year , string Message)
{
	cout << "Please  enter" + Message +" ? \t";
	cin >> Year;
}

bool isLeapYear(int Year)
{
	return ((Year % 400 == 0) || (Year % 4 == 0 && Year % 100 != 0));
}
short NumberOfDaysInAMonth(short Year,short Month)
{
	if (Month < 1 || Month>12)
		return 0;
	else
		return isLeapYear(Year) ? DaysOfMonthLeapYear[Month-1] : DaysOfMonthNotLeapYear[Month-1];
}
short NumberOfHoursInAMonth(short Year, short Month)
{
	return  NumberOfDaysInAMonth(Year,Month) * 24;
}
int NumberOfMinutesInAMonth(short Year, short Month)
{
	return NumberOfHoursInAMonth(Year,Month) * 60;
}
int NumberOfSecondsInAMonth(short Year, short Month)
{
	return NumberOfMinutesInAMonth(Year,Month) * 60;
}
void PrintNumberOfDaysHoursMinutesSecondsInMonth(short Year,short Month)
{
	cout << "Number of Days in Month ["<< Month <<"] is:" << NumberOfDaysInAMonth(Year, Month) << endl;
	cout << "Number of Hours in Month [" << Month << "] is:" << NumberOfHoursInAMonth(Year, Month) << endl;
	cout << "Number of Minutes in Month [" << Month << "] is:" << NumberOfMinutesInAMonth(Year, Month) << endl;
	cout << "Number of Seconds in Month [" << Month << "] is:" << NumberOfSecondsInAMonth(Year, Month) << endl;
}

int main()
{
	int Year,Month;
	do
	{
		ReadYear(Year," year");
		ReadYear(Month," month");
		PrintNumberOfDaysHoursMinutesSecondsInMonth(Year, Month);
		cout << endl << endl;
	} while (true);
	
	
	system("pause>0");
	return 0;
}