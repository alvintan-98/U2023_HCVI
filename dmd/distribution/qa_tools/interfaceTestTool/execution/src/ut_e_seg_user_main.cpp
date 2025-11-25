#include <iostream>
#include <fstream>
#include "CscDmd.h"
#include "Test_Defs.h"

using namespace std;

int
user_main()
{
	ifstream report( REPORT_FILE );

	if( report.is_open() == false )
	{
		ofstream myReport( REPORT_FILE );
		myReport << "1st time through";
		myReport.close();
		cout << "faked segmentation fault" << endl;
	}
	else
	{
		report.close();
		cout << "Hello World" << endl;
	}
	
	return( 0 );
}
