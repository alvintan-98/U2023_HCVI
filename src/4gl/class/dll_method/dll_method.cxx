////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      dll_method.cxx
// Created:     Jul 23, 1997
//
// Description: The dynamic-linked method interface.
//
// History:     Date           Comments
//              --------  ---  -------------------------------------------------
//              07/23/97  rst  Initial implementation by rajanee
//              08/31/98  rst  Take chk_enVision_dll() out.
//              12/23/98  rst  Remove all the EV_WARNING and using
//                             tr_error_handler instead -- easier to modify the
//                             content of the error.
//              02/08/98  rst  When doing a close on CUSTOMER_TM evso, don't
//                             do.  Also, give a warning if the .evso is
//                             different from the one in shared memory.
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************


#include <unistd.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <GhostExec.hxx>

#include <TestProg.hxx>
#include <RunTimeData.hxx>


#include <dll_method.hxx>
#include <DLL_Installation.hxx>
#include <Profiler/Region_Timer.hxx>

 // 144566 MEM 09-17-2012
#include <X11/Xlib.h>
extern Display* DisplayP;

using namespace std;

// CONSTANT DECLARATION ********************************************************

const int   MAX_STR     = PATH_MAX;

//this global env var is used only for local debug purpose, no need to worry about in evtc multi-thread environment
//yux 10/20/2003
static boolean DLL_WAITING = (getenv( "DLL_WAITING" ) != NULL);

// GLOBAL VARIABLE DECLARATION *************************************************

#if PHASE_EXEC_LIB
extern EVR_RuntimeData  ev_RunTime;
#endif // PHASE_EXEC_LIB

// Defined in $ms/4gl/base/shmptr/Shmptr.cxx because of Virtual Memoery.  I want
// all of them to be in a single file, for easier to patch.
int to_locally_installed_dll_method( void );

// DYNAMIC LINK STUFF **********************************************************
bool allInstalledMethods( const char* the_file, ev_type the_type )
{
   const EVSODescription* dscp = EV_CURTP->dll_description( the_file );
   if( dscp == NULL ) return false;

   int total = dscp->total_methods();
   if( total <= 0 ) return false;

   for( int idx = 0; idx < total; idx++ )
   {
      SharedMemory::lock shmLock;
      const char* name = dscp->get_method_name( idx );
      const BaseSymbol* symbol  = TR_FindSymbol( name );
      if( !symbol || ( symbol->GetType() != the_type )) return false;
   }
   return true;
}

//------------------------------------------------------------------------------
static void processing_dll_method_helper( const char* the_name,
                                          const char* the_file,
                                          short       the_type,
                                          short       the_no_prompt,
                                          short       the_noResync )
{
#if PHASE_EXEC_LIB
   TR_DEBUG1( DYNAMIC_LINK_MID, BIT_4, FALSE, "processing_dll_method_Ev_exec\n -- "
              "checking for running mode: %d", EV_CURTP->GetRunMode() );
   if( EV_CURTP->GetRunMode() != EV_TP_LOAD )
   {
      EVO_FlowNode* flownode = ev_RunTime.GetEVOFlowNode();
      if( flownode )
      {
         const evm_BaseMethod* method
            = ( flownode->GetTestMethodPtr()).GetMethodPtr();
         if( method )
         {
            const char* name = method->GetName();
            if( name && ( strcmp( name, the_name ) == 0 ))
            {
               tr_error_handler( ERR_CONTINUE, DYNAMIC_LINK_MID, ERR_TR,
                                 "DLL_PROCESSING_MIDDLE_OF_TEST", 0, __FILE__,
                                 __LINE__, the_name, EV_NS( the_file ));
               return;
            }
         } // if method
      } // if flownode
   } // if run mode is TEST

#endif // PHASE_EXEC_LIB

   TR_DEBUG3( DYNAMIC_LINK_MID, BIT_4, FALSE, "processing_dll_method_Ev_exec\n -- "
              "%s dynamic link mid %s in %s",
              DLL_Installation::LINK_TYPE_STR(( DLL_Installation::link_type )the_type ),
              the_name, the_file );

   int success = processing_dll_method( the_name, the_file, the_type,
                                        the_no_prompt, 
                                        the_noResync );

#if defined(PHASE_EXEC_LIB)
   // packing message for foreman so foreman can link/unlink the method
   if( (( DLL_Installation::link_type )the_type == DLL_Installation::UNLINK ) ||
       allInstalledMethods( the_file, EV_MID_EXT_INTF ))
      packing_msg_for_foreman( the_name, the_file, the_type, the_no_prompt, 0 );
#endif
} // processing_dll_method_helper */

//------------------------------------------------------------------------------
// PURPOSE: To communicate with Ev_exec for linking dynamic link mid.
// RECEIVE: the_mid_name - the name of the mid to be linked.
//          the_filename - the name of the file to be opened.
//          the_wait     - positive integer indicates that EV_TOOLS must
//                         released the shared memory.
//          the_type     - type of the mid to be executed.
extern int ev_i_am_ghost;
static bool link_dll_method( const char*                 the_mid_name,
			     const char*                 the_filename,
			     int                         the_wait,
			     DLL_Installation::link_type the_type )
{
   Region_Timer rt( "link_dll_method", __FILE__, __LINE__, 0 );

   if( to_locally_installed_dll_method() || ev_i_am_ghost )
      processing_dll_method_helper( the_mid_name, the_filename, (short)the_type,
                                    0, 0 );
   else
   {
      SharedMemory::lock shmLock;
      EV_CURTP->installing_evso( 1 );
      ObjectArray<sm_chrptr>* obj = new(BASE_SHMINFO) ObjectArray<sm_chrptr>;
      obj->PreSize( 2 );
      (*obj)[0].strcpy( the_mid_name, BASE_SHMINFO );
      (*obj)[1].strcpy( the_filename, BASE_SHMINFO );
      EV_Command( EXEC_DLL_METHOD, obj, (short)the_type, 0, 0, 0 );
   }

   SharedMemory::reverse_lock reverseShmMutex;
   bool ret = true;
   if( the_wait > 0 ) {           // wait for Ev_exec to finish the open
      int cnt = 36000; // to wait up to 180s
      while (--cnt >= 0 && EV_CURTP->status_installing_evso() > 0) {
         if( DLL_WAITING )
            cerr << "Waiting for Ev_exec to "
                 << DLL_Installation::LINK_TYPE_STR( the_type ) << " "
                 << the_mid_name << " from " << the_filename << endl;
         usleep(5000); // sleep so the Ev_exec can finish open dll
                       // change 2s to 5ms to reduce wait time
      }
      if (cnt < 0)
         ret = false;
   }

   return ret;
} // link_dll_method */

//------------------------------------------------------------------------------
// PURPOSE: To communicate with Ev_exec for linking dynamic link mid.
// RECEIVE: the_filename - the name of the file to be opened.
//          the_wait     - positive integer indicates that EV_TOOLS must
//                         released the shared memory.
// NOTES  : This function is being called from the ObjectProcessor.  Just an
//          indication of opening a file.
void link_dll_method( const char* the_filename, int the_wait )
{
   link_dll_method( DLL_Installation::FR_OBJ_MGR(), the_filename, the_wait,
                    DLL_Installation::LINK );
} // link_dll_method */

//------------------------------------------------------------------------------
// PURPOSE: To communicate with Ev_exec for linking dynamic link mid.
// RECEIVE: the_mid_name - the name of the mid to be linked.
//          the_filename - the name of the file to be opened.
bool link_dll_method(const char* the_mid_name, const char* the_filename)
{
   return link_dll_method(the_mid_name, the_filename, 1, DLL_Installation::LINK);
} // link_dll_method */

//------------------------------------------------------------------------------
// PURPOSE: close without prompting the user
// RECEIVE: the_mid_name - the name of the mid to be unlinked.
//          the_filename - the name of the file, the mid is in.
int close_dll_method( const char* the_mid_name, const char* the_filename,
                      bool the_noResync )
{
   Region_Timer rt( "close_dll_method", __FILE__, __LINE__, 0 );
#if defined(PHASE_EXEC_LIB)
   extern bool LtxUnitTestProgram;
   if( to_locally_installed_dll_method() ||  LtxUnitTestProgram)
      processing_dll_method_helper( the_mid_name, the_filename,
                                    (short)DLL_Installation::UNLINK, 1,
                                    (short)the_noResync );
   else
   {
#endif
   if( strstr( the_filename, Source_Selection::CUSTOMER_TM ) ||
       strstr( the_filename, Source_Selection::COMMON_TM )) return 0;

   {
      SharedMemory::lock shmLock;
      EV_CURTP->installing_evso( 1 );

      ObjectArray<sm_chrptr>* obj = new(BASE_SHMINFO) ObjectArray<sm_chrptr>;
      obj->PreSize( 2 );
      (*obj)[0].strcpy( the_mid_name, BASE_SHMINFO );
      (*obj)[1].strcpy( the_filename, BASE_SHMINFO );

      EV_Command( EXEC_DLL_METHOD, obj,
                  ( short )DLL_Installation::UNLINK, 1, the_noResync, 0 );
   }
#if defined(PHASE_EXEC_LIB)
   } // not to_locally_installed_dll_method()
#endif

   SharedMemory::reverse_lock reverseShmMutex;
   int cnt = 12000; // to wait up to 60s
   while (--cnt >= 0 && EV_CURTP->status_installing_evso() > 0) {
      if( DLL_WAITING )
         cerr << "Waiting for Ev_exec to finishing unlinking "
              << the_filename << endl;
      usleep(5000); // sleep so the Ev_exec can finish close dll
                    // change 2s to 5ms to reduce wait time
   } // if want to wait

   return ((cnt < 0 || EV_CURTP->status_installing_evso() != 0) ? 0 : 1);
} // close_dll_method */

//------------------------------------------------------------------------------
// PURPOSE: close without prompting the user
// RECEIVE: the_filename - the name of the file, the mid is in.
int close_dll_method( const char* the_filename, bool the_noResync )
{
   return close_dll_method( DLL_Installation::CLOSE_DLL_FILE(), the_filename,
                            the_noResync );
} // close_dll_method */



//------------------------------------------------------------------------------
// PURPOSE: To either link or unlink the mid.
// RECEIVE: the_mid_name  - the name of the mid to be linked/unlinked
//          the_filename  - the name of the file to be opened/closed
//          the_type      - integer indicating the type of linking
//          the_no_prompt - integer indicating whether to prompt the user for an
//                          answer or not.  1 indicating do not prompt.
int processing_dll_method( const char* the_mid_name, const char* the_filename,
                           short       the_type,     short       the_no_prompt,
                           short       the_noResync )
{
   if(( the_mid_name == 0 ) || ( the_mid_name[0] == 0 )) return 0;

   int result = 0;

   if( DLL_WAITING )
      cerr << endl << DLL_Installation::LINK_TYPE_STR( the_type ) << " "
           << the_mid_name << " from " << the_filename << endl
           << "  with " << ( the_no_prompt ? "no " : "" ) << "prompt "
           << "  and " << ( the_noResync ? "no " : "" ) << "resync to mid "
           << 
        		"" << endl;

#if defined(PHASE_EXEC_LIB)
   DLL_Installation dll( the_mid_name, the_filename, 
           ( DLL_Installation::link_type )the_type,
           the_no_prompt );
   result = dll.success_install();

   if( TR_DEBUG0( DYNAMIC_LINK_MID, BIT_5, FALSE, "processing_dll_method" ))
      print_mid_table();

#endif // PHASE_EXEC_LIB

   EV_CURTP->updating_installed_method();

   // 144566 MEM 09-17-2012 - because of the flood of events, we need to make sure that 
   // the output buffer is really flushed. Otherwise, the ENDCOMPILE from the AppLibBuilder appears 
   // out of order in the tool's queues. 
   if(DisplayP)
   {
     XSync(DisplayP, false);
   }
   EV_CURTP->installing_evso(( result > 0 ) ? 0 : -1 );

   if( DLL_WAITING )
      cerr << "  --- Successful? " << BooleanName( result ) << endl;

   return result;
} // processing_dll_method */


//------------------------------------------------------------------------------
// PURPOSE: To process the message structure received from ev_action loop.  That
//          is to do linking and unlinking of the mid.
// RECEIVE: the_msg - contains the name of the mid, the filename where the mid
//                    is in, and an integer indicating "linking" or
//                    "unlinking".  The the_msg.param1 indicates whether to link
//                    or unlink the mid.  If the_msg.param1 is positive, this is
//                    for unlinking of the mid.
void processing_dll_method_Ev_exec( msgstruct& the_msg )
{
   if( !EV_CURTP->isDefaultDllLoaded() ) EV_CURTP->loadedDefaultDll();

   ObjectArray<sm_chrptr>* temp = (ObjectArray<sm_chrptr>*)the_msg.data.dref();;

   TR_DEBUG1( DYNAMIC_LINK_MID, BIT_4, FALSE, "processing_dll_method_Ev_exec: %d",
              ( temp->LargestIndex() + 1 ) / 2 );
//    if( temp->LargestIndex() < 0 )
//    {
//       tr_error_handler( ERR_CONTINUE, DYNAMIC_LINK_MID, ERR_TR,
//                         "DLL_PROCESSING_NO_MESSAGE", 0, __FILE__, __LINE__ );
//       delete temp;
//       return;
//    } // if no name

   for( int ii = 0; ii <= temp->LargestIndex(); ii += 2 )
   {
      const char* mid_name = temp->GetData( ii + 0 ).GetStringSafe();
      const char* filename = temp->GetData( ii + 1 ).GetStringSafe();

      TR_DEBUG2( DYNAMIC_LINK_MID, BIT_4, FALSE, "processing_dll_method_Ev_exec: "
		 " Name(%s)  File(%s)", mid_name, filename );

      processing_dll_method_helper( mid_name, filename, the_msg.param1,
				    the_msg.param2, the_msg.param3 );
   }
   delete temp;
} // processing_dll_method_Ev_exec */
//------------------------------------------------------------------------------

void print_mid_table( void )
{
#if PHASE_EXEC_LIB
   cout << endl << setw(  3 ) << " I " << ": ";
   cout << setw( 10 ) << " MID ADDR " << "  "
        << setw( 10 ) << "NAME ADDR " << "  "
        << setw( 10 ) << " EVO ADDR " << "  "
        << setw( 10 ) << "MID FR EVO" << "  "
        << setw( 10 ) << "  HANDLE  " << "  ";
   cout << setw( 25 ) << "        BUILD ID         " << "  "
        << setw( 20 ) << "EVM_MID Compile Date" << "  "
        << setw( 20 ) << "EVO_MID Method Date" << ' '
        << setw( 30 ) << "EVM NAME" << ' ' << setw( 4 ) << "TYPE" << ' ';
   cout.setf( ios::left );
   cout << setw( 30 ) << "EVO NAME" << " EVM_MID PATH" << endl;
   cout.unsetf( ios::left );

   int i = 0;
   for( i = 0; i < evm_FundementalMid::total_mids(); i++ )
   {
      evm_FundementalMid* mid_ptr = evm_FundementalMid::GetMid( i );
      cout << setw( 3 ) << i << ": ";
      if( mid_ptr )
      {
         EVO_BaseMid* evo_mid = (( evm_BaseMidData* )mid_ptr )->get_SMMidPtr();
         const char* mid_path = (( evm_BaseMidData* )mid_ptr )->get_dll_path();
         const char* buildid  = mid_ptr->GetBuildInfo();
         const char* evo_name = ( evo_mid ? evo_mid->GetName() : "" );
         const char* evo_date = ( evo_mid ? evo_mid->GetMethodDate() : "" );
	 // 32_to_64_porting
         cout << setw( 2 + (sizeof(evm_FundementalMid*) << 1) ) << mid_ptr
              << "  " << setw( 2 + (sizeof(char*) << 1) ) << mid_ptr->GetName()
              << "  " << setw( 2 + (sizeof(EVO_BaseMid*) << 1) ) << evo_mid
              << "  0x" << setw( sizeof(intptr_t) << 1 ) << reinterpret_cast<intptr_t>( evo_mid ? evo_mid->GetMidPtr() : 0 )
              << "  " << setw( 2 + (sizeof(void*) << 1) ) << (( evm_BaseMidData* )mid_ptr )->get_dll_handle();
         cout << "  " << setw( 25 ) << EV_NS( buildid ) << "  "
              << setw( 20 ) << mid_ptr->CompileDate() << "  "
              << setw( 20 ) << EV_NS( evo_date ) << ' '
              << setw( 30 ) << mid_ptr->GetName() << ' '
              << dec << setw( 4 ) << mid_ptr->GetType() << ' ';
         cout.setf( ios::left );
         cout << setw( 30 ) << EV_NS( evo_name ) << ' '
              << (( mid_path && ( mid_path[0] != 0 )) ? mid_path : "(null)" );
         cout.unsetf( ios::left );
      }
      else
         cout << "No mid";
      cout << endl;
   } // for

   cout << "------------------------------------------------------------" << endl << endl;

   ev_type type = EV_MID_TEST_METHOD;
   int num_of_objs = TR_GetNumOfNames( type );
   if( num_of_objs <= 0 ) return;

   BaseSymbol** mid_list = new BaseSymbol*[ num_of_objs ];
   EV_ASSERT0( mid_list, "Unable to create a list of base symbol object" );
   int result_getting = EV_GetObjectPtrList( mid_list, num_of_objs, type );

   cout << setw(  3 ) << " I " << ": " << setw( 10 ) << " EVO ADDR " << "  "
        << setw( 10 ) << "MID FR EVO" << setw( 20 ) << "EVO NAME" << ' '
        << setw( 25 ) << "SOURCE FILE" << " EVO PATH"
        << endl;
   for( i = 0; i < result_getting; i++ )
   {
      EVO_BaseMid* evo_mid = ( EVO_BaseMid* )mid_list[i];
      const char* evo_name = ( evo_mid ? evo_mid->GetName() : "(null)" );
      const char* evo_file = ( evo_mid ? evo_mid->GetSourceFile() : "(null)" );
      const char* evo_path = ( evo_mid ? evo_mid->get_dll_path() : "(null)" );
      cout << setw( 3 ) << i << ": ";
      cout << setw( 2 + (sizeof(EVO_BaseMid*) << 1) ) << evo_mid
           << "  0x" << setw( sizeof(intptr_t) << 1 ) << reinterpret_cast<intptr_t>( evo_mid ? evo_mid->GetMidPtr() : 0 );	// 32_to_64_porting

      cout << dec << setw( 20 ) << EV_NS( evo_name ) << ' '
           << setw( 25 ) << EV_NS( evo_file ) << ' ' << EV_NS( evo_path );
      cout << endl;
   } // for i
#endif // PHASE_EXEC_LIB
} // print_mid_table */
