/////////////////////////////////////////////////////////////////////////////////
//  File name:		UT_OutputImpl.cpp                                          //
//  Description:	UT for OutputImpl.cpp file under src/common directory      //
//  Developer:		Jenny La                                                   //
//  Date:			8/19/2004                                                  //
/////////////////////////////////////////////////////////////////////////////////


//<unitTestName>UT_OutputImpl</unitTestName>
//<unitTestFiles>
//OutputImpl.cpp
//</unitTestFiles>

#include "Exec.h"
#include "OutputImpl.h"
#include "Tester.h"
#include <iostream>

using namespace std;
int main(int argc, char *argv[])
{
	int errCount = 0;
	
	// create an instance of CSCOutputImpl
	// testing function : static CSCOutputImpl * getInstance();
	cout << "Testing function: static CSCOutputImpl * getInstance()" << endl;
	CSCOutputImpl * test = CSCOutputImpl::getInstance();
	cout << "..........................................." << endl;

	// testing function : bool isLogOn() && void setLogOn()
	cout << "Testing function : bool isLogOn() && void setLogOn(bool flag)" << endl;
	test->setLogOn(!test->isLogOn());
	if ( test->isLogOn() == true )
		cout << "Creating instance: m_logF pass" << endl;
	else
	{	cout << "Creating instance: m_logF fail" << endl;
		errCount++;
	}
	cout << "..........................................." << endl;

	// testing function : bool isDebugOn() && void setDebugOn()
	cout << "Testing function : bool isDebugOn() && void setDebugOn(bool flag)" << endl;
	test->setDebugOn(!test->isDebugOn());
	if ( test->isDebugOn() == true )
		cout << "Creating instance: m_debugF pass" << endl;
	else 
	{	cout << "Creating instance: m_debugF fail" << endl;
		errCount++;
	}
	cout << "Bye !!! ";
	/* not complete - need more work 
	// testing function : void CSCOutputImpl::open(CSCOutputTypes outputDes, const std::string &filename)
	cout << "Testing function : void CSCOutputImpl::open(CSCOutputTypes outputDes, const std::string &filename)" << endl;
	enum CSCOutputTypes{ DATALOG, SUMMARY, DEBUG, SCRIPT };
	//CSCOutputTypes type = DATALOG;
	const string mylog = string("mylog");
	cout << "opening files ...." ;
	test->open(DATALOG, mylog);
	test->close(DATALOG);
	*/
	return 0;
}
