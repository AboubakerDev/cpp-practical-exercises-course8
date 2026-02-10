#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <ctime>
#include <string>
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

stDate ReadFullDate()
{
	stDate Date;
	Date.Day = ReadDay();
	Date.Month = ReadMonth();
	Date.Year = ReadYear();
	return Date;
}

short ReadNumberToAdd()
{
	short NumberToAdd;
	cout << "\nHow many days to Add? ";
	cin >> NumberToAdd;
	return NumberToAdd;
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

short NumberOfDaysInYear(short Year)
{
	return isLeapYear(Year) ? 366 : 365;
}

bool isLastDay(stDate Date)
{
	return (Date.Day == NumberOfDaysInAMonth(Date.Year, Date.Month));
}

bool isLastMonth(stDate Date)
{
	return (Date.Month == 12);
}

bool IsDate1BeforeDate2(stDate Date1, stDate Date2)
{
	return (Date1.Year < Date2.Year) ? true : ((Date1.Year ==
		Date2.Year) ? (Date1.Month < Date2.Month ? true : (Date1.Month ==
			Date2.Month ? Date1.Day < Date2.Day : false)) : false);
}

int GetDifferenceInDays(stDate Date1, stDate Date2)
{
	int Diffrence = 0;
	bool b = true;
	if (Date1.Year > Date2.Year)
	{
		stDate temp = Date1;
		Date1 = Date2;
		Date2 = temp;
		b = false;
	}

	for (short i = Date1.Year; i < Date2.Year; i++)
	{
		Diffrence += NumberOfDaysInYear(i);
	}
	Diffrence -= NumberOfDaysFromTheBeginingOfTheYear(Date1.Day, Date1.Month, Date1.Year);
	Diffrence += NumberOfDaysFromTheBeginingOfTheYear(Date2.Day, Date2.Month, Date2.Year);
	if (!b)
		Diffrence = -Diffrence;
	return Diffrence;
}

short DayOfWeekOrder(stDate Date)
{
	short a = (14 - Date.Month) / 12;
	short y = Date.Year - a;
	short m = Date.Month + (12 * a) - 2;

	return (Date.Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
}

stDate  GetSystemDate()
{
	stDate Date;

	time_t t = time(nullptr);
	tm* now = localtime(&t);

	Date.Day = now->tm_mday;
	Date.Month = now->tm_mon + 1;   
	Date.Year = now->tm_year + 1900;

	return Date;
}

bool IsEndOfWeek(stDate Date)
{
	return (DayOfWeekOrder(Date) == 6);
}

bool IsWeekEnd(stDate Date)
{
	return (DayOfWeekOrder(Date) == 6 || DayOfWeekOrder(Date) == 5);
}

bool IsBusinessDay(stDate Date)
{
	return !IsWeekEnd(Date);
}

short DaysUntilTheEndOfWeek(stDate Date)
{
	return 6 - DayOfWeekOrder(Date);
}

short DaysUntilTheEndOfMonth(stDate Date)
{
	return NumberOfDaysInAMonth(Date.Year,Date.Month) - Date.Day + 1;
}

short DaysUntilTheEndOfYear(stDate Date)
{
	return NumberOfDaysInYear(Date.Year) - NumberOfDaysFromTheBeginingOfTheYear(Date.Day,Date.Month,Date.Year) + 1;
}
int main()
{
	//stDate Date1 = GetSystemDate();
	stDate Date1;
	Date1.Year = 2022;
	Date1.Month = 9;
	Date1.Day = 23;
	cout << "\nToday is " << DayShortName(DayOfWeekOrder(Date1))
		<< " , "
		<< Date1.Day << "/" << Date1.Month << "/" << Date1.Year <<
		endl;
	//---------------------
	cout << "\nIs it End of Week?\n";
	if (IsEndOfWeek(Date1))
		cout << "Yes it is Saturday, it's of Week.";
	else
		cout << "No it's Not end of week.";
	//---------------------
	cout << "\n\nIs it Weekend?\n";
	if (IsWeekEnd(Date1))
		cout << "Yes it is a week end.";
	else
		cout << "No today is " <<
		DayShortName(DayOfWeekOrder(Date1)) << ", Not a weekend.";
	//---------------------
	cout << "\n\nIs it Business Day?\n";
	if (IsBusinessDay(Date1))
		cout << "Yes it is a business day.";
	else
		cout << "No it is NOT a business day.";
	//---------------------
	cout << "\n\nDays until end of week : "
		<< DaysUntilTheEndOfWeek(Date1) << " Day(s).";
	//---------------------
	cout << "\nDays until end of month : "
		<< DaysUntilTheEndOfMonth(Date1) << " Day(s).";
	//---------------------
	cout << "\nDays until end of year : "
		<< DaysUntilTheEndOfYear(Date1) << " Day(s).";
	system("pause>0");
	return 0;
}