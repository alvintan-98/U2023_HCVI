#include "NumToStr.h"
#include <string>
#include <sstream>
#include <iostream>

#ifdef WIN32

	#define int64  __int64 		
	#define Uint64 unsigned __int64 		

#else

	#define int64 long long		
	#define Uint64 unsigned long long		

#endif

std::string toString(int number)
{
	std::ostringstream out;
	out << number;
	return out.str();
}

int toNumber(const std::string& str)
{
	std::istringstream is(str);
	int number;
	is >> number;
	return number;
}

int64 changeToDecimal(const std::string& str)
{	
	if (str.size()==1)
		return (int64)(str[0]-'0');
	int64 ans = 0;
	if (str[0]=='0' && str[1]=='x')			// If hexadecimal number
	{		
		int tiv = 0;
		for (int i=2;i<str.size();i++)
		{
			if (str[i]>='0' && str[i]<='9')
				tiv = str[i]-'0';
			else
			{
				if (str[i]=='A' || str[i]=='a') tiv = 10;
				if (str[i]=='B' || str[i]=='b') tiv = 11;
				if (str[i]=='C' || str[i]=='c') tiv = 12;
				if (str[i]=='D' || str[i]=='d') tiv = 13;
				if (str[i]=='E' || str[i]=='e') tiv = 14;
				if (str[i]=='F' || str[i]=='f') tiv = 15;
			}
			ans*=16;			
			ans+=tiv;
		}
	}
	else
	if (str[0]=='0')						// If octal number
	{		
		int tiv = 0;
		for (int i=1;i<str.size();i++)
		{
			tiv = str[i]-'0';
			ans*=8;			
			ans+=tiv;
		}
	}
	else									// If decimal number
	{
		int tiv = 0;
		for (int i=0;i<str.size();i++)
		{
			tiv = str[i]-'0';
			ans*=10;			
			ans+=tiv;
		}
	}	
	return ans;
}