//******************************************************************************
//
//  Module : VX6_RegisterDiagnostics.hxx
//  Purpose: Header file for VX6_RegisterDiagnostics
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_VX6_REGISTERDIAGNOSTICS_HXX_)
#define _VX6_REGISTERDIAGNOSTICS_HXX_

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

class VX6_RegisterDiagnostics : public evm_BaseTestMethod
{
   public: 
      enum RegGenericEnum { NilGenericEnum = 0,
                            AllOnes = 1,
                            AllZeros = 2,
                            Alternating_0F = 3,
                            Alternating_F0 = 4,
                            Alternating_5A = 5,
                            Alternating_A5 = 6,
                            Alternating_96 = 7,
                            Alternating_69 = 8,
                            WalkingOne = 9,
                            WalkingZero = 10,
                            ByteBus = 11,
                            UserDefined = 12
      }; // enum RegGenericEnum


      // The following functions are to be coded by the TestMethod programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      tm_rslt                 Execute( void );
      virtual boolean         ParamCheck( void );
      virtual void            MakeReady( EVt_MethodStages )     { SetCalMethod(); }

      // The following functions are coded by the MethodTool in the mid file.
      VX6_RegisterDiagnostics( void );
      ~VX6_RegisterDiagnostics( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );
      void setupTask(evc_Pgid testPins);  //, int testSel, boolean debugEnable);

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      EV_IntArray                         TestEnable;
      EV_IntArray                         TestResult;
      EV_IntArray                         NumberOfTests;
      EV_IntArray                         NumberOfFails;
      int                                 TotalTests;
      int                                 TotalFails;
      arg_switch                          DebugAnalysis;
      arg_switch                          CharacterizationAnalysis;
      evc_Pgid                            PinsUT;
      EV_IntArray                         genericEnum;
      EV_IntArray                         genericInt;
      EV_IntArray                         TestFunction;
      int                                 BoardId;
      int                                 CrossTalkBoardId;
      EV_ArgStrArray                      BoardName;
      EV_ArgStrArray                      CrossTalkBoardName;
      int                                 TestRegister;
      boolean                             NotUseSkipList;
      BaseSymbol*                         ExactInteger;
      boolean                             DebugMode;
      boolean                             Loop;
      boolean                             WriteOrRead;
      EV_String                           DebugRegister;
      int                                 DebugData;
      EV_IntArray                         BoardRev;
      friend struct                       vx6RegisterContext;

      // Here is the member function for initializing the local member data.
      void init_local_member_data( void );
      void free_local_member_data( void );


 public:
      evc_Pgid &getPinsUt() { return(PinsUT); }
      // Here is the member function requested by the programmer.

}; // class VX6_RegisterDiagnostics */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define VX6_RegisterDiagnostics_ARGUMENT_ARRAYS \
boolean*                            TestEnable_arg       = ( boolean* )TestEnable.GetArray(); \
tm_rslt*                            TestResult_arg       = ( tm_rslt* )TestResult.GetArray(); \
int*                                NumberOfTests_arg    = ( int* )NumberOfTests.GetArray(); \
int*                                NumberOfFails_arg    = ( int* )NumberOfFails.GetArray(); \
RegGenericEnum*                     genericEnum_arg      = ( RegGenericEnum* )genericEnum.GetArray(); \
int*                                genericInt_arg       = ( int* )genericInt.GetArray(); \
dcv_RegisterTest*                   TestFunction_arg     = ( dcv_RegisterTest* )TestFunction.GetArray(); \
EV_String*                          BoardName_arg        = ( EV_String* )BoardName.GetArray(); \
EV_String*                          CrossTalkBoardName_arg = ( EV_String* )CrossTalkBoardName.GetArray(); \
int*                                BoardRev_arg         = ( int* )BoardRev.GetArray(); \
int                                 number_of_columns    = TestEnable.GetNumOfElements()

#endif // _VX6_REGISTERDIAGNOSTICS_HXX_
