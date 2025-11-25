////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      UnitTestInfo.cxx
// Created:     Jul 16, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              07/16/07       Initial implementation by juliet
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <dlfcn.h>


// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <TestProg.hxx>
#include <Device.hxx>
#include <UTLErrorHandlerSA.hxx>
// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************
typedef int (*HutFuncPtr)();
class UTSOHandleInfo
{
   public:
      UTSOHandleInfo( void* the_handle );
      ~UTSOHandleInfo();
      HutFuncPtr getFuncPtr() const { return my_fptr; }
      void*      getHandle()  const { return my_handle; }
      void       setHandle( void* the_handle );

   private:
      void*      my_handle;
      HutFuncPtr my_fptr;
};

static PointerKeeper<UTSOHandleInfo> UTLibList( "UnitTestLibrary", 10 );

// CLASS IMPLEMENTATION ********************************************************
UnitTestInfo::UnitTestInfo( const char* the_utso_fullname )
   : BaseSharedObject(),
     my_files(),
     my_reload( BASE_SHARED_SHMINFO )
{
   if( the_utso_fullname && the_utso_fullname[0] )
      addRreload( the_utso_fullname );
}

//------------------------------------------------------------------------------
UnitTestInfo::UnitTestInfo( const char* the_utso_fullname[] )
   : BaseSharedObject(),
     my_files(),
     my_reload( BASE_SHARED_SHMINFO )
{
   for( int ii = 0;
        the_utso_fullname[ii] && the_utso_fullname[ii][0];
        ++ii )
      addRreload( the_utso_fullname[ii] );
}

//------------------------------------------------------------------------------
UnitTestInfo::~UnitTestInfo()
{
   my_files.Zap();
   my_reload.Memory_Destroy();
}

//------------------------------------------------------------------------------
void UnitTestInfo::addUtso( const char* the_fullname )
{
   if( !the_fullname || !the_fullname[0] ) return;
   addRreload( the_fullname );
}

//------------------------------------------------------------------------------
void UnitTestInfo::addRreload( const char* the_fullname )
{
   int index = my_files.FindName( the_fullname );
   if( index < 0 )
      my_files.AddName( the_fullname, BASE_SHARED_SHMINFO );
   else
      my_reload[index] = true;
}

//==============================================================================
UTSOHandleInfo::UTSOHandleInfo( void* the_handle )
   : my_handle( the_handle ),
     my_fptr( NULL )
{
   if( the_handle )
      my_fptr = ( int(*)() )dlsym( the_handle, "RunHardwareUT" );
}

//------------------------------------------------------------------------------
UTSOHandleInfo::~UTSOHandleInfo()
{
   my_handle = 0;
   my_fptr = 0;
}

//------------------------------------------------------------------------------
void UTSOHandleInfo::setHandle( void* the_handle )
{
   my_handle = the_handle;
   if( the_handle )
      my_fptr = ( int(*)() )dlsym( the_handle, "RunHardwareUT" );
}

//==============================================================================
bool UnitTestInfo::runUnitTest( BaseSymbol* the_symbol )
{
   if( shouldRunUnitTest( the_symbol ) == false )
      return false;

   int num = my_files.NumNames();
   for( int ii = 0; ii < num; ++ii )
   {
      const char* file = my_files.GetName( ii );
      if( file && file[0] )
      {
         if( UTLibList[ii] == NULL )
         {
            UTLibList.add_pointer_address( new UTSOHandleInfo( dlopen( file,
                                                                       RTLD_NOW )));
         }
         else if( my_reload[ii] )
         {
            if( UTLibList[ii]->getHandle() )
               dlclose( UTLibList[ii]->getHandle() );
            UTLibList.get_pointer_address( ii )->setHandle( dlopen( file,
                                                                    RTLD_NOW ));
            my_reload[ii] = false;
         }
         if( UTLibList[ii]->getHandle() == 0 ) // can't dlopen
         {
            EV_String err( "Installing Unit Test Library:\n\nFile: " );
            err += file;
            err += ( "\n\n  Unable to open the dynamic-linked library file "
                     "because\n" );
            err += dlerror();

            tr_error_handler( ERR_CONTINUE, DYNAMIC_LINK_MID, ERR_TR,
                              "ERROR_1_STR", 0, __FILE__, __LINE__,
                              err.getSafeString() );
         }

         // need to do this here because only the following codes are hardware
         // unit test.  If we do it once outside this loop, the output to the
         // error log file from envision won't be the normal time stamp mode.
         // It can be in learn mode of the unit test.  We do not want that.
         extern bool LtxUnitTestProgram;
         LtxUnitTestProgram = true;
         UTL_InstallErrorHandler( UnitTestProgramErrorHandler );

         // doing this so that the error log file is of the same name as the
         // utso filename with the .err as an extension.
         UTL_SetErrorLogFile( file );

         HutFuncPtr fptr = UTLibList[ii]->getFuncPtr();
         if (fptr) {
            (*fptr)();

            if (UnitTestProgramUnexpectedErrors() > 0)
               std::cout << "Error: Mismatched errors reported." << std::endl
                         << "FAILURE: 1 out of 1 tests failed." << std::endl;
         }

         // reset everything back to normal envision error handler
         LtxUnitTestProgram = false;
         UTL_UninstallErrorHandler();
         UTL_ResetErrorLogFile();

#if defined(JULIET)
         static int count = -1;
         ++count;
         if( count == 1 )
            tr_error_handler( ERR_EVERROR, BASE_SHARED_OBJECT, ERR_TR, "ERROR_1_STR", 0, __FILE__,
                              __LINE__, "err_everror 1" );
         else if( count == 2 )
            tr_error_handler( ERR_CONTINUE, BASE_SHARED_OBJECT, ERR_TR, "ERROR_1_STR", 0, __FILE__,
                              __LINE__, "err_continue 2" );
         else if( count == 3 )
            tr_error_handler( ERR_SEVERE, BASE_SHARED_OBJECT, ERR_TR, "ERROR_1_STR", 0, __FILE__,
                              __LINE__, "err_severe 3" );
         else if( count == 4 )
            tr_error_handler( ERR_YES_NO, BASE_SHARED_OBJECT, ERR_TR, "ERROR_1_STR", 0, __FILE__,
                              __LINE__, "err_yes_no 4" );
         else if( count == 5 )
            tr_error_handler( ERR_FATAL, BASE_SHARED_OBJECT, ERR_TR, "ERROR_1_STR", 0, __FILE__,
                              __LINE__, "err_fatal 5" );
         else if( count == 6 )
            tr_error_handler( ERR_ADVISORY, BASE_SHARED_OBJECT, ERR_TR, "ERROR_1_STR", 0, __FILE__,
                              __LINE__, "err_advisory 5" );
#endif
      }
   }
   return true;
}

//------------------------------------------------------------------------------
void UnitTestInfo::closeAllLibs()
{
   for( int ii = UTLibList.get_last(); ii >= 0; --ii )
      if( UTLibList[ii] )
      {
         if( UTLibList[ii]->getHandle() )
            dlclose( UTLibList[ii]->getHandle() );
         UTLibList.remove_pointer_address( ii );
      }
}

//------------------------------------------------------------------------------
bool UnitTestInfo::shouldRunUnitTest( BaseSymbol* the_symbol ) const
{
   // no utso loaded
   if( my_files.NumNames() <= 0 ) return false;

   // this is not an execution of active flow
   BaseSymbol* flow = EV_CURTP->GetActiveNewFlow();
   if( !the_symbol || !flow || ( flow != the_symbol )) return false;

   // the active adapterboard's SyncToConfig is not true.
   Loadboard* lb = (Loadboard*)EV_CURTP->GetActiveLoadboard();
   if(( lb && !lb->IsSyncToConfig() ) && ( !EV_CURTP->IsDiagProg() )) return false;

   return true;
}

bool UnitTestInfo::containsUtso() const
{
    return (my_files.NumNames() > 0);
}
