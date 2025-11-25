//******************************************************************************
//
//  Module : dvm_ck_tests.hxx
//  Purpose: Header file for dvm_ck_tests
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_DVM_CK_TESTS_HXX_)
#define _DVM_CK_TESTS_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.hxx>
#include <TMMid.hxx>
#include <IDrivers/LTXdiags.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class dvm_ck_tests : public evm_BaseTestMethod
{
   public: 

      // The following functions are to be coded by the TestMethod programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      tm_rslt                 Execute( void );
      virtual void            MakeReady( EVt_MethodStages stage );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual evm_ReturnValue RTParamCheck( boolean &result );
      virtual void            Reset( void );
      virtual void            Release( void );
      virtual void            Help( void );
      static  void            ProgramLoad ( void );
      static  void            ProgramUnLoad ( void );
      static  void            ProcessStart ( void );
      static  void            ProcessEnd ( void );
      static  void            ResetRecover( void );

      // The following functions are coded by the MethodTool in the mid file.
      dvm_ck_tests( void );
      ~dvm_ck_tests( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      boolean                             IsHP3457A;
      boolean                             IsHP3458A;
      int                                 Error;
      int                                 AuxError;
      boolean                             UserSelected_FactoryTestMode;
      boolean                             UseTestTool;
      boolean                             TraceEnvisionEntryPoints;
      enum                                EnumProgramMode
      {
         CK_MODE=0,
         CAL_MODE
      }; // enum EnumProgramMode

      int                                 ProgramMode;
      StiMeterMan*                        meterMan;
      StiSba*                             sba;
      StiGpib*                            gpib;

      // Here is the member function for initializing the local member data.
      void init_local_member_data( void );
      void free_local_member_data( void );

      // Here is the member function requested by the programmer.
      boolean           GetUserSelections();
      boolean           HasUserRequestedReset();
      boolean           GetDvmInventory();
      boolean           PerformInventory();
      boolean           IsDvmPresent();
      boolean           DvmFunctionalCheck();
      boolean           DvmCalibration(int mode);
      boolean           DvmTemperatureCheck();
      boolean           StoreCalibrationString();
      boolean           PresetDvm();
      boolean           IdentifyDvm();
      boolean           GetDvmErrors();
      boolean           WaitForDvm(float timeout);
}; // class dvm_ck_tests */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define dvm_ck_tests_ARGUMENT_ARRAYS \

#endif // _DVM_CK_TESTS_HXX_

