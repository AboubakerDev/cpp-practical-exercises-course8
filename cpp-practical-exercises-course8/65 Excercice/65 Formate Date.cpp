#include <iostream>
#include <string>
#include <vector>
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

string ReadString()
{
	string S1;
	getline(cin, S1);
	return S1;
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

stPeriod ReadFullPeriod()
{
	stPeriod Period;
	cout << "Please enter Start date:\n\n";
	Period.StartDate = ReadFullDate();
	cout << "\nPlease enter end date:\n\n";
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

bool IsOverlapPeriods(stPeriod Period1, stPeriod Period2)
{
	if (CompareDates(Period2.EndDate, Period1.StartDate) == enDateCompare::Before
		||
		CompareDates(Period2.StartDate, Period1.EndDate) == enDateCompare::After)
		return false;
	else
		return true;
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

bool IsLastDayInMonth(stDate Date)
{
	return (Date.Day == NumberOfDaysInAMonth(Date.Year, Date.Month));
}

bool IsLastMonthInYear(stDate Date)
{
	return (Date.Month == 12);
} 

stDate IncreaseDateByOneDay(stDate Date)
{
	if (IsLastDayInMonth(Date))
	{
		if (IsLastMonthInYear(Date))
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

int PeriodLengthInDays(stPeriod Period, bool IncludeEndDay = false)
{
	return GetDifferenceInDays(Period.StartDate, Period.EndDate,IncludeEndDay);
}

bool isDateInPeriod(stDate Date, stPeriod Period)
{
	return !(CompareDates(Date, Period.StartDate) == enDateCompare::Before
		|| CompareDates(Date, Period.EndDate) == enDateCompare::After);
}

int CountOverlapDays(stPeriod Period1, stPeriod Period2)
{
	if (!IsOverlapPeriods(Period1, Period2))
		return 0;
	int Period1Length = PeriodLengthInDays(Period1, true);
	int Period2Length = PeriodLengthInDays(Period2, true);
	int OverlapDays = 0;
	
	if (Period1Length < Period2Length)
	{
		while (IsDate1BeforeDate2(Period1.StartDate,Period1.EndDate))
		{
			if (isDateInPeriod(Period1.StartDate, Period2))
				OverlapDays++;
			Period1.StartDate = IncreaseDateByOneDay(Period1.StartDate);
		}
	}
	else
	{
		while (IsDate1BeforeDate2(Period2.StartDate,Period2.EndDate))
		{
			if (isDateInPeriod(Period2.StartDate, Period1))
				OverlapDays++;
			Period2.StartDate = IncreaseDateByOneDay(Period2.StartDate);
		}
	}
	return OverlapDays;
}

bool IsValidDate(stDate Date)
{
	if (Date.Day < 1 || Date.Day>31 || Date.Month < 1 || Date.Month>12)
		return false;
	if (Date.Day <= NumberOfDaysInAMonth(Date.Year, Date.Month))
		return true;
	else
		return false;
}

vector<string> SplitString(string S1, string Delim)
{
	vector<string> vString;
	short pos = 0;
	string sWord; // define a string variable
	// use find() function to get the position of the delimiters
	while ((pos = S1.find(Delim)) != std::string::npos)
	{
		sWord = S1.substr(0, pos); // store the word
		if (sWord != "")
		{
			vString.push_back(sWord);
		}
		S1.erase(0, pos + Delim.length());
	}
	if (S1 != "")
	{
		vString.push_back(S1); // it adds last word of the string.
	}
	return vString;
}

stDate StringToDate(string StringDate)
{
	vector<string> v = SplitString(StringDate,"/");
	stDate Date
	{
		         static_cast<short>(stoi(v[2])),
		         static_cast<short>(stoi(v[1])),
		         static_cast<short>(stoi(v[0])),
	};
	return Date;
}

string DateToString(stDate Date,string Dil="/")
{
	return to_string(Date.Day) + Dil + to_string(Date.Month) + Dil + to_string(Date.Year);
}

string ReplaceWordInString(string S1, string StringToReplace,string sRepalceTo)
{
	short pos = S1.find(StringToReplace);
	while (pos != std::string::npos)
	{
		S1 = S1.replace(pos, StringToReplace.length(),
			sRepalceTo);
		pos = S1.find(StringToReplace);//find next
	}
	return S1;
}
 
string FormateDate(stDate Date, string DateFormat = "dd/mm/yyyy")
{
	string FormattedDateString = "";
	FormattedDateString = ReplaceWordInString(DateFormat, "dd",
		to_string(Date.Day));
	FormattedDateString = ReplaceWordInString(FormattedDateString,
		"mm", to_string(Date.Month));
	FormattedDateString = ReplaceWordInString(FormattedDateString,
		"yyyy", to_string(Date.Year));
	return FormattedDateString;
}

string ReadStringDate(string Message)
{
	string DateString;
	cout << Message;
	getline(cin >> ws, DateString);
	return DateString;
}

int main()
{
	string DateString = ReadStringDate("\nPlease Enter Datedd / mm / yyyy ? ");
	stDate Date = StringToDate(DateString);
	cout << "\n" << FormateDate(Date) << "\n";
	cout << "\n" << FormateDate(Date, "yyyy/dd/mm") << "\n";
	cout << "\n" << FormateDate(Date, "mm/dd/yyyy") << "\n";
	cout << "\n" << FormateDate(Date, "mm-dd-yyyy") << "\n";
	cout << "\n" << FormateDate(Date, "dd-mm-yyyy") << "\n";
	cout << "\n" << FormateDate(Date, "Day:dd, Month:mm,Year:yyyy") << "\n";
	
		
	system("pause>0");
	return 0;
}