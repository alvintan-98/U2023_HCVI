#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <winsock2.h>
#include <iostream.h>
#include "HSMS.h"

const char *c = "Eduard";

class myHSMSequip : public HSMSequip
{	
	public:

		myHSMSequip(int a,int b):HSMSequip(a,b){}		
	private:

		void stateChangeLog(const char *msg,int length);

		void dataMsgLog(const char *msg,int length);
	
		void msgGetLog(const char *msg,int length);
		
		void msgSendLog(const char *msg,int length);
		
		void allInformLog(const char *msg,int length);
};

void myHSMSequip::stateChangeLog(const char *msg,int length)
{
	for (int i=0;i<length;i++)
		cout << msg[i];
	cout << endl;
}

void myHSMSequip::dataMsgLog(const char *msg,int length)
{
	/*for (int i=0;i<length;i++)
		cout << msg[i];
	cout << endl;*/
}

void myHSMSequip::msgGetLog(const char *msg,int length)
{
	/*for (int i=0;i<length;i++)
		cout << msg[i];
	cout << endl;*/
}

void myHSMSequip::msgSendLog(const char *msg,int length)
{
	/*for (int i=0;i<length;i++)
		cout << msg[i];
	cout << endl;*/
}

void myHSMSequip::allInformLog(const char *msg,int length)
{
	/*for (int i=0;i<length;i++)
		cout << msg[i];
	cout << endl;*/
}





int main()
{		
	myHSMSequip testingEquip(5010,300);			
	int t;
	while (cin >> t)
	{
		cout << "Sending Eduard" << endl;
		for (int i=1;i<=t;i++)
			testingEquip.sendDataMsg(1,i,c,strlen(c));
	}

	

	return 0;
}