#include <iostream>
#include <string>

using namespace std;



void ReadYear(int &Year)
{
	cout << "Please  enter Year?\t";
	cin >> Year;
}

bool IsLeapYear(int Year)
{
	if (Year % 400 == 0)
		return true;
	else
		if (Year % 4 == 0 && Year % 100 != 0)
			return true;
		else
			return false;
}

int main()
{
	int Year;
	do
	{
		
		ReadYear(Year);
		if (IsLeapYear(Year))
			cout << Year << " is leap year" << endl;
		else
			cout << Year << " is'nt leap year" << endl;
	} while (true);
	
	
	system("pause>0");
	return 0;
}