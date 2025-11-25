#include "VMemory.hxx"

using namespace std;

int to_locally_installed_dll_method( void )
{
#if defined(PHASE_EXEC_LIB)
   if( using_VMemory() ) return 1;
#endif

   int is_syntax_checked( void );
   return is_syntax_checked();
}

void displayUsingVMemory( void )
{
   static int VMemoryDisplay = 0;
   if( VMemoryDisplay || !using_VMemory() ) return;

   cout << "________________________________________________________________________________"
	<< endl << endl
	<< "                              Using Virtual Memory" << endl << endl;
   
   void displayENVDebugLibraryRevision( void );
   displayENVDebugLibraryRevision();

   VMemoryDisplay = 1;

   cout << "________________________________________________________________________________"
	<< endl << endl;
}
