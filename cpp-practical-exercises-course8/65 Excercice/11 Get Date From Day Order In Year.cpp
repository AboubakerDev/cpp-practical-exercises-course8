#include <iostream>
using namespace std;

short DaysOfMonthLeapYear[12] = { 31,29,31,30,31,30,31,31,30,31,30,31 };
short DaysOfMonthNotLeapYear[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
 
struct stDate {
	short Year;
	short Month;
	short Day;
};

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

short ReadDay()
{
	short Day;
	cout << "\nPlease enter a Day? ";
	cin >> Day;
	return Day;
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

short NumberOfDaysFromTheBeginingOfTheYear(short Day, short Month, short Year)
{
	short TotalDays = 0;
	for (size_t i = 1; i < Month; i++)
	{
		TotalDays += NumberOfDaysInAMonth(Year, i);
	}
	TotalDays += Day;
	return TotalDays;
}

stDate GetDateFromDayOrderInYear(short TotalDays,short Year)
{
	stDate Date{ Year,1,0};
	while (TotalDays > NumberOfDaysInAMonth(Year, Date.Month))
	{
		TotalDays -= NumberOfDaysInAMonth(Year, Date.Month);
		Date.Month++;
	}
	Date.Day = TotalDays;
	return Date;
}

int main()
{
	do {
		short Year = ReadYear();
		short Month = ReadMonth();
		short Day = ReadDay();
		cout << "\nNumber of Days from the begining of the year is "<< NumberOfDaysFromTheBeginingOfTheYear(Day, Month, Year);
		stDate Date = GetDateFromDayOrderInYear(NumberOfDaysFromTheBeginingOfTheYear(Day, Month, Year), Year);
		cout << "\nDate for [" << NumberOfDaysFromTheBeginingOfTheYear(Day, Month, Year) <<"] is:  "
			 << Date.Day <<"/"<< Date.Month<<"/" << Date.Year;
	} while (true);

	system("pause>0");
	return 0;
}