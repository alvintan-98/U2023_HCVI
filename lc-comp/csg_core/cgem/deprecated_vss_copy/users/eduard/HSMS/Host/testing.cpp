#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <winsock2.h>
#include <iostream>
#include <string>
#include "HSMS.h"

int main()
{		
	hostParam hs;
	hs.port = 5010;	hs.ip = "127.0.0.1";
	hs.answerTime = 100; hs.timeLinktest = 300,hs.timeReq = 300;hs.timeRsp = 300;
	
	
	
	HSMShost testingHost(hs);	
		
	std::string s;

	while (std::cin >> s)
	{
		if (s == "S")
		{
			std::cout << " Separating Connection" << std::endl;
			testingHost.SeparateConnection();
		}
		if (s == "C")
		{
			std::cout << "Connecting.." << std::endl;
			testingHost.Connect();
		}
	}		

	return 0;
}