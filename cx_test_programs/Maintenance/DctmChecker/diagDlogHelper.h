//******************************************************************************
//
//  Module : diagDlogHelper.hxx
//  Purpose: Header file for datalog helper class
//
//******************************************************************************

#if !defined(_DIAGDLOGHELPER_HXX_)
#define _DIAGDLOGHELPER_HXX_

// IMPORT LIBRARIES ************************************************************

//#include <tm_globals.hxx>
//#include <TMMid.hxx>
//#include <LTXdiags.hxx>
#include "EV_StrBase.hxx"
#include "string_typedefs.hxx"

#include <diagCriteria.hxx>
//#include <diagTestUtils.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

enum  EnumParameterCompare
{
   above=0,
   below,
   between,
   equals,
   passfail
}; // enum EnumParameterCompare

// CLASS DECLARATION ***********************************************************

class diagDlogHelper
{
   public:

      diagDlogHelper( void );
      diagDlogHelper( const char* name, int chansPerSlot, int attribColumnWidth, int precision/*, DiagValueFormat format*/ );
      ~diagDlogHelper( void );

      static const char* CompileDate( void );

     public:
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      int                                 Test_SlotNum;
      int                                 Test_ChanNum;
      int                                 Test_BreakInTestNum;
      EV_String                           Test_Name;
      EV_String                           Test_Schematic;
      EV_String                           Test_SignalString;
      EV_String                           Test_SignalSearchString;
      EV_String                           Test_SignalReplaceString;
      int                                 Test_BoardSerialNumber;

      EV_String                           Program_Name;
      int                                 Program_AttributeColumnWidth;
      int                                 Program_ChannelsPerSlot;
      int                                 Program_Precision;
      DiagValueFormat                     Program_DiagFormat;                   // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
      bool                             Program_SingleStepMode;
      int                                 Program_BreakInTestNum;
      bool                             Program_FactoryTestMode;

      int                                 Parameter_RangeNum;
      EV_String                           Parameter_Name;
      EV_String                           Parameter_Description;
      EV_String                           Parameter_SignalReplaceString;
      EV_String                           Parameter_DiagSignalName;
      int                                 Parameter_GuardBandPercent;
      double                            Parameter_Flt_Target;
      double                            Parameter_Flt_Value;
      EV_String                           Parameter_Units;
      double                            Parameter_Flt_Max;
      double                            Parameter_Flt_Min;
      int                                 Parameter_Int_Target;
      int                                 Parameter_Int_Value;
      int                                 Parameter_Int_Max;
      int                                 Parameter_Int_Min;
      bool                             Parameter_Boolean_Target;
      bool                             Parameter_Boolean_Value;
      bool                             Parameter_IsSimulatedDataAvailable;
      int                                 Parameter_CompareEnum;
      int                                 Parameter_Point;
      int                                 DlogParameterCount;
      int                                 DlogFailCount;
      enum                                EnumProgramMode
      {
         CAL_MODE=0,
         VERIFY_MODE
      }; // enum EnumProgramMode

//      diagTestUtils                       diagUtil;
      DCV::DiagCriteriaFlt                     dlogF;
      DCV::DiagCriteriaInt                     dlogI;

      int                                 ProgramMode;
      bool                             IsTesterSimulated;
      bool                             IsSimulatedAsPass;
      bool                             IsSimulatedAsFailHigh;
      bool                             IsSimulatedAsFailLow;


      // Here is the member function requested by the programmer.
   public:
      bool           BreakWhenSelected( const char* breakDescription, ... );
      bool           DataLogTestTitle(int increment = 10000);
      bool           DefineParameter( const char* name, int range, double target, const char* units, EnumParameterCompare compareEnum, double min, double max, const char* description, const char* signal); // depricate
      bool           DefineParameter( const char* name, int range, double target, EnumParameterCompare compareEnum, double min, double max, const char* units, const char* signal, const char* descriptionFormat, ... );
      bool           DefineParameter( const char* name, int range, int point, double target, EnumParameterCompare compareEnum, double min, double max, const char* units, const char* signal, const char* descriptionFormat, ... );
      bool           DefineParameter( const char* name, int range, const char* paramSufix, const char* descriptPrefixSuffix, bool selectDescriptSuffix, double target, EnumParameterCompare compareEnum, double min, double max, const char* units, const char* signal, const char* descriptionFormat, ... );

      bool           DefineParameter( const char* name, int range, int target, const char* units, EnumParameterCompare compareEnum, int min, int max, const char* description, const char* signal); // depricate
      bool           DefineParameter( const char* name, int range, int target, EnumParameterCompare compareEnum, int min, int max, const char* units, const char* signal, const char* descriptionFormat, ... );

      bool           DefineParameter( const char* name, int range, bool target, EnumParameterCompare compareEnum, const char* description, const char* signal); // depricate

      bool           DefineTest(const char* name, const char* schematic, int slotNum, int chanNum, const char* signal, const char* signalReplace);
      bool           DataLogParameterAndBreakOnFail( double value, DiagValueFormat diagFormat = FloatFormat, int precision = 8, DCV::DLOG_SCALE_ENUM scale = DCV::DLOG_SCALE_NONE);
      bool              DataLogParameterAndBreakOnFail( double dBCarrierValue, double carrierRefValue,  double  dBcLimitAdjust=0.0, DiagValueFormat diagFormat= FloatFormat, int precision=8);
      bool           DataLogParameterAndBreakOnFail( int value, DiagValueFormat diagFormat);
      bool           DataLogParameterAndBreakOnFail(bool value);
      bool           DataLogReadingAndBreakOnFail(double value, DiagValueFormat diagFormat, const char* name, int range, double target, const char* units, double min, double max, const char* description, const char* signal, int precision=8 );
      bool           DataLogReadingAndBreakOnFail(double value, const char* name, double target, double tol, const char* description, int precision=8 );
	  void              SetIsTesterSimulated( bool isSim);
      void              SetSimulationAsPass();
      void              SimulatedDataIsNotAvailable();

      void              DataLogTestEnd( bool testBool );
      char*             timeStamp(char* time_buf);     // Returns the current date and time


}; // class diagDlogHelper */

#endif // _DIAGDLOGHELPER_HXX_
