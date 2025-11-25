// ****************************** Unison ***************************************
// ErrBifs.cpp
// Unit test code for error bifs
// ****************************** Unison ***************************************
// The following 4 legacy files are in here for testing only.
#include <Device.hxx>
#include <NewFlow.hxx>
#include <contextStack.hxx>

#include <BaseObjSupport.h>
#include <Unison.h>		// global definitions
#include <unit_test/LtxSutMacros.h>

// *****************************************************************************
#include <sys/time.h>

namespace
{

// *****************************************************************************

int errorCount = 0;

void ErrBifsProgramErrorHandler()
{
   //IMPORT_UT_CONTEXT();
   ++errorCount;
}

void ErrBifsProgramErrorHandler2()
{
   IMPORT_UT_CONTEXT();
   ++errorCount;
}

TEST( ErrorHandlingBifs )
{
   UTL_ErrorLog* log = UTL_ErrorLog::instance();
   CHECK( log );

   // error should be printed out with "In ErrBifsProgramErrorHandler" before
   // the error.  This means it executes the handler before processing the
   // error.
   ERR.InstallErrorHandler( ErrBifsProgramErrorHandler );

   ERR.ReportError( ERR_GENERIC_WARNING, "Testing Fault Handling Bifs 1",
                    IntS( 12 ), SITE_1, UTL_VOID );
   CHECK_EQUAL( 0, log->GetErrorNum() ); // all errors are process immediately
                                         // when it's a unit test.

   ERR.ReportError( ERR_GENERIC_WARNING, "Testing Fault Handling Bifs 2",
                    FloatM( 13 ), SITE_2, UTL_VOID );
   CHECK_EQUAL( 0, log->GetErrorNum() ); // all errors are process immediately
                                         // when it's a unit test.

   ERR.InstallErrorHandler( ErrBifsProgramErrorHandler2 );
   ERR.ReportError( ERR_GENERIC_WARNING, "Testing Fault Handling Bifs 2",
                    FloatM( 14 ), SITE_2, UTL_VOID );
   CHECK_EQUAL( 0, log->GetErrorNum() ); // all errors are process immediately
                                         // when it's a unit test.

   // there should be no print out of the execution of the handler.
   ERR.UninstallErrorHandler();
   ERR.ReportError( ERR_GENERIC_WARNING, "Testing Fault Handling Bifs 3",
                    FloatM( 13 ), SITE_3, UTL_VOID );
   CHECK_EQUAL( 0, log->GetErrorNum() ); // all errors are process immediately
                                         // when it's a unit test.
   CHECK_EQUAL(4,errorCount);
}

struct ERR_BIFS_ERROR_INFO
{
      ERR_CODE code;
      StringS  msg;
      BasicVar val;
      SITE     site;
      PinML    pins;
};

ERR_BIFS_ERROR_INFO errors[] =
{
   { ERR_GENERIC_WARNING, "Testing Fault Handling Bifs Iterator 0", IntS( 0 ), SITE_1, UTL_VOID },
   { ERR_GENERIC_WARNING, "Testing Fault Handling Bifs Iterator 1", IntS( 1 ), SITE_1, UTL_VOID },
   { ERR_GENERIC_WARNING, "Testing Fault Handling Bifs Iterator 2", IntS( 2 ), SITE_2, UTL_VOID },
   { ERR_GENERIC_WARNING, "Testing Fault Handling Bifs Iterator 3", IntS( 3 ), SITE_3, UTL_VOID },
   { ERR_GENERIC_WARNING, "Testing Fault Handling Bifs Iterator 4", IntS( 4 ), SITE_4, UTL_VOID },
   { ERR_GENERIC_WARNING, "Testing Fault Handling Bifs Iterator 5", IntS( 5 ), SITE_1, UTL_VOID },
   { ERR_GENERIC_WARNING, "Testing Fault Handling Bifs Iterator 6", IntS( 6 ), SITE_2, UTL_VOID }
};

TEST( ErrorLogIteratorBifs )
{
   // This test does context testing that requires errors not be processed
   // Incrementing the recursive count to 1 will cause this.
   // The count is reset and errors are checked & cleared at the end
   UTL_ErrorLog* log = UTL_ErrorLog::instance();
   CHECK( log );
   UTL_ErrorRecursion recursion(log);

   // I need to immitate how a context stack might be, here's the attempt.
   Loadboard*   lb1 = new(BASE_SHMINFO) Loadboard( "MyAdaptorBoard1" );
   EVO_Flow*    mf1 = new(BASE_SHMINFO) EVO_Flow( "MyMainflow1" );
   EVO_SubFlow* sf1 = new(BASE_SHMINFO) EVO_SubFlow( "MySubflow1" );
   int num = 3;
   int ii  = 0;
   {
      StackContext sc1( lb1 );
      num = 3;
      for( ; ii < num; ++ii ) // error 0 - 2
         ERR.ReportError( errors[ii].code, errors[ii].msg, errors[ii].val,
                          errors[ii].site, errors[ii].pins );

      {
         StackContext sc2( mf1 );
         num = 4;
         for( ; ii < num; ++ii ) // error 3
            ERR.ReportError( errors[ii].code, errors[ii].msg, errors[ii].val,
                             errors[ii].site, errors[ii].pins );

         StackContext sc3( sf1 );
         num = 6;
         for( ; ii < num; ++ii ) // error 4 - 5
            ERR.ReportError( errors[ii].code, errors[ii].msg, errors[ii].val,
                             errors[ii].site, errors[ii].pins );
      }
   }
   {
      StackContext sc3( sf1 );
      num = 7;
      for( ; ii < num; ++ii ) // error 6
         ERR.ReportError( errors[ii].code, errors[ii].msg, errors[ii].val,
                          errors[ii].site, errors[ii].pins );
   }

   ErrLogIter iter_sc1;
   // Testing getting various context
   {
      StackContext sc1( mf1 );
      ii = 3;
      for( iter_sc1.Start(); !iter_sc1.End(); ++iter_sc1, ++ii )
         CHECK_EQUAL( errors[ii].msg, iter_sc1.GetMessage() );
      CHECK_EQUAL( 6, ii );
   }
   {
      StackContext sc1( lb1 );
      ii = 0;
      for( iter_sc1.Start(); !iter_sc1.End(); ++iter_sc1, ++ii )
         CHECK_EQUAL( errors[ii].msg, iter_sc1.GetMessage() );
      CHECK_EQUAL( 6, ii );
   }
   {
      StackContext sc1( sf1 );
      ii = 4;
      for( iter_sc1.Start(); !iter_sc1.End(); ++iter_sc1, ++ii )
         CHECK_EQUAL( errors[ii].msg, iter_sc1.GetMessage() );
      CHECK_EQUAL( 7, ii );
   }
   {
      StackContext sc1( lb1 );
      StackContext sc2( mf1 );
      StackContext sc3( sf1 );
      ii = 4;
      for( iter_sc1.Start(); !iter_sc1.End(); ++iter_sc1, ++ii )
         CHECK_EQUAL( errors[ii].msg, iter_sc1.GetMessage() );
      CHECK_EQUAL( 6, ii );
   }

   {  // Checking Delete and InsertError
      StackContext sc1( sf1 );

      // Delete the fifth error
      iter_sc1.Start();
      ++iter_sc1;
      iter_sc1.Delete();
      ii = 4;
      for( iter_sc1.Start(); !iter_sc1.End(); ++iter_sc1, ++ii )
      {
         CHECK_EQUAL( errors[ii].msg, iter_sc1.GetMessage() );
         if( ii == 4 ) ++ii;
      }
      CHECK_EQUAL( 7, ii );

      // Put back what's we delete earlier
      iter_sc1.Start();
      iter_sc1++;
      ii = 5;
      iter_sc1.InsertError( errors[ii].code, errors[ii].msg, errors[ii].val,
                            errors[ii].site, errors[ii].pins );
      ii = 4;
      for( iter_sc1.Start(); !iter_sc1.End(); ++iter_sc1, ++ii )
         CHECK_EQUAL( errors[ii].msg, iter_sc1.GetMessage() );
      CHECK_EQUAL( 7, ii );

      // Check iter_sc1++ operator
      iter_sc1.Start();
      iter_sc1++;
      iter_sc1++;
      CHECK_EQUAL( errors[6].msg, iter_sc1.GetMessage() );
      // Check --iter_sc1 operator
      --iter_sc1;
      CHECK_EQUAL( errors[5].msg, iter_sc1.GetMessage() );
      // Check iter_sc1-- operator
      iter_sc1--;
      CHECK_EQUAL( errors[4].msg, iter_sc1.GetMessage() );

      // delete the last error
      iter_sc1.Start();
      ++iter_sc1;
      ++iter_sc1;
      iter_sc1.Delete();
      ii = 4;
      for( iter_sc1.Start(); !iter_sc1.End(); ++iter_sc1, ++ii )
         CHECK_EQUAL( errors[ii].msg, iter_sc1.GetMessage() );
      CHECK_EQUAL( 6, ii );

      // Check errors when attempting to call the functions beyond the end of the error log (issue a fatal error and the program terminates)
//    iter_sc1.Delete();
//    iter_sc1.InsertError( ERR_INTERNAL, errors[6].msg, errors[6].val, errors[6].site, errors[6].pins );              // ERR_FATAL
//    iter_sc1.InsertError( ERR_GENERIC_YES_NO_DIALOG, errors[6].msg, errors[6].val, errors[6].site, errors[6].pins ); // ERR_DIALOG_YES_NO
//    iter_sc1.InsertError( errors[6].code, errors[6].msg, errors[6].val, errors[6].site, errors[6].pins );            // other error severity
//    iter_sc1.GetProgramContext();
//    iter_sc1.GetTime();
//    iter_sc1.GetStatementName();
//    iter_sc1.GetFileName();
//    iter_sc1.GetLineNumber();
//    iter_sc1.GetCode();
//    iter_sc1.GetSeverity();
//    iter_sc1.GetMessage();
//    iter_sc1.GetPins();
//    iter_sc1.GetSite();
//    iter_sc1.GetDialogAnswer();
//    iter_sc1.SetCode( ERR_INVALID_PIN );
//    iter_sc1.SetSeverity( UTL::ERR_FATAL );
//    iter_sc1.SetMessage( "AAAA" );
//    iter_sc1.SetPins( UTL_VOID );
//    iter_sc1.SetSite( NO_SITES );
//    iter_sc1.SetDialogAnswer( ERR_DIALOG_ANSWER_NO );
   }

   {  // Check getting and setting content of the error
      UTL_ErrorLog* log = UTL_ErrorLog::instance();
      CHECK( log != NULL );

      UTL_ErrorInfoBase* eb = log->GetError( 0 );
      CHECK( eb != NULL );

      StackContext sc1( lb1 );
      iter_sc1.Start();

      CHECK_EQUAL( eb->GetTime(), iter_sc1.GetTime() );
      CHECK_EQUAL( eb->GetStatementName(), iter_sc1.GetStatementName() );
      CHECK_EQUAL( eb->GetFileName(), iter_sc1.GetFileName() );
      CHECK_EQUAL( eb->GetLineNumber(), iter_sc1.GetLineNumber() );
      CHECK_EQUAL( errors[0].code, iter_sc1.GetCode() );
      CHECK_EQUAL( errors[0].msg,  iter_sc1.GetMessage() );
      CHECK_EQUAL( errors[0].pins, iter_sc1.GetPins() );
      CHECK_EQUAL( errors[0].site, iter_sc1.GetSite() );

      CHECK( eb->HasContext() );

      if( eb->HasContext() )
      {
         UTL_ErrorInfo* error = (UTL_ErrorInfo*)eb;
         ObjectSL objs_logs = error->GetProgramContext();
         CHECK( objs_logs.Valid() );

         ObjectSL objs_bifs = iter_sc1.GetProgramContext();
         CHECK( objs_bifs.Valid() );

         CHECK_EQUAL( objs_logs, objs_bifs );
      }

      // Test SetCode for all codes
      iter_sc1.SetCode( ERR_INVALID_PIN );
      CHECK_EQUAL( ERR_INVALID_PIN, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_RECURSIVE_ERROR_HANDLER );
      CHECK_EQUAL( ERR_RECURSIVE_ERROR_HANDLER, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_INTERNAL );
      CHECK_EQUAL( ERR_INTERNAL, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_GENERIC_ADVISORY );
      CHECK_EQUAL( ERR_GENERIC_ADVISORY, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_GENERIC_CRITICAL );
      CHECK_EQUAL( ERR_GENERIC_CRITICAL, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_XLEGACY_CRITICAL );
      CHECK_EQUAL( ERR_XLEGACY_CRITICAL, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_GENERIC_YES_NO_DIALOG );
      CHECK_EQUAL( ERR_GENERIC_YES_NO_DIALOG, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_INVALID_SITE );
      CHECK_EQUAL( ERR_INVALID_SITE, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_INVALID_PARAMETER );
      CHECK_EQUAL( ERR_INVALID_PARAMETER, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_INVALID_OBJECT );
      CHECK_EQUAL( ERR_INVALID_OBJECT, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_INVALID_CONTEXT );
      CHECK_EQUAL( ERR_INVALID_CONTEXT, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_INVALID_NAME );
      CHECK_EQUAL( ERR_INVALID_NAME, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_INVALID_SETUP );
      CHECK_EQUAL( ERR_INVALID_SETUP, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_PARAMETER_OUT_OF_RANGE );
      CHECK_EQUAL( ERR_PARAMETER_OUT_OF_RANGE, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_OBJECT_NOT_FOUND );
      CHECK_EQUAL( ERR_OBJECT_NOT_FOUND, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_TYPE_MISMATCH );
      CHECK_EQUAL( ERR_TYPE_MISMATCH, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_TYPE_CHANGE );
      CHECK_EQUAL( ERR_TYPE_CHANGE, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_DELETE_NOT_ALLOWED );
      CHECK_EQUAL( ERR_DELETE_NOT_ALLOWED, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_CHANGE_NOT_ALLOWED );
      CHECK_EQUAL( ERR_CHANGE_NOT_ALLOWED, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_RESOURCE_UNAVAILABLE );
      CHECK_EQUAL( ERR_RESOURCE_UNAVAILABLE, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_INSUFFICIENT_DATA );
      CHECK_EQUAL( ERR_INSUFFICIENT_DATA, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_INSUFFICIENT_CRITICAL_MEMORY );
      CHECK_EQUAL( ERR_INSUFFICIENT_CRITICAL_MEMORY, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_INSUFFICIENT_FATAL_MEMORY );
      CHECK_EQUAL( ERR_INSUFFICIENT_FATAL_MEMORY, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_GENERIC_OK_DIALOG );
      CHECK_EQUAL( ERR_GENERIC_OK_DIALOG, iter_sc1.GetCode() );
      iter_sc1.SetCode( ERR_GENERIC_WARNING );

      // Test SetSeverity for all codes
      iter_sc1.SetSeverity( UTL::ERR_FATAL );
      CHECK_EQUAL( UTL::ERR_FATAL, iter_sc1.GetSeverity() );
      iter_sc1.SetSeverity( UTL::ERR_ADVISORY );
      CHECK_EQUAL( UTL::ERR_ADVISORY, iter_sc1.GetSeverity() );
      iter_sc1.SetSeverity( UTL::ERR_CRITICAL );
      CHECK_EQUAL( UTL::ERR_CRITICAL, iter_sc1.GetSeverity() );
      iter_sc1.SetSeverity( UTL::ERR_DIALOG_YES_NO );
      CHECK_EQUAL( UTL::ERR_DIALOG_YES_NO, iter_sc1.GetSeverity() );
      iter_sc1.SetSeverity( UTL::ERR_DIALOG_OK );
      CHECK_EQUAL( UTL::ERR_DIALOG_OK, iter_sc1.GetSeverity() );
      iter_sc1.SetSeverity( ERR_WARNING );
      CHECK_EQUAL( UTL::ERR_WARNING, iter_sc1.GetSeverity() );

      // Test SetDialogAnswer for all codes
      iter_sc1.SetMessage( "AAAA" );
      CHECK_EQUAL( "AAAA", iter_sc1.GetMessage() );
      iter_sc1.SetMessage( errors[0].msg );

      iter_sc1.SetSite( NO_SITES );
      CHECK_EQUAL( NO_SITES, iter_sc1.GetSite() );
      iter_sc1.SetSite( SITE_1 );

      iter_sc1.SetPins( UTL_VOID );
   }

   CHECK_EQUAL(6,log->GetErrorNum());
   log->Clear();
}

} // The end of namespace

TEST(EmptyStack)
{
   ERR.UninstallErrorHandler(); // uninstall ErrBifsProgramErrorHandler
   ERR.UninstallErrorHandler(); // uninstall UnitTestProgramErrorHandler
   ERR.UninstallErrorHandler(); // uninstall empty stack

   // used to get segv when called after uninstalling an empty error handler stack
   ERR.ReportError(ERR_GENERIC_WARNING, "Uninstall empty stack", UTL_VOID, SITE_1, UTL_VOID);
}

//==============================================================================
//   Support
//==============================================================================
bool SetupSites()
    {
    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[3] = SITE_4;
    arr1[2] = SITE_3;
    arr1[1] = SITE_2;
    utl_Sites::SetLoadedSites(arr1, 4);
    return true;
    }

// needed to load something so Object Access is set to have shared memory
LOAD_OBJECTS_RUN_ALL_WITH_SETUP( "/vobs/objects/object_access/spec/unit_test/spec.uno", SetupSites);
