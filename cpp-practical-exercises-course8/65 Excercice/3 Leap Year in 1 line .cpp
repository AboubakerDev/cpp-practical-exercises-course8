#include <iostream>
#include <string>
#include <vector>

using namespace std;



void ReadYear(int &Year)
{
	cout << "Please  enter Year?\t";
	cin >> Year;
}

bool IsLeapYear(int Year)
{
	return ((Year % 400 == 0) || (Year % 4 == 0 && Year % 100 != 0));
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