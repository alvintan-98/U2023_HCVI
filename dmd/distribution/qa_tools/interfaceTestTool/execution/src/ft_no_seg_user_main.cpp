#include <unistd.h>
#include "CscDmd.h"
#include "IT_ProgramInterface.h"

using namespace std;

int
user_main()
{
	//cout << "\n*** Sleeping now ***" << endl;
	//sleep( 60 );
	//cout << "Finished sleep" << endl;

	IT_ProfileReaderInterface 	pri;
	IT_ExecutionTableInterface 	eti;
	IT_StateTableInterface 		sti;
	IT_LogInterface 		li( &sti );
	IT_ProgramInterface 		program( &pri, &eti, &li, &sti );

	string myString( "FT_Indy.prf" );
	program.Start( myString );

	return( 0 );
}
