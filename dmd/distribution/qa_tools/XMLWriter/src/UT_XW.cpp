//
// unit test
//
#include <iostream>
#include <string>
#include <fstream>
#include "XW_Interface.h"

using namespace std;

#define fileName "my_xml_file.txt"
#define goldFileName "UT_XW_gold_file.txt"

int
main( int argc, char *argv[])
{
	char storage[ STORAGE_SIZE + 1 ];
	char goldStorage[ STORAGE_SIZE + 1 ];

	cout << "Starting Constructor" << endl;
	XW_Interface *con = new XW_Interface ( "bogus 1", "bogus 2" );

	//
	// first data set
	//
	cout << "Sending 1st data set" << endl;
	con->DataSetName( "dataSetName" );
	con->DataSetComments( "Condition or comments" );
	con->DataSetValue( "1.00E-05" );
	con->DataSetValue( "1.00E-05" );
	con->DataSetValue( "1.00E-05" );

	//
	// second data set
	//
	cout << "Sending 2nd data set" << endl;
	con->DataSetName( "next dataSetName" );
	con->DataSetComments( "Condition or comments" );
	con->DataSetValue( "1.00E-05" );
	con->DataSetValue( "1.00E-05" );
	con->DataSetValue( "1.00E-05" );

	//
	// benchmark
	//
	cout << "Sending Benchmark Value" << endl;
	con->BenchmarkValue( "22" );

	//
	// exit condition
	//
	cout << "Sending exit condition" << endl;
	con->ExitCondition( "22" );

	//
	// write file
	//
	cout << "Writing the XML file" << endl;
	con->Write( fileName );

	cout << "Calling the destructor" << endl;
	delete( con );

	//
	// open the file just written and compare to a gold file
	//
	cout << "Opening " << fileName << endl;
	fstream myFile( fileName );
	if( myFile.is_open() == false )
	{
		cout << "Cannot open " << fileName << endl;
		cout << "Unit test fails" << endl;
		return( 1 );
	}

	cout << "Opening " << goldFileName << endl;
	fstream goldFile( goldFileName );
	if( goldFile.is_open() == false )
	{
		cout << "Cannot open " << goldFileName << endl;
		cout << "Unit test fails" << endl;
		myFile.close();
	}

	//
	// yank a line from each and compare
	//
	cout << "Comparing " << fileName << " and " << goldFileName << endl;
	while( !myFile.eof() && !goldFile.eof())
	{
		myFile.getline( storage, STORAGE_SIZE, '\n' );
		goldFile.getline( goldStorage, STORAGE_SIZE, '\n' );
		if( strcmp( storage, goldStorage ) != 0 )
		{
			cout << fileName << " line readback: " << storage << endl;
			cout << goldFileName << " line readback: " << goldStorage << endl;
			cout << "Unit test fails" << endl;
			myFile.close();
			goldFile.close();

			return( 1 );
		}
	}

	if( myFile.eof() && !goldFile.eof() || !myFile.eof() && goldFile.eof())
	{
		cout << "The number of lines in " << fileName;
		cout << " and " << goldFileName << " are inconsistent" << endl;
		cout << "Unit test fails" << endl;
		myFile.close();
		goldFile.close();

		return( 1 );
	}

	myFile.close();
	goldFile.close();

	cout << "Unit test passes" << endl;
	
	return( 0 );
}
