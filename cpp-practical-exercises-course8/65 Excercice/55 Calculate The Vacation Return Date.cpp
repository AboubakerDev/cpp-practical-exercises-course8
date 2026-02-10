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
	cout << "Please enter a Month? ";
	cin >> Month;
	return Month;
}

short ReadYear()
{
	short Year;
	cout << "Please enter a year? ";
	cin >> Year;
	return Year;
}

short ReadDay()
{
	short Day;
	cout << "Please enter a Day? ";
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

short ReadVacationDays()
{
	short VacationDays;
	cout << "\nPlease enter Vacation Days? ";
	cin >> VacationDays;
	return VacationDays;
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

bool IsLastMonthInYear(short Month)
{
	return (Month == 12);
}

bool IsLastDayInMonth(stDate Date)
{
	return (Date.Day == NumberOfDaysInAMonth(Date.Year,Date.Month));
}

stDate IncreaseDateByOneDay(stDate Date)
{
	if (IsLastDayInMonth(Date))
	{
		if (IsLastMonthInYear(Date.Month))
		{
			Date.Month = 1;
			Date.Day = 1;
			Date.Year++;
		}
		else
		{
			Date.Day = 1;
			Date.Month++;
		}
	}
	else
	{
		Date.Day++;
	}
	return Date;
}

int GetDifferenceInDays(stDate Date1, stDate Date2, bool IncludeEndDay = false)
{
	int Days = 0;
	while (IsDate1BeforeDate2(Date1, Date2))
	{
		Days++;
		Date1 = IncreaseDateByOneDay(Date1);
	}
	return IncludeEndDay ? ++Days : Days;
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

short CalculateVacationDays(stDate DateFrom, stDate DateTo, bool IncludeEndDay = false)
{
	int Days = 0;
	while (IsDate1BeforeDate2(DateFrom, DateTo))
	{
		if(IsBusinessDay(DateFrom))
		Days++;
		DateFrom = IncreaseDateByOneDay(DateFrom);
	}
	return IncludeEndDay ? ++Days : Days;
}

stDate IncreaseDateByXDays(short X, stDate Date)
{
	for (short i = 1; i <= X; i++)
	{
		Date = IncreaseDateByOneDay(Date);
	}
	return Date;
}

stDate CalculateTheVacationReturnDate(stDate Date,short VacationDays)
{
	for (size_t i = 1; i < VacationDays; i++)
	{
		if (IsWeekEnd(Date))
			Date = IncreaseDateByXDays(2,Date);
		Date = IncreaseDateByOneDay(Date);
	}
	return Date;
}

int main()
{
	cout << "Vacation Starts:" << endl;
	stDate Date = ReadFullDate();
	short VacationDays = ReadVacationDays();
	stDate Date2 = CalculateTheVacationReturnDate(Date, VacationDays);
	cout << "\nReturn Date: " << DayShortName(DayOfWeekOrder(Date2)) <<" . " << Date2.Day << "/" << Date2.Month << "/" << Date2.Year;
	system("pause>0");
	return 0;
}