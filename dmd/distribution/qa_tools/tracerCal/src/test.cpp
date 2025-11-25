//
// main for tracerCal
//
#include <iostream>
#include <fstream>
#include <sstream>
#include <assert.h>
#include "CSCTracer.h"
#include "test.h"

using namespace std;

int
main( int argc, char *argv[])
{
	//ofstream testLog( "test.log" );
	double myReturn = -1;

	CSC_BENCHMARK_CREATE( test1, "test1" );

	return( 0 );

#if 0
	CSC_BENCHMARK_CREATE( test1, "test1", 2000000000 );
	//CSC_BENCHMARK_CREATE( test1, "test1", 0 );
	//CSC_BENCHMARK_CREATE( test2, "test2", 0 );

	CSC_BENCHMARK_START_ORD( test1, 0 );
	myReturn = CSC_BENCHMARK_END_ORD( test1, 0, true );
	cout << "Function returns: " << myReturn << endl;

	CSC_BENCHMARK_START_ORD( test1, 1 );
	myReturn = CSC_BENCHMARK_END_ORD( test1, 1, false );
	cout << "Function returns: " << myReturn << endl;
	
	CSC_BENCHMARK_START_ORD( test1, 2 );
	myReturn = CSC_BENCHMARK_END_ORD( test1, 2, true );
	cout << "Function returns: " << myReturn << endl;
	
	CSC_BENCHMARK_START( test1, "TRACER_TEST", "START_1" );
	myReturn = CSC_BENCHMARK_END( test1, "TRACER_TEST", "END_1", true );
	cout << "Function returns: " << myReturn << endl;

	CSC_BENCHMARK_START( test1, "TRACER_TEST", "START_2" );
	myReturn = CSC_BENCHMARK_END( test1, "TRACER_TEST", "END_2", false );
	cout << "Function returns: " << myReturn << endl;
	
	CSC_BENCHMARK_START( test1, "TRACER_TEST", "START_3" );
	myReturn = CSC_BENCHMARK_END( test1, "TRACER_TEST", "END_3", true );
	cout << "Function returns: " << myReturn << endl;
	
	testLog << test1;
	testLog.close();
	
	CSC_BENCHMARK_CREATE( test2, "test2", 0 );

	ifstream testLog2( "test.log" );
	testLog2 >> test2;
	testLog2.close();

	CSC_BENCHMARK_START_ORD( test2, 0 );
	myReturn = CSC_BENCHMARK_END_ORD( test2, 0, true );
	cout << "Function returns: " << myReturn << endl;

	CSC_BENCHMARK_START_ORD( test2, 1 );
	myReturn = CSC_BENCHMARK_END_ORD( test2, 1, false );
	cout << "Function returns: " << myReturn << endl;
	
	CSC_BENCHMARK_START_ORD( test2, 2 );
	myReturn = CSC_BENCHMARK_END_ORD( test2, 2, true );
	cout << "Function returns: " << myReturn << endl;
	
	CSC_BENCHMARK_START( test2, "TRACER_TEST", "START_1" );
	myReturn = CSC_BENCHMARK_END( test2, "TRACER_TEST", "END_1", true );
	cout << "Function returns: " << myReturn << endl;

	CSC_BENCHMARK_START( test2, "TRACER_TEST", "START_2" );
	myReturn = CSC_BENCHMARK_END( test2, "TRACER_TEST", "END_2", false );
	cout << "Function returns: " << myReturn << endl;
	
	CSC_BENCHMARK_START( test2, "TRACER_TEST", "START_3" );
	myReturn = CSC_BENCHMARK_END( test2, "TRACER_TEST", "END_3", true );
	cout << "Function returns: " << myReturn << endl;
	
	return( 0 );
#endif
#if 0
	//
	// EXPERIMENT
	//
	streambuf *save_sbuf_cout;
	//streambuf *save_sbuf_fout;
	streambuf *save_sbuf_sout;
	streambuf *save_sbuf_sin;

	//ofstream fout;
	ostringstream sout;
	istringstream sin;
	string w;

	//fout.open( "test.txt" );
	//assert( fout );

	save_sbuf_cout = cout.rdbuf();
	assert( save_sbuf_cout );

	//save_sbuf_fout = fout.rdbuf();
	//assert( save_sbuf_fout );

	save_sbuf_sout = sout.rdbuf();
	assert( save_sbuf_sout );

	save_sbuf_sin = sin.rdbuf();
	assert( save_sbuf_sin );

	//sin.istream::rdbuf( save_sbuf_cout );
	cout.rdbuf( save_sbuf_sout );
	cout << "Reading into sout" << endl;
	cout.rdbuf( save_sbuf_cout );
	cout << "cout normal" << endl;
	cout << sout.str();
	w = sout.str();
	cout << w;
	//cout << "Reading into sin" << endl;
	
	//while( sin >> w )
	//{
		//cout << w << "\n";
	//}

	//-------- A -------
	//cout << "A to cout" << endl;
	//fout << "A to fout" << endl;
	//sout << "A to sout" << endl;

	//------- B ----------
	//cout.rdbuf( save_sbuf_sout );

	//cout << "B to cout" << endl;
	//fout << "B to fout" << endl;
	//sout << "B to sout" << endl;

	//cout.rdbuf( save_sbuf_cout );

	//-------- C ---------
	//cout << "C to cout" << endl;
	//fout << "C to fout" << endl;
	//sout << "C to sout" << endl;
	
	//------- D ----------
	//sout.ostream::rdbuf( save_sbuf_cout );

	//cout << "D to cout" << endl;
	//fout << "D to fout" << endl;
	//sout << "D to sout" << endl;

	//sout.ostream::rdbuf( save_sbuf_sout );

	//-------- E ------------
	//cout << "E to cout" << endl;
	//fout << "E to fout" << endl;		
	//sout << "E to sout" << endl;

	//fout.close();
	//assert( fout );

	return( 0 );
#endif
}
