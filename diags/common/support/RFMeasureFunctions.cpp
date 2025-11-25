#include "RFCommonFunctions.h"
#include "RFLoadboardFunctions.h"
#include "DiagCommonSupport.h"
#include "GNUplotSV.h"              // for SV plotting
#include "RFCalTestIDRegistry.h"    // DCV TestIDs
#include "RFMacrosFunctions.h"

using namespace std;
using namespace DCV;


namespace RFFunctions
{


//-------------------------------------------------------------------------------------------------
// RFDIAGDigitizer TestTool Functional 
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
// Prerequisites:
// 1) Initialize
// 2) LoadboardOpen
// 3) SourceConnect
void RFDIAGDigitizerSetProperties(
   // RFDIAG.SetDigitizer Arguments
   PinML Pins,
   FloatS ConverterRate,
   UnsignedS DecimationRatio,
   UnsignedS Samples,
   FloatS FilterFrequency,
   RFPrecisionS Precision,
   UnsignedS Loops,
   UnsignedS Averages,
   RFAverageModeS AverageMode,
   BoolS LowSampling,
   FloatS Carrier,

   RFFrequencyTypeS FrequencyType,
   FloatS Frequency,
   BoolS SyncDDC,
   BoolS UTPSync,
   DSPConverterSelectionS ConverterSelection,

   // RFDIAG.SetMeasureUser Arguments
   //PinML Pins; // same as SetDigitizer
   RFRcvPathS Path,
   RFMeasureModeS Mode,
   FloatM1D Level,
   FloatM1D RFFrequency,
   FloatM1D LOOffset,
   RFFilterTypeS FilterType,
   FloatM1D IFFilterFrequency,
   FloatM1D DiplexerFrequency,
   RFIFPathS if_path, // default = RF_IF_PATH_AUTO?
   UnsignedS Harmonic // default = 1?
   )
{
    //------------------------------------------
    // Get pointer to Measure Digitizer Settings
    //------------------------------------------

    if(pRFDiagDig != NULL) 
        pRFDiagDig = new RFDIAGDigitizer();
       // pRFDiagDig = RFDIAGDigitizer::Instance(); // singleton

    //------------------------------------------
    // Set the SetDigitizer arguments
    //------------------------------------------

    if(Pins != UTL_VOID)                 pRFDiagDig->Pins = Pins;
    if(ConverterRate != UTL_VOID)        pRFDiagDig->ConverterRate = ConverterRate;
    if(DecimationRatio != UTL_VOID)      pRFDiagDig->DecimationRatio = DecimationRatio;
    if(Samples != UTL_VOID)              pRFDiagDig->Samples = Samples;
    if(FilterFrequency != UTL_VOID)      pRFDiagDig->FilterFrequency = FilterFrequency;
    if(Precision != UTL_VOID)            pRFDiagDig->Precision = Precision;
    if(Loops != UTL_VOID)                pRFDiagDig->Loops = Loops;
    if(Averages != UTL_VOID)             pRFDiagDig->Averages = Averages;
    if(AverageMode != UTL_VOID)          pRFDiagDig->AverageMode = AverageMode;
    if(LowSampling != UTL_VOID)          pRFDiagDig->LowSampling = LowSampling;
    if(Carrier != UTL_VOID)              pRFDiagDig->Carrier = Carrier;

    if(FrequencyType != UTL_VOID)        pRFDiagDig->FrequencyType = FrequencyType;
    if(Frequency != UTL_VOID)            pRFDiagDig->Frequency = Frequency;
    if(SyncDDC != UTL_VOID)              pRFDiagDig->SyncDDC = SyncDDC;
    if(UTPSync != UTL_VOID)              pRFDiagDig->UTPSync = UTPSync;
    if(ConverterSelection != UTL_VOID)   pRFDiagDig->ConverterSelection = ConverterSelection;

    //------------------------------------------
    // Set the SetMeasureUser arguments
    //------------------------------------------

    //pRFDiagDig->Pins,
    if(Path != UTL_VOID)                 pRFDiagDig->Path = Path;
    if(Mode != UTL_VOID)                 pRFDiagDig->Mode = Mode;
    if(Level != UTL_VOID)                pRFDiagDig->Level = Level;
    if(RFFrequency != UTL_VOID)          pRFDiagDig->RFFrequency = RFFrequency;
    if(LOOffset != UTL_VOID)             pRFDiagDig->LOOffset = LOOffset;
    if(FilterType != UTL_VOID)           pRFDiagDig->FilterType = FilterType;
    if(IFFilterFrequency != UTL_VOID)    pRFDiagDig->IFFilterFrequency = IFFilterFrequency;
    if(DiplexerFrequency != UTL_VOID)    pRFDiagDig->DiplexerFrequency = DiplexerFrequency;
    if(if_path != UTL_VOID)              pRFDiagDig->if_path = if_path; // default = RF_IF_PATH_AUTO,
    if(Harmonic != UTL_VOID)             pRFDiagDig->Harmonic =  Harmonic; // default = 1

    return;
} // RFDIAGDigitizerSetProperties

//-------------------------------------------------------------------------------------------------
// Prerequisites:
// 1) RFInitialize
// 2) LoadboardOpen
// 3) MeasureConnect
void MeasureScalarDefineSetup( PinML srcPins) 
{
		RF.DefineSetup("MeasureScalarSetup", srcPins , RF_SOURCE_CW);
		RF.DefineSetup("MeasureScalarSetup", pRFDiagDig->Pins, RF_MEASURE);
		RF.ResolveSetup("MeasureScalarSetup");
		if( RFDIAG.GetSetupResolved()==false )		
			ERROR_COUT << "Error: MeasureScalarDefineSetup did not resolve" << endl; 
}


//-------------------------------------------------------------------------------------------------
// Prerequisites:
// 1) RFInitialize
// 2) LoadboardOpen
// 3) MeasureConnect
// 4) SourceDefineSetup or MeasureDefineSetup
// 5) RFDIAGDigitizerSetProperties
void RFDIAGDigitizerSetup(BoolS doSetDig, BoolS doSetMeasUser)
{

    // Set Digitizer
    if(doSetDig) {
    
    if(MATH.Abs(pRFDiagDig->Frequency)>-0.0)
    {
        RFDIAG.SetDigitizer(
           pRFDiagDig->Pins,
           pRFDiagDig->ConverterRate,
           pRFDiagDig->DecimationRatio,
           pRFDiagDig->Samples,
           pRFDiagDig->FilterFrequency,
           pRFDiagDig->Precision,
           pRFDiagDig->Loops,
           pRFDiagDig->Averages,
           pRFDiagDig->AverageMode,
           pRFDiagDig->LowSampling,
           pRFDiagDig->Carrier,

           pRFDiagDig->FrequencyType,
           pRFDiagDig->Frequency,
           pRFDiagDig->SyncDDC,
           pRFDiagDig->UTPSync,
           pRFDiagDig->ConverterSelection
           );
     }
     else
     {
           
        RF.SetDigitizer(
           pRFDiagDig->Pins,
           pRFDiagDig->ConverterRate,
           pRFDiagDig->DecimationRatio,
           pRFDiagDig->Samples,
           pRFDiagDig->FilterFrequency,
           pRFDiagDig->Precision,
           pRFDiagDig->Averages,
           pRFDiagDig->AverageMode,
           pRFDiagDig->Loops,
           pRFDiagDig->LowSampling      
           );
           
           
    }
           
}

    // Set Measure User
    if(doSetMeasUser) RFDIAG.SetMeasureUser(
           pRFDiagDig->Pins,
           pRFDiagDig->Path,
           pRFDiagDig->Mode,
           pRFDiagDig->Level,
           pRFDiagDig->RFFrequency,
           pRFDiagDig->LOOffset,
           pRFDiagDig->FilterType,
           pRFDiagDig->IFFilterFrequency,
           pRFDiagDig->DiplexerFrequency,
           pRFDiagDig->if_path, // default = RF_IF_PATH_AUTO,
           pRFDiagDig->Harmonic // default = 1
           );
           
    RF.Prepare();       
           
    return;
} // MeasureSetSettings


//-------------------------------------------------------------------------------------------------
// Prerequisites:
// 1) RFInitialize
// 2) LoadboardOpen
// 3) MeasureConnect
// 4) SourceDefineSetup or MeasureScalarDefineSetup
// 5) RFDIAGDigitizerSetProperties
// 6) RFDIAGDigitizerSetup
FloatM1D RFDIAGDigitizerReadPower( FloatS meterDelay)
{
    if(Trace) std::cout << "RFDIAGDigitizerReadPower() ENTER" << std::endl;

    UnsignedS numPins = pRFDiagDig->Pins.GetNumPins();
    FloatM1D powerM1D(numPins, -99.9);

    if(IS_TESTER)
    {
        //----------
        // ReadPower
        //----------
        
        //TRACE_COUT << "pRFDiagDig->PrepareStartReadPower( " <<  isIncident << ", " << meterDelay << ");" << endl;
        powerM1D = pRFDiagDig->ReadPower( meterDelay);

    }
    else
    {
        powerM1D = pRFDiagDig->Level;
    }
    
    //TRACE_VAR( powerM1D )

    if(Trace) std::cout << "RFDIAGDigitizerReadPower() END" << std::endl;
    return powerM1D;
} // RFDIAGDigitizerReadPower




} // namespace RFFunctions

