#include <iostream>
#include <string>
#include <vector>

using namespace std;

string Numbers0To19[20] = {"zero","one","two","three","four","five","six","seven",
              "eight","nine","ten","eleven","twelev","thirteen","fourteen","fifteen","sixteen"
	          ,"seventeen","eighteen","nineteen"};
string Numbers20To90[10] = {"","","twenty","thirty", "forty", "fifty", 
                                "sixty", "seventy", "eighty", "ninety"};

void ReadInteger(long long &Number)
{
	cout << "Please  enter a number?\t";
	cin >> Number;
}
vector <long long> IntegerToVector(long long Number)
{
	vector <long long> v;
	while (Number != 0)
	{
		v.push_back(Number % 10);
		Number = (Number - Number % 10) / 10;
	}
	return v;
}


string IntegerToString(long long Number)
{
	vector <long long> v = IntegerToVector(Number);
	string s="";
	if (Number < 0)
		return "minus " + IntegerToString(-Number);
	else
	if (Number == 0)
		return "zero";
	else
	if (Number < 20)
		s = Numbers0To19[Number];
	else
		if (Number < 100)
		{
			s += Numbers20To90[v[1]];
			if (v[0] != 0)
				s += "-" + Numbers0To19[v[0]];
		}
		else
			if (Number < 1000)
			{
				s += Numbers0To19[v[2]] + " hundred";
				if (v[0] != 0 || v[1] != 0)
					s = s + " and " +IntegerToString(Number - v[2] * 100);
			}
			else
				if (Number < 1000000)
				{
					s = IntegerToString((Number - (Number % 1000)) / 1000) + " thousand "
						+ IntegerToString((Number % 1000));
				}
				else
					if (Number < 1000000000)
					{
						s = IntegerToString((Number - (Number % 1000000)) / 1000000) 
							+ " million " + IntegerToString((Number % 1000000));
					}
					else
						if (Number < 1000000000000)
						{
							s = IntegerToString((Number - (Number % 1000000000)) / 1000000000)
								+ " Billion " + IntegerToString((Number % 1000000000));
						}
	return s;
}
int main()
{
	long long Number;
	do
	{
		ReadInteger(Number);
		cout << IntegerToString(Number) << endl;
	} while (true);
	
	
	system("pause>0");
	return 0;
}