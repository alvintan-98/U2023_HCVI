/////////////////////////////////////////////////////////////////////////////////
//  File name:		UT_CSCAPIs.cpp                                             //
//  Description:	UT for CSCAPIs.cpp file under src/common directory         //
//  Developer:		Jenny La                                                   //
//  Date:			8/12/2004                                                  //
/////////////////////////////////////////////////////////////////////////////////


//<unitTestName>UT_CSCAPIs</unitTestName>
//<unitTestFiles>
//CSCAPIs.cpp
//</unitTestFiles>


#include "CSCAPIs.h"
#include <iostream>
using namespace std;

int main(int argc, char *argv[])
{
	//CSCAPIs * test = CSCAPIs::getInstance();
	// test correct case using 10 sets of key/name 
	string key[11];
	string name[11];
	
	key[1] = string("CSCTester::createTiming");
	key[2] = string("CSCTester::removeTiming");
	key[3] = string("CSCTester::getTimingNames");
	key[4] = string("CSCTester::Timing");
	key[5] = string("CSCTimingInterface::apply");
	key[6] = string("CSCTimingInterface::retrieve");
	key[7] = string("CSCTimingInterface::createWaveformTable");
	key[8] = string("CSCTimingInterface::removeWaveformTable");
	key[9] = string("CSCTimingInterface::getWftNames");
	key[10] = string("CSCTimingInterface::Wft");
	
	name[1] = string("cscTester->createTiming");
	name[2] = string("cscTester->removeTiming");
	name[3] = string("cscTester->getTimingNames");
	name[4] = string("cscTester->Timing");
	name[5] = string("cscTester->Timing->apply");
	name[6] = string("cscTester->Timing->retrieve");
	name[7] = string("cscTester->Timing->createWaveformTable");
	name[8] = string("cscTester->Timing->removeWaveformTable");
	name[9] = string("cscTester->Timing->getWftNames");
	name[10] = string("cscTester->Timing->Wft");
	
	// test inverse : correct key - wrong name
	key[0] = string("CSCTester::createTiming");
	name[0] = string("cssTester->error");

	// test inverse : wrong key - correct name 
	// n/a for testing 
	// key[12] = string("CSCERRORS");
	// name[12] = string("cscTester->createTiming");

	// test inverse : wrong key - wrong name
	// n/a for testing
	// key[13] = string("CSCERROR");
	// name[13] = string("cscTester->error");

	int errCount = 0;
	bool flag;
	CSCAPIs test;
	
	// test func 1
	CSCAPIs* test_ptr = test.getInstance();
	cout << "Testing function : CSCAPIs * CSCAPIs::getInstance()" << endl;
	cout << "m_instance = " << &test_ptr << endl;
	cout << "..........................." << endl;

	// test func 2
	cout << "Testing function : bool CSCAPIs::findAPI(const std::string &APIKey, std::string &APIName)" << endl;
	int i = 1;
	for ( ; i<11; i++ )
	{
        flag = test.findAPI(key[i], name[i]);
		if ( !flag )
		{
			errCount++;
			cout << "Fail at key " << key[i] << endl;
		}
	}
	
	// test inverse
	flag = test.findAPI(key[0], name[0]);
	if ( !flag )
	{
		errCount++;
		cout << "Test inverse fail" << endl;
	}
	
	cout << "errCount = " << errCount << endl;
	cout << "..........................." << endl;


	// error count
	if ( errCount == 0 )
		cout << "CSCAPIs pass." << endl;
	else
		cout << "CSCAPIs fail." << endl;
	cout <<"Good bye !!!" << endl;

	// clean-up
	delete test_ptr;	
}

