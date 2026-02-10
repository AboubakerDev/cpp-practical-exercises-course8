#include <iostream>
using namespace std;

short DaysOfMonthLeapYear[12] = { 31,29,31,30,31,30,31,31,30,31,30,31 };
short DaysOfMonthNotLeapYear[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };

short DayOfWeekOrder(short Day, short Month, short Year)
{
	short a, y, m;
	a = (14 - Month) / 12;
	y = Year - a;
	m = Month + (12 * a) - 2;
	// Gregorian:
	//0:sun, 1:Mon, 2:Tue...etc
	return (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m)
		/ 12)) % 7;
}

string DayShortName(short DayOfWeekOrder)
{
	string arrDayNames[] = {
	"Sun","Mon","Tue","Wed","Thu","Fri","Sat" };
	return arrDayNames[DayOfWeekOrder];
}

string MonthShortName(short Month)
{
	string arrDayNames[] = {
	"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };
	return arrDayNames[Month - 1];
}

short ReadMonth()
{
	short Month;
	cout << "\nPlease enter a Month? ";
	cin >> Month;
	return Month;
}

short ReadYear()
{
	short Year;
	cout << "\nPlease enter a year? ";
	cin >> Year;
	return Year;
}

bool isLeapYear(int Year)
{
	return ((Year % 400 == 0) || (Year % 4 == 0 && Year % 100 != 0));
}

short NumberOfDaysInAMonth(short Year, short Month)
{
	if (Month < 1 || Month>12)
		return 0;
	else
		return isLeapYear(Year) ? DaysOfMonthLeapYear[Month - 1] : DaysOfMonthNotLeapYear[Month - 1];
}

void PrinthMonthCalendar(short Year, short Month)
{
	cout << endl << "\t______________________" << MonthShortName(Month) << "__________________________" << endl << endl;
	for (size_t i = 0; i < 7; i++)
	{
		cout << "\t" << DayShortName(i) << " ";
	}
	cout << endl;
	short NumberofDaysInAMonth = NumberOfDaysInAMonth(Year, Month);
	short FirstDayInMonthOfWeekOrder = DayOfWeekOrder(1, Month, Year);

	for (size_t j = 1; j <= FirstDayInMonthOfWeekOrder; j++)
	{
		cout << "\t  ";
	}
	for (size_t i = 1; i <= NumberofDaysInAMonth; i++)
	{
		cout << "\t  ";
		for (size_t j = FirstDayInMonthOfWeekOrder; j < 7; j++)
		{
			cout << i << "\t  ";
			i++;
			if (i > NumberofDaysInAMonth)
				break;
		}
		i--;
		FirstDayInMonthOfWeekOrder = 0;
		cout << endl;
	}
	cout << endl << "\t____________________________________________________" << endl << endl;
}

void PrintYearCalendar(short Year)
{

	for (short i = 1; i <= 12; i++)
	{
		PrinthMonthCalendar(Year, i);
		cout << endl <<endl ;
	}
}

int main()
{
	do {
		short Year = ReadYear();
		PrintYearCalendar(Year);
	} while (true);

	system("pause>0");
	return 0;
}