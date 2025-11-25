//******************************************************************************
//
//  Module : enVision_AsciiDL.hxx
//  Purpose: Header file for enVision_AsciiDL
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_ENVISION_ASCIIDL_HXX_)
#define _ENVISION_ASCIIDL_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.hxx>
#include <DLMid.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class enVision_AsciiDL : public evm_BaseDlogMethod
{
   public:

      // The following functions are to be coded by the DatalogFormat programmer.
      virtual void Setup( EV_SetupDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );
      virtual void ExecStart( EV_ExecStartDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );
      virtual void ExecEnd( EV_ExecEndDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );
      virtual void StartOfTest( EV_TestDlog& dlog,FILE* fout, boolean immediate, void* ptr = NULL );
      virtual void EndOfTest( EV_EndOfTestDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );
      virtual void Reset( EV_ResetDlog& dlog, FILE* fout, boolean immediate, void* ptr= NULL );
      virtual void Text( EV_TextDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );
      virtual void Summary( EV_SummaryDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );
      virtual void Wafer( EV_WaferDlog& dlog, FILE* fout, boolean immediate, void* ptr= NULL );
      virtual void Characterize( EV_CharacterizeDlog& dlog, FILE* fout, boolean immediate, void* ptr= NULL );
      virtual void Release( EV_ReleaseDlog& dlog, FILE* fout, boolean immediate, void* ptr= NULL );
      virtual void TestVoltagePMU( EV_VoltagePMUDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );
      virtual void TestVoltageADC( EV_VoltageAdcDlog& dlog, FILE* fout, boolean immediate, void* ptr= NULL );
      virtual void TestCurrentPMU( EV_CurrentPMUDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );
      virtual void TestCurrentPS( EV_CurrentPSDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );
      virtual void TestCurrentPSPattern( EV_CurPSPatDlog& dlog, FILE* fout, boolean immediate, void* ptr= NULL );
      virtual void TestPatterns( EV_PatsDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );
      virtual void TestPins( EV_PinsDlog&, FILE* fout, boolean immediate, void* ptr = NULL );
      virtual void TestPinsSeq( EV_PSeqDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );
      virtual void TestPinsType( EV_PinsTypeDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );
      virtual void TestFloat( EV_FloatDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );
      virtual void TestInt( EV_IntDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );
   // virtual void TestCurrentPPMU( EV_CurrentPPMUDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );
   // virtual void TestVoltagePPMU( EV_VoltagePPMUDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );
      virtual void TestCapacitance( EV_CapacitanceDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );
      virtual void TestLinearity( EV_LinearityDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );
      virtual void TestFrequency( EV_FrequencyDlog& dlog, FILE* fout, boolean immediate, void* ptr = NULL );
      static  void ProgramLoad( void );
      static  void ProgramUnLoad( void );
      static  void ProcessStart( void );
      static  void ProcessEnd( void );
      static void ResetRecover( void );
      virtual void TestRedundancy(EV_RedundancyDlog&,FILE*,boolean,void*ptr=NULL);

      // The following functions are coded by the MethodTool in the mid file.
      enVision_AsciiDL( void );
      ~enVision_AsciiDL( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private:
}; // class enVision_AsciiDL */

#endif // _ENVISION_ASCIIDL_HXX_
