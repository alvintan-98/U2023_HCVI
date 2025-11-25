//******************************************************************************
//
//  Module : RegCapMem.hxx
//  Purpose: Header file for RegCapMem
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_REGCAPMEM_HXX_)
#define _REGCAPMEM_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.h>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class RegCapMem : public evm_BaseTestMethod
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
      RegCapMem( void );
      ~RegCapMem( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
   public:
      EV_IntArray                         TestEnable;
      evc_Pgid                            PinUT;
   public:
      EV_IntArray                         FPGA_RevReg;
      EV_IntArray                         FPGA_DataBus;
      EV_IntArray                         Send_Memory_Data;
      EV_IntArray                         Send_Memory_Addr;
      EV_IntArray                         Capture_Memory_Data;
      EV_IntArray                         Capture_Memory_Addr_1;
      EV_IntArray                         Capture_Memory_Addr_2;
   private:
      EV_IntArray                         GenericInt;
      EV_IntArray                         GenericInt_1;
      EV_FloatArray                       GenericFloat;
      dcv_Boardtype                       BoardType;
      arg_switch                          AnalysisSwitch;
      arg_switch                          CharacterizationSwitch;
      EV_IntArray                         NumberOfTests;
      EV_IntArray                         NumberOfFails;
      int                                 TotalTests;
      int                                 TotalFails;
}; // class RegCapMem */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define RegCapMem_ARGUMENT_ARRAYS \
boolean*                            TestEnable_arg       = ( boolean* )TestEnable.GetArray(); \
boolean*                            FPGA_RevReg_arg      = ( boolean* )FPGA_RevReg.GetArray(); \
boolean*                            FPGA_DataBus_arg     = ( boolean* )FPGA_DataBus.GetArray(); \
boolean*                            Send_Memory_Data_arg = ( boolean* )Send_Memory_Data.GetArray(); \
boolean*                            Send_Memory_Addr_arg = ( boolean* )Send_Memory_Addr.GetArray(); \
boolean*                            Capture_Memory_Data_arg = ( boolean* )Capture_Memory_Data.GetArray(); \
boolean*                            Capture_Memory_Addr_1_arg = ( boolean* )Capture_Memory_Addr_1.GetArray(); \
boolean*                            Capture_Memory_Addr_2_arg = ( boolean* )Capture_Memory_Addr_2.GetArray(); \
int*                                GenericInt_arg       = ( int* )GenericInt.GetArray(); \
int*                                GenericInt_1_arg     = ( int* )GenericInt_1.GetArray(); \
tr_float_t*                         GenericFloat_arg     = ( tr_float_t* )GenericFloat.GetArray(); \
const char**                        GenericFloat_unit    = GenericFloat.GetUnit(); \
int*                                NumberOfTests_arg    = ( int* )NumberOfTests.GetArray(); \
int*                                NumberOfFails_arg    = ( int* )NumberOfFails.GetArray(); \
int                                 number_of_columns    = TestEnable.GetNumOfElements()

#endif // _REGCAPMEM_HXX_
