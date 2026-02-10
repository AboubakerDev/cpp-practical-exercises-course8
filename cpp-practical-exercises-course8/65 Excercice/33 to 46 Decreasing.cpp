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

stDate DateAfterAddingDays(stDate Date,short DaysToAdd)
{
	DaysToAdd += NumberOfDaysFromTheBeginingOfTheYear(Date.Day, Date.Month, Date.Year);
	stDate DateAfterAddingDays = { Date.Year,1,1};
	while (DaysToAdd >= 365)
	{
		DaysToAdd -= NumberOfDaysInYear(DateAfterAddingDays.Year);
		DateAfterAddingDays.Year++;
	}
	short DaysOfMonth = NumberOfDaysInAMonth(DateAfterAddingDays.Year,DateAfterAddingDays.Month);
	while (DaysToAdd >= DaysOfMonth)
	{
		DaysToAdd -= NumberOfDaysInAMonth(DateAfterAddingDays.Year, DateAfterAddingDays.Month);
		DateAfterAddingDays.Month++;
		DaysOfMonth = NumberOfDaysInAMonth(DateAfterAddingDays.Year, DateAfterAddingDays.Month);
	}
	DateAfterAddingDays.Day = DaysToAdd;
	return DateAfterAddingDays;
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
		b == false;
	}

	for (size_t i = Date1.Year; i < Date2.Year; i++)
	{
		Diffrence += NumberOfDaysInYear(i);
	}
	Diffrence -= NumberOfDaysFromTheBeginingOfTheYear(Date1.Day, Date1.Month, Date1.Year);
	Diffrence += NumberOfDaysFromTheBeginingOfTheYear(Date2.Day, Date2.Month, Date2.Year);
	if (!b)
		Diffrence = -Diffrence;
	return Diffrence;
}

stDate DecreaseDateByOneDay(stDate Date)
{
	if (Date.Day == 1)
	{
		if (Date.Month == 1)
		{
			Date.Year--;
			Date.Day = 31;
			Date.Month = 12;
		}
		else
		{
			Date.Month--;
			Date.Day = NumberOfDaysInAMonth(Date.Year,Date.Month);
		}
	}
	else
	{
		Date.Day--;
	}
	return Date;
}

stDate DecreaseDateByXDays(short x,stDate Date)
{
	for (size_t i = 0; i < x; i++)
	{
		Date = DecreaseDateByOneDay(Date);
	}
	return Date;
}

stDate DecreaseDateByOneWeek(stDate Date)
{
	for (size_t i = 0; i < 7; i++)
	{
		Date = DecreaseDateByOneDay(Date);
	}
	return Date;
}

stDate DecreaseDateByXWeeks(short x,stDate Date)
{
	for (size_t i = 0; i < x; i++)
	{
		Date = DecreaseDateByOneWeek(Date);
	}
	return Date;
}

stDate DecreaseDateByOneMonth(stDate Date)
{
	if (Date.Month == 1)
	{
		Date.Year--;
		Date.Month = 12;
	}
	else
	{
		Date.Month--;
	}
	return Date;
}

stDate DecreaseDateByXMonths(short x, stDate Date)
{

	for (size_t i = 0; i < x; i++)
	{
		Date = DecreaseDateByOneMonth(Date);
	}
	return Date;

}

stDate DecreaseDateByOneYear(stDate Date)
{
	Date.Year--;
	return Date;
}

stDate DecreaseDateByXYears(short x, stDate Date)
{
	for (size_t i = 0; i < x; i++)
	{
		Date = DecreaseDateByOneYear(Date);
	}
	return Date;
}

stDate DecreaseDateByXYearsFaster(short x, stDate Date)
{
	Date.Year -= x;
	return Date;
}

stDate DecreaseDateByOneDecade(stDate Date)
{
	Date.Year -= 10;
	return Date;
}

stDate DecreaseDateByXDecades(short x, stDate Date)
{
	for (size_t i = 0; i < x; i++)
	{
		Date = DecreaseDateByOneDecade(Date);
	}
	return Date;
}

stDate DecreaseDateByXDecadesFaster(short x, stDate Date)
{
	Date.Year -= x * 10;
	return Date;
}

stDate DecreaseDateByOneCentury(stDate Date)
{
	Date.Year -= 100;
	return Date;
}

stDate DecreaseDateByOneMillennium(stDate Date)
{
	Date.Year -= 1000;
	return Date;
}

int main()
{
	do {
		stDate Date1 = ReadFullDate();
		cout << "\nDate After: \n";
		Date1 = DecreaseDateByOneDay(Date1);
		cout << "\n01-Subtracting one day is: "
			<< Date1.Day << "/" << Date1.Month << "/" << Date1.Year;
		Date1 = DecreaseDateByXDays(10, Date1);
		cout << "\n02-Subtracting 10 days is: "
			<< Date1.Day << "/" << Date1.Month << "/" << Date1.Year;
		Date1 = DecreaseDateByOneWeek(Date1);
		cout << "\n03-Subtracting one week is: "
			<< Date1.Day << "/" << Date1.Month << "/" << Date1.Year;
		Date1 = DecreaseDateByXWeeks(10, Date1);
		cout << "\n04-Subtracting 10 weeks is: "
			<< Date1.Day << "/" << Date1.Month << "/" << Date1.Year;
		Date1 = DecreaseDateByOneMonth(Date1);
		cout << "\n05-Subtracting one month is: "
			<< Date1.Day << "/" << Date1.Month << "/" << Date1.Year;
		Date1 = DecreaseDateByXMonths(5, Date1);
		cout << "\n06-Subtracting 5 months is: "
			<< Date1.Day << "/" << Date1.Month << "/" << Date1.Year;
		Date1 = DecreaseDateByOneYear(Date1);
		cout << "\n07-Subtracting one year is: "
			<< Date1.Day << "/" << Date1.Month << "/" << Date1.Year;
		Date1 = DecreaseDateByXYears(10, Date1);
		cout << "\n08-Subtracting 10 Years is: "
			<< Date1.Day << "/" << Date1.Month << "/" << Date1.Year;
		Date1 = DecreaseDateByXYearsFaster(10, Date1);
		cout << "\n09-Subtracting 10 Years (faster) is: "
			<< Date1.Day << "/" << Date1.Month << "/" << Date1.Year;
		Date1 = DecreaseDateByOneDecade(Date1);
		cout << "\n10-Subtracting one Decade is: "
			<< Date1.Day << "/" << Date1.Month << "/" << Date1.Year;
		Date1 = DecreaseDateByXDecades(10, Date1);
		cout << "\n11-Subtracting 10 Decades is: "
			<< Date1.Day << "/" << Date1.Month << "/" << Date1.Year;
		Date1 = DecreaseDateByXDecadesFaster(10, Date1);
		cout << "\n12-Subtracting 10 Decade (faster) is: "
			<< Date1.Day << "/" << Date1.Month << "/" << Date1.Year;
		Date1 = DecreaseDateByOneCentury(Date1);
		cout << "\n13-Subtracting One Century is: "
			<< Date1.Day << "/" << Date1.Month << "/" << Date1.Year;
		Date1 = DecreaseDateByOneMillennium(Date1);
		cout << "\n14-Subtracting One Millennium is: "
			<< Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

	} while (true);

	system("pause>0");
	return 0;
}