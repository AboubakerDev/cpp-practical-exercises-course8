#include <iostream>
using namespace std;

short DaysOfMonthLeapYear[12] = { 31,29,31,30,31,30,31,31,30,31,30,31 };
short DaysOfMonthNotLeapYear[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
 
struct stDate {
	short Year;
	short Month;
	short Day;
};

struct stPeriod {
	stDate StartDate;
	stDate EndDate;
};

enum enDateCompare
{
	Before = -1,
	Equal = 0,
	After = 1
};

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

stPeriod ReadFullPeriod()
{
	stPeriod Period;
	cout << "Please enter Start date:\n\n";
	Period.StartDate = ReadFullDate();
	cout << "Please enter end date:\n\n";
	Period.EndDate = ReadFullDate();
	return Period;
}

bool IsDate1BeforeDate2(stDate Date1, stDate Date2)
{
	return (Date1.Year < Date2.Year) ? true : ((Date1.Year ==
		Date2.Year) ? (Date1.Month < Date2.Month ? true : (Date1.Month ==
			Date2.Month ? Date1.Day < Date2.Day : false)) : false);
}

bool IsDate1EqualDate2(stDate Date1, stDate Date2)
{
	return (Date1.Year == Date2.Year) ? ((Date1.Month ==
		Date2.Month) ? ((Date1.Day == Date2.Day) ? true : false) : false)
		: false;
}

bool IsDate1AfterDate2(stDate Date1, stDate Date2)
{
	return (!IsDate1BeforeDate2(Date1,Date2) && !IsDate1EqualDate2(Date1, Date2));
}

enDateCompare CompareDates(stDate Date1, stDate Date2)
{
	if (IsDate1AfterDate2(Date1, Date2))
		return enDateCompare::After;
	else
		if (IsDate1EqualDate2(Date1, Date2))
			return enDateCompare::Equal;
		else
			return enDateCompare::Before;
}

bool isPeriodsOverlap(stPeriod Period1, stPeriod Period2)
{
	if (CompareDates(Period2.EndDate, Period1.StartDate) == enDateCompare::Before
		||
		CompareDates(Period2.StartDate, Period1.EndDate) == enDateCompare::After)
		return false;
	else
		return true;
}

int main()
{
	cout << "Enter Period 1:" << endl;
	stPeriod Period1 = ReadFullPeriod();
	cout << "Enter Period 1:" << endl;
	stPeriod Period2 = ReadFullPeriod();
	if (isPeriodsOverlap(Period1, Period2))
		cout << "Yes, Periods Overlap";
	else
		cout << "No, Periods not Overlap";
	system("pause>0");
	return 0;
}