#pragma warning(disable : 4996)
#include <ctime>
#include <iostream>
#include <iomanip> 
#include <string>

using namespace std;
short DaysOfMonthLeapYear[12] = {31,29,31,30,31,30,31,31,30,31,30,31};
short DaysOfMonthNotLeapYear[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
struct stTodayDate
{
	short Year;
	short Month;
	short Day;
};
void ReadNumber(short & Number, string Message)
{
	cout << "Please  enter" + Message +" ? \t";
	cin >> Number;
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

short NumberOfDaysInAYear(short Year)
{
	return isLeapYear(Year) ? 366 : 365;
}
 
stTodayDate ToDayDate()
{
	stTodayDate TodayDate;
	time_t t = time(0); // get time now
	char* dt = ctime(&t); // convert in string form
	tm* gmtm = gmtime(&t);
	TodayDate.Year = gmtm->tm_year + 1900;
	TodayDate.Month = gmtm->tm_mon + 1;
	TodayDate.Day = gmtm->tm_mday;
	return TodayDate;
}

void DayOrder(short Year, short Month, short Day)
{
	tm date = {};
	
	date.tm_year = Year - 1900;
	date.tm_mon = Month - 1;
	date.tm_mday = Day;
	date.tm_isdst = -1;


	mktime(&date);           

	string weekDays[] = {
		"Sunday", "Monday", "Tuesday",
		"Wednesday", "Thursday", "Friday", "Saturday"
	};
	cout << left << setw(12) << "Date" << ":" << Day << "/" << Month << "/" << Year << endl;
	cout << left << setw(12) << "Day Order" << ":" << date.tm_wday << endl;
	cout << left << setw(12) << "Day Name" << ":" << weekDays[date.tm_wday] << endl;
}
 


int main()
{
	short Year,Month,Day;
	
	do
	{
		ReadNumber(Year," year");
		ReadNumber(Month," month");
		ReadNumber(Day, " Day");
		cout << endl << endl;
		DayOrder(Year, Month, Day);
	} while (true);
	system("pause>0");
	return 0;
}


