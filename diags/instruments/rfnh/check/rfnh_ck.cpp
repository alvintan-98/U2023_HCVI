/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "rfnh_ck.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "DiagCommonSupport.h"                          // for WriteSVArray
#include "config/icpi_dighb/DIGHBGlobals.h"             // for CHANNELS_PER_BOARD
#include "dev/PinGroupFilter.h"                         // PinGroupFilter
#include "dev/DcvPowerMonitor.h"                        
#include "dev/DcvReg.h"
#include "dev/DcvMemory.h"
#include "HBDIG_RegTest.h"           // Structures that show registers to test
#include "testerbus/hwaccess/HWContext.h"                  // LTXC::Core::HWContext
#include "DcvSync.h"					  // for sync support

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::HBDIG;
using namespace LTXC::HBDIG::SEG1;
using namespace LTXC::HBDIG::SEG1::HBDIG;
using namespace std;
static int testID = 10000000;



static DCV::UnisonDlog* pDatalogger;

static bool pDlogTestResult;


  bool bEnableAllTests;

  bool bEnableFPGATests;
  bool bEnableDIGHBFpgaRevCheck;
  bool bEnableDIGHBTemperatureCheck;
  bool bEnableDIGHBPowerMonitorsCheck;
  bool bEnableDIGHBRegistersCheck;
  bool bEnableDIGHBMemoryCheck;
  bool bEnableDIGHBAdcCheck;
  bool bEnableDIGHBConnectionCheck;
  bool bEnableDIGHBSamplesCheck;
  bool bEnableDIGHBFiltersCheck;
  bool bEnableDIGHBSyncBusCheck;
  bool bEnableBaseBandMemoryCheck;
  bool bEnablePowerStatsCheck;
  bool bEnableSynthAdcCheck;
  bool bEnableAwgAdcCheck;
  bool bEnableSourceAdcCheck;
  bool bEnableFemRmsDetectorCheck;
  bool bEnableDigADCBitsCheck;
  bool bEnableDigBBOffsetGainCheck;
  bool bEnableDigIFCheck;
  bool bEnableLBInternalParallelCheck;
  bool bEnableLBInternalParallelPhaseNoiseCheck;
  bool bEnableLBInternalSingleCheck;
  bool bEnableAwgIQCableCheck;
  bool bEnableSourceAndAWGFiltersCheck;
  bool bEnableHighPassFiltersCheck;
  bool bEnableIOCheck;
  bool bDisableIOCheck;
  bool bDigPhaseLevelCheck;

  bool bExtendedMemoryCheck;
  bool bEnablePlots;
  bool bNhTrace;

// Trace Macros used in this file
#define NH_TRACE( name , val ) if( bNhTrace) std::cout << "NH_TRACE: File= "  << __FILE__ << " line=" << std::dec << __LINE__ << ": "<< name << " = " << val << std::endl;


static TMResultM IOcheck(void);
static void      IOCheckAssignResourcesDMD (void);
static void      IOCheckAssignResourcesDMDx(void);
static TMResultM IORFExternalLoopBack(UnsignedS sourcePort, UnsignedS measPort, FloatS SourceFreq, FloatS IFfreq);
static TMResultM IOBBLevel_PhaseCheck(RFNHDigBBGainS digBBGain,RFNHDigBBImpedanceS digBBImped);
static TMResultM IOCheckRefClkDig(FloatS RefClkFreq, FloatS RefClkAtten, RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, RFNHDigBBOffsetS digBBOffset, UnsignedS digNumPoints, FloatS digFs, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq);
static TMResultM IOCheckAwgDigBB(RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, RFNHDigBBOffsetS digBBOffset, FloatS BBfreq, FloatS awgFs, UnsignedS awgNumPoints, UnsignedS awgInterpolationRatio, BoolS awgZeroHold, UnsignedS digNumPoints, FloatS digFs, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq);
static TMResultM IOCheckAwgDigBBuserDCoffset(RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, RFNHDigBBOffsetS digBBOffset, FloatS BBfreq, FloatS awgFs, UnsignedS awgNumPoints, UnsignedS awgInterpolationRatio, BoolS awgZeroHold, UnsignedS digNumPoints, FloatS digFs, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq);
static TMResultM IOCheck3p3DigBB(RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, RFNHDigBBOffsetS digBBOffset, UnsignedS digNumPoints, FloatS digFs, FloatS numUtpAvgs, UnsignedS numDecRatio);
static TMResultM IOCheckAwgMarkersDigTriggers(PinM AwgPin, PinM AwgPinUnused, DSPMarkerS awgMarker, FloatS BBfreq, FloatS awgFs, UnsignedS awgNumPoints, PinM DigPin, PinML DigPinUnused, FloatS digFs, UnsignedS digNumPoints);
static TMResultM IOCheckAwgTrigger(PinM AwgPin, PinM AwgPinUnused, DSPMarkerS awgMarker, FloatS BBfreq, FloatS awgFs, UnsignedS awgNumPoints, PinM DigPin, PinML DigPinUnused, FloatS digFs, UnsignedS digNumPoints);
static PinML     K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, K14, K15, K16, K17, K18;
static PinML     ALL_CBIT, NO_CBIT, P5V1, R5V1;

static TMResultM LoopBackInternalParDiag(FloatS SourceFreq, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq);
static TMResultM LoopBackInternalSingle (FloatS SourceFreq, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, RFNHSourcePathS sourcePath, RFNHSourceFilterS sourceFilterI, RFNHSourceFilterS sourceFilterQ, RFNHRecvGainS recvGain, RFNHRecvIFFilterS recvIfFilter, RFNHRecvDiscS recvDisc );
static TMResultM LoopBackDsaStepTest    (FloatS SourceFreq, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq);
static TMResultM LoopBackInternalParDiagPhaseNoise(FloatS SourceFreq, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, UnsignedS numDecRatio, FloatS NcoFreq);

static TMResultM Check50MhzSourceFilter(FloatS SourceFreq, FloatS IFfreq, FloatS AwgFs, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, UnsignedS AwgNumPoints, FloatS AwgNcoFreq);
static TMResultM Check200MhzAwgFilter  (FloatS SourceFreq, FloatS IFfreq, FloatS AwgFs, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, UnsignedS AwgNumPoints, FloatS AwgNcoFreq);
static TMResultM Check65MHzIFFilter    (FloatS SourceFreq, FloatS IFfreq,               FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio);
static TMResultM Check200MHzIFFilter   (FloatS SourceFreq, FloatS IFfreq,               FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio);
static TMResultM Check1p6GHzHPF        (FloatS SourceFreq, FloatS SourceFreqOffset, FloatS IFfreq, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio);
static TMResultM Check3p1GHzHPF        (FloatS SourceFreq, FloatS SourceFreqOffset, FloatS IFfreq, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio);

static	TMResultM CheckSourceLOFilter (FloatS SourceFreq, FloatS IFfreq, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio);
static void SetRFsource (FloatS SourceFreq, RFNHSourceFilterS sourceFilterI, RFNHSourceFilterS sourceFilterQ, RFNHRecvFEPathS recvFePath);
static void ConnectRFsource(UnsignedS PortNum, RFNHRecvFEPathS recvFePath);
static void ConnectRFmeasure(FloatS SourceFreq, FloatS IFfreq, RFNHRecvFEPathS recvFePath, RFNHRecvGainS recvGain, RFNHRecvIFFilterS recvIfFilter, RFNHRecvDiscS recvDisc);
static void ConnectRFmeasureSingle(UnsignedS PortNum, FloatS SourceFreq, FloatS IFfreq, RFNHRecvFEPathS recvFePath, RFNHRecvGainS recvGain, RFNHRecvIFFilterS recvIfFilter, RFNHRecvDiscS recvDisc);
static void SetSourceDsaAttenuation(FloatS Dsa1Atten, FloatS Dsa2Atten, FloatS Dsa3Atten);
static void SetMeasureDsaAttenuation(FloatS ifAtten, FloatS rxAtten);

static FloatS    MeasureRFpower(UnsignedS DigChan, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq);

static TMResultM CheckAwgAdc(void);
static void      SetAwgDcOutput   (FloatS VoltsI, FloatS VoltsQ   , FloatS &VoltsOutI, FloatS &VoltsOutQ, BoolS useMainDAC);
static TMResultM CheckAwgIQCables (FloatS SourceFreq, FloatS IFfreq, BoolS IleadsQ, FloatS BBfreq, FloatS awgFs, FloatS awgNumPoints, UnsignedS awgInterpolationRatio,BoolS awgZeroHold, FloatS digFs, UnsignedS digNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq);
static void      setAwgSourceModRF(FloatS SourceFreq, RFNHSourceFilterS sourceFilterI, RFNHSourceFilterS sourceFilterQ, BoolS IleadsQ, FloatS BBfreq, FloatS Fs, UnsignedS numPoints, UnsignedS awgInterpolationRatio, BoolS awgZeroHold);

static void      SetAwgNco(FloatS BBfreq, FloatS awgFs, UnsignedS awgInterpolationRatio, BoolS awgZeroHold, FloatS IawgMemValue, FloatS QawgMemValue);
static void      LoadAwgMemNco(UnsignedS numPoints, FloatS IawgMemValue, FloatS QawgMemValue);
static void      CreateLoadStartAwgWaveform(BoolS IleadsQ, FloatS BBfreq, FloatS Fs, UnsignedS numPoints, UnsignedS awgInterpolationRatio, BoolS awgZeroHold, BoolS useMainDAC);

static IntS      BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples);

static TMResultM CheckDigIF(FloatS Fs, FloatS numPoints, UnsignedS numUtpAvgs, UnsignedS numDecRatio);
static TMResultM CheckDigAdcBitsDiag(FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio);
static void      CaptureDigitizerDiag   (FloatS1D &digData1D, UnsignedS DigChan, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, BoolS ShowPlot);
static void      CaptureDigitizerDiagPar(FloatS2D &digData2D,                    FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, BoolS ShowPlot);
static void      CalcPowerFreq       (FloatS1D DigData,        FloatS &measPow, FloatS &measFreq, FloatS &measDigSnr, FloatS IFfreq, FloatS digFs, UnsignedS dignumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, UnsignedS awgInterpolationRatio);
static void      CalcPowerFreqComplex(FloatS1D DigDataComplex, FloatS &measPow, FloatS &measFreq, FloatS &measDigSnr, FloatS IFfreq, FloatS digFs, UnsignedS dignumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, UnsignedS awgInterpolationRatio);
static void      CalcTHD(FloatS1D DigData, FloatS &measDigTHD, FloatS IFfreq, FloatS digFs, UnsignedS dignumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, UnsignedS awgInterpolationRatio);

//static TMResultM CheckADCsPowerOn(void);
static TMResultM CheckAwgAdc(void);
static TMResultM CheckSourceAdc(void);
static TMResultM CheckSynthAdc(void);
static FloatS    CalculateLogDetectTemp(FloatS ADCfloat);
static FloatS    CalculateRmsDetPow(FloatS ADCfloat);

static TMResultM CheckFemRmsDet(FloatS SourceFreq);

//static TMResultM CheckFPGA(void);
static TMResultM CheckDIGHBFpgaRev(void);
static TMResultM CheckDIGHBTemperature(void);
static TMResultM CheckDIGHBPowerMonitors(void);
static TMResultM CheckDIGHBRegisters(void);
static TMResultM CheckDIGHBMemory(void);
static TMResultM CheckDIGHBAdc(void);
static TMResultM CheckDIGHBSamples(unsigned int iBrick);
static TMResultM CheckDIGHBFilters(unsigned int iBrick);
static TMResultM CheckDIGHBSyncBus(unsigned int iBrick);
static TMResultM CheckDIGHBConnection(unsigned int iBrick);
static TMResultM CheckDIGHB( unsigned int iBrick, unsigned int iDig, unsigned int ilevel);
static TMResultM CheckBaseboardMemory(IntS NumAwgMemBlocks, IntS NumDigMemBlocks);
static void      CheckAwgMemory(UnsignedS1D WriteAwgMemArray, unsigned NumAwgMemBlocks, unsigned AwgMemStartAddr, FloatS &numFails);
static void      CheckDigMemory(UnsignedS1D WriteDigMemArray, unsigned NumDigMemBlocks, unsigned DigMemStartAddr, FloatS &numFails);
static TMResultM NighthawkReadPowerStats(void);
static TMResultM CheckBoardInfo(void);
static BoolS     CheckDutInterconnectBoardPresent(void);
static BoolS     PromptUserForOk(std::string message);

//------------------------------------------------------------------------
// CheckDIGHBRegisters support functions/variables
//------------------------------------------------------------------------
// derived class from dcvReg
class DIGHBdcvReg : public LTXC::DCVAPI::dcvReg
{
	protected:
	virtual bool  recoverReg(int slot, LTXC::Core::Register &reg, LTXC::Core::HWContext &hwc);
};
static LTXC::DCVAPI::DiagStatus DIGHBRegisterTest(
	const utl_IPinML& iPins,
	int   max_channels_per_section,
	const struct phxRegInfo *phxInfo);
static int verbose(0);
//------------------------------------------------------------------------
// CheckDIGHBAdc support functions
//------------------------------------------------------------------------
static UnsignedM1D DigitizePattern(const PinM& InputPin, const UnsignedS& NumSamples, const FloatS& SampleRate, const unsigned short& pattern);
static BoolS IsDIGHBPatternValid(const unsigned short& pattern);
static BoolS IsDIGHBPatternRepeatable(UnsignedM1D patternData);
//------------------------------------------------------------------------
// CheckDIGHB Samples, Filters, & SyncBus support functions
//------------------------------------------------------------------------
static FloatS DigitizeAndMeasurePower(int iBrick, PinM digpin, FloatS LOOffset, FloatS sampleRate, DSPFilterTypeS filterType, FloatS filterFreq, FloatS1D& timeData, int sync_line = -1);
int CalculateBin(int    N,       // (in)    number of samples
                 double Fs,      // (in)    sampling frequency
                 double Ftone);  // (in)    desired tone frequency
static void PlotFrequencyDomain(
   FloatS1D& inArray,                  // the FloatS1D inArray
   const StringS& plotFileName,        // plotFileName,
   const StringS& title,               // plotTitle,
   const FloatS& sampleRate            // sampleRate,
   );
static StringS GetDIGHBInfo(PinM digpin, BoolS IsCoax1);
static void PlotFloatS2DArray(
   const UTL::FloatS2D& inArray,          // the S2D inArray
   const UTL::IntS width,                 // dim1, Columns, 1 xaxis + N yaxis + 2 limits
   const UTL::IntS length,                // dim2, Rows, length of inArray
   const UTL::FloatS emptyVal,            // initial value to be used to identify empty rows
   const UTL::StringS plotFileName,       // plotFileName,
   const UTL::StringS plotTitle,          // plotTitle,
   const UTL::StringS plotXLabel,         // XLabel,
   const UTL::StringS plotYLabel,         // YLabel,
   const UTL::StringS plotDescription,    // Series 0 description
   const UTL::StringS plotSeriesPrefix,   // SeriesPrefix,
   const UTL::BoolS plotShowGrid,         // Show Grid
   const UTL::IntS plotLinesPointsStyle,  // LinesPointsStyle
   const UTL::StringS1D& plotSeriesSuffixArray,
   const UTL::BoolS enablePlot
   );
//------------------------------------------------------------------------

static RFBrickS nhBrickEnum = RF_BRICK_1;  //global variables for Nighthawk bricks
static PinML    digNHPins; // = "ALL_DIGNH"; //"Slot216_DIG_1+Slot216_DIG_2+Slot216_DIG_3+Slot216_DIG_4";
static PinML    rfNHPins; 
static PinML    digHBPins; // "ALL_DIGHB"
static UnsignedS numBricks;
static UnsignedS PortNumIndex = 0;
static UnsignedS DigNumIndex  = 0;
static UnsignedS MaxDigChan   = 4;
static UnsignedS MaxPortNum   = 4;
static UnsignedS MaxRmsDetNum = 4;
static FloatS    RmsDetectorVoltsToDb = 0.080; // rms detector 80mv/db
static FloatS    RmsDetTapPowerLoss   = 20.0;  // rms detector power loss due to tap off
static BoolS     dutInterconnectBoardPresent = false;
static BoolS dutInterconnectCpeCpldPresent = false;
static StringS CpinRev;
static StringS baseboardPartNumber, baseboardSerialNumber, baseboardRevision; 	  	
static StringS nhUnitPartNumber, nhUnitSerialNumber, nhUnitRevision;

static UnsignedS NUMAVG1   = 1;
static UnsignedS NUMAVG10  = 10; 
static UnsignedS NUMAVG100 = 100;

static BoolS ILEADSQ = true;
static BoolS QLEADSI = false;
static BoolS MainDAC = true;

static TMResultM CheckDigBBOffsetGain(UnsignedS1D &digOffset, FloatS1D &digForwardGain, RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, RFNHDigBBOffsetS digBBOffset, FloatS Fs, UnsignedS numPoints, UnsignedS numUtpAvgs, UnsignedS numDecRatio, BoolS printOffsetResults);
static TMResultM CheckDigBBRelativeAccuracy(UnsignedS1D &digOffset, FloatS1D &digForwardGain, RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, RFNHDigBBOffsetS digBBOffset, FloatS Fs, UnsignedS numPoints, UnsignedS numUtpAvgs, UnsignedS numDecRatio, BoolS printOffsetResults);



static StringS GetNHBoxString ( RFBrickS nhBrickEnum);
static StringS GetDigBBImpedanceString(RFNHDigBBImpedanceS digBBImpedance);
static StringS GetDigBBOffsetString (RFNHDigBBOffsetS digBBOffset);

    
enum SYNTH_POWER_LEVELS{
     M_4DBM = 0,  //source LO level
     M_1DBM = 1,
     P_2DBM = 2,
     P_5DBM = 3   //measure LO level
};        
    
   
bool debug_inventory = false;
 
BoolS InventoryCheck(const StringS ResourceName)
{
    if(debug_inventory) cout <<  "InventoryCheck( ResourceName=" << ResourceName << " )" << endl;
    BoolS ResourcePresent = false;
    BoolS ValidSlot;    
    for (int x=0; x < 255 ; x++) {    
        StringS1D SlotResource = SYS.GetHardwareType(x, ValidSlot);
        if(debug_inventory) cout << "slot " << x << " resource = " << SlotResource << endl;
        if (ValidSlot) {
            for (int y = 0; y < SlotResource.GetSize(); y++) {             
            if(debug_inventory) cout << "Slot " << x << " Resource " << y << " is = " << SlotResource[y] << endl;
                if (SlotResource[y] == ResourceName) {     
                    ResourcePresent = true;
                    return ResourcePresent; 
                } //end if		
            } //end for
        } // end ValidSlot		
        else
        {
            //cout << "Invalid slot" << endl;
        }		
    } //end for
    return ResourcePresent;
}
     
BoolS InventoryCheck(const StringS ResourceName, int slot)
{
    if(debug_inventory) cout <<  "InventoryCheck( ResourceName=" << ResourceName << "slot=" << slot << " )" <<endl;
    BoolS ResourcePresent = false;
    BoolS ValidSlot;    

    StringS1D SlotResource = SYS.GetHardwareType(slot, ValidSlot);
    if(debug_inventory) cout << "slot " << slot << " resource = " << SlotResource << endl;
    if (ValidSlot) {
        for (int y = 0; y < SlotResource.GetSize(); y++) {             
        if(debug_inventory) cout << "Slot " << slot << " Resource " << y << " is = " << SlotResource[y] << endl;
            if (SlotResource[y] == ResourceName) {     
                ResourcePresent = true;
                return ResourcePresent; 
            } //end if		
        } //end for
    } // end ValidSlot
    else
    {
        //cout << "Invalid slot" << endl;
    }		

    return ResourcePresent;
}
     
void InventoryDump()
{
    BoolS ValidSlot;    
    for (int x=0; x < 255 ; x++) {    
        StringS1D SlotResource = SYS.GetHardwareType(x, ValidSlot);
        cout << "slot " << x << " resource = " << SlotResource << endl;
        if (ValidSlot) {
            for (int y = 0; y < SlotResource.GetSize(); y++) {             
            cout << "Slot " << x << " Resource " << y << " is = " << SlotResource[y] << endl;
            } //end for
        } // end ValidSlot
    } //end for
}


static PinM testPin = "Slot216_DIG_1";  
static const StringS testPinArray[8] =       {"Slot216_RF_1","Slot216_RF_2","Slot216_RF_3","Slot216_RF_4","Slot217_RF_1","Slot217_RF_2","Slot217_RF_3","Slot217_RF_4"};  
static UnsignedS nhBrickIndex;   

// These become offsets to the base test ID defined in the localRegistry
static int checkFPGA_BaseTestID                                 = 0;    
static int checkBBMemory_BaseTestID                             = 0;       
static int checkReadPwrStats_BaseTestID                         = 0; 
static int checkSynthAdc_BaseTestID                             = 0;   
static int checkAwgAdc_BaseTestID                               = 0;   
static int checkSourceAdc_BaseTestID                            = 0;   
static int checkFemRmsDetector_BaseTestID                       = 0;  
static int checkDigADC_Bit_BaseTestID                           = 0;  
static int checkDigBBOffsetGain_BaseTestID                      = 0;  
static int checkLoopBackInternalParDiag_BaseTestID              = 0;  
static int checkLoopBackInternalParDiagPhaseNoise_BaseTestID    = 0; 
static int checkLoopBackInternalSingle_BaseTestID               = 0; 
static int checkAwgIQCables_BaseTestID                          = 0;  
static int checkSourceFilter_BaseTestID                         = 0;  
static int checkHighPassFilter_BaseTestID                       = 0;  
static int checkIO_BaseTestID                                   = 0;
static    StringS dlogNHBoxString;

void NighthawkChecker(PinML& nhPins)
{
    TMResultM   TestResult     = TM_PASS;
    TMResultM   TestResultBrick1 = TM_PASS;
    TMResultM   TestResultBrick2 = TM_PASS;
    BoolM       TestFailed     = false;
    BoolS       IsNighthawkThere;
    BoolS       IsDIGHBConnected = false;

    pDatalogger->useRegistry(localRegistry);

    pDatalogger->DLogTestMessage(0," ");
    pDatalogger->DLogTestMessage(0,"********************************************************************");  
    pDatalogger->DLogTestMessage(0,"**************      NightHawk Diagnostics     **********************");  
    pDatalogger->DLogTestMessage(0,"********************************************************************");  
    pDatalogger->DLogTestMessage(0," ");

    UnsignedS ADCword;
    FloatS    ADCfloat;
    ADCword = 0; //initialize

    ADCfloat= 0;
    UnsignedS PortNum;
    UnsignedS nhBrickIndex;
    bool nhBrickNum1Selected = false;
    bool nhBrickNum2Selected = false;

    StringS nhBrickString;

    // Print list of nhPins to be tested in this box
    int numPins = nhPins.GetNumPins();
    for( int p = 0; p < numPins; p++)
    {
        pDatalogger->DLogTestMessage(0,"\t"+nhPins[p].GetName());
    }
    pDatalogger->DLogTestMessage(0," ");
    
    static bool fp=false;
    if(fp){
        DSP.DriverCommand("LOG_OFF"); //LOG_ON
        RF.DriverCommand("LOG_OFF");
        RF.DriverCommand("WAVEFORM_DUMP_OFF");
        DSP.DriverCommand("WAVEFORM_DUMP_OFF");
        //DSP.DriverCommand("DUMP_STATUS");
        //RF.DriverCommand("DUMP_STATUS");
        //RF.DriverCommand("DUMP_SETUP")       
        //DSP.DriverCommand("IO_LOG_ON");
        //RF.DriverCommand(nhBrickEnum, "IO_LOG_OFF");
        //RFDIAG.EnableNighthawkLog();
       fp=false;
    }  
     
    UnsignedS nhckMonth, nhckDay, nhckYear, nhckHour, nhckMinute, nhckSecond; 
    TIME.GetDate(nhckMonth, nhckDay, nhckYear);
    TIME.GetTime(nhckHour, nhckMinute, nhckSecond);
    pDatalogger->DLogTestMessage(0,"\tProgram Date Time       = " + nhckYear + nhckMonth + nhckDay + " " + nhckHour + ":" + nhckMinute + ":" + nhckSecond);

    static StringS rfnhchkVersion = "1.1.25";

    StringS programFileName = SYS.GetProgramFileName();
    pDatalogger->DLogTestMessage(0,"\tProgram File Name       = " + programFileName);

	  StringS programPath = SYS.GetProgramPath();
    pDatalogger->DLogTestMessage(0,"\tProgram Path            = " + programPath);

	  StringS testerName = SYS.GetTesterName();
    pDatalogger->DLogTestMessage(0,"\tTester Name             = "+ testerName);
    
	  StringS testerOs   = SYS.GetTesterOS();
    pDatalogger->DLogTestMessage(0,"\tTester Operating System = " + testerOs);
    
	  StringS headType   = SYS.GetTestHeadType();
    pDatalogger->DLogTestMessage(0,"\tTester Type             = " + headType);

    pDatalogger->DLogTestMessage(0," ");
    IsNighthawkThere = RFDIAG.IsNighthawkCPIn();
    pDatalogger->DLogTestMessage(0,"\tNighthawk CPIn present " + StringS(IsNighthawkThere ? "TRUE" : "FALSE"));

    TestResult |= DLOG.Value(UnsignedS((bool)IsNighthawkThere), 1 , 1,  UTL_VOID, "NightHawk CPIn Present", "NullBin", TestFailed, UTL_VOID);

int slotNum =1;
int hilimit =1;
int lolimit =1;
int target =1;

    if(TestFailed == true) //stop program if Nighthawk not present
    {
        if(SYS.TesterSimulated() == false)
            TestStatus = TM_PASS;
            return;
    }

    /* Check how many Nighthawks */
	BoolS RFNH_BRICK_1_PRESENT = InventoryCheck("rfnh_brick_1") | InventoryCheck("RFNH", 216);
    pDatalogger->DLogTestMessage(0,"\tNighthawk Brick 1 present " + StringS(RFNH_BRICK_1_PRESENT ? "TRUE" : "FALSE"));
        
	BoolS RFNH_BRICK_2_PRESENT = InventoryCheck("rfnh_brick_2") | InventoryCheck("RFNH", 217);
    pDatalogger->DLogTestMessage(0,"\tNighthawk Brick 2 present " + StringS(RFNH_BRICK_2_PRESENT ? "TRUE" : "FALSE"));

    if((RFNH_BRICK_1_PRESENT) && (RFNH_BRICK_2_PRESENT))
        numBricks = 2;
    else if((RFNH_BRICK_1_PRESENT) || (RFNH_BRICK_2_PRESENT))
        numBricks = 1;
    else
        numBricks = 0;

    pDatalogger->DLogTestMessage(0,"\tNighthawk Bricks present " + CONV.UnsignedToString(numBricks));
    
    //*******************************************************************************************************************************
    // DIGHB Inventory Check
    //*******************************************************************************************************************************

    // Is DIGHB there ( ie...and is it connected to NH)
    //IsDIGHBConnected = InventoryCheck("rfnh_brick_1") | InventoryCheck("DIGHB", 28);
    BoardInfoStruct Info;
    PinML allDIGHBpins("ALL_DIGHB");
    if (allDIGHBpins.ValidGroup())
    {
        IntM slotM = allDIGHBpins[0].GetSlotNumber();
        int hbSlot = slotM[SITE_1].GetScalarValue();
        Info = SYS.TesterBoardInfo( TESTHEAD_CRATE, hbSlot, IsDIGHBConnected );
        //Info = SYS.TesterBoardInfo( TESTHEAD_CRATE, 28, IsDIGHBConnected );
    }

    if(SYS.TesterSimulated())
    {
        IsDIGHBConnected = true;
    }

    pDatalogger->DLogTestMessage(0,"\tHummingbird Digitizer present " + StringS( IsDIGHBConnected ? "TRUE" : "FALSE"));
    pDatalogger->DLogTestMessage(0," "); 
    if(IsDIGHBConnected)
    {
        pDatalogger->DLogTestMessage(0,"********************************************************************");
        pDatalogger->DLogTestMessage(0,"DIGHB Part Numbers, Serial Numbers and Revision Numbers ");
        pDatalogger->DLogTestMessage(0,"********************************************************************");
        pDatalogger->DLogTestMessage(0, "\tHummingbird PartNum    = " + Info.Prefix+"-"+Info.PartNumber+"-"+Info.Variation);
        //pDatalogger->DLogTestMessage(0, "\tHummingbird PPrefix     = " + Info.Prefix);
        //pDatalogger->DLogTestMessage(0, "\tHummingbird PPartNumber = " + Info.PartNumber);
        //pDatalogger->DLogTestMessage(0, "\tHummingbird PVariation  = " + Info.Variation);
        pDatalogger->DLogTestMessage(0, "\tHummingbird PRevision   = " + Info.Revision);
        pDatalogger->DLogTestMessage(0, "\tHummingbird PSerialNum  = " + Info.SerialNumber);
        //pDatalogger->DLogTestMessage(0, "\tHummingbird PPartName   = " + Info.PartName);
    } // if( IsDIGHBConnected)
    
    // Determine which bricks are selected to test
    PinML pinBk1Rf1, pinBk1Rf2, pinBk1Rf3, pinBk1Rf4;
    PinML pinBk1Dig1, pinBk1Dig2, pinBk1Dig3, pinBk1Dig4;
    PinML pinBk1Awg1, pinBk1Awg2, pinBk1Awg3, pinBk1Awg4;
    PinML pinBk1Clk;
    PinML pinBk2Rf1, pinBk2Rf2, pinBk2Rf3, pinBk2Rf4;
    PinML pinBk2Dig1, pinBk2Dig2, pinBk2Dig3, pinBk2Dig4;
    PinML pinBk2Awg1, pinBk2Awg2, pinBk2Awg3, pinBk2Awg4;
    PinML pinBk2Clk;
    if(RFNH_BRICK_1_PRESENT)
    {
        pinBk1Rf1 = "Slot216_RF_1";
        pinBk1Rf2 = "Slot216_RF_2";
        pinBk1Rf3 = "Slot216_RF_3";
        pinBk1Rf4 = "Slot216_RF_4";
        pinBk1Dig1 = "Slot216_DIG_1";
        pinBk1Dig2 = "Slot216_DIG_2";
        pinBk1Dig3 = "Slot216_DIG_3";
        pinBk1Dig4 = "Slot216_DIG_4";
        pinBk1Awg1 = "Slot216_AWG_1";
        pinBk1Awg2 = "Slot216_AWG_2";
        pinBk1Awg3 = "Slot216_AWG_3";
        pinBk1Awg4 = "Slot216_AWG_4";
        pinBk1Clk = "Slot216_CLK_1";        
        if( nhPins.HasIntersection(pinBk1Rf1) ||
            nhPins.HasIntersection(pinBk1Rf2) ||
            nhPins.HasIntersection(pinBk1Rf3) ||
            nhPins.HasIntersection(pinBk1Rf4) ||

            nhPins.HasIntersection(pinBk1Dig1) ||
            nhPins.HasIntersection(pinBk1Dig2) ||
            nhPins.HasIntersection(pinBk1Dig3) ||
            nhPins.HasIntersection(pinBk1Dig4) ||

            nhPins.HasIntersection(pinBk1Awg1) ||
            nhPins.HasIntersection(pinBk1Awg2) ||
            nhPins.HasIntersection(pinBk1Awg3) ||
            nhPins.HasIntersection(pinBk1Awg4) ||

            nhPins.HasIntersection(pinBk1Clk)  )
        {
            nhBrickNum1Selected =  true;
        }        
    }
    if(RFNH_BRICK_2_PRESENT)
    {
        pinBk2Rf1 = "Slot217_RF_1";
        pinBk2Rf2 = "Slot217_RF_2";
        pinBk2Rf3 = "Slot217_RF_3";
        pinBk2Rf4 = "Slot217_RF_4";
        pinBk2Dig1 = "Slot217_DIG_1";
        pinBk2Dig2 = "Slot217_DIG_2";
        pinBk2Dig3 = "Slot217_DIG_3";
        pinBk2Dig4 = "Slot217_DIG_4";
        pinBk2Awg1 = "Slot217_AWG_1";
        pinBk2Awg2 = "Slot217_AWG_2";
        pinBk2Awg3 = "Slot217_AWG_3";
        pinBk2Awg4 = "Slot217_AWG_4";
        pinBk2Clk = "Slot217_CLK_1";
        if( nhPins.HasIntersection(pinBk2Rf1) ||
            nhPins.HasIntersection(pinBk2Rf2) ||
            nhPins.HasIntersection(pinBk2Rf3) ||
            nhPins.HasIntersection(pinBk2Rf4) ||

            nhPins.HasIntersection(pinBk2Dig1) ||
            nhPins.HasIntersection(pinBk2Dig2) ||
            nhPins.HasIntersection(pinBk2Dig3) ||
            nhPins.HasIntersection(pinBk2Dig4) ||

            nhPins.HasIntersection(pinBk2Awg1) ||
            nhPins.HasIntersection(pinBk2Awg2) ||
            nhPins.HasIntersection(pinBk2Awg3) ||
            nhPins.HasIntersection(pinBk2Awg4) ||

            nhPins.HasIntersection(pinBk2Clk)  )
        {
            nhBrickNum2Selected =  true;
        }        
    }

    // Loop through the bricks
    for( nhBrickIndex=0; nhBrickIndex<numBricks; ++nhBrickIndex)
    {
       const char* zdigHBPins = NULL;        
       if(nhBrickIndex==0 && nhBrickNum1Selected)
       {
            nhBrickEnum = RF_BRICK_1;
            rfNHPins = "Slot216_RF_1+Slot216_RF_2+Slot216_RF_3+Slot216_RF_4";
            digNHPins = "Slot216_DIG_1+Slot216_DIG_2+Slot216_DIG_3+Slot216_DIG_4";

            if( IsDIGHBConnected)
            {
                digHBPins = allDIGHBpins; 
            }
            PortNumIndex = 0;
            DigNumIndex  = 0;
            testPin = "Slot216_RF_1";
        }
        else if(nhBrickIndex==1 &&  nhBrickNum2Selected)
        {
            nhBrickEnum = RF_BRICK_2;
            rfNHPins = "Slot217_RF_1+Slot217_RF_2+Slot217_RF_3+Slot217_RF_4";
            digNHPins = "Slot217_DIG_1+Slot217_DIG_2+Slot217_DIG_3+Slot217_DIG_4";

            if( IsDIGHBConnected)
            {
                digHBPins = allDIGHBpins; 
            }
            PortNumIndex = 4;
            DigNumIndex  = 4;
            testPin = "Slot217_RF_1";
        }
        else
        {
            // no brick selected for this nhbrickIndex
            continue;
        }

        dlogNHBoxString = GetNHBoxString(nhBrickEnum);

        pDatalogger->DLogTestMessage(0," "); 
        pDatalogger->DLogTestMessage(0,"************************************************************");
        pDatalogger->DLogTestMessage(0,"Inventory  " + nhBrickEnum);
        pDatalogger->DLogTestMessage(0,"************************************************************");
            
        pDatalogger->DLogTestMessage(0,"********************************************************************");
        pDatalogger->DLogTestMessage(0,"\tNighthawk Part Numbers, Serial Numbers and Revision Numbers ");
        pDatalogger->DLogTestMessage(0,"********************************************************************");
        CpinRev = RFDIAG.GetNighthawkCpinRev(nhBrickEnum);
        pDatalogger->DLogTestMessage(0,"\tNighthawk CPIn        Revision      " + CpinRev);    
        pDatalogger->DLogTestMessage(0," ");

       RFDIAG.GetNighthawkUnitInfo(nhBrickEnum, nhUnitPartNumber, nhUnitSerialNumber, nhUnitRevision);
       pDatalogger->DLogTestMessage(0,"\tNighthawk Part Number " + nhUnitPartNumber);
       pDatalogger->DLogTestMessage(0,"\tNighthawk Serial Number " + nhUnitSerialNumber);
       pDatalogger->DLogTestMessage(0,"\tNighthawk Revision " + nhUnitRevision);
       pDatalogger->DLogTestMessage(0," ");

       RFDIAG.GetNighthawkBaseBoardInfo(nhBrickEnum, baseboardPartNumber, baseboardSerialNumber, baseboardRevision); 
        pDatalogger->DLogTestMessage(0,"\tNighthawk Baseboard   Part   Number " + baseboardPartNumber);    
        pDatalogger->DLogTestMessage(0,"\tNighthawk Baseboard   Serial Number " + baseboardSerialNumber);    
        pDatalogger->DLogTestMessage(0,"\tNighthawk Baseboard   Revision      " + baseboardRevision);    

        TestResult |= CheckBoardInfo();
 

        //execution based on characterisation parameters
        if(bEnableAllTests || bEnableFPGATests)
           TestResult |= CheckFPGA();

StringS rfTitle;

        // NH/BroadCom
        if(bEnableAllTests || bEnableDIGHBFpgaRevCheck)
        {
            if(IsDIGHBConnected)
            {
               rfTitle = "RFNH Check DIGHB FPGA Revision";
               pDatalogger->DLogTestTitle(rfTitle);
               TestResult |= CheckDIGHBFpgaRev();
           }
        }

        if(bEnableAllTests || bEnableDIGHBTemperatureCheck)
        {
            if(IsDIGHBConnected)
            {
               rfTitle = "RFNH Check DIGHB Temperature";
               pDatalogger->DLogTestTitle(rfTitle);
               TestResult |= CheckDIGHBTemperature();
           }
        }

        if(bEnableAllTests || bEnableDIGHBPowerMonitorsCheck)
        {
            if(IsDIGHBConnected)
            {
               rfTitle = "RFNH Check DIGHB Power Monitors";
               pDatalogger->DLogTestTitle(rfTitle);
               TestResult |= CheckDIGHBPowerMonitors();
           }
        }

        if(bEnableAllTests || bEnableDIGHBRegistersCheck)
        {
            if(IsDIGHBConnected)
            {
               rfTitle = "RFNH Check DIGHB Registers";
               pDatalogger->DLogTestTitle(rfTitle);
               TestResult |= CheckDIGHBRegisters();
           }
        }

        if(bEnableAllTests || bEnableDIGHBMemoryCheck)
        {
            if(IsDIGHBConnected)
            {
               rfTitle = "RFNH Check DIGHB Memory";
               pDatalogger->DLogTestTitle(rfTitle);
               TestResult |= CheckDIGHBMemory();
           }
        }

        if(bEnableAllTests || bEnableDIGHBAdcCheck)
        {
            if(IsDIGHBConnected)
            {
               rfTitle = "RFNH Check DIGHB ADC";
               pDatalogger->DLogTestTitle(rfTitle);
               TestResult |= CheckDIGHBAdc();
           }
        }

        if(bEnableAllTests || bEnableDIGHBConnectionCheck)
        {
            if(IsDIGHBConnected)
            {
               rfTitle = "RFNH Check DIGHB Connection";
               pDatalogger->DLogTestTitle(rfTitle);
               TestResult |= CheckDIGHBConnection(nhBrickIndex);
           }
        }

        if(bEnableAllTests || bEnableDIGHBSamplesCheck)
        {
            if(IsDIGHBConnected)
            {
               rfTitle = "RFNH Check DIGHB Samples";
               pDatalogger->DLogTestTitle(rfTitle);
               TestResult |= CheckDIGHBSamples(nhBrickIndex);
           }
        }

        if(bEnableAllTests || bEnableDIGHBFiltersCheck)
        {
            if(IsDIGHBConnected)
            {
               rfTitle = "RFNH Check DIGHB Filters";
               pDatalogger->DLogTestTitle(rfTitle);
               TestResult |= CheckDIGHBFilters(nhBrickIndex);
           }
        }

        if(bEnableAllTests || bEnableDIGHBSyncBusCheck)
        {
            if(IsDIGHBConnected)
            {
               rfTitle = "RFNH Check DIGHB SyncBus";
               pDatalogger->DLogTestTitle(rfTitle);
               TestResult |= CheckDIGHBSyncBus(nhBrickIndex);
           }
        }
        BoolM fullMemTest;

        if(bEnableAllTests || bEnableBaseBandMemoryCheck)
        {
        
           if(bExtendedMemoryCheck==true)
               TestResult |= CheckBaseboardMemory(256, 512); //these are in blocks of Mb for AWG and DIG respectively
           else
               TestResult |= CheckBaseboardMemory(1, 1); 
        }

        if(bEnableAllTests || bEnablePowerStatsCheck) 
           TestResult |= NighthawkReadPowerStats();

        if(bEnableAllTests || bEnableSynthAdcCheck)
            TestResult |= CheckSynthAdc();

        if(bEnableAllTests ||  bEnableAwgAdcCheck) 
            TestResult |= CheckAwgAdc();

        if(bEnableAllTests || bEnableSourceAdcCheck) 
            TestResult |= CheckSourceAdc();         
 
        if(bEnableAllTests || bEnableFemRmsDetectorCheck)
        {
           rfTitle = "RFNH Check Fem Rms Detector";
        
            pDatalogger->DLogTestTitle( rfTitle );
            testID = checkFemRmsDetector_BaseTestID;   
            TestResult |= CheckFemRmsDet(300e6);
            TestResult |= CheckFemRmsDet(500e6);
            TestResult |= CheckFemRmsDet(900e6);
            TestResult |= CheckFemRmsDet(1.0e9);
            TestResult |= CheckFemRmsDet(1.2e9);
            TestResult |= CheckFemRmsDet(2.0e9);
            TestResult |= CheckFemRmsDet(2.2e9);
            TestResult |= CheckFemRmsDet(2.4e9);
            TestResult |= CheckFemRmsDet(3.0e9);
            TestResult |= CheckFemRmsDet(5.2e9);
            TestResult |= CheckFemRmsDet(5.8e9);
         }


        if(bEnableAllTests || bEnableDigADCBitsCheck)
        {
                      //check digitizer   
            rfTitle = "RFNH Check Dig ADC Bits";
            pDatalogger->DLogTestTitle( rfTitle );
            testID = checkDigADC_Bit_BaseTestID; 
            TestResult |= CheckDigAdcBitsDiag(125e6 , 512*1024, 1,  1); //check at max sampling rate   
            TestResult |= CheckDigAdcBitsDiag(125e6 , 512*1024, 10, 1);  
            TestResult |= CheckDigAdcBitsDiag(125e6 , 512*1024, 1,  256);    
            TestResult |= CheckDigAdcBitsDiag(50e6  , 512*1024, 1,  1); //check at min sampling rate   
            TestResult |= CheckDigAdcBitsDiag(50e6  , 512*1024, 10, 1);   
            TestResult |= CheckDigAdcBitsDiag(50e6  , 512*1024, 1,  256);   
        
        }

        if(bEnableAllTests || bEnableDigBBOffsetGainCheck)
        {
                   //check digitizer   
            rfTitle = "RFNH Check Dig BB Offset Gain";
            pDatalogger->DLogTestTitle( rfTitle );
            testID = checkDigBBOffsetGain_BaseTestID; 
            UnsignedS1D digOffset(MaxDigChan);
            FloatS1D    digForwardGain(MaxDigChan);
            TestResult |= CheckDigBBOffsetGain(digOffset, digForwardGain, NH_BB_GAIN_1P55, NH_BB_HIZ, NH_BB_GND, 102.4e6, 64*1024, 1, 1, true);
            TestResult |= CheckDigBBOffsetGain(digOffset, digForwardGain, NH_BB_GAIN_4,    NH_BB_HIZ, NH_BB_GND, 102.4e6, 64*1024, 1, 1, true);
            TestResult |= CheckDigBBOffsetGain(digOffset, digForwardGain, NH_BB_GAIN_16,   NH_BB_HIZ, NH_BB_GND, 102.4e6, 64*1024, 1, 1, true);
            TestResult |= CheckDigBBOffsetGain(digOffset, digForwardGain, NH_BB_GAIN_1P55, NH_BB_LOZ, NH_BB_GND, 102.4e6, 64*1024, 1, 1, true);
            TestResult |= CheckDigBBOffsetGain(digOffset, digForwardGain, NH_BB_GAIN_4,    NH_BB_LOZ, NH_BB_GND, 102.4e6, 64*1024, 1, 1, true);
            TestResult |= CheckDigBBOffsetGain(digOffset, digForwardGain, NH_BB_GAIN_16,   NH_BB_LOZ, NH_BB_GND, 102.4e6, 64*1024, 1, 1, true); 
        }


        if((bEnableAllTests) &&  (bDigPhaseLevelCheck))       //Only run if enabled SPR167625
        {
            //check digitizer   
            rfTitle = "RFNH Check Dig BB Relative Gain";
            pDatalogger->DLogTestTitle( rfTitle );
            testID = checkDigBBOffsetGain_BaseTestID; 
            UnsignedS1D digOffset(MaxDigChan);
            FloatS1D    digForwardGain(MaxDigChan);

            TestResult |= CheckDigBBRelativeAccuracy(digOffset, digForwardGain, NH_BB_GAIN_1P55, NH_BB_HIZ, NH_BB_GND, 102.4e6, 64*1024, 1, 1, true);
            TestResult |= CheckDigBBRelativeAccuracy(digOffset, digForwardGain, NH_BB_GAIN_4,    NH_BB_HIZ, NH_BB_GND, 102.4e6, 64*1024, 1, 1, true);
            TestResult |= CheckDigBBRelativeAccuracy(digOffset, digForwardGain, NH_BB_GAIN_16,   NH_BB_HIZ, NH_BB_GND, 102.4e6, 64*1024, 1, 1, true);
            TestResult |= CheckDigBBRelativeAccuracy(digOffset, digForwardGain, NH_BB_GAIN_1P55, NH_BB_LOZ, NH_BB_GND, 102.4e6, 64*1024, 1, 1, true);
            TestResult |= CheckDigBBRelativeAccuracy(digOffset, digForwardGain, NH_BB_GAIN_4,    NH_BB_LOZ, NH_BB_GND, 102.4e6, 64*1024, 1, 1, true);
            TestResult |= CheckDigBBRelativeAccuracy(digOffset, digForwardGain, NH_BB_GAIN_16,   NH_BB_LOZ, NH_BB_GND, 102.4e6, 64*1024, 1, 1, true); 
        }






        if(bEnableAllTests || bEnableDigIFCheck) 
        {
            rfTitle = "RFNH Check Dig IF";
            pDatalogger->DLogTestTitle( rfTitle );
           TestResult |= CheckDigIF(102.4e6, 64*1024, 1, 1);  
        }
      
        if(bEnableAllTests || bEnableLBInternalParallelCheck)
        {
          rfTitle = "RFNH Check Loop Back Internal Parallel Diag";
          pDatalogger->DLogTestTitle( rfTitle );
          testID = checkLoopBackInternalParDiag_BaseTestID; 
       
           //Internal LoopBack
           pDatalogger->DLogTestMessage(0," ");

           pDatalogger->DLogTestMessage(0,"NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 "+ CONV.FloatToString(FloatS(300e6)));
           TestResult |= LoopBackInternalParDiag(300e6, 4.096e6, 100.0*1.024e6, 128*1024, 1, 1, 0);    

           pDatalogger->DLogTestMessage(0,"NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 "+ CONV.FloatToString(FloatS(900e6)));
           TestResult |= LoopBackInternalParDiag(900e6, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0);    

           pDatalogger->DLogTestMessage(0,"NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP10 "+ CONV.FloatToString(FloatS(900e6)));
           TestResult |= LoopBackInternalParDiag(900e6, 20e6, 100.0*1.024e6, 128*1024, 10, 1, 0);    
    
           //diag code, min sample rate
           pDatalogger->DLogTestMessage(0,"NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 DecRatio 1 Fs=50MHz"+ CONV.FloatToString(FloatS(900e6)));
           TestResult |= LoopBackInternalParDiag(900e6, 4e6, 50e6, 128*1024, 1, 1, 0);    

           pDatalogger->DLogTestMessage(0,"NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 DecRatio 1 Fs=62.5MHz"+ CONV.FloatToString(FloatS(900e6)));
           TestResult |= LoopBackInternalParDiag(900e6, 4e6, 62.5e6, 128*1024, 1, 1, 0);    

           //diag code, max sample rate
           pDatalogger->DLogTestMessage(0,"NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 DecRatio 1 Fs=125MHz"+ CONV.FloatToString(FloatS(900e6)));
           TestResult |= LoopBackInternalParDiag(900e6, 4e6, 125e6, 128*1024, 1, 1, 0);    

           //diag code, max sample rate, decimation ratio 2
           pDatalogger->DLogTestMessage(0,"NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 DecRatio 2 Fs-125MHz"+ CONV.FloatToString(FloatS(900e6)));
           TestResult |= LoopBackInternalParDiag(900e6, 4e6, 125e6, 128*1024, 1, 2, 0);    

           //diag code using DDC
           pDatalogger->DLogTestMessage(0,"NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 DecRatio 2 DDC "+ CONV.FloatToString(FloatS(900e6)));
           TestResult |= LoopBackInternalParDiag(900e6, 4e6, 100.0*1.024e6, 128*1024, 1, 2, 4e6);    

           //diag code using DDC
           pDatalogger->DLogTestMessage(0,"NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP10 DecRatio 2 DDC "+ CONV.FloatToString(FloatS(900e6)));
           TestResult |= LoopBackInternalParDiag(900e6, 4e6, 100.0*1.024e6, 128*1024, 10, 2, 4e6);    

           //diag code using DDC
           pDatalogger->DLogTestMessage(0,"NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP10 DecRatio 4 DDC "+ CONV.FloatToString(FloatS(900e6)));
           TestResult |= LoopBackInternalParDiag(900e6, 4e6, 100.0*1.024e6, 128*1024, 10, 4, 4e6);    

           //diag code using DDC
           DLOG.Text("NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP10 DecRatio 8 DDC "+ CONV.FloatToString(FloatS(900e6)));
           TestResult |= LoopBackInternalParDiag(900e6, 1e6, 100.0*1.024e6, 128*1024, 10, 8, 1e6);    

           //diag code using DDC
           pDatalogger->DLogTestMessage(0,"NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP10 DecRatio 16 DDC "+ CONV.FloatToString(FloatS(900e6)));
           TestResult |= LoopBackInternalParDiag(900e6, 1e6, 100.0*1.024e6, 128*1024, 10, 16, 1e6);    

           //2.2Ghz
           pDatalogger->DLogTestMessage(0,"NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 DecRatio 2 DDC "+ CONV.FloatToString(FloatS(2.2e9)));
           TestResult |= LoopBackInternalParDiag(2.2e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0);    

           pDatalogger->DLogTestMessage(0,"NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 DecRatio 2 DDC "+ CONV.FloatToString(FloatS(2.2e9)));
           TestResult |= LoopBackInternalParDiag(2.2e9, 20e6, 100.0*1.024e6, 128*1024, 1, 2, 20e6);    

           //2.4Ghz
           pDatalogger->DLogTestMessage(0,"NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 DecRatio 1 DDC "+ CONV.FloatToString(FloatS(2.4e9)));
           TestResult |= LoopBackInternalParDiag(2.4e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0);    

           pDatalogger->DLogTestMessage(0,"NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 DecRatio 2 DDC "+ CONV.FloatToString(FloatS(2.4e9)));
           TestResult |= LoopBackInternalParDiag(2.4e9, 20e6, 100.0*1.024e6, 128*1024, 1, 2, 20e6);    

           //3.0Ghz
           pDatalogger->DLogTestMessage(0,"NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 DecRatio 1 DDC "+ CONV.FloatToString(FloatS(3e9)));
           TestResult |= LoopBackInternalParDiag(3e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0);    

           //3.5Ghz
           pDatalogger->DLogTestMessage(0,"NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 DecRatio 1 DDC "+ CONV.FloatToString(FloatS(3.5e9)));
           TestResult |= LoopBackInternalParDiag(3.5e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0);    

 
           //5.2Ghz
           pDatalogger->DLogTestMessage(0,"NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 DecRatio 1 DDC "+ CONV.FloatToString(FloatS(5.2e9)));
           TestResult |= LoopBackInternalParDiag(5.2e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0);    
           
           pDatalogger->DLogTestMessage(0,"NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 DecRatio 2 DDC "+ CONV.FloatToString(FloatS(5.2e9)));
           TestResult |= LoopBackInternalParDiag(5.2e9, 20e6, 100.0*1.024e6, 128*1024, 1, 2, 20e6);    

           //5.8Ghz
           pDatalogger->DLogTestMessage(0,"NH Loopback Parallel Diag - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz -RX NoFilter UTP1 DecRatio 1 DDC "+ CONV.FloatToString(FloatS(5.8e9)));
           TestResult |= LoopBackInternalParDiag(5.8e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0);    
        }

        if(bEnableAllTests || bEnableLBInternalParallelPhaseNoiseCheck)
        {

             rfTitle = "RFNH Check Loop Back Internal Parallel Diag Phase Noise";
             pDatalogger->DLogTestTitle( rfTitle );
             testID = checkLoopBackInternalParDiagPhaseNoise_BaseTestID; 

              pDatalogger->DLogTestMessage(0,"NH Loopback Phase Noise");       
              TestResult |= LoopBackInternalParDiagPhaseNoise(900e6, 4.096e6, 50e6, 128*1024, 1, 0);
              TestResult |= LoopBackInternalParDiagPhaseNoise(900e6, 4.096e6, 50e6, 128*1024, 2, 0);
              TestResult |= LoopBackInternalParDiagPhaseNoise(900e6, 4.096e6, 62.5e6, 128*1024, 1, 0);
              TestResult |= LoopBackInternalParDiagPhaseNoise(900e6, 4.096e6, 62.5e6, 128*1024, 2, 0);
              TestResult |= LoopBackInternalParDiagPhaseNoise(900e6, 4.096e6, 125e6, 128*1024, 1, 0);
              TestResult |= LoopBackInternalParDiagPhaseNoise(900e6, 4.096e6, 125e6, 128*1024, 2, 0);
              
              TestResult |= LoopBackInternalParDiagPhaseNoise(900e6, 20e6, 102.4e6, 128*1024, 1, 0);        
              TestResult |= LoopBackInternalParDiagPhaseNoise(2.4e9, 20e6, 102.4e6, 128*1024, 1, 0);
              TestResult |= LoopBackInternalParDiagPhaseNoise(5.2e9, 20e6, 102.4e6, 128*1024, 1, 0);

        }

        if(bEnableAllTests || bEnableLBInternalSingleCheck)
        {
             rfTitle = "RFNH Check Loop Back Internal Single";
             pDatalogger->DLogTestTitle( rfTitle );
             testID = checkLoopBackInternalSingle_BaseTestID; 

              //loopback, measure 1 port path at a time
              //900MHz loopback
              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 200MHz -RX NoFilter...." + CONV.FloatToString(FloatS(900e6)));
              TestResult |= LoopBackInternalSingle(900e6, 20e6, 100.0*1.024e6, 128*1024, 1, 2, 20e6, SRC_GAIN_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_200_MHZ, DISC_NO_FILTER);
       
              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Gain-Gain Filter 50MHz - Receive Thru-Gain IF Filter 200MHz -RX NoFilter...." + CONV.FloatToString(FloatS(900e6)));
              TestResult |= LoopBackInternalSingle(900e6, 20e6, 100.0*1.024e6, 128*1024, 1, 2, 20e6, SRC_GAIN_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_GAIN, IF_LPF_200_MHZ, DISC_NO_FILTER);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Gain-Gain Filter 50MHz - Receive Gain-Thru IF Filter 200MHz -RX NoFilter...." + CONV.FloatToString(FloatS(900e6)));
              TestResult |= LoopBackInternalSingle(900e6, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_THRU, IF_LPF_200_MHZ, DISC_NO_FILTER);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Gain-Gain Filter 50MHz - Receive Thru-Thru IF Filter 200MHz -RX NoFilter...." + CONV.FloatToString(FloatS(900e6)));
              TestResult |= LoopBackInternalSingle(900e6, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_THRU, IF_LPF_200_MHZ, DISC_NO_FILTER);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Gain-Gain Filter Bypass - Receive Gain-Gain IF Filter 65MHz- RX NoFilter...." + CONV.FloatToString(FloatS(900e6)));
              TestResult |= LoopBackInternalSingle(900e6, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_LF, RF_I_FILTER_BYPASS, RF_Q_FILTER_BYPASS, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_NO_FILTER);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Thru-Gain Filter 50MHz -Receive Gain-Gain IF Filter 200MHz -RX NoFilter...." + CONV.FloatToString(FloatS(900e6)));
              TestResult |= LoopBackInternalSingle(900e6, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_THRU_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_200_MHZ, DISC_NO_FILTER);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Thru-Thru Filter 50MHz -Receive Gain-Gain IF Filter 200MHz -RX NoFilter...." + CONV.FloatToString(FloatS(900e6)));
              TestResult |= LoopBackInternalSingle(900e6, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_THRU_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_200_MHZ, DISC_NO_FILTER);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Thru-Gain Filter 50MHz -Receive Thru-Gain IF Filter 200MHz -RX NoFilter...." + CONV.FloatToString(FloatS(900e6)));
              TestResult |= LoopBackInternalSingle(900e6, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_THRU_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_GAIN, IF_LPF_200_MHZ, DISC_NO_FILTER);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Thru-Gain Filter 50MHz -Receive Gain-Thru IF Filter 200MHz -RX NoFilter...." + CONV.FloatToString(FloatS(900e6)));
              TestResult |= LoopBackInternalSingle(900e6, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_THRU_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_THRU, IF_LPF_200_MHZ, DISC_NO_FILTER);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Thru-Gain Filter Bypass - Receive Gain-Gain IF Filter 65MHz- RX NoFilter...." + CONV.FloatToString(FloatS(900e6)));
              TestResult |= LoopBackInternalSingle(900e6, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_THRU_GAIN_LF, RF_I_FILTER_BYPASS, RF_Q_FILTER_BYPASS, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_NO_FILTER);
              
              //2.2GHz loopback
              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.2e9)));
              TestResult |= LoopBackInternalSingle(2.2e9, 20e6, 100.0*1.024e6, 128*1024, 1, 2, 20e6, SRC_GAIN_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);
        
              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Thru-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.2e9)));
              TestResult |= LoopBackInternalSingle(2.2e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_THRU_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Thru-Thru Filter 50MHz - Receive Gain-Gain IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.2e9)));
              TestResult |= LoopBackInternalSingle(2.2e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_THRU_THRU, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Gain-Gain Filter 50e6 - Receive Thru-Gain IF Filter 65e6 - RX hpf1p6...." + CONV.FloatToString(FloatS(2.2e9)));
              TestResult |= LoopBackInternalSingle(2.2e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Gain-Gain Filter 50MHz - Receive Gain-Thru IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.2e9)));
              TestResult |= LoopBackInternalSingle(2.2e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_THRU, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Gain-Gain Filter 50MHZ - Receive Thru-Thru IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.2e9)));
              TestResult |= LoopBackInternalSingle(2.2e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_THRU, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Thru-Gain Filter 50MHz - Receive Thru-Gain IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.2e9)));
              TestResult |= LoopBackInternalSingle(2.2e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_THRU_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);
              
              //2.4GHz loopback
              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.4e9)));
              TestResult |= LoopBackInternalSingle(2.4e9, 20e6, 100.0*1.024e6, 128*1024, 1, 2, 20e6, SRC_GAIN_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Gain-Gain Filter 50MHz - Receive Thru-Gain IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.4e9)));
              TestResult |= LoopBackInternalSingle(2.4e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Thru-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.4e9)));
              TestResult |= LoopBackInternalSingle(2.4e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_THRU_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Thru-Thru Filter 50MHz - Receive Gain-Gain IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.4e9)));
              TestResult |= LoopBackInternalSingle(2.4e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_THRU_THRU, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Thru-Gain Filter 50MHz - Receive Thru-Gain IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.4e9)));
              TestResult |= LoopBackInternalSingle(2.4e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_THRU_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Thru-Gain Filter 50MHz - Receive Gain-Thru IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(2.4e9)));
              TestResult |= LoopBackInternalSingle(2.4e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_THRU_GAIN_LF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_THRU, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

              //5.2e9 loopback
              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Gain-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz - RX hpf3p1...." + CONV.FloatToString(FloatS(5.2e9)));
              TestResult |= LoopBackInternalSingle(5.2e9, 20e6, 100.0*1.024e6, 128*1024, 1, 2, 20e6, SRC_GAIN_GAIN_HF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Thru-Gain Filter 50MHz - Receive Gain-Gain IF Filter 65MHz - RX hpf3p1...." + CONV.FloatToString(FloatS(5.2e9)));
              TestResult |= LoopBackInternalSingle(5.2e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_THRU_GAIN_HF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Thru-Thru Filter 50MHz - Receive Gain-Gain IF Filter 65MHz - RX hpf3p1...." + CONV.FloatToString(FloatS(5.2e9)));
              TestResult |= LoopBackInternalSingle(5.2e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_THRU_THRU, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Gain-Gain Filter 50MHz - Receive Thru-Gain IF Filter 65MHz - RX hpf3p1...." + CONV.FloatToString(FloatS(5.2e9)));
              TestResult |= LoopBackInternalSingle(5.2e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_HF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Gain-Gain Filter 50MHZ - Receive Gain-Thru IF Filter 65MHz - RX hpf3p1...." + CONV.FloatToString(FloatS(5.2e9)));
              TestResult |= LoopBackInternalSingle(5.2e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_HF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_THRU, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Gain-Gain Filter 50MHz - Receive Thru-Thru IF Filter 65MHz - RX hpf3p1...." + CONV.FloatToString(FloatS(5.2e9)));
              TestResult |= LoopBackInternalSingle(5.2e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_HF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_THRU, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Thru-Gain Filter 50MHZ - Receive Thru-Gain IF Filter 65MHz - RX hpf3p1...." + CONV.FloatToString(FloatS(5.2e9)));
              TestResult |= LoopBackInternalSingle(5.2e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_THRU_GAIN_HF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Gain-Gain Filter 50MHz - Receive Thru-Gain IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(5.2e9)));
              TestResult |= LoopBackInternalSingle(5.2e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_HF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);

              pDatalogger->DLogTestMessage(0,"NH Loopback - Source Gain-Gain Filter 50MHz - Receive Gain-Thru IF Filter 65MHz - RX hpf1p6...." + CONV.FloatToString(FloatS(5.2e9)));
              TestResult |= LoopBackInternalSingle(5.2e9, 20e6, 100.0*1.024e6, 128*1024, 1, 1, 0, SRC_GAIN_GAIN_HF, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, RECV_GAIN_THRU, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);
          
              //check IF and RX DSA steps
              pDatalogger->DLogTestMessage(0,"NH Loopback - SRC, Recv SRC, IF, RX DSA steps..." + CONV.FloatToString(FloatS(900e6)));
              TestResult |= LoopBackDsaStepTest(900e6, 41e6, 100.0*1.024e6, 128*1024, 1, 1, 0);    
        }

        if(bEnableAllTests || bEnableAwgIQCableCheck)
        {
             rfTitle = "RFNH Check Awg IQ Cables";
             pDatalogger->DLogTestTitle( rfTitle );
             testID = checkAwgIQCables_BaseTestID; 

              //check AWG I/Q cables
              TestResult |= CheckAwgIQCables(2.4e9, 41e6, QLEADSI, 1e6, 100*1.024e6, 128*1024, 1,  false, 100*1.024e6, 64*1024, 1, 1, 0);
              TestResult |= CheckAwgIQCables(2.4e9, 41e6, ILEADSQ, 1e6, 100*1.024e6, 128*1024, 1,  false, 100*1.024e6, 64*1024, 1, 1, 0);
              TestResult |= CheckAwgIQCables(2.4e9, 41e6, ILEADSQ, 1e6, 100*1.024e6, 128*1024, 1,  true,  100*1.024e6, 64*1024, 1, 1, 0);
              TestResult |= CheckAwgIQCables(2.4e9, 41e6, ILEADSQ, 1e6, 100*1.024e6, 128*1024, 2,  false, 100*1.024e6, 64*1024, 1, 1, 0);
              TestResult |= CheckAwgIQCables(2.4e9, 41e6, ILEADSQ, 1e6, 100*1.024e6, 128*1024, 4,  false, 100*1.024e6, 64*1024, 1, 1, 0);
              TestResult |= CheckAwgIQCables(2.4e9, 41e6, ILEADSQ, 1e6, 100*1.024e6, 128*1024, 8,  false, 100*1.024e6, 64*1024, 1, 1, 0);
              TestResult |= CheckAwgIQCables(2.4e9, 41e6, ILEADSQ, 1e6, 100*1.024e6, 128*1024, 16, false, 100*1.024e6, 64*1024, 1, 1, 0);
        }

        if(bEnableAllTests || bEnableSourceAndAWGFiltersCheck)
        {
             rfTitle = "RFNH Check Source and AWG Filters";
             pDatalogger->DLogTestTitle( rfTitle );
             testID = checkSourceFilter_BaseTestID; 

              pDatalogger->DLogTestMessage(0,"NH Loopback Check Source 50MHZ LPF, AWG 200MHz LPF, IF 65MHz LPF, IF 200MHz LPF");
              TestResult |= Check50MhzSourceFilter(2.4e9, 41e6,  100e6, 100*1.024e6, 128*1024, 1, 1, 1024, 35e6);
              TestResult |= Check50MhzSourceFilter(2.4e9, 41e6,  200e6, 100*1.024e6, 128*1024, 1, 1, 1024, 35e6);
              TestResult |= Check200MhzAwgFilter  (2.4e9, 41e6,  100e6, 100*1.024e6, 128*1024, 1, 1, 1024, 110e6);
              TestResult |= Check200MhzAwgFilter  (2.4e9, 41e6,  200e6, 100*1.024e6, 128*1024, 1, 1, 1024, 110e6);
              TestResult |= Check65MHzIFFilter    (2.4e9, 41e6,  100*1.024e6, 128*1024, 1, 2);
              TestResult |= Check200MHzIFFilter   (2.4e9, 115e6, 100*1.024e6, 128*1024, 1, 2);
              
        }

        if(bEnableAllTests || bEnableHighPassFiltersCheck)
        {
             rfTitle = "RFNH Check High Pass Filters";
             pDatalogger->DLogTestTitle( rfTitle );
             testID = checkHighPassFilter_BaseTestID; 


              pDatalogger->DLogTestMessage(0,"NH Loopback Check 1.6GHz HPF, 3.1GHz HPF");       
              TestResult |= Check1p6GHzHPF   (1.6e9, 700e6, 41e6, 100*1.024e6, 128*1024, 1, 2);
              TestResult |= Check3p1GHzHPF   (3.1e9, 1.1e9, 41e6, 100*1.024e6, 128*1024, 1, 2);


             pDatalogger->DLogTestMessage(0,"NH Loopback Check Source LO Filters");
             TestResult |= CheckSourceLOFilter (220e6, 51e6, 100*1.024e6, 128*1024, 1, 1); //source freq equiv to 2nd harm to check filters
             TestResult |= CheckSourceLOFilter (800e6, 41e6, 100*1.024e6, 128*1024, 1, 1);
             TestResult |= CheckSourceLOFilter (1.8e9, 41e6, 100*1.024e6, 128*1024, 1, 1);
             TestResult |= CheckSourceLOFilter (5.0e9, 41e6, 100*1.024e6, 128*1024, 1, 1);
        }

        if( (bEnableAllTests || bEnableIOCheck) && !bDisableIOCheck)
        {
           rfTitle = "RFNH Check IO";
           pDatalogger->DLogTestTitle( rfTitle );
           testID = checkIO_BaseTestID; 

           TestResult |= IOcheck();
        }

        if(nhBrickIndex==0)
        {
            TestResultBrick1 = TestResult;
            pDatalogger->DLogTestMessage(0," ");               
            pDatalogger->DLogTestMessage(0,"************************************************************");
            pDatalogger->DLogTestMessage(0," Result RF BRICK 1    " + TestResultBrick1);
            pDatalogger->DLogTestMessage(0,"************************************************************");
            pDatalogger->DLogTestMessage(0," ");               
        }
        else if(nhBrickIndex==1)
        {
            TestResultBrick2 = TestResult;
            pDatalogger->DLogTestMessage(0," ");               
            pDatalogger->DLogTestMessage(0,"************************************************************");
            pDatalogger->DLogTestMessage(0," Result RF BRICK 2    " + TestResultBrick2);
            pDatalogger->DLogTestMessage(0,"************************************************************");
            pDatalogger->DLogTestMessage(0," ");                
        }
        TestResult = TM_PASS;

    } // for( nhBrickIndex

    TestResult |= TestResultBrick1;
    TestResult |= TestResultBrick2;

    if (pDlogTestResult == true) 
       TestStatus = TM_PASS;
    else 
       TestStatus = TM_FAIL;
    return;
    
} // NighthawkChecker()

static TMResultM IOcheck(void){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    StringS     MyString;
    PinM AwgPin1, AwgPin2, DigPin1, DigPin2, DigPin3, DigPin4;
    
    if(CheckDutInterconnectBoardPresent()){            
        SYS.EnableDUTPower(P5V1 + R5V1);     
        CBIT.Open(ALL_CBIT);
        TIME.Wait(10e-3);  

        pDatalogger->DLogTestMessage(0,"IOcheck RF Loopback");         
        TestResult |= IORFExternalLoopBack(1, 2, 900e6, 41e6);
        TestResult |= IORFExternalLoopBack(2, 1, 900e6, 41e6);
        TestResult |= IORFExternalLoopBack(3, 4, 900e6, 41e6);
        TestResult |= IORFExternalLoopBack(4, 3, 900e6, 41e6);       
 
        DLOG.Text("IOcheck 3.3V");          
        pDatalogger->DLogTestMessage(0,"IOcheck 3.3V");  
        CBIT.Set(K2+K4, ALL_CBIT); 
        TIME.Wait(5e-3);          
        TestResult |= IOCheck3p3DigBB(NH_BB_GAIN_1P55, NH_BB_HIZ, NH_BB_GND, 128*1024, 102.4e6, 1, 1);
        TestResult |= IOCheck3p3DigBB(NH_BB_GAIN_1P55, NH_BB_HIZ, NH_BB_DUT, 128*1024, 102.4e6, 1, 1);
        CBIT.Set(K2+K4 + K6+K10, ALL_CBIT);              
        TIME.Wait(5e-3);
        TestResult |= IOCheck3p3DigBB(NH_BB_GAIN_1P55, NH_BB_HIZ, NH_BB_DUT, 128*1024, 102.4e6, 1, 1);
        CBIT.Open(K2+K4 + K6+K10);

        pDatalogger->DLogTestMessage(0,"IOcheck LJC to DIG");         
        CBIT.Set(K1+K3, ALL_CBIT);        
        TIME.Wait(5e-3);          
        TestResult|= IOCheckRefClkDig(26e6, 15.0, NH_BB_GAIN_1P55, NH_BB_LOZ, NH_BB_GND, 128*1024, 102.4e6, 1, 1, 0);
        CBIT.Open(K1+K3);             

        pDatalogger->DLogTestMessage(0,"IOcheck AWG to DIG");                  
        TIME.Wait(5e-3);        
        TestResult |= IOCheckAwgDigBB(NH_BB_GAIN_1P55, NH_BB_LOZ, NH_BB_GND, 1e6, 100e6, 128*1024, 1, false, 128*1024, 102.4e6, 1, 1, 0);
        TestResult |= IOCheckAwgDigBB(NH_BB_GAIN_1P55, NH_BB_LOZ, NH_BB_GND, 1e6, 200e6, 128*1024, 1, false, 128*1024, 102.4e6, 1, 1, 0);
        TestResult |= IOCheckAwgDigBB(NH_BB_GAIN_1P55, NH_BB_HIZ, NH_BB_GND, 1e6, 200e6, 128*1024, 1, false, 128*1024, 102.4e6, 1, 1, 0);
 
        pDatalogger->DLogTestMessage(0,"IOcheck DIG User Offset");    
        TestResult |= IOCheckAwgDigBBuserDCoffset(NH_BB_GAIN_1P55, NH_BB_HIZ, NH_BB_GND, 1e6, 200e6, 128*1024, 1, false, 128*1024, 102.4e6, 1, 1, 0);
        TestResult |= IOCheckAwgDigBBuserDCoffset(NH_BB_GAIN_1P55, NH_BB_HIZ, NH_BB_DUT, 1e6, 200e6, 128*1024, 1, false, 128*1024, 102.4e6, 1, 1, 0);
        CBIT.Set(K5+K6+K7+K8+K9+K10+K11+K12, ALL_CBIT);             
        TIME.Wait(5e-3);        
        TestResult |= IOCheckAwgDigBBuserDCoffset(NH_BB_GAIN_1P55, NH_BB_HIZ, NH_BB_DUT, 1e6, 200e6, 128*1024, 1, false, 128*1024, 102.4e6, 1, 1, 0);
        CBIT.Open(K5+K6+K7+K8+K9+K10+K11+K12);             

        pDatalogger->DLogTestMessage(0,"IOcheck AWG Marker to DIG DUT Triggers");
        if(nhBrickEnum==RF_BRICK_1){
            AwgPin1 = "Slot216_AWG_1";
            AwgPin2 = "Slot216_AWG_2";
            DigPin1 = "Slot216_DIG_1";
            DigPin2 = "Slot216_DIG_2";
            DigPin3 = "Slot216_DIG_3";
            DigPin4 = "Slot216_DIG_4";           
        }
        else if(nhBrickEnum==RF_BRICK_2){
            AwgPin1 = "Slot217_AWG_1";
            AwgPin2 = "Slot217_AWG_2";        
            DigPin1 = "Slot217_DIG_1";
            DigPin2 = "Slot217_DIG_2";
            DigPin3 = "Slot217_DIG_3";
            DigPin4 = "Slot217_DIG_4";      
        }              
        TestResult |= IOCheckAwgMarkersDigTriggers(AwgPin1, AwgPin2, DSP_MARKER_1, 1e6, 102.4e6, 1024*64, DigPin1, DigPin2+DigPin3+DigPin4, 102.4e6, 1024*64);
        TestResult |= IOCheckAwgMarkersDigTriggers(AwgPin1, AwgPin2, DSP_MARKER_1, 1e6, 102.4e6, 1024*64, DigPin2, DigPin1+DigPin3+DigPin4, 102.4e6, 1024*64);
        TestResult |= IOCheckAwgMarkersDigTriggers(AwgPin2, AwgPin1, DSP_MARKER_2, 1e6, 102.4e6, 1024*64, DigPin3, DigPin1+DigPin2+DigPin4, 102.4e6, 1024*64);
        TestResult |= IOCheckAwgMarkersDigTriggers(AwgPin2, AwgPin1, DSP_MARKER_2, 1e6, 102.4e6, 1024*64, DigPin4, DigPin1+DigPin2+DigPin3, 102.4e6, 1024*64);

        pDatalogger->DLogTestMessage(0,"IOcheck AWG DUT Trigger AWG Marker to Digitzer DUT Triggers");
        TestResult |= IOCheckAwgTrigger(AwgPin1, AwgPin2, DSP_MARKER_1, 1e6, 102.4e6, 1024*64, DigPin1, DigPin2+DigPin3+DigPin4, 102.4e6, 1024*64);
        TestResult |= IOCheckAwgTrigger(AwgPin1, AwgPin2, DSP_MARKER_1, 1e6, 102.4e6, 1024*64, DigPin2, DigPin1+DigPin3+DigPin4, 102.4e6, 1024*64);
        TestResult |= IOCheckAwgTrigger(AwgPin2, AwgPin1, DSP_MARKER_2, 1e6, 102.4e6, 1024*64, DigPin3, DigPin1+DigPin2+DigPin4, 102.4e6, 1024*64);
        TestResult |= IOCheckAwgTrigger(AwgPin2, AwgPin1, DSP_MARKER_2, 1e6, 102.4e6, 1024*64, DigPin4, DigPin1+DigPin3+DigPin4, 102.4e6, 1024*64);

        //Only run if enabled SPR167625
        if (bDigPhaseLevelCheck)
        {
           TestResult |= IOBBLevel_PhaseCheck(NH_BB_GAIN_1P55, NH_BB_HIZ );
           TestResult |= IOBBLevel_PhaseCheck(NH_BB_GAIN_4 , NH_BB_HIZ );
           TestResult |= IOBBLevel_PhaseCheck(NH_BB_GAIN_16, NH_BB_HIZ);
           TestResult |= IOBBLevel_PhaseCheck(NH_BB_GAIN_1P55, NH_BB_LOZ );
           TestResult |= IOBBLevel_PhaseCheck(NH_BB_GAIN_4 , NH_BB_LOZ );
           TestResult |= IOBBLevel_PhaseCheck(NH_BB_GAIN_16, NH_BB_LOZ);
        }




















        // SPR 164836 - remove I/O CPE CPLD check
        #if 0
        //if(dutInterconnectCpeCpldPresent)
        StringS headType   = SYS.GetTestHeadType();        
        if(headType == "DMDx") //available only on dmdx
         {
            DLOG.Text("IOcheck CPE CPLD");
	        pDatalogger->DLogTestMessage(0,"IOcheck CPE CPLD");
            TestResult |= IOCpeCpldCheck();
         }
        #endif

        SYS.DisableDUTPower(P5V1 + R5V1);              
    }

    return TestResult;
}


static TMResultM IORFExternalLoopBack(UnsignedS sourcePort, UnsignedS measPort, FloatS SourceFreq, FloatS IFfreq){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
 
    RFNHRecvDiscS recvDisc;
    RFNHRecvGainS recvGain;
    double      freqLowLimit, freqHighLimit, powLowLimit, powHighLimit;
    FloatS      RFpow;
    StringS     dlogString;
    StringS     MyString;
 
    powLowLimit = -6.0;
    powHighLimit = 6.0;
 
    if((sourcePort<1) || (sourcePort>4)){
        std::cout<<"Wrong RF Source Port number ....."<<std::endl;
    }
    if((measPort<1) || (sourcePort>4)){
        std::cout<<"Wrong RF Measure Port number ....."<<std::endl;    
    }
    if(measPort==sourcePort)
        std::cout<<"Wrong RF Measure and Source Port number, can not be the same...."<<std::endl;

    SetRFsource(SourceFreq, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, FE_SOURCE);
    if(SourceFreq<1.6e9)  
    {
        SetSourceDsaAttenuation(12.0, 12.0, 28.0); //dsa1, dsa2, dsa3, these are in dB
        recvDisc = DISC_NO_FILTER;
    }
    else if((SourceFreq>=1.6e9) && (SourceFreq<2.3e9))
    {
         SetSourceDsaAttenuation(12.0, 12.0, 12.0); //dsa1, dsa2, dsa3, these are in dB   
         recvDisc = DISC_HPF_1_6_GHZ;
    }
    else if((SourceFreq>2.3e9) && (SourceFreq<3.1e9))
    {
         SetSourceDsaAttenuation(12.0, 12.0, 14.0); //dsa1, dsa2, dsa3, these are in dB   
         recvDisc = DISC_HPF_1_6_GHZ;
    }
    else
    {
        SetSourceDsaAttenuation(12.0, 12.0, 3.0); //dsa1, dsa2, dsa3, these are in dB
        recvDisc = DISC_HPF_3_1_GHZ;
    }
    ConnectRFsource(sourcePort, FE_SOURCE);
    ConnectRFmeasureSingle(measPort, SourceFreq, IFfreq, FE_RECV, RECV_GAIN_GAIN, IF_LPF_65_MHZ, recvDisc);
    SetMeasureDsaAttenuation(12.0, 12.0); // IF dsa, RX dsa, these are in dB
    RFpow = MeasureRFpower(measPort, IFfreq, 102.4e6, 1024*128, 1, 1, 0);
 
    dlogString = "RF Power  Freq=" + CONV.FloatToString(SourceFreq) + " Source Port=" + CONV.UnsignedToString(sourcePort+PortNumIndex) + " Meas Port=" + CONV.UnsignedToString(measPort+PortNumIndex) + " " + dlogNHBoxString ;
    //TestResult |= DLOG.Value(RFpow, powLowLimit , powHighLimit,  "dBm", dlogString, "NullBin", TestFailed, UTL_VOID);
               


   double d_value;;
   double d_hilimit;
   double d_lolimit;
   double d_target; 

    d_value= RFpow;
    d_hilimit = powHighLimit;
    d_lolimit = powLowLimit;
    d_target = (powHighLimit-powLowLimit)/2 + powLowLimit;
    testPin = testPinArray[1];
    testPin = testPinArray[measPort + PortNumIndex -1];         
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM, dlogString);

    return TestResult;
}

static TMResultM IOBBLevel_PhaseCheck(RFNHDigBBGainS digBBGain,RFNHDigBBImpedanceS digBBImped)
{
    FloatS nh_dig_range;
    StringS gainString;
    FloatS awgDigGain;
    FloatS awgRange = 0.3125;
    FloatS dutImped =50;

    //cout<<"IO Phase and level check" << endl;
    if(digBBGain==NH_BB_GAIN_1P55)
    {
        nh_dig_range = 0.5;
        gainString ="NH_BB_GAIN_1P55";
        awgDigGain = 1;
        awgRange = 0.3125;

    }
    else if(digBBGain==NH_BB_GAIN_4)
    {
       nh_dig_range = 0.125;
       gainString ="NH_BB_GAIN_4";
       awgDigGain = .25;
       awgRange = 0.3125;
    }
    else
    {
       nh_dig_range = 0.03125;
       gainString ="NH_BB_GAIN_16";
       awgDigGain = 0.125;
       awgRange = 0.1;
    }


    StringS  impedString;
    if (digBBImped = NH_BB_LOZ)
    {
       impedString = "NH_BB_LOZ";
       dutImped = 50.0;
    }
    else
    {
       impedString = "NH_BB_HIZ";
       dutImped = 200.0;
    }

   StringS rfTitle = "RFNH Check IO Level and Phase Detector. " + gainString + ". " + impedString;
   pDatalogger->DLogTestTitle( rfTitle );

   TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    const static StringS   wave_name("wave_1MHz_norm");
    const static FloatS    smp_freq = 160e6;
    const static FloatS    sig_freq = 1e6;
    const static unsigned  smp_n = unsigned(smp_freq / sig_freq);
    FloatS1D    iwave(smp_n, 0.0);

    PinM DigPin1,DigPin2,DigPin3,DigPin4;
    PinM AwgPin1,AwgPin2;
    StringS1D dlogCommentArray(6);


   //Select the Brick
   if(nhBrickEnum==RF_BRICK_1)
   {


      AwgPin1 = "Slot216_AWG_1";
      AwgPin2 = "Slot216_AWG_2";
      DigPin1 = "Slot216_DIG_1";
      DigPin2 = "Slot216_DIG_2";
      DigPin3 = "Slot216_DIG_3";
      DigPin4 = "Slot216_DIG_4";


/*Compare all
      dlogCommentArray[0] = "Dig1 and Dig2.";
      dlogCommentArray[1] = "Dig1 and Dig3.";
      dlogCommentArray[2] = "Dig1 and Dig4.";
      dlogCommentArray[3] = "Dig2 and Dig3.";
      dlogCommentArray[4] = "Dig2 and Dig4.";
      dlogCommentArray[5] = "Dig3 and Dig4.";
*/

      dlogCommentArray[0] = "Dig1 and Dig2.";
      dlogCommentArray[1] = "Dig3 and Dig4.";







   }
   else if(nhBrickEnum==RF_BRICK_2)
   {
      AwgPin1 = "Slot217_AWG_1";
      AwgPin2 = "Slot217_AWG_2";
      DigPin1 = "Slot217_DIG_1";
      DigPin2 = "Slot217_DIG_2";
      DigPin3 = "Slot217_DIG_3";
      DigPin4 = "Slot217_DIG_4";

/*
      dlogCommentArray[0] = "Dig5 and Dig6.";
      dlogCommentArray[1] = "Dig5 and Dig7.";
      dlogCommentArray[2] = "Dig5 and Dig8.";
      dlogCommentArray[3] = "Dig6 and Dig7.";
      dlogCommentArray[4] = "Dig6 and Dig8.";
      dlogCommentArray[5] = "Dig7 and Dig8.";
*/      
      dlogCommentArray[0] = "Dig5 and Dig6.";
      dlogCommentArray[1] = "Dig7 and Dig8.";



   }              

//**************************************
//**********    AWG setup    ***********   
//**************************************
    iwave[1 * 2 + 0] =  1.0;
    iwave = MATH.InverseFFT(iwave);
    DSP.DefineWaveform        (wave_name,AwgPin1 + AwgPin2);
    DSP.SetRange              (wave_name, awgRange);
    DSP.LoadNormalizedWaveform(wave_name,AwgPin1, iwave);
    DSP.LoadNormalizedWaveform(wave_name,AwgPin2, iwave);
    DSP.Connect               (AwgPin1 + AwgPin2, DSP_TO_DUT, DSP_MODE_SE);
    DSP.Select                (wave_name,AwgPin1 + AwgPin2);
    DSP.SetGain               (AwgPin1 + AwgPin2, 1.0, DSP_ANALOG_GAIN);
    DSP.SetGain               (AwgPin1 + AwgPin2, 1.0, DSP_DIGITAL_GAIN);
    DSP.SetDUTImpedance       (AwgPin1 + AwgPin2,dutImped );
    DSP.SetSampleRate         (wave_name,smp_freq);
    DSP.SetLoopCount          (wave_name,0);
    DSP.Prepare();

//**************************************
//**********    DIG setup    ***********   
//**************************************
    StringS         cap_name     = "cap_sine_wave";
    unsigned        cap_smp_n    = 128*1024; 
    DSPFilterTypeS  filter_type  = DSP_FILTER_LOW_PASS;
    FloatS          filter_freq  = 28e6;
    UnsignedS       utp_average  = 1;
    int             bin_num;
    FloatM2D        data_ary(cap_smp_n);
    FloatS1D        fft_ary(cap_smp_n);
    FloatS1D        Phase(6);
    FloatS1D        Level(6);

   FloatS1D sampRate(2);
   sampRate[0] = 62.6e6;	
   sampRate[1] = 125.0e6; 	
		
   for (int i =0; i<2;++i)
   {
       DSP.DisableDownconversionMode(DigPin1+DigPin2+DigPin3+DigPin4);
       DSP.Connect(DigPin1+DigPin2+DigPin3+DigPin4, DSP_TO_DUT, DSP_MODE_SE);
       DSP.DefineWaveform(cap_name, DigPin1+DigPin2+DigPin3+DigPin4);
       DSP.DefineWaveform(cap_name, DigPin1+DigPin2+DigPin3+DigPin4);
       DSP.Select(cap_name, DigPin1+DigPin2+DigPin3+DigPin4);
       DSP.SetSampleRate(cap_name,sampRate[i]);
       DSP.SetPoints(cap_name, cap_smp_n);
       DSP.SetFilter(cap_name, filter_type, filter_freq);
       DSP.SetRange(cap_name, nh_dig_range);
       DSP.SetUTPAveraging(cap_name, utp_average);
       DSP.Prepare();  	

       DSP.SetDUTImpedance(DigPin1+DigPin2+DigPin3+DigPin4,dutImped );

       bin_num = BinNumberReal(sig_freq, sampRate[i], cap_smp_n);
       //Start AWG and DIG
       DSP.Start(AwgPin1 + AwgPin2);
       TIME.Wait(0.05);
       DSP.Start(DigPin1+DigPin2+DigPin3+DigPin4);
       DSP.SetTimeout(0.02);
       if (DSP.Wait(DigPin1 + DigPin2 + DigPin3 + DigPin4).AnyEqual(true)) 
       {
         std::cout << "ERROR: DIG time out" << std::endl;
       }
       if (DSP.ReadOverrangeFlag(DigPin1 + DigPin2 +DigPin3 + DigPin4 ).AnyEqual(true)) 
       {
         std::cout << "WARNING: DIG over range" << std::endl;
       }
       DSP.ReadWaveform(cap_name, DigPin1+DigPin2+DigPin3+DigPin4, data_ary, data_ary);
   }//for i

   //Calculate the phase and levels
   for (int n =0; n< 4; ++n)
   {		 
       FloatS1D tempArray1 = data_ary[SITE_1][n];
       fft_ary = MATH.FFT(tempArray1);
       Level[n] = MATH.Max(tempArray1) -  MATH.Min(tempArray1);	
       Phase[n] = MATH.ATan(fft_ary[bin_num*2]/fft_ary[bin_num*2+1]);
       Phase[n] = MATH.Deg(Phase[n]);
       //cout<<"Chan: "<<n<<" "<< "\tMax: "  <<  MATH.Max(tempArray1)   << "\tMin: " << MATH.Min(tempArray1) << endl; 
       //cout<<"Phase. Chan: "<<n<<" " <<  Phase[n]  << "\tLevels: " << Level[n] << endl; 
   }//For n




      //calculate the Phase and Level differences between the channels
      FloatS1D PhaseError(6);
      FloatS1D LevelError(6);
      PhaseError[0] = Phase[1] - Phase[0];
      PhaseError[1] = Phase[3] - Phase[2];


      /*
      PhaseError[0] = Phase[1] - Phase[0];
      PhaseError[1] = Phase[2] - Phase[0];
      PhaseError[2] = Phase[3] - Phase[0];
      PhaseError[3] = Phase[2] - Phase[1];
      PhaseError[4] = Phase[3] - Phase[1];
      PhaseError[5] = Phase[3] - Phase[2];
      */
FloatS1D clkTicks(MaxDigChan);
      //trap the wrap around
      for (int n =0; n<2; ++n)
      {
         if (PhaseError[n] < -175)
         {
            PhaseError[n]+= 180;
            //cout<<"Caught  < 175" <<endl;
         }
         else if (PhaseError[n] > 175)
         {
               
            PhaseError[n]-= 180;
           // cout<<"Caught  < 175" <<endl;
         }

 
         clkTicks[n] =    PhaseError[n]/((360 * sig_freq  )/ sampRate[1]);
         //cout<<"Phase Error : "  << PhaseError[n]   << "\tClock ticks: " << clkTicks[n]  <<endl;


      }
      LevelError[0] = 20*MATH.Log(Level[1] +1e-12) - 20*MATH.Log(Level[0] +1e-12);
      LevelError[1] = 20*MATH.Log(Level[3] +1e-12) - 20*MATH.Log(Level[2] +1e-12);

//Dlog
      for (int n=0;n<2;++n)
      {
         //cout<< "Level Error: " << LevelError[n] <<"\tPhase Error: " << PhaseError[n]<<endl;

         testPin = DigPin1;
         StringS dlogString = "BB External Loopback. Phase Difference Between " +dlogCommentArray[n] + " " + gainString;
         FloatS d_hilimit = 2.5;
         FloatS d_lolimit = -2.5;
         FloatS d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        // pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, PhaseError[n], d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DEGREE,dlogString); 


         testPin = DigPin1;
         dlogString = "BB External Loopback. Number Clock Samples Difference Between " + dlogCommentArray[n] + " " + gainString;
         d_hilimit = 0.5; 
         d_lolimit = -0.5;
         d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
         pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, clkTicks[n], d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,dlogString); 


         dlogString = "BB External Loopback. Level Difference Between " + dlogCommentArray[n] + " " + gainString;
         d_hilimit = 1.0;
         d_lolimit = -1.0;
         d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
         pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, LevelError[n], d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DB,dlogString); 

      }//for n
   //cleanup
    //---------
    DSP.Stop(AwgPin1 + AwgPin2);
    DSP.Disconnect(DigPin1+DigPin2+DigPin3+DigPin4+AwgPin1 + AwgPin2, DSP_TO_DUT);

    return TestResult;

}

static TMResultM IOCheckRefClkDig(FloatS RefClkFreq, FloatS RefClkAtten, RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, RFNHDigBBOffsetS digBBOffset, UnsignedS digNumPoints, FloatS digFs, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    int tempTestID;

   double d_value;
   double d_hilimit;
   double d_lolimit;
   double d_target;;

               
    FloatM freqLowLimit, freqHighLimit;
    freqLowLimit  = (RefClkFreq) - 1e3;
    freqHighLimit = (RefClkFreq) + 1e3;
      
    RFDIAG.StopNighthawkDig(nhBrickEnum);
        
    /* setup DIG variables */
    UnsignedS DigChan;   
    FloatS   MeasDigFreq;
    FloatS   measDigSnr;
    FloatS   MeasDigPow;
    FloatS1D DigData(digNumPoints);  
    StringS dlogBBTermString;
    StringS dlogString;

    //complex definitions
    UnsignedS numComplexPoints = digNumPoints*2;
    FloatS1D DigDataComplex(numComplexPoints);
    FloatS   measDigPowerComplex;
    FloatS1D llimDdc(MaxDigChan), hlimDdc(MaxDigChan);
    FloatS   llim, hlim, llimPow, hlimPow, llimNoDCoffset, hlimNoDCoffset, llimDCoffset, hlimDCoffset;
    StringS MyString;

    
    llimPow = -6.0;
    hlimPow =  6.0;

    UnsignedS1D digOffset(MaxDigChan);
    FloatS1D    digForwardGain(MaxDigChan);


    CheckDigBBOffsetGain(digOffset, digForwardGain, digBBGain, digBBImpedance, NH_BB_GND, digFs, digNumPoints, numUtpAvgs, numDecRatio, false);
    TIME.Wait(10e-3);

    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, digBBOffset, 1+DigNumIndex); //NH_BB_GND, NH_BB_DUT
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, digBBOffset, 2+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, digBBOffset, 3+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, digBBOffset, 4+DigNumIndex);

    if(digBBGain==0){
        if(digBBImpedance==1){
            llim = llimPow;
            hlim = hlimPow;
        }
        else
        {         
            llim = llimPow + 6.0 + 6.0;//Hiz rsults should be 6dB higher than Loz, AWG will also be 6dB higher
            hlim = hlimPow + 6.0 + 6.0;
        }
    }
    else if(digBBGain==1){
        if(digBBImpedance==1){                            
            llim = llimPow - (MATH.Log((FloatS)(1.55/4.0 + 1e-18)))*10.0;//increase limit by difference in gain
            hlim = hlimPow - (MATH.Log((FloatS)(1.55/4.0 + 1e-18)))*10.0;
        }
        else
        {            
            llim = llimPow + 6.0 - (MATH.Log((FloatS)(1.55/4.0 + 1e-18)))*10.0;//Hiz rsults should be 6dB higher than Loz
            hlim = hlimPow + 6.0 - (MATH.Log((FloatS)(1.55/4.0 + 1e-18)))*10.0;
         }
    }
    else if(digBBGain==2){
        if(digBBImpedance==1){               
            llim = llimPow - (MATH.Log((FloatS)(1.55/16.0 + 1e-18)))*10.0;//increase limit by difference in gain
            hlim = hlimPow - (MATH.Log((FloatS)(1.55/16.0 + 1e-18)))*10.0;                }
        else
        {           
            llim = llimPow + 6.0 - (MATH.Log((FloatS)(1.55/16.0 + 1e-18)))*10.0;//Hiz rsults should be 6dB higher than Loz
            hlim = hlimPow + 6.0 - (MATH.Log((FloatS)(1.55/16.0 + 1e-18)))*10.0;     
        }
    }
    else{
        DLOG.Text("Wrong BB DIG Gain Path...");
    }

    if((RefClkAtten<0) || (RefClkAtten>31.75))
        DLOG.Text("NH Reference Clock Attenuation must be 0 to 31.75dB..");
    
    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, RefClkFreq);
    RFDIAG.SetNighthawkSynthDutDsa(nhBrickEnum, RefClkAtten*4);
    TIME.Wait(10e-3);     

 
 

    DigChan=0;
    if(NcoFreq==0.0){
        CaptureDigitizerDiag(DigData, DigChan, digFs, digNumPoints, numUtpAvgs, numDecRatio, 0, false);        
        DigData/=digForwardGain[DigChan];
        CalcPowerFreq(DigData, MeasDigPow, MeasDigFreq, measDigSnr, RefClkFreq, digFs, digNumPoints, numUtpAvgs, numDecRatio, 0, 0);
 
        dlogString = "RefClock to DIG Power " + dlogBBTermString + CONV.FloatToString(RefClkFreq) + " " + "Fs " + CONV.FloatToString(digFs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(MeasDigPow, llim , hlim,  "dBm", dlogString, "NullBin", TestFailed, UTL_VOID);     
         d_value=MeasDigPow;
         d_hilimit =hlim;
         d_lolimit =llim;
         d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM,dlogString);


    }
    else //if using Digital Down converter math is complex, double the number of points.  Decimation Ration must be 2 or greater when using DDC!!!!
    {
        CaptureDigitizerDiag(DigDataComplex, DigChan, digFs, digNumPoints, numUtpAvgs, numDecRatio, NcoFreq, false);  
        DigDataComplex/=digForwardGain[DigChan];        
        CalcPowerFreqComplex(DigDataComplex, measDigPowerComplex, MeasDigFreq, measDigSnr, RefClkFreq, digFs, digNumPoints, numUtpAvgs, numDecRatio, NcoFreq, 1);

        dlogString = "RefClock to DIG Power "+ dlogBBTermString + CONV.FloatToString(RefClkFreq) + " DDC " + numDecRatio + " NCOFreq " + CONV.FloatToString(NcoFreq) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " " + dlogNHBoxString;
        measDigPowerComplex+=6.0;//DDC rsults should be 6dB lower than normal           
        TestResult |= DLOG.Value(measDigPowerComplex, llim , hlim,  "dBm", dlogString, "NullBin", TestFailed, UTL_VOID); //using DDC should be 6dB less than normal                              

        double d_value=measDigPowerComplex;
        double d_hilimit =hlim;
        double d_lolimit =llim;
        double d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM,dlogString);




    }
 
    RFDIAG.StopNighthawkDig(nhBrickEnum);
    
    return TestResult;
}

static TMResultM IOCheckAwgDigBB(RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, RFNHDigBBOffsetS digBBOffset, FloatS BBfreq, FloatS awgFs, UnsignedS awgNumPoints, UnsignedS awgInterpolationRatio, BoolS awgZeroHold, UnsignedS digNumPoints, FloatS digFs, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    int tempTestID;
              
    double d_value;
   double d_hilimit;
   double d_lolimit;
   double d_target;





    FloatS VoltsOutI, VoltsOutQ;   
    FloatM freqLowLimit, freqHighLimit;
    freqLowLimit  = (BBfreq) - 1e3;
    freqHighLimit = (BBfreq) + 1e3;
 
    StringS dlogDigBBImpedanceString;
    dlogDigBBImpedanceString = GetDigBBImpedanceString(digBBImpedance);
 
    RFDIAG.StopNighthawkAwg(nhBrickEnum);
    RFDIAG.StopNighthawkDig(nhBrickEnum);
        
    SetAwgDcOutput(200e-3, 200e-3, VoltsOutI, VoltsOutQ, MainDAC); //set awg dc output to optimal level for source modulator    
    RFDIAG.SetNighthawkAwgPath(nhBrickEnum, OUTPUT_TO_BB);
    
    FloatS IawgMemValue = 1.0/MATH.Sqrt(2.0);
    FloatS QawgMemValue = 1.0/MATH.Sqrt(2.0);
    SetAwgNco(BBfreq, awgFs, awgInterpolationRatio, awgZeroHold, IawgMemValue, QawgMemValue);
    
    /* setup DIG variables */
    UnsignedS DigChan, AwgChan;   
    FloatS   MeasDigFreq;
    FloatS   measDigSnr;
    FloatS   measDigTHD;
    FloatS   MeasDigPow;
    FloatS   MeasDigDC;
    FloatS2D DigData(MaxDigChan, digNumPoints);  
    StringS dlogBBTermString;
    StringS dlogBBOffsetString;
    StringS dlogString;
    StringS awgString;
 
    //complex definitions
    UnsignedS numComplexPoints = digNumPoints*2;
    FloatS2D DigDataComplex(MaxDigChan, numComplexPoints);
    FloatS   measDigPowerComplex;
    FloatS1D llimDdc(MaxDigChan), hlimDdc(MaxDigChan);
    FloatS   llim, hlim, llimPow, hlimPow, llimNoDCoffset, hlimNoDCoffset, llimDCoffset, hlimDCoffset;
    
    llimNoDCoffset = -15e-3;
    hlimNoDCoffset =  15e-3;
    
    llimDCoffset = ((0.33*1.5)-(0.33))*(0.9);
    hlimDCoffset = ((0.33*1.5)-(0.33))*(1.1);
 
    llimPow = -10.0; //-22.0;
    hlimPow =   0.0; //-12.0;

    UnsignedS1D digOffset(MaxDigChan);
    FloatS1D    digForwardGain(MaxDigChan);
 
    CheckDigBBOffsetGain(digOffset, digForwardGain, digBBGain, digBBImpedance, NH_BB_GND, digFs, digNumPoints, numUtpAvgs, numDecRatio, false);
      
//    if(digBBImpedance==1){ 
//        dlogBBTermString = " Term LoZ ";   
//    }
//    else{
//        dlogBBTermString = " Term HiZ ";   
//    }
//    
//    if(digBBOffset==0){     
//        dlogBBOffsetString = " Offset GND ";
//    }
//    else if(digBBOffset==1){
//        dlogBBOffsetString = " Offset DUT ";
//    }
        
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, digBBOffset, 1+DigNumIndex); //NH_BB_GND, NH_BB_DUT
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, digBBOffset, 2+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, digBBOffset, 3+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, digBBOffset, 4+DigNumIndex);

    if(digBBGain==0){
        if(digBBImpedance==1){
            llim = llimPow;
            hlim = hlimPow;
        }
        else
        {         
            llim = llimPow + 6.0 + 6.0;//Hiz rsults should be 6dB higher than Loz, AWG will also be 6dB higher
            hlim = hlimPow + 6.0 + 6.0;
        }
    }
    else if(digBBGain==1){
        if(digBBImpedance==1){                        
            llim = llimPow - (MATH.Log((FloatS)(1.55/4.0 + 1e-18)))*10.0;//increase limit by difference in gain
            hlim = hlimPow - (MATH.Log((FloatS)(1.55/4.0 + 1e-18)))*10.0;
        }
        else
        {           
            llim = llimPow + 6.0 - (MATH.Log((FloatS)(1.55/4.0 + 1e-18)))*10.0;//Hiz rsults should be 6dB higher than Loz
            hlim = hlimPow + 6.0 - (MATH.Log((FloatS)(1.55/4.0 + 1e-18)))*10.0;
         }
    }
    else if(digBBGain==2){
        if(digBBImpedance==1){       
            llim = llimPow - (MATH.Log((FloatS)(1.55/16.0 + 1e-18)))*10.0;//increase limit by difference in gain
            hlim = hlimPow - (MATH.Log((FloatS)(1.55/16.0 + 1e-18)))*10.0;                }
        else
        {           
            llim = llimPow + 6.0 - (MATH.Log((FloatS)(1.55/16.0 + 1e-18)))*10.0;//Hiz rsults should be 6dB higher than Loz
            hlim = hlimPow + 6.0 - (MATH.Log((FloatS)(1.55/16.0 + 1e-18)))*10.0;     
        }
    }
    else{
        DLOG.Text("Wrong BB DIG Gain Path...");
    }      
    TIME.Wait(10e-3);

    if(NcoFreq==0.0){
        CaptureDigitizerDiagPar(DigData, digFs, digNumPoints, numUtpAvgs, numDecRatio, 0, false);

        tempTestID  = testID;
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {
           testID = tempTestID;
           DigData[DigChan]/=digForwardGain[DigChan];
            CalcPowerFreq(DigData[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, BBfreq, digFs, digNumPoints, numUtpAvgs, numDecRatio, 0, 0);

            if(DigChan<2)
                AwgChan = 1 + DigNumIndex;
            else
                AwgChan = 2 + DigNumIndex;
                
            dlogString = "AWG" + CONV.UnsignedToString(AwgChan)  + " to DIG Power     " + dlogBBTermString + dlogBBOffsetString + CONV.FloatToString(BBfreq) + " AWG FS=" + CONV.FloatToString(awgFs) + " DIG Fs=" + CONV.FloatToString(digFs) + " " + dlogDigBBImpedanceString + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " " + dlogNHBoxString;
            TestResult |= DLOG.Value(MeasDigPow, llim , hlim,  "dBm", dlogString, "NullBin", TestFailed, UTL_VOID);    
            d_value=MeasDigPow;
            d_hilimit =hlim;
            d_lolimit =llim;
            d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
            testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
            pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM,dlogString);



            dlogString = "AWG" + CONV.UnsignedToString(AwgChan)  + " to DIG SNR       " + dlogBBTermString + dlogBBOffsetString + CONV.FloatToString(BBfreq) + " AWG FS=" + CONV.FloatToString(awgFs) + " DIG Fs=" + CONV.FloatToString(digFs) + " " + dlogDigBBImpedanceString + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " " + dlogNHBoxString;
            TestResult |= DLOG.Value(measDigSnr, 60 , 150,  "dB", dlogString, "NullBin", TestFailed, UTL_VOID);    
            d_value=measDigSnr;
            d_hilimit =150;
            d_lolimit =60;
            d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
            testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
            pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DB,dlogString);



            CalcTHD(DigData[DigChan], measDigTHD, BBfreq, digFs, digNumPoints, numUtpAvgs, numDecRatio, 0, 0);
            dlogString = "AWG" + CONV.UnsignedToString(AwgChan) + " to DIG THD       " + dlogBBTermString + dlogBBOffsetString + CONV.FloatToString(BBfreq) + " AWG FS=" + CONV.FloatToString(awgFs) + " DIG Fs=" + CONV.FloatToString(digFs) + " " + dlogDigBBImpedanceString + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " " + dlogNHBoxString;
            TestResult |= DLOG.Value(measDigTHD, -210 , -110,  "dB", dlogString, "NullBin", TestFailed, UTL_VOID);  //SPR158464 Changed lower limit due for cpk. It cant be too good.   
            d_value=measDigTHD;
            d_hilimit =-110;
            d_lolimit =-210; //SPR158464 Changed lower limit due for cpk. It cant be too good.
            d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
            testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
            pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DB,dlogString);

            //MeasDigDC = MATH.Average(DigData[DigChan]);
            //dlogString = "AWG to DIG DC Offset " + dlogBBTermString + dlogBBOffsetString + CONV.FloatToString(BBfreq) + " " + "Fs " + CONV.FloatToString(digFs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
            //TestResult |= DLOG.Value(MeasDigDC, llimNoDCoffset , hlimNoDCoffset,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);               
        }
    }
               
    else //if using Digital Down converter math is complex, double the number of points.  Decimation Ration must be 2 or greater when using DDC!!!!
    {
        CaptureDigitizerDiagPar(DigDataComplex, digFs, digNumPoints, numUtpAvgs, numDecRatio, NcoFreq, false);  

        tempTestID = testID;
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {
            testID  = tempTestID;
            DigDataComplex[DigChan]/=digForwardGain[DigChan];        
            CalcPowerFreqComplex(DigDataComplex[DigChan], measDigPowerComplex, MeasDigFreq, measDigSnr, BBfreq, digFs, digNumPoints, numUtpAvgs, numDecRatio, NcoFreq, awgInterpolationRatio);
    
            dlogString = "AWG to DIG Power "+ dlogBBTermString  + dlogBBOffsetString + CONV.FloatToString(BBfreq) +" DDC " + numDecRatio + " NCOFreq " + CONV.FloatToString(NcoFreq) + " " + dlogDigBBImpedanceString  + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " " + dlogNHBoxString;
            measDigPowerComplex+=6.0;//DDC rsults should be 6dB lower than normal
            TestResult |= DLOG.Value(measDigPowerComplex, llim , hlim,  "dBm", dlogString, "NullBin", TestFailed, UTL_VOID); //using DDC should be 6dB less than normal
            d_value=measDigSnr;
            d_hilimit =hlim;
            d_lolimit =llim;
            d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
            testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
            pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM,dlogString);
        }
    }
               
    RFDIAG.StopNighthawkAwg(nhBrickEnum);
    RFDIAG.StopNighthawkDig(nhBrickEnum);
    
    return TestResult;
}


   

static TMResultM IOCheckAwgDigBBuserDCoffset(RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, RFNHDigBBOffsetS digBBOffset, FloatS BBfreq, FloatS awgFs, UnsignedS awgNumPoints, UnsignedS awgInterpolationRatio, BoolS awgZeroHold, UnsignedS digNumPoints, FloatS digFs, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    FloatS VoltsOutI, VoltsOutQ;   
    FloatM freqLowLimit, freqHighLimit;
    freqLowLimit  = (BBfreq) - 1e3;
    freqHighLimit = (BBfreq) + 1e3;
    
    RFDIAG.StopNighthawkAwg(nhBrickEnum);
    RFDIAG.StopNighthawkDig(nhBrickEnum);
        
    SetAwgDcOutput(0e-3, 0e-3, VoltsOutI, VoltsOutQ, MainDAC);
    RFDIAG.SetNighthawkAwgPath(nhBrickEnum, OUTPUT_TO_BB);
    
    /* setup DIG variables */

    UnsignedS DigChan, AwgChan;   
    FloatS   MeasDigFreq;
    FloatS   measDigSnr;
    FloatS   MeasDigPow;
    FloatS   MeasDigDC;
    FloatS2D DigData(MaxDigChan, digNumPoints);  
    StringS dlogString;
    StringS dlogDigBBOffsetString;
    dlogDigBBOffsetString = GetDigBBOffsetString(digBBOffset);
    StringS dlogDigBBImpedance;
    dlogDigBBImpedance = GetDigBBImpedanceString(digBBImpedance);
 
    //complex definitions
    UnsignedS numComplexPoints = digNumPoints*2;
    FloatS2D DigDataComplex(MaxDigChan, numComplexPoints);
    FloatS   measDigPowerComplex;
    FloatS1D llimDdc(MaxDigChan), hlimDdc(MaxDigChan);
    FloatS   llim, hlim, llimPow, hlimPow, llimOffset, hlimOffset;

    UnsignedS1D digOffset(MaxDigChan);
    FloatS1D    digForwardGain(MaxDigChan);
    CheckDigBBOffsetGain(digOffset, digForwardGain, digBBGain, digBBImpedance, digBBOffset, digFs, digNumPoints, numUtpAvgs, numDecRatio, false);
   
        llimOffset = -15e-3;
        hlimOffset =  15e-3;
        
//    if(digBBImpedance==1){ 
//        dlogBBTermString = " Term LoZ ";   
//    }
//    else{
//        dlogBBTermString = " Term HiZ ";   
//    }
//    
//    if(digBBOffset==0){     
//        dlogBBOffsetString = " Offset GND ";
//    }
//    else if(digBBOffset==1){
//        dlogBBOffsetString = " Offset DUT ";
//    }
        
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, digBBOffset, 1+DigNumIndex); //NH_BB_GND, NH_BB_DUT
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, digBBOffset, 2+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, digBBOffset, 3+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, digBBOffset, 4+DigNumIndex);
    TIME.Wait(10e-3);

    CaptureDigitizerDiagPar(DigData, digFs, digNumPoints, numUtpAvgs, numDecRatio, 0, false);

    int tempTestID = testID;
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
       testID = tempTestID;
        DigData[DigChan]/=digForwardGain[DigChan];
        CalcPowerFreq(DigData[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, BBfreq, digFs, digNumPoints, numUtpAvgs, numDecRatio, 0, 0);
       
        
     if(DigChan<2)
          AwgChan = 1 + DigNumIndex;
      else
          AwgChan = 2 + DigNumIndex;
        MeasDigDC = MATH.Average(DigData[DigChan]);
        dlogString = "AWG" + CONV.UnsignedToString(AwgChan) + " to DIG DC " + dlogDigBBOffsetString + " " + dlogDigBBImpedance + " " + CONV.FloatToString(BBfreq) + " " + "Fs " + CONV.FloatToString(digFs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(MeasDigDC, llimOffset , hlimOffset,  "mV", dlogString, "NullBin", TestFailed, UTL_VOID);               
         double d_value=MeasDigDC;
         double d_hilimit = hlimOffset;
         double d_lolimit =llimOffset;
         double d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
         pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_MILLI, DCV::DLOG_UNIT_VOLT,dlogString);
    }
                             
    RFDIAG.StopNighthawkAwg(nhBrickEnum);
    RFDIAG.StopNighthawkDig(nhBrickEnum);
    
    return TestResult;
}

static TMResultM IOCheck3p3DigBB(RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, RFNHDigBBOffsetS digBBOffset, UnsignedS digNumPoints, FloatS digFs, FloatS numUtpAvgs, UnsignedS numDecRatio){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;             
    FloatS VoltsOutI, VoltsOutQ;   

    StringS dlogDigBBOffsetString;
    dlogDigBBOffsetString = GetDigBBOffsetString (digBBOffset);

    RFDIAG.StopNighthawkDig(nhBrickEnum);   
    /* setup DIG variables */
    UnsignedS DigChan;   
    FloatS   MeasDigFreq;
    FloatS   measDigSnr;
    FloatS   MeasDigPow;
    FloatS   MeasDigDC;
    FloatS1D DigData(digNumPoints);  
    StringS dlogBBTermString;
    StringS dlogBBOffsetString;
    StringS dlogString;
    FloatS  llim, hlim;
    
        llim = 3.3*(0.73);  // SPR157469: Nighthawk Checker IOCheck limits will need to be revised  
        hlim = 3.3*(1.27);  // Limits are revised based on Cpk loop data taken from 3 boards

    UnsignedS1D digOffset(MaxDigChan);
    FloatS1D    digForwardGain(MaxDigChan);

    CheckDigBBOffsetGain(digOffset, digForwardGain, digBBGain, digBBImpedance, digBBOffset, digFs, digNumPoints, numUtpAvgs, numDecRatio, false);
    
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, digBBOffset, 1+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, digBBOffset, 2+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, digBBOffset, 3+DigNumIndex);
    RFDIAG.ConnectNighthawkDigBB(digBBGain, digBBImpedance, digBBOffset, 4+DigNumIndex);
    TIME.Wait(10e-3);

    DigChan=1;
    CaptureDigitizerDiag(DigData, DigChan, digFs, digNumPoints, numUtpAvgs, numDecRatio, 0, false);     
    DigData/=digForwardGain[DigChan];
    MeasDigDC = MATH.Average(DigData);
    MeasDigDC *= 10.0; //divide by 10 resistor network on IO board
            
    dlogString = "IO 3.3V DIG " + dlogBBTermString + dlogBBOffsetString + " Fs=" + CONV.FloatToString(digFs) + " " + dlogDigBBOffsetString + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " " + dlogNHBoxString;
    TestResult |= DLOG.Value(MeasDigDC, llim , hlim,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);           
      double d_value=MeasDigDC;
      double d_hilimit = hlim;
      double d_lolimit = llim;
      double d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[DigChan + PortNumIndex];         
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DB,dlogString);

    RFDIAG.StopNighthawkDig(nhBrickEnum);
    
    return TestResult;
}

static TMResultM IOCheckAwgMarkersDigTriggers(PinM AwgPin, PinM AwgPinUnused, DSPMarkerS awgMarker, FloatS BBfreq, FloatS awgFs, UnsignedS awgNumPoints, PinM DigPin, PinML DigPinUnused, FloatS digFs, UnsignedS digNumPoints){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;         

    UnsignedS   numAwgLoops = 0; // 0=loop forever;
    FloatM1D rdData(digNumPoints);
    FloatM1D simData(digNumPoints);

    UnsignedS DigChan;    
    UnsignedS numDecRatio = 1;
    UnsignedS numUtpAvgs  = 1;
    UnsignedS awgInterpolationRatio = 1;
    FloatS1D  DigData(digNumPoints);
    FloatS1D  MeasDigPFFT(digNumPoints/2+1);
    FloatS1D  MeasDigSpectrum(digNumPoints/2+1);
    FloatS    MeasDigPow;
    StringS   dlogString;
    FloatM    powLowLimit  = -12.0;
    FloatM    powHighLimit = -0.0;
    FloatM    freqLowLimit = BBfreq*0.9; //0.9MHz;
    FloatM    freqHighLimit= BBfreq*1.1; //1.1MHz;
 
    DSP.Initialize(AwgPin);
    DSP.Initialize(DigPin);
    DSP.Initialize(DigPinUnused);
    DSP.Initialize(AwgPinUnused);

		DSP.SetDUTImpedance( AwgPin,50.0 );
		DSP.SetDUTImpedance( DigPin,50.0 );
		DSP.SetDUTImpedance( AwgPinUnused,50.0 );
		DSP.SetDUTImpedance( DigPinUnused,50.0 );

    DSP.DisableInterpolationMode(AwgPin);
    DSP.DisableInterpolationMode(AwgPinUnused);
    DSP.Connect(AwgPin      , DSP_TO_DUT, DSP_MODE_SE );       
    DSP.Connect(AwgPinUnused, DSP_TO_DUT, DSP_MODE_SE ); 
    DSP.Connect(DigPin      , DSP_TO_DUT, DSP_MODE_SE );
    DSP.Connect(DigPinUnused, DSP_TO_DUT, DSP_MODE_SE );   
 
    DSP.SetResolution( AwgPin, DSP_RESOLUTION_HR );
	  DSPResolutionM res=DSP.GetResolution(AwgPin); 
    //DSP.ConnectDZ(AwgPin,DSP_DZ_LOCAL);
    //DSP.EnableLowPrecisionMode(AwgPin);
    ConnectStateM cst =DSP.GetConnectState(AwgPin,DSP_TO_DUT);
    //cst.Print();
    DSPConnectModeM cm= DSP.GetConnectMode(AwgPin,DSP_TO_DUT);
    //cm.Print();
  
    // ****************************************
    // Setup AWG waveform
    //*****************************************
    //Create Sinewave
    FloatS1D awgData(awgNumPoints), awgData2(awgNumPoints);

    /* M/N=Ft/Fs */
    UnsignedS M = (BBfreq/awgFs)*awgNumPoints*awgInterpolationRatio;
    FloatS1D  WriteAwgMemArray(awgNumPoints);
    VP.GenerateRamp(0, FloatS(1), WriteAwgMemArray, 1, awgNumPoints);   
    VP.Sin((FloatS1D(WriteAwgMemArray)/MATH.Pow(FloatS(2),FloatS(16)))*(float)M*2.0*MATH.Rad(FloatS(180)), 1, awgData, 1, awgNumPoints); 
    awgData2 = 0.0;

    //Waveform definition
    DSP.DefineWaveform( "MyAwg", AwgPin); //+AwgPinUnused);
    DSP.LoadNormalizedWaveform( "MyAwg", awgData);
    //DSP.LoadWaveform  ( "MyAwg", awgData);
    //DSP.LoadWaveform  ( "MyAwg", awgData2); 
    //DSP.LoadNormalizedWaveform( "MyAwg", awgData);
    DSP.SetSampleRate ( "MyAwg", awgFs);
    DSP.SetPoints     ( "MyAwg", awgNumPoints);
    DSP.SetLoopCount  ( "MyAwg", numAwgLoops); //0 for loopforever
    DSP.SetRange      ( "MyAwg", 0.3);
  
    //***********************************
    // Setup Markers
    //*************************************  
    UnsignedM1D mCount(1);
    mCount.SetValue(0, 8192);
    //mCount.SetValue(1,16384);
    //mCount.SetValue(2,24576);
    //mCount.SetValue(3,32767);
    DSP.EnableMarker(AwgPin , awgMarker);
    DSP.ClearMarker ("MyAwg", AwgPin);
    DSP.LoadMarkers ("MyAwg", AwgPin, awgMarker, mCount/2);
    DSP.EnableInterpolationMode(AwgPin);
    DSP.SetInterpolationRatio("MyAwg",awgInterpolationRatio); 

	  //***************************************
	  //Set up Triggers
	  //***************************************
    //DSP.ConnectDUTTrigger(AwgPin,DSP_TRIGGER_START,DSP_TRIGGER_RISING);    
    //**************************************
    // Setup remainder of AWG
    //**************************************
    DSP.SetGain      ( AwgPin      ,1 ,DSP_ANALOG_GAIN);
    DSP.SetGain      ( AwgPinUnused,1 ,DSP_DIGITAL_GAIN);
    DSP.SetOffsetMode( AwgPin      ,   DSP_OFFSET_INTERNAL );
    DSP.SetOffsetMode( AwgPinUnused,   DSP_OFFSET_INTERNAL );  
    DSP.SetStaticDCOutputOnStop( AwgPin      , 0.0);
    DSP.SetStaticDCOutputOnStop( AwgPinUnused, 0.0);
    DSP.SetCommonModeOffset    ( AwgPin      , 0.0);
    DSP.SetCommonModeOffset    ( AwgPinUnused, 0.0);   
    //************************************
    // Prepare
    //************************************ 
    DSP.Select( "MyAwg", AwgPin ); 
    DSP.Prepare();
    
    //********************************
    //Setup DIG Waveform
    //********************************
	  DSP.DefineWaveform( "MyDig", DigPin+DigPinUnused );
    DSP.SetSampleRate ( "MyDig", digFs);
    DSP.SetPoints     ( "MyDig", digNumPoints );
    DSP.SetRange      ( "MyDig", 0.6);
    DSP.SetUTPAveraging("MyDig", numUtpAvgs);
    DSP.SetDecimationRatio( "MyDig", numDecRatio);
    DSP.Select        ( "MyDig", DigPin+DigPinUnused );
    DSP.Prepare();      
    //*********************************
    // Setup remainder of Dig
    //*********************************
    DSP.SetOffsetMode      ( DigPin, DSP_OFFSET_GROUND );
    DSP.SetCommonModeOffset( DigPin,  0);
    DSP.SetInvalidMeasureValue(DigPin+DigPinUnused,0);
    FloatM invalid = DSP.GetInvalidMeasureValue(DigPin);
	  //invalid[SITE_1].Print();	
	  //***************************************
	  //Set up Triggers
	  //***************************************
    //DSP.ConnectTrigger(DigPin,DSP_TRIGGER_AWG_START);
    DSP.ConnectDUTTrigger(DigPin,DSP_TRIGGER_START,DSP_TRIGGER_RISING);
    //DSP.ConnectDUTTrigger(pList,DSP_TRIGGER_START,DSP_TRIGGER_RISING);
    //DSP.ConnectTrigger(DigPin,DSP_TRIGGER_START_TOGETHER);
    //DSP.DisconnectTrigger(DigPin,DSP_TRIGGER_START);

    //********************************
    // Do Test
    //******************************** 
    DSP.SetTimeout(10e-3 +(1/digFs/numDecRatio)*digNumPoints*numUtpAvgs);
    DSP.Start(AwgPin);
 	  DSP.Start(DigPin);  
	
    BoolM1D dig_tmout = DSP.Wait(DigPin);
    dlogString = "Marker " + awgMarker + " " + AwgPin +  " to " + DigPin + " DUT Trigger Timeout " + " " + dlogNHBoxString;
    TestResult |= DLOG.Value(dig_tmout[0], 0 , 0,  UTL_VOID, dlogString, "NullBin", TestFailed, UTL_VOID);
 

bool i_value;
 if (dig_tmout[0] == false)
     i_value = true;
 else 
     i_value = false;


bool i_hilimit = true;
bool i_lolimit = true;
bool i_target =true;
        testPin = testPinArray[DigChan];
pDlogTestResult |= pDatalogger->DLog( ++testID,AwgPin, i_value, i_target,i_lolimit , i_hilimit , DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_BOOL,dlogString);







 
	  BoolM1D overRange = DSP.ReadOverrangeFlag(DigPin);
    if(overRange==true){
	    printf("Overrange\n");
      //overRange.Print();
    }   
    //************************************
    // Capture waveform
    //************************************
    DSP.ReadWaveform( "MyDig" , DigPin, rdData , simData, DSP_DATA_TYPE_ALL );  
    //NH_PLOT.TimeArray("DIG Read data", "TimeDomain", "ttrace1", rdData);

    // Create multisite data set
    //for ( SiteIter site = ActiveSites.Begin(); !site.End(); ++site ){
        //for(DigChan=0; DigChan<MaxDigChan; ++DigChan){   
            //DigData[*site] = rdData[*site][0];//[DigChan]; 
            DigData = rdData[SITE_1]; 
 
            MeasDigPFFT     = MATH.PowerFFT(DigData);
            MeasDigSpectrum = MATH.Log(MeasDigPFFT+(1.0*10e-18))*10.0;    
    
            MeasureFrequencyResultsS MeasDigResults;   
            MeasDigResults = MATH.MeasureFrequency(DigData,digFs/double(numDecRatio),0);  
            MeasDigPow     = CONV.VoltsTodBm(MeasDigResults.InterpolatedCarrierMagnitudeRMS+(1.0*10e-18), 50.0);

            dlogString = "Marker " + awgMarker + " " + AwgPin + " to " + DigPin + " DUT Trigger Power Fs=" + CONV.FloatToString(digFs) + " " + dlogNHBoxString;
            TestResult |= DLOG.Value(MeasDigPow, powLowLimit , powHighLimit,  "dBm", dlogString, "NullBin", TestFailed, UTL_VOID);


            double d_value= MeasDigPow;
            double d_hilimit = powHighLimit[SITE_1];
            double d_lolimit =powLowLimit[SITE_1];
            double d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
            pDlogTestResult |= pDatalogger->DLog( ++testID,AwgPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM,dlogString);

            dlogString = "Marker " + awgMarker + " " + AwgPin + " to " + DigPin + " DUT Trigger Freq  Fs=" + CONV.FloatToString(digFs) + " " + dlogNHBoxString;
            TestResult |= DLOG.Value(MeasDigResults.InterpolatedFrequencyOfTheCarrier, freqLowLimit , freqHighLimit,  "MHz", dlogString, "NullBin", TestFailed, UTL_VOID);
    
            d_value=MeasDigResults.InterpolatedFrequencyOfTheCarrier;
            d_hilimit = freqHighLimit[SITE_1];
            d_lolimit =freqLowLimit[SITE_1];
            d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
            pDlogTestResult |= pDatalogger->DLog( ++testID,AwgPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_MEGA, DCV::DLOG_UNIT_HZ,dlogString);






            //NH_PLOT.TimeArray("MyPlot","MyGrid", "MyTrace"+CONV.UnsignedToString(DigChan),DigData);
            //NH_PLOT.TimeArray("MyPlot","MyGrid2","MyTrace"+CONV.UnsignedToString(DigChan),MeasDigSpectrum); 
        //}
    //}

    //*******************************
    // Clean up
    //*******************************
    //DSP.Disconnect( AwgPin, DSP_TO_DUT);
    //DSP.Disconnect( DigPin, DSP_TO_DUT);
    //DSP.DisconnectTrigger(DigPin,DSP_TRIGGER_AWG_START);
    DSP.DisconnectTrigger(DigPin,DSP_TRIGGER_START);
    DSP.Stop(AwgPin);
    //DSP.Stop(DigPin);
    DSP.DeleteWaveform("MyAwg");
    DSP.DeleteWaveform("MyDig");
 
    return TestResult;
}


static TMResultM IOCheckAwgTrigger(PinM AwgPin, PinM AwgPinUnused, DSPMarkerS awgMarker, FloatS BBfreq, FloatS awgFs, UnsignedS awgNumPoints, PinM DigPin, PinML DigPinUnused, FloatS digFs, UnsignedS digNumPoints){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;         

    UnsignedS   numAwgLoops = 1000; // 0=loop forever;
    FloatM1D rdData(digNumPoints);
    FloatM1D simData(digNumPoints);

    UnsignedS DigChan;    
    UnsignedS numDecRatio = 1;
    UnsignedS numUtpAvgs  = 1;
    UnsignedS awgInterpolationRatio = 1;
    FloatS1D  DigData(digNumPoints);
    FloatS1D  MeasDigPFFT(digNumPoints/2+1);
    FloatS1D  MeasDigSpectrum(digNumPoints/2+1);
    FloatS    MeasDigPow;
    StringS   dlogString;
    FloatM    powLowLimit  = -12.0;
    FloatM    powHighLimit = -0.0;
    FloatM    freqLowLimit = BBfreq*0.9; //0.9MHz;
    FloatM    freqHighLimit= BBfreq*1.1; //1.1MHz;
 
    DSP.Initialize(AwgPin);
    DSP.Initialize(DigPin);
    DSP.Initialize(DigPinUnused);
    DSP.Initialize(AwgPinUnused);

		DSP.SetDUTImpedance( AwgPin,50.0 );
		DSP.SetDUTImpedance( DigPin,50.0 );
		DSP.SetDUTImpedance( AwgPinUnused,50.0 );
		DSP.SetDUTImpedance( DigPinUnused,50.0 );

    DSP.DisableInterpolationMode(AwgPin);
    DSP.DisableInterpolationMode(AwgPinUnused);
    DSP.Connect(AwgPin      , DSP_TO_DUT, DSP_MODE_SE );       
    DSP.Connect(AwgPinUnused, DSP_TO_DUT, DSP_MODE_SE ); 
    DSP.Connect(DigPin      , DSP_TO_DUT, DSP_MODE_SE );
    DSP.Connect(DigPinUnused, DSP_TO_DUT, DSP_MODE_SE );   
 
    DSP.SetResolution( AwgPin, DSP_RESOLUTION_HR );
	  DSPResolutionM res=DSP.GetResolution(AwgPin); 
    //DSP.EnableLowPrecisionMode(AwgPin);
    ConnectStateM cst =DSP.GetConnectState(AwgPin,DSP_TO_DUT);
    //cst.Print();
    DSPConnectModeM cm= DSP.GetConnectMode(AwgPin,DSP_TO_DUT);
    //cm.Print();
  
    // ****************************************
    // Setup AWG waveform
    //*****************************************
    //Create Sinewave
    FloatS1D awgData(awgNumPoints), awgData2(awgNumPoints);

    /* M/N=Ft/Fs */
    UnsignedS M = (BBfreq/awgFs)*awgNumPoints*awgInterpolationRatio;
    FloatS1D  WriteAwgMemArray(awgNumPoints);
    VP.GenerateRamp(0, FloatS(1), WriteAwgMemArray, 1, awgNumPoints);   
    VP.Sin((FloatS1D(WriteAwgMemArray)/MATH.Pow(FloatS(2),FloatS(16)))*(float)M*2.0*MATH.Rad(FloatS(180)), 1, awgData, 1, awgNumPoints); 
    awgData2 = 0.0;

    //Waveform definition
    DSP.DefineWaveform( "MyAwg", AwgPin); //+AwgPinUnused);
    DSP.LoadNormalizedWaveform( "MyAwg", awgData);
    //DSP.LoadWaveform  ( "MyAwg", awgData);
    //DSP.LoadWaveform  ( "MyAwg", awgData2); 
    //DSP.LoadNormalizedWaveform( "MyAwg", awgData);
    DSP.SetSampleRate ( "MyAwg", awgFs);
    DSP.SetPoints     ( "MyAwg", awgNumPoints);
    DSP.SetLoopCount  ( "MyAwg", numAwgLoops); //0 for loopforever
    DSP.SetRange      ( "MyAwg", 0.3);
  
    //***********************************
    // Setup Markers
    //*************************************  
    UnsignedM1D mCount(1);
    mCount.SetValue(0, 8192);
    //mCount.SetValue(1,16384);
    //mCount.SetValue(2,24576);
    //mCount.SetValue(3,32767);
    DSP.EnableMarker(AwgPin , awgMarker);
    DSP.ClearMarker ("MyAwg", AwgPin);
    DSP.LoadMarkers ("MyAwg", AwgPin, awgMarker, mCount/2);
    DSP.EnableInterpolationMode(AwgPin);
    DSP.SetInterpolationRatio("MyAwg",awgInterpolationRatio); 

	  //***************************************
	  //Set up Triggers
	  //***************************************
    DSP.ConnectDUTTrigger(AwgPin,DSP_TRIGGER_START,DSP_TRIGGER_RISING);    
    //**************************************
    // Setup remainder of AWG
    //**************************************
    DSP.SetGain      ( AwgPin      ,1 ,DSP_ANALOG_GAIN);
    DSP.SetGain      ( AwgPinUnused,1 ,DSP_DIGITAL_GAIN);
    DSP.SetOffsetMode( AwgPin      ,   DSP_OFFSET_INTERNAL );
    DSP.SetOffsetMode( AwgPinUnused,   DSP_OFFSET_INTERNAL );  
    DSP.SetStaticDCOutputOnStop( AwgPin      , 0.0);
    DSP.SetStaticDCOutputOnStop( AwgPinUnused, 0.0);
    DSP.SetCommonModeOffset    ( AwgPin      , 0.0);
    DSP.SetCommonModeOffset    ( AwgPinUnused, 0.0);   
    //************************************
    // Prepare
    //************************************ 
    DSP.Select( "MyAwg", AwgPin ); 
    DSP.Prepare();
    
    //********************************
    //Setup DIG Waveform
    //********************************
	  DSP.DefineWaveform( "MyDig", DigPin+DigPinUnused );
    DSP.SetSampleRate ( "MyDig", digFs);
    DSP.SetPoints     ( "MyDig", digNumPoints );
    DSP.SetRange      ( "MyDig", 0.6);
    DSP.SetUTPAveraging("MyDig", numUtpAvgs);    
    DSP.SetDecimationRatio( "MyDig", numDecRatio);
    DSP.Select        ( "MyDig", DigPin+DigPinUnused );
    DSP.Prepare();      
    //*********************************
    // Setup remainder of Dig
    //*********************************
    DSP.SetOffsetMode      ( DigPin, DSP_OFFSET_GROUND );
    DSP.SetCommonModeOffset( DigPin,  0);
    DSP.SetInvalidMeasureValue(DigPin+DigPinUnused,0);
    FloatM invalid = DSP.GetInvalidMeasureValue(DigPin);
	  //invalid[SITE_1].Print();	
	  //***************************************
	  //Set up Triggers
	  //***************************************
    //DSP.ConnectTrigger(DigPin,DSP_TRIGGER_AWG_START);
    DSP.ConnectDUTTrigger(DigPin,DSP_TRIGGER_START,DSP_TRIGGER_RISING);
    //DSP.ConnectDUTTrigger(pList,DSP_TRIGGER_START,DSP_TRIGGER_RISING);
    //DSP.ConnectTrigger(DigPin,DSP_TRIGGER_START_TOGETHER);
    //DSP.DisconnectTrigger(DigPin,DSP_TRIGGER_START);

    //********************************
    // Do Test
    //******************************** 
    DSP.SetTimeout(10e-3 +((1/awgFs))*awgNumPoints*(numAwgLoops+1));
    DSP.Start(DigPin);  
    DSP.Start(AwgPin);
    if(nhBrickEnum==RF_BRICK_1)
        CBIT.Set(K17, ALL_CBIT);     
    else if(nhBrickEnum==RF_BRICK_2)
        CBIT.Set(K18, ALL_CBIT);          
    
    TIME.Wait(10e-3);    
    CBIT.Open(K17+K18);  
      
	  BoolM1D awg_tmout = DSP.Wait(AwgPin);
    dlogString = "DUT Trigger " + AwgPin + " Timeout" + " " + dlogNHBoxString;
    TestResult |= DLOG.Value(awg_tmout[0], 0 , 0,  UTL_VOID, dlogString, "NullBin", TestFailed, UTL_VOID);
      

 bool  i_value;
 if (awg_tmout[0] == false)
     i_value = true;
 else 
     i_value = false;


 bool i_hilimit = true;
 bool i_lolimit = true;
 bool i_target = true;
 pDlogTestResult |= pDatalogger->DLog( ++testID,AwgPin, i_value, i_target,  i_lolimit, i_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_BOOL,dlogString);















      
    BoolM1D dig_tmout = DSP.Wait(DigPin);
    dlogString = "DUT Trigger " + AwgPin + " Marker " + awgMarker + " " + AwgPin +  " to " + DigPin + " DUT Trigger Timeout " + " " + dlogNHBoxString;
    TestResult |= DLOG.Value(dig_tmout[0], 0 , 0,  UTL_VOID, dlogString, "NullBin", TestFailed, UTL_VOID);
 



 //i_value;
 if (dig_tmout[0] == false)
     i_value = true;
 else 
     i_value = false;


 i_hilimit = true;
 i_lolimit = true;
 i_target = true;
pDlogTestResult |= pDatalogger->DLog( ++testID,AwgPin, i_value, i_target, i_hilimit, i_lolimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_BOOL,dlogString);









	  BoolM1D overRange = DSP.ReadOverrangeFlag(DigPin);
    if(overRange==true){
	    printf("Overrange\n");
      //overRange.Print();
    }   
    //************************************
    // Capture waveform
    //************************************
    DSP.ReadWaveform( "MyDig" , DigPin, rdData , simData, DSP_DATA_TYPE_ALL );  
    //NH_PLOT.TimeArray("DIG Read data", "TimeDomain", "ttrace1", rdData);

    // Create multisite data set
    //for ( SiteIter site = ActiveSites.Begin(); !site.End(); ++site ){
        //for(DigChan=0; DigChan<MaxDigChan; ++DigChan){   
            //DigData[*site] = rdData[*site][0];//[DigChan]; 
            DigData = rdData[SITE_1]; 
 
            MeasDigPFFT     = MATH.PowerFFT(DigData);
            MeasDigSpectrum = MATH.Log(MeasDigPFFT+(1.0*10e-18))*10.0;    
    
            MeasureFrequencyResultsS MeasDigResults;   
            MeasDigResults = MATH.MeasureFrequency(DigData,digFs/double(numDecRatio),0);  
            MeasDigPow     = CONV.VoltsTodBm(MeasDigResults.InterpolatedCarrierMagnitudeRMS+(1.0*10e-18), 50.0);

            dlogString = "DUT Trigger " + AwgPin + " Marker " + awgMarker + " " + AwgPin +  " to " + DigPin + " DUT Trigger Power Fs=" + CONV.FloatToString(digFs) + " " + dlogNHBoxString;
            TestResult |= DLOG.Value(MeasDigPow, powLowLimit , powHighLimit,  "dBm", dlogString, "NullBin", TestFailed, UTL_VOID);
            double d_value=MeasDigPow;
            double d_hilimit =powHighLimit[SITE_1];
            double d_lolimit =powLowLimit[SITE_1];
            double d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
            pDlogTestResult |= pDatalogger->DLog( ++testID,AwgPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM,dlogString);


            dlogString = "DUT Trigger " + AwgPin + " Marker " + awgMarker + " " + AwgPin +  " to " + DigPin + " DUT Trigger Freq  Fs=" + CONV.FloatToString(digFs) + " " + dlogNHBoxString;
            TestResult |= DLOG.Value(MeasDigResults.InterpolatedFrequencyOfTheCarrier, freqLowLimit , freqHighLimit,  "MHz", dlogString, "NullBin", TestFailed, UTL_VOID);
            d_value=MeasDigResults.InterpolatedFrequencyOfTheCarrier;
            d_hilimit =freqHighLimit[SITE_1];
            d_lolimit =freqLowLimit[SITE_1];
            d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
            pDlogTestResult |= pDatalogger->DLog( ++testID,AwgPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HZ,dlogString);
    
            //NH_PLOT.TimeArray("MyPlot","MyGrid", "MyTrace"+CONV.UnsignedToString(DigChan),DigData);
            //NH_PLOT.TimeArray("MyPlot","MyGrid2","MyTrace"+CONV.UnsignedToString(DigChan),MeasDigSpectrum); 
        //}
    //}

    //*******************************
    // Clean up
    //*******************************
    //DSP.Disconnect( AwgPin, DSP_TO_DUT);
    //DSP.Disconnect( DigPin, DSP_TO_DUT);
    DSP.DisconnectTrigger(AwgPin,DSP_TRIGGER_START);
    DSP.DisconnectTrigger(DigPin,DSP_TRIGGER_START);
    DSP.Stop(AwgPin);
    //DSP.Stop(DigPin);
    DSP.DeleteWaveform("MyAwg");
    DSP.DeleteWaveform("MyDig");
 
    return TestResult;
}


TMResultM CheckFPGA(void){

    StringS rfTitle = "RFNH Check FPGA";
    pDatalogger->DLogTestTitle( rfTitle );
    testID = checkFPGA_BaseTestID;


    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    PinM testPin = "Slot216_RF_1";
   

        if(nhBrickEnum==RF_BRICK_1)
        {
            testPin = "Slot216_RF_1";         
        }
        else if(nhBrickEnum==RF_BRICK_2)
        {
            testPin = "Slot217_RF_1";         
        }



    /*FPGA Revision*/
    UnsignedS FPGARevision;
    UnsignedS TestRegister;

    pDatalogger->DLogTestMessage(0," ");
    pDatalogger->DLogTestMessage(0,"NH FPGA & Baseboard ");
 
    //static BoolS IsNighthawkCPIn(void);
    //IsNighthawkThere = RFDIAG.IsNighthawkCPIn();
    //std::cout<<"\tNighthawk CPIn present "<<(IsNighthawkThere ? "TRUE" : "FALSE")<<std::endl;
    //pDatalogger->DLogTestMessage(0,"\tNighthawk CPIn present " + StringS(IsNighthawkThere ? "TRUE" : "FALSE"));
    //TestResult |= DLOG.Value(UnsignedS(bool(IsNighthawkThere)), 1 , 1,  UTL_VOID, "NightHawk CPIn Present", "NullBin", TestFailed, UTL_VOID);
 
    // returns the value read from the given register.
    //static UnsignedS ReadRegister (const UnsignedS& Brick, const UnsignedS& Address);
    FPGARevision = RFDIAG.ReadRegister ((unsigned)nhBrickEnum, 0x500); //CPIn
    //std::cout<<" "<<std::endl;
    std::cout<<"\tNighthawk Baseboard FPGA Internal Revision 0x"<<hex<<FPGARevision<<"   "<<nhBrickEnum<<std::endl;
    FPGARevision = FPGARevision&(0x00FFFFFF); //mask the encryption bits
    TestResult |= DLOG.Value(FPGARevision, 0x010127 , UTL_VOID,  UTL_VOID, "NightHawk FPGA Internal Revision " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    unsigned h_value = FPGARevision;
    unsigned h_hilimit =  0x00FFFFFF;
    unsigned h_lolimit = 65831;
    unsigned h_target =  65831;


    //DiagSupportLib::GetTaskLimits ("NH Baseboard FPGA Internal Revision", h_target, h_lolimit, h_hilimit, (unsigned)1, (unsigned)0, (unsigned)100);

    StringS dlogString =  "NightHawk FPGA Internal Revision " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, h_value, h_target,h_lolimit , h_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,dlogString);
    //FPGARevision = RFDIAG.ReadNighthawkRegister (nhBrickEnum, 0x60); //CPIx    
    //DLOG.Value(FPGARevision, 0x109 , 0x109,  UTL_VOID, "NightHawk FPGA Revision");

    // writes the given value to the given register.
    //static void WriteRegister (const UnsignedS& Brick, const UnsignedS& Address, const UnsignedS& Value);
    RFDIAG.WriteRegister ((unsigned)nhBrickEnum, 0x504, 0x0);//write to test register and then read back
    TestRegister = RFDIAG.ReadRegister ((unsigned)nhBrickEnum, 0x504); //CPIn
    TestResult |= DLOG.Value(TestRegister, 0x0 , 0x0,  UTL_VOID, "NightHawk FPGA Test Register W/R 0 "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
      h_value = TestRegister;
      h_hilimit = 0x0;
      h_lolimit = 0x0;
      h_target = 0x0;
      dlogString =   "NightHawk FPGA Test Register W/R 0 " + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, h_value, h_target, h_lolimit, h_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,dlogString);


    RFDIAG.WriteRegister ((unsigned)nhBrickEnum, 0x504, 0x3BADBEEF);//write to test register and then read back
    TestRegister = RFDIAG.ReadRegister ((unsigned)nhBrickEnum, 0x504); //CPIn
    TestResult |= DLOG.Value(TestRegister, 0x3BADBEEF , 0x3BADBEEF,  UTL_VOID, "NightHawk FPGA Test Register W/R 3BADBEEF "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
      h_value = TestRegister;
      h_hilimit = 0x3BADBEEF;
      h_lolimit = 0x3BADBEEF;
      h_target = 0x3BADBEEF;
      dlogString =   "NightHawk FPGA Test Register W/R 3BADBEEF "+ dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, h_value, h_target, h_lolimit, h_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,dlogString);


      FPGARevision = RFDIAG.ReadRegister ((unsigned)nhBrickEnum, 0xFC); //CPIn
    TestResult |= DLOG.Value(FPGARevision, 0x010101 , UTL_VOID,  UTL_VOID, "NightHawk FPGA Revision " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
      h_value = FPGARevision;
      h_hilimit = 0x00FFFFFF;
      h_lolimit = 65793;
      h_target = 65793;
      dlogString =   "NightHawk FPGA Revision " + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, h_value, h_target, h_lolimit, h_hilimit , DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,dlogString);
    //UnsignedS FanStatus, AD9558Status, PexStatus, Max16046Status;    
    //FanStatus = RFDIAG.ReadRegister ((unsigned)nhBrickEnum, 0x514);
    //TestResult |= DLOG.Value(FanStatus, 0x3 , 0x3,  UTL_VOID, "Baseboard Fan 2P5V", "NullBin", TestFailed, UTL_VOID);

    //AD9558Status = RFDIAG.ReadRegister ((unsigned)nhBrickEnum, 0x51C);
    //TestResult |= DLOG.Value(AD9558Status, 0x0 , 0xF,  UTL_VOID, "Baseboard AD9558 REF Status", "NullBin", TestFailed, UTL_VOID);

    //PexStatus = RFDIAG.ReadRegister ((unsigned)nhBrickEnum, 0x518);
    //TestResult |= DLOG.Value(PexStatus, 0xF , 0xF,  UTL_VOID, "Baseboard PEX Status", "NullBin", TestFailed, UTL_VOID);
    
    //currently not implemented, voltage monitor
    //   Max16046Status = RFDIAG.ReadRegister (nhBrickEnum, 0x520);
    //   TestResult |= DLOG.Value(Max16046Status, 0xF , 0xF,  UTL_VOID, "MAX16046 Status", "NullBin", TestFailed, UTL_VOID);

    UnsignedS FPGATempADCcode;
    FloatS    FPGATemp;
    FPGATempADCcode = RFDIAG.ReadRegister ((unsigned)nhBrickEnum, 0x0524); //read FPGA temperature sensor    
    FPGATemp = (((double)FPGATempADCcode*503.975)/1024)-273.15;
    TestResult |= DLOG.Value(FPGATemp, 20, 70, "C", "Baseboard FPGA Temperature "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);    

      double    d_value=FPGATemp;
      double   d_hilimit = 70.;
      double   d_lolimit = 20;
      double   d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
      dlogString = "Baseboard FPGA Temperature " + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DEGREE,dlogString);


    FloatS bbOutletTemp, bbInletTemp, u10Temp, u13Temp;
    RFDIAG.GetNighthawkBoardTemp(nhBrickEnum, bbOutletTemp, bbInletTemp, u10Temp, u13Temp);
    TestResult |= DLOG.Value(bbOutletTemp, 20, 50, "C", "Baseboard Outlet Temperature "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value=bbOutletTemp;
    d_hilimit = 50.;
    d_lolimit = 20;
    d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
    dlogString = "Baseboard Outlet Temperature "+ dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DEGREE,dlogString);


    TestResult |= DLOG.Value(bbInletTemp,  20, 50, "C", "Baseboard Inlet  Temperature "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value=bbInletTemp;
    d_hilimit = 50.;
    d_lolimit = 20;
    d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
    dlogString ="Baseboard Inlet  Temperature "+ dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DEGREE,dlogString);







    TestResult |= DLOG.Value(u10Temp    ,  20, 50, "C", "Baseboard U10    Temperature "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID); //if u10 not present same reading as outlet temp
    d_value=u10Temp;
    d_hilimit = 50.;
    d_lolimit = 20;
    d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
    dlogString = "Baseboard U10    Temperature " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DEGREE,dlogString);






    TestResult |= DLOG.Value(u13Temp    ,  20, 50, "C", "Baseboard U13    Temperature "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID); //if u13 not presetn same reading as outlet temp
    d_value=u13Temp;
    d_hilimit = 50.;
    d_lolimit = 20;
    d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
    dlogString = "Baseboard U13    Temperature "+ dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DEGREE,dlogString);















    UnsignedS FPGAStatus, pllLock, vccIntAlarm, vccAuxAlarm, userTempAlarm, overTemp;
    FPGAStatus = RFDIAG.ReadRegister ((unsigned)nhBrickEnum, 0x0508); //read FPGA status
    pllLock       = FPGAStatus&0x007C;
    vccIntAlarm   = FPGAStatus&0x20000;
    vccAuxAlarm   = FPGAStatus&0x40000;
    userTempAlarm = FPGAStatus&0x80000;
    overTemp      = FPGAStatus&0x10000;
    TestResult |= DLOG.Value(pllLock,       0x7C, 0x7C, UTL_VOID, "DDR3 Clock Reset, PLL Lock "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
      h_value = pllLock;
      h_hilimit =  0x7C;
      h_lolimit =  0x7C;
      h_target = 0x7C;
      dlogString =    "DDR3 Clock Reset, PLL Lock "  + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, h_value, h_target, h_lolimit, h_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,dlogString);
    TestResult |= DLOG.Value(vccIntAlarm,   0, 0, UTL_VOID, "VCCINT ALARM: low 0.95V,  high 1.05V "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
      h_value = vccIntAlarm;
      h_hilimit =  0;
      h_lolimit =  0;
      h_target = 0;
      dlogString =    "VCCINT ALARM: low 0.95V,  high 1.05V "  + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, h_value, h_target, h_lolimit, h_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,dlogString);
    TestResult |= DLOG.Value(vccAuxAlarm,   0, 0, UTL_VOID, "VCCAUX ALARM: low 2.375V, high 2.625V "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
      h_value = vccAuxAlarm;
      h_hilimit =  0;
      h_lolimit =  0;
      h_target = 0;
      dlogString =    "VCCAUX ALARM: low 2.375V, high 2.625V "  + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, h_value, h_target, h_lolimit, h_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,dlogString);
    TestResult |= DLOG.Value(userTempAlarm, 0, 0, UTL_VOID, "User Temp ALARM(C):trigger temp  85, reset temp 60 "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
      h_value = userTempAlarm;
      h_hilimit =  0;
      h_lolimit =  0;
      h_target = 0;
      dlogString =    "User Temp ALARM(C):trigger temp  85, reset temp 60 "  + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, h_value, h_target, h_lolimit, h_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,dlogString);
    TestResult |= DLOG.Value(overTemp,      0, 0, UTL_VOID, "User Temp ALARM(C):trigger temp 125, reset temp 70 "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
      
      h_value = userTempAlarm;
      h_hilimit =  0;
      h_lolimit =  0;
      h_target = 0;
      dlogString =   "User Temp ALARM(C):trigger temp 125, reset temp 70 "  + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, h_value, h_target,  h_lolimit, h_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,dlogString);
    UnsignedS CalSize;
    CalSize = RFDIAG.GetNighthawkCalStorageSize(nhBrickEnum);
    TestResult |= DLOG.Value(CalSize, 14614528, UTL_VOID, UTL_VOID, "Calibration Storage Size Bytes "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
      UnsignedS    i_value = CalSize;
      UnsignedS   i_hilimit =  14614528;
      UnsignedS   i_lolimit =  14614528;
      UnsignedS   i_target = 14614528;
      dlogString =    "Calibration Storage Size Bytes "  + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, i_value, i_target,  i_lolimit, i_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,dlogString);

   return TestResult;
}

static void CheckAwgMemory(UnsignedS1D WriteAwgMemArray, unsigned NumAwgMemBlocks, unsigned AwgMemStartAddr,FloatS &numFails){
    UnsignedS1D ReadAwgMemArray  ((WriteAwgMemArray.GetSize()), 0x0000);
    unsigned *writeptrAwg, *dummyAwg;
    unsigned *readptrAwg;
    int i, StepThruMem;
    BoolS       DebugMemTest   = false; //true;
    numFails = 0;
   
    WriteAwgMemArray.GetPointers(writeptrAwg, dummyAwg);
    ReadAwgMemArray.GetPointers (readptrAwg,  dummyAwg);
  
    for(i=0;i<NumAwgMemBlocks;++i)
    {   
        RFDIAG.WriteNighthawkAwgMemory(nhBrickEnum, AwgMemStartAddr+((WriteAwgMemArray.GetSize())*i), writeptrAwg, WriteAwgMemArray.GetSize());  
        RFDIAG.ReadNighthawkAwgMemory (nhBrickEnum, AwgMemStartAddr+((ReadAwgMemArray.GetSize())*i),  readptrAwg,  ReadAwgMemArray.GetSize());
        if(WriteAwgMemArray!=ReadAwgMemArray)
        {
            for(StepThruMem=0; StepThruMem<(WriteAwgMemArray.GetSize()); ++StepThruMem) //step thru each point if fail
            {
                if(WriteAwgMemArray[StepThruMem]!=(ReadAwgMemArray[StepThruMem]))
                {
                    ++numFails;
                    if(DebugMemTest)
                        std::cout<<dec<<"Bad Awg mem location "<<StepThruMem<<std::endl;
                }
            }
        }
    }
}

static void CheckDigMemory(UnsignedS1D WriteDigMemArray, unsigned NumDigMemBlocks, unsigned DigMemStartAddr,FloatS &numFails){
    UnsignedS1D ReadDigMemArray  ((WriteDigMemArray.GetSize()), 0x0000);
    unsigned *writeptrDig, *dummyDig;
    unsigned *readptrDig;
    int i, StepThruMem;
    BoolS       DebugMemTest   = false; //true;
    numFails = 0;
    
    WriteDigMemArray.GetPointers(writeptrDig, dummyDig);
    ReadDigMemArray.GetPointers (readptrDig,  dummyDig);
  
    for(i=0;i<NumDigMemBlocks;++i)
    {     
        RFDIAG.WriteNighthawkDigMemory(nhBrickEnum, DigMemStartAddr+((WriteDigMemArray.GetSize())*i), writeptrDig, WriteDigMemArray.GetSize());  
        RFDIAG.ReadNighthawkDigMemory (nhBrickEnum, DigMemStartAddr+((ReadDigMemArray.GetSize())*i),  readptrDig,  ReadDigMemArray.GetSize());
        if(WriteDigMemArray!=ReadDigMemArray)
        {
            for(StepThruMem=0; StepThruMem<(WriteDigMemArray.GetSize()); ++StepThruMem) //step thru each point if fail
            {
                if(WriteDigMemArray[StepThruMem]!=(ReadDigMemArray[StepThruMem]))
                {
                    ++numFails;
                    if(DebugMemTest)
                        std::cout<<dec<<"Bad Dig mem location "<<StepThruMem<<std::endl;
                }
            }
        }
    }
}

static TMResultM CheckDIGHBFpgaRev(void)
{
    TMResultM   TestResult     = TM_PASS;

    int             testID;
    UnsignedS       digSlotNum;          
    unsigned int    revision;          
    unsigned int    expected;
    unsigned int    loLimit;
    unsigned int    hiLimit;
    StringS         commentString;

    PinML dighbpins("ALL_DIGHB"); // All pins from adapter board. 
    NH_TRACE( "dighbpins", dighbpins)
    utl_IPinML iPins = UTL_GetInternalPinML(dighbpins);

    PinGroupFilter filterOnePinPerSlot(iPins, DIGHB::CHANNELS_PER_BOARD);	// Select any available channel on the slot
    utl_IPinML onePinPerSlot(filterOnePinPerSlot.PinMLGroup());

    // loop pins
    for (utl_IPinMLIter i_pins = onePinPerSlot.Begin(); !i_pins.End(); ++i_pins)
    {
            PinM digpin = (*i_pins).GetPinName();
            digSlotNum = (*i_pins).GetBoardSlot();
            testID = digSlotNum;
            BoolM TestFailed = false;
            NH_TRACE( "digpin", digpin)
            NH_TRACE( "digSlotNum", digSlotNum)

            //CPLD Revision
            // Do not check revision on DMDx or DMD testers. Xseries only test. See SPR 165000
            StringS headType   = SYS.GetTestHeadType();
            if (headType != "DMD" && headType != "DMDx")
            {
                revision = DSPDIAG.GetCPLDRevision(digpin);
                DiagSupportLib::GetTaskLimits("DIGHB_CPLD_Revision", expected, loLimit, hiLimit, expected, loLimit, hiLimit);
                if (SYS.TesterSimulated()) revision = expected;
                IO.Print(commentString, "CPLD Revision %hu.%hu.%hu, DigHBSlot%u ", (UnsignedS)((revision >> 16) & 0xFF), (UnsignedS)((revision >> 8) & 0xFF), (UnsignedS)(revision & 0xFF), digSlotNum);
                TestFailed = false;
                TestResult |= DLOG.Value( UnsignedS(revision), UnsignedS(loLimit), UnsignedS(hiLimit),  UTL_VOID, commentString, "NullBin", TestFailed, UTL_VOID);
                pDlogTestResult |= pDatalogger->DLog(testID, digpin, revision, expected, loLimit, hiLimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, commentString);
            }

            //FPGA Revision
            revision = DSPDIAG.GetFPGARevision(digpin);
            DiagSupportLib::GetTaskLimits("DIGHB_FPGA_Revision", expected, loLimit, hiLimit, expected, loLimit, hiLimit);
            if (SYS.TesterSimulated()) revision = expected;
            IO.Print(commentString, "FPGA Revision %hu.%hu.%hu, DigHBSlot%u ", (UnsignedS)((revision >> 16) & 0xFF), (UnsignedS)((revision >> 8) & 0xFF), (UnsignedS)(revision & 0xFF), digSlotNum);
            TestFailed = false;
            TestResult |= DLOG.Value( UnsignedS(revision), UnsignedS(loLimit), UnsignedS(hiLimit),  UTL_VOID, commentString, "NullBin", TestFailed, UTL_VOID);
            pDlogTestResult |= pDatalogger->DLog(testID+10, digpin, revision, expected, loLimit, hiLimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, commentString);
    }

    return TestResult;
}

static TMResultM CheckDIGHBTemperature(void)
{
    TMResultM   TestResult     = TM_PASS;

    double  loLimit = 5.0;
    double  hiLimit = 70.0;
    double  expected = 35.0;
    double  temp = 0;

    PinML dighbpins("ALL_DIGHB"); // All pins from adapter board. 
    NH_TRACE( "dighbpins", dighbpins)
    utl_IPinML iPins = UTL_GetInternalPinML(dighbpins);

    PinGroupFilter filterOnePinPerSlot(iPins, DIGHB::CHANNELS_PER_BOARD);	// Select any available channel on the slot
    utl_IPinML onePinPerSlot(filterOnePinPerSlot.PinMLGroup());
    SlotIPinMLMap onePinPerSlotMap(filterOnePinPerSlot.SlotPinMLGroupMap());

    int numDigits = 1;
    SlotIPinMLMap::iterator slotItr;
    for (slotItr = onePinPerSlotMap.begin(); slotItr!= onePinPerSlotMap.end(); slotItr++ )
    {
            int slot = (*slotItr).first;
            NH_TRACE( "digSlotNum", slot)

            temp = UTL_SYSTEMDIAG::GetTempSensor(slot, 0, 35.0);
            DiagSupportLib::GetTaskLimits("DIGHB_OutputTemperature", expected, loLimit, hiLimit, expected, loLimit, hiLimit);
            if (SYS.TesterSimulated()) temp = expected;
            BoolM TestFailed = false;
            TestResult |= DLOG.Value( FloatS(temp), FloatS(loLimit), FloatS(hiLimit),  UTL_VOID, "DIGHB Output Temperature (i2c 0)", "NullBin", TestFailed, UTL_VOID);
            pDlogTestResult |= DCV::GenericDlog::DLog(10, slot, TR_NO_INT, temp, expected, loLimit, hiLimit,
                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DEGREE, "DIGHB Output Temperature (i2c 0)", numDigits);

            TestFailed = false;
            temp = UTL_SYSTEMDIAG::GetTempSensor(slot, 1, 35.0);
            DiagSupportLib::GetTaskLimits("DIGHB_InputTemperature", expected, loLimit, hiLimit, expected, loLimit, hiLimit);
            if (SYS.TesterSimulated()) temp = expected;
            TestResult |= DLOG.Value( FloatS(temp), FloatS(loLimit), FloatS(hiLimit),  UTL_VOID, "DIGHB Input Temperature (i2c 0)", "NullBin", TestFailed, UTL_VOID);
            pDlogTestResult |= DCV::GenericDlog::DLog(20, slot, TR_NO_INT, temp, expected, loLimit, hiLimit,
                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DEGREE, "DIGHB Input Temperature (i2c 1)", numDigits);

    }

    return TestResult;
}

namespace /*unnamed*/ {


    // The limit values in this structure are initialized to at compile time.
    // The XML limits are filled in during Execute()

    // Xseries DIGHB     
    dcvPwrMonChInfo mon1Channels[] =
    {
        {   /* channel  */ 0,
            /* name     */ "P0V9_CPIN_MON",
            /* expected */ 0.9,
            /* loLim    */ 0.75,
            /* hiLim    */ 1.05
        },
        {   /* channel  */ 1,
            /* name     */ "P1V5_MON",
            /* expected */ 1.5,
            /* loLim    */ 1.4,
            /* hiLim    */ 1.65
        },
        {   /* channel  */ 2,
            /* name     */ "P2V5_CPIN_MON",
            /* expected */ 2.5,
            /* loLim    */ 2.25,
            /* hiLim    */ 2.75
        },
        {   /* channel  */ 3,
            /* name     */ "P1V8_MON",
            /* expected */ 1.8,
            /* loLim    */ 1.6,
            /* hiLim    */ 2.0
        },
        {   /* channel  */ 4,
            /* name     */ "P1V1_CPIN_MON",
            /* expected */ 1.1,
            /* loLim    */ 0.95,
            /* hiLim    */ 1.2
        },
		// Channel 5 is not used.
        {   /* channel  */ 6,
            /* name     */ "P1V35_MON",
            /* expected */ 1.35,
            /* loLim    */ 1.25,
            /* hiLim    */ 1.6
        },
        {   /* channel  */ 7,
            /* name     */ "P1V0_MON", 
            /* expected */ 1.0,
            /* loLim    */ 0.85,
            /* hiLim    */ 1.15
        },
		// Channels 8 and 9 not used.
        {   /* channel  */ 10,
            /* name     */ "P1V2_MON",
            /* expected */ 1.2,
            /* loLim    */ 1.1,
            /* hiLim    */ 1.35
        },
        {   /* channel  */ 11,
            /* name     */ "SEQ_B_MON",
            /* expected */ 2.6,
            /* loLim    */ 1.4,
            /* hiLim    */ 5.5
        }
    };

    const dcvPwrMonChInfo mon2Channels[] =
    {
		// Channel 0 is not used.
        {   /* channel  */ 1,
            /* name     */ "P2V0_FPGA1_MON",
            /* expected */ 2.00,
            /* loLim    */ 1.80,
            /* hiLim    */ 2.20
        },
        {   /* channel  */ 2,
            /* name     */ "P2V0_FPGA2_MON",
            /* expected */ 2.00,
            /* loLim    */ 1.80,
            /* hiLim    */ 2.20
        },
        {   /* channel  */ 3, 
            /* name     */ "P2V5_FPGA_MON",
            /* expected */ 2.5,
            /* loLim    */ 2.25,
            /* hiLim    */ 2.75
        },
        {   /* channel  */ 4,
            /* name     */ "P3V3_FPGA1_MON",
            /* expected */ 3.3,
            /* loLim    */ 3.15,
            /* hiLim    */ 3.45
        },
        {   /* channel  */ 5,
            /* name     */ "P3V3_FPGA2_MON",
            /* expected */ 3.3,
            /* loLim    */ 3.15,
            /* hiLim    */ 3.45
        }
		// Channels 6 thru 11 not used.
    };
    size_t sizeof_mon1 = sizeof(mon1Channels) / sizeof(mon1Channels[0]);
    size_t sizeof_mon2 = sizeof(mon2Channels) / sizeof(mon2Channels[0]);

    dcvPwrMonInfo pwrMonInfo1 = {
        /* partName      */ "MAX16046",
        /* busName       */ "CpiB2",
        /* devAddr       */ 0xA0,
        /* numOfChToTest */ sizeof_mon1,
        /* channels      */ mon1Channels
    };

    dcvPwrMonInfo pwrMonInfo2 = {
        /* partName      */ "MAX16046",
        /* busName       */ "CpiB2",
        /* devAddr       */ 0xA4,
        /* numOfChToTest */ sizeof_mon2,
        /* channels      */ mon2Channels
    };

    // DMDx DIGHB     
    dcvPwrMonChInfo mon1ChannelsDMDx[] =
    {
        {   /* channel  */ 0,
            /* name     */ "48V_I_SENSE",
            /* expected */ 0.072,
            /* loLim    */ 0.0,
            /* hiLim    */ 0.420
        },
        {   /* channel  */ 1,
            /* name     */ "INST_PWR_GOOD",
            /* expected */ 2.5,
            /* loLim    */ 2.25,
            /* hiLim    */ 2.75
        },
        // Channel 2 is not used.
        {   /* channel  */ 3,
            /* name     */ "N5V0BI_MON",
            /* expected */ 3.0,
            /* loLim    */ 2.75,
            /* hiLim    */ 3.25
        },
        {   /* channel  */ 4,
            /* name     */ "P10V5BI_MON",
            /* expected */ 3.4,
            /* loLim    */ 3.15,
            /* hiLim    */ 3.65
        },
        {   /* channel  */ 5,
            /* name     */ "P5VBI_MON",
            /* expected */ 5.0,
            /* loLim    */ 4.75,
            /* hiLim    */ 5.25
        },
        {   /* channel  */ 6,
            /* name     */ "P0V9BI_MON",
            /* expected */ 0.9,
            /* loLim    */ 0.75,
            /* hiLim    */ 1.05
        },
        {   /* channel  */ 7,
            /* name     */ "P2V5BI_MON", 
            /* expected */ 2.5,
            /* loLim    */ 2.25,
            /* hiLim    */ 2.75
        },
        {   /* channel  */ 8,
            /* name     */ "P1V8BI_MON",
            /* expected */ 1.8,
            /* loLim    */ 1.55,
            /* hiLim    */ 2.05
        },
        {   /* channel  */ 9,
            /* name     */ "P1V5BI_MON",
            /* expected */ 1.5,
            /* loLim    */ 1.25,
            /* hiLim    */ 1.75
        },
        {   /* channel  */ 10,
            /* name     */ "P1V1BI_MON",
            /* expected */ 1.1,
            /* loLim    */ 0.85,
            /* hiLim    */ 1.35
        },
        {   /* channel  */ 11,
            /* name     */ "P3V3BI_MON",
            /* expected */ 3.3,
            /* loLim    */ 3.05,
            /* hiLim    */ 3.55
        }
    };

    const dcvPwrMonChInfo mon2ChannelsDMDx[] =
    {
        // Channel 0 is not used.
        {   /* channel  */ 0,
            /* name     */ "P1V0_MON",
            /* expected */ 1.00,
            /* loLim    */ 0.80,
            /* hiLim    */ 1.20
        },
        {   /* channel  */ 1,
            /* name     */ "P1V5_MON",
            /* expected */ 1.50,
            /* loLim    */ 1.25,
            /* hiLim    */ 1.75
        },
        {   /* channel  */ 2,
            /* name     */ "P1V8_MON",
            /* expected */ 1.8,
            /* loLim    */ 1.55,
            /* hiLim    */ 2.05
        },
        {   /* channel  */ 3,
            /* name     */ "P2V5_FPGA_MON",
            /* expected */ 2.5,
            /* loLim    */ 2.25,
            /* hiLim    */ 2.75
        },
        {   /* channel  */ 4,
            /* name     */ "P2V0_FPGA1_MON",
            /* expected */ 2.0,
            /* loLim    */ 1.75,
            /* hiLim    */ 2.25
        },
        {   /* channel  */ 5,
            /* name     */ "P2V0_FPGA2_MON",
            /* expected */ 2.0,
            /* loLim    */ 1.75,
            /* hiLim    */ 2.25
        },
        {   /* channel  */ 6,
            /* name     */ "P3V3_FPGA1_MON",
            /* expected */ 3.30,
            /* loLim    */ 3.05,
            /* hiLim    */ 3.55
        },
        {   /* channel  */ 7,
            /* name     */ "P3V3_FPGA2_MON",
            /* expected */ 3.30,
            /* loLim    */ 3.05,
            /* hiLim    */ 3.55
        }
        // Channels 8 thru 11 not used.
    };
    size_t sizeof_mon1_DMDx = sizeof(mon1ChannelsDMDx) / sizeof(mon1ChannelsDMDx[0]);
    size_t sizeof_mon2_DMDx = sizeof(mon2ChannelsDMDx) / sizeof(mon2ChannelsDMDx[0]);

    dcvPwrMonInfo pwrMonInfo1DMDx = {
        /* partName      */ "MAX16046",
        /* busName       */ "CpiB2",
        /* devAddr       */ 0xA0,
        /* numOfChToTest */ sizeof_mon1_DMDx,
        /* channels      */ mon1ChannelsDMDx
    };

    dcvPwrMonInfo pwrMonInfo2DMDx = {
        /* partName      */ "MAX16046",
        /* busName       */ "CpiB2",
        /* devAddr       */ 0xA4,
        /* numOfChToTest */ sizeof_mon2_DMDx,
        /* channels      */ mon2ChannelsDMDx
    };
};

static TMResultM CheckDIGHBPowerMonitors(void)
{
    TMResultM   TestResult     = TM_PASS;

    std::string const &systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());

    PinML dighbpins("ALL_DIGHB"); // All pins from adapter board. 
    //cout << dighbpins << endl;
    utl_IPinML iPins = UTL_GetInternalPinML(dighbpins);

    bool testPassed(true);
    if( systemType.compare("PHX") == 0 )
    {
        testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo1DMDx, iPins);
        testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo2DMDx, iPins);
    }
    else // Xseries 
    {
        testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo1, iPins);
        testPassed &= DcvPowerMonitor::doPowerMonitorTest(pwrMonInfo2, iPins);
    }
    pDlogTestResult |= testPassed;

    return testPassed ? TM_PASS : TM_FAIL;
}

//------------------------------------------------------------------------
// CheckDIGHBRegisters support functions/variables
//------------------------------------------------------------------------
// The following function recovers the SegBus after a "deadbad1" (= BUS OFF)
// Returns true if a Bus error was detected (and recovered)
bool DIGHBdcvReg::recoverReg(int /*slot*/, LTXC::Core::Register &reg, Core::HWContext &hwc)
{
	// A register error occurred. Check for bus shutdown (0xdeadbad1) and reset it
	int resetWaitDly(1); // Wait 1us after issuing an SBUS reset
	int errBits = reg.read(CPIN::SBUS_STAT) & CPIN::SBUS_STAT_SB_OFF;
	if (errBits != 0) {
		reg.write(CPIN::SBUS_CTL, CPIN::SBUS_CTL_RST);
		hwc.usDelay().wait(reg.getTag(resetWaitDly).get());
		return true;
	} 
	return false;
}

//------------------------------------------------------------------------

static LTXC::DCVAPI::DiagStatus DIGHBRegisterTest(
	const utl_IPinML& iPins,
	int   max_channels_per_section,
	const struct phxRegInfo *phxInfo)
{
	using namespace UTL;
	bool dlogPassed(true);
	char strMsg[256];
	DIGHBdcvReg testDcvReg;
	int testCrossTalk;

//	DiagSupportLib::GetCharParameter("Verbose", verbose);
//	DiagSupportLib::GetCharParameter("TestCrossTalkMethod", testCrossTalk);

	std::map<int, PinGroupFilter *> formatFilterMap; 	// Pin filter map
	std::map<int, utl_IPinML *> pinInfoGrpMap;				// IPinML map

	for (int regCnt=0; strcmp(phxInfo->regName, "LAST_REG"); ++regCnt, ++phxInfo)
	{
		if ((phxInfo->wrMask == 0) ||
			(phxInfo->regNum == 0x78) || (phxInfo->regNum == 0x8C) || // do not test I2C_RD or SPI_RD registers per Bill Fritzsche
			(phxInfo->regNum == 0x8 ) || // do not test CPLD register SBUS_LFSR
			(phxInfo->regNum == 0xC)  || // do not test CPLD register FPGA_DIAG
			(phxInfo->regNum == 0x20) || // do not test CPLD register SYN_INT_RCV
			(phxInfo->regNum == 0x24) || // do not test CPLD register SYN_EXT_RCV
			(phxInfo->regNum == 0x28) || // do not test CPLD register START_SEL
			(phxInfo->regNum == 0x2C) || // do not test CPLD register ARM_SEL
			(phxInfo->regNum == 0x30)    // do not test CPLD register STOP_SEL
			)
		{
			continue; // No bits to test
		}

		int testID = phxInfo->regNum;
		int regFmt = phxInfo->regFmt;
		int numChan = regFmt ? regFmt : max_channels_per_section; // One register per segment

		// Bus registers include all of Segment 0 plus Page 0 of all other segments.
		if ((phxInfo->segNum == 0) || (phxInfo->regNum < 0x100))
		{
			regFmt = 0;                          // 0 = Bus register
		}
		else if (regFmt == 0)
		{
			// Promote others from per-slot (regFmt 0) to per-segment (regFmt 64)
			regFmt = max_channels_per_section;  // Non-zero = resourced register
		}

		if (formatFilterMap.count(regFmt) == 0) {
			formatFilterMap[regFmt] = new PinGroupFilter(iPins, numChan);
		}
		PinGroupFilter *filtGrp = formatFilterMap[regFmt];

		if (pinInfoGrpMap.count(regFmt) == 0) {
			pinInfoGrpMap[regFmt] = new utl_IPinML(filtGrp->PinMLGroup());
		}
		utl_IPinML *pinInfoGrp = pinInfoGrpMap[regFmt];

		dcvRegInfo regInfo = {
			pinInfoGrp,
			phxInfo->regName,
			static_cast<int>(phxInfo->regNum),
			static_cast<int>(phxInfo->wrMask),
			static_cast<int>(phxInfo->weMask),
			static_cast<int>(phxInfo->segNum),
			regFmt,
			testID,
			{true,true,true}};

		testDcvReg.addReg(regInfo);
	}

	if (verbose) {
		int cnt = 0;
		std::cout << "\n";
		struct phxRegInfo *phxInfo = &(HBDIG_REGTEST[0]);
		for (int regCnt=0; strcmp(phxInfo->regName, "LAST_REG"); ++regCnt, ++phxInfo)
		{
			if (phxInfo->wrMask == 0) {
				continue; // No bits to test
			}

			dcvRegInfo tmp = testDcvReg.getReg(cnt);

			snprintf(strMsg, sizeof(strMsg),
				"RegId %3d: Pgid=%d, NumPins=%2d, Seg=%d, Fmt=%2d, Reg: %s",
				cnt,
				tmp.pinsToTest->GetPgid(), 
				tmp.pinsToTest->GetNumPins(),
				tmp.segNum,
				tmp.regFmt,
				tmp.regName.c_str());

			std::cout << strMsg << std::endl;
			cnt++;          
		}
	}

	// run register test

	dlogPassed = testDcvReg.doRegTest((LTXC::DCVAPI::testMethodEnum)testCrossTalk);

        // clean up the pgid's.
	std::map<int, PinGroupFilter *> ::iterator FilterIter(formatFilterMap.begin());
	while (FilterIter != formatFilterMap.end()) {
		delete (*FilterIter).second;
		++FilterIter;
	}

	std::map<int, utl_IPinML *>     ::iterator PinInfoIter(pinInfoGrpMap.begin());
	while (PinInfoIter != pinInfoGrpMap.end()) {
		delete (*PinInfoIter).second;
		++PinInfoIter;
	}

	return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

} // end DIGHBRegisterTest()

static TMResultM CheckDIGHBRegisters(void)
{
    TMResultM   TestResult     = TM_PASS;

    PinML dighbpins("ALL_DIGHB"); // All pins from adapter board. 
    //cout << dighbpins << endl;
    utl_IPinML iPins = UTL_GetInternalPinML(dighbpins);

    bool testPassed(true);
    testPassed &= DIGHBRegisterTest(iPins, DIGHB::CHANNELS_PER_SEGMENT, &(HBDIG_REGTEST[0]));
    pDlogTestResult |= testPassed;

    return testPassed ? TM_PASS : TM_FAIL;
}

static TMResultM CheckDIGHBMemory(void)
{
    TMResultM   TestResult     = TM_PASS;

    bool testPassed(true);

    PinML dighbpins("ALL_DIGHB"); // All pins from adapter board. 
    //cout << dighbpins << endl;
    utl_IPinML iPins = UTL_GetInternalPinML(dighbpins);

    // Get test mode
    bool sim_mode = Core::TesterBusIf::isSimMode();

    // Get parameters from SMC+
    int startAddr = 0x0;
    int length = 0x7ffffff;
    int memInc = 0x64000;    
    //if ( !DiagSupportLib::GetCharParameter("StartAddr", startAddr)) {
            startAddr = 0x0;
    //}
    //if ( !DiagSupportLib::GetCharParameter("Length", length)) {
            length = 0xffffffff;
    //}
    //if ( !DiagSupportLib::GetCharParameter("Inc", memInc)) {
            //memInc = 1;    
    //}

    //==================================================
    // Vector Memory SoDimm Test using testerbus
    //==================================================

    PinGroupFilter filtGrpBySegment(iPins, DIGHB::CHANNELS_PER_SEGMENT);
    utl_IPinML pinInfoGrpBySegment(filtGrpBySegment.PinMLGroup());

    dcvMemoryInfo sodimmMemInfo;
    sodimmMemInfo.memName               = "VMC memory segment1";
    sodimmMemInfo.regAddress            = LTXC::HBDIG::SEG1::HBDIG::MEMDAT_P;
    sodimmMemInfo.regData               = LTXC::HBDIG::SEG1::HBDIG::MEMDAT;
    sodimmMemInfo.testID                = 20000;
    sodimmMemInfo.pinsToTest            = pinInfoGrpBySegment;
    sodimmMemInfo.regAddress_Msk        = 0x7fffffff;
    sodimmMemInfo.regAddress_Wprtct     = 0x0;
    sodimmMemInfo.regData_Msk           = 0xffffffff;
    sodimmMemInfo.regData_Wprtct        = 0x0;
    sodimmMemInfo.segNum                = 1; 
    sodimmMemInfo.regFmt                = 0; // DIGHB::CHANNELS_PER_SEGMENT;
    sodimmMemInfo.startAddrToTest       = startAddr;
    sodimmMemInfo.addressInc            = memInc;
    sodimmMemInfo.numberOfFailsToDlog   = 20;
    sodimmMemInfo.numberOfPassesToDlog  = 0;
    if (sim_mode) {
            sodimmMemInfo.lengthOfAddressToTest = 32;
    } else {
            sodimmMemInfo.lengthOfAddressToTest = length;
    }
    for (int i=0; i<NUMOFPAT; i++) {
            sodimmMemInfo.patternsToTest[i] = true;
    }
    dcvMemory testVmcMemory(sodimmMemInfo);
    testPassed &= testVmcMemory.doMemTest();


    sodimmMemInfo.memName               = "VMC memory segment2";
    sodimmMemInfo.regAddress            = LTXC::HBDIG::SEG2::HBDIG::MEMDAT_P;
    sodimmMemInfo.regData               = LTXC::HBDIG::SEG2::HBDIG::MEMDAT;
    sodimmMemInfo.testID                = 30000;
    sodimmMemInfo.pinsToTest            = pinInfoGrpBySegment;
    sodimmMemInfo.regAddress_Msk        = 0x7fffffff;
    sodimmMemInfo.regAddress_Wprtct     = 0x0;
    sodimmMemInfo.regData_Msk           = 0xffffffff;
    sodimmMemInfo.regData_Wprtct        = 0x0;
    sodimmMemInfo.segNum                = 2; 
    sodimmMemInfo.regFmt                = 0; // DIGHB::CHANNELS_PER_SEGMENT;
    sodimmMemInfo.startAddrToTest       = startAddr;
    sodimmMemInfo.addressInc            = memInc;
    sodimmMemInfo.numberOfFailsToDlog   = 20;
    sodimmMemInfo.numberOfPassesToDlog  = 0;
    if (sim_mode) {
            sodimmMemInfo.lengthOfAddressToTest = 32;
    } else {
            sodimmMemInfo.lengthOfAddressToTest = length;
    }
    for (int i=0; i<NUMOFPAT; i++) {
            sodimmMemInfo.patternsToTest[i] = true;
    }
    dcvMemory testVmcMemory2(sodimmMemInfo);
    testPassed &= testVmcMemory2.doMemTest();


    //==================================================
    // Vector Memory SoDimm Test using BIST
    //==================================================

    unsigned long ddrBistStatus;
    struct ddrBistDatSel
    {
            StringS   name;
            const int  mode; 
    }
    ddrBistDatSel [] =
    {
            { "DDR BIST All ones",                              0x6},
            { "DDR BIST All zeros",                             0x4},
            { "DDR BIST LFSR32 - random shift register",        0x2},
            { "DDR BIST Alternating Ones and Zeros",            0x0},
    };


    for( PinMLIter pinIter = dighbpins.Begin(); !pinIter.End(); pinIter += DIGHB::CHANNELS_PER_SEGMENT)
    {
            IntS slot = (*pinIter).GetSlotNumber()[SITE_1];
            IntS channel = (*pinIter).GetSlotChannel()[SITE_1];

            for (int bistIdx = 0; bistIdx < sizeof(ddrBistDatSel)/sizeof(ddrBistDatSel[0]); ++bistIdx )
            {
                    DSPDIAG.Write(*pinIter, (const unsigned short)DDR_BIST_DPTH, DDR_BIST_DPTH_DEPTH_RESET); // reset memory depth = 0x3ffffff0
                    DSPDIAG.Write(*pinIter, (const unsigned short)DDR_BIST_CSR, DDR_BIST_CSR_DAT_SEL_WE | ddrBistDatSel[bistIdx].mode | DDR_BIST_CSR_START_RESET);
                    int cnt;
                    for (cnt = 0; cnt < 1000; ++cnt)
                    {
                            ddrBistStatus = DSPDIAG.Read(*pinIter, (const unsigned short)DDR_BIST_CSR);
                            if (~ddrBistStatus & DDR_BIST_CSR_START_RESET) break;
                            TIME.Wait(1e-3);
                    }
                    if (false) cout << "\t cnt: " << cnt << "\t DDR_BIST_CSR: " << hex << uppercase << ddrBistStatus << nouppercase << dec << "\t" << ddrBistDatSel[bistIdx].name << endl;
                    int bistResult = (ddrBistStatus & DDR_BIST_CSR_ERR) ? 1 : 0;
                    int testID = bistIdx * 100 + 30; 
                    testPassed &= DCV::GenericDlog::DLog(testID, slot, channel, bistResult, 0, 0, 0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, ddrBistDatSel[bistIdx].name);
            }
    }
    TIME.Wait(10e-3);

    pDlogTestResult |= testPassed;

    return testPassed ? TM_PASS : TM_FAIL;
}

//------------------------------------------------------------------------
// CheckDIGHBAdc support functions
//------------------------------------------------------------------------
// Uses the DIGHB to start digitizing signals on the input pin.
static UnsignedM1D DigitizePattern(const PinM& InputPin, const UnsignedS& NumSamples, const FloatS& SampleRate, const unsigned short& pattern)
{
	//std::cout << "DigitizePattern( " << InputPin << ", NumSamples=" << NumSamples << ", SampleRate="<< SampleRate  << ", pattern=" << pattern  << " )" << std::endl;

	// Define a waveform to contain the digitized input signal
	DSP.DefineWaveform("Waveform", InputPin);
	DSP.DisableDownconversionMode(InputPin);
	DSP.SetSampleRate("Waveform", SampleRate);
	DSP.SetPoints("Waveform", NumSamples);
	DSP.SetFilter("Waveform", DSP_FILTER_BYPASS, 50e6);
	DSP.SetLoopCount("Waveform", 1);

	// Select and prepare waveform
	DSP.Select("Waveform", InputPin);
	DSP.Prepare();

	// Set the internal test pattern of the ADCLS (ADC52LB69)
	const unsigned char mode = 0x66; // single pattern for CHA & CHB of ADC52LB69
	DSPDIAG.SetTestPatternADCLS(InputPin, mode, pattern);

	// Start the digitizer and wait for capture to finish
	DSP.Start(InputPin);
	DSP.Wait(InputPin);

	// Read back data using sized SV array
	//FloatM1D waveData(NumSamples), simData(NumSamples, pattern);
	//DSP.ReadWaveform("Waveform", InputPin, waveData, simData);
	//std::cout << "waveData: " << waveData << std::endl;

	unsigned long simData =  pattern << 7; 
	UnsignedM1D sampleData(NumSamples);
	DSPDIAG.Write(InputPin, MEMDAT_P, 0x00000000);
	for (int idx = 0 ; idx < NumSamples; ++idx)
	{
		unsigned long sample = (SYS.TesterSimulated() ? pattern << 7 : DSPDIAG.Read(InputPin, MEMDAT));
		sample >>=7;
		//std::cout << "\t sample: " <<  std::hex << std::uppercase << sample << std::nouppercase << std::dec << std::endl;
		sampleData[SITE_1][idx] = sample;
		//sampleData[SITE_1][idx] = (unsigned long)((waveData[SITE_1][idx] / 32767.5 - 0.5) * 128.0);
	}
	//std::cout << "sampleData: " <<  std::hex << std::uppercase << sampleData << std::nouppercase << std::dec << std::endl;

	return sampleData;
}

static BoolS IsDIGHBPatternValid(const unsigned short& pattern)
{
	unsigned short patterns[] = {0x1,0x2,0x4,0x8,0x10,0x20,0x40,0x80,0x100,0x200,0x400,0x800,0x1000,0x2000,0x4000,0x8000};

	std::set<unsigned short> patternsSet (patterns, patterns+16);

	return (patternsSet.count(pattern)!=0);
}

static BoolS IsDIGHBPatternRepeatable(UnsignedM1D patternData)
{
	return (patternData==patternData[SITE_1][0]);
}

static TMResultM CheckDIGHBAdc(void)
{
    TMResultM   TestResult     = TM_PASS;

    PinML dighbpins("ALL_DIGHB"); // All pins from adapter board. 
    StringS commentString;
    //cout << dighbpins << endl;

    bool testPassed(true);
    // Loop through the digitizer pins
    for (PinMLIter ipin = dighbpins.Begin(); !ipin.End(); ++ipin)
    {
            IntM slotNum = (*ipin).GetSlotNumber();
            IntM slotChan = (*ipin).GetSlotChannel();
            PinM pin = *ipin;
            //std::cout << "slotNum: " << slotNum << "\tslotChan: "<< slotChan << "\tpin: "<< pin << std::endl;

            // Walk a "1" across the data bus
            for (unsigned short pattern = 1; pattern != 0; pattern <<= 1)
            {
                    UnsignedS testID = pattern * 10;

                    // This sets and reads the internal memory for the test pattern
                    UnsignedM1D patternData = DigitizePattern(*ipin, 16, 150e6, pattern);
                    //std::cout << "patternData: " <<  std::hex << std::uppercase << patternData << std::nouppercase << std::dec << "\tIsDIGHBPatternValid: "<< IsDIGHBPatternValid(patternData[SITE_1][0]) << "\tIsDIGHBPatternRepeatable: "<< IsDIGHBPatternRepeatable(patternData) << std::endl;

                    if( IsDIGHBPatternValid(patternData[SITE_1][0]) && IsDIGHBPatternRepeatable(patternData) )
                    {
                            IO.Print(commentString, " ADCLS Data Bus Test, TestPattern = %8x ", (UnsignedS)pattern);
                            testPassed &= pDatalogger->DLogPassMessage(slotNum[SITE_1].GetScalarValue() , slotChan[SITE_1].GetScalarValue() , testID, commentString, "");
                    }
                    else
                    {
                            IO.Print(commentString, " ADCLS Data Bus Test, TestPattern = %8x, ReadPattern = %8x ", (UnsignedS)pattern, (UnsignedS)patternData[SITE_1][0]);
                            testPassed &= pDatalogger->DLogFailMessage(slotNum[SITE_1].GetScalarValue(), slotChan[SITE_1].GetScalarValue(), testID, commentString, "");
                            //pDatalogger->DLogTestMessage( 0, "" );
                    }
            } //for (unsigned int pattern

    } // ffor (PinMLIter
    pDlogTestResult |= testPassed;

    return testPassed ? TM_PASS : TM_FAIL;
}

static TMResultM CheckDIGHBSamples(unsigned int iBrick)
{
    TMResultM   TestResult     = TM_PASS;

    bool            testPassed(true);
    double          power;
    double          refPower;
    double          expected;
    double          loTol;
    double          hiTol;
    int             testID;
    StringS         digInfoString;
    FloatS          frequency = 1e9;    // source frequency
    StringS         commentString = "";
    int             numDigits = 3;
    RFGeneratorM1D  GeneratorID;

    double LOOffset = 1.11e6; //1.101e6;
    double sampleRates[] = { 
        125e6,
        250e6,
        251e6,
        399e6,
        400e6
    }; // TBD add 400e6 for ADCHS in step 3

    // Get Characterization Parameters
    //GetCharParameters();

    // Loop through the digitizers
    for( int iDig = 0; iDig < 4; iDig++ )
    {
        // allow for skipping non-selected digitizer option
        //if( SelectedDigOption!=0 && (SelectedDigOption!=digitizerOption)) continue;

        testID = (iBrick+1)*1000 + (iDig+1)*100;

        // Internally connect NH Measure to Source
        // Source NH RF
        PinM nhRfPinM = rfNHPins[iDig];
        PinM nhdigPinM = digNHPins[iDig];
        NH_TRACE( "nhRfPinM", nhRfPinM )


        RF.DefineSetup("Setup", nhRfPinM, RF_SOURCE_CW);
        RF.DefineSetup("Setup", nhRfPinM, RF_MEASURE);
        RF.ResolveSetup("Setup");
        RF.SelectSetup("Setup");

        double levelsdBm[2] =  { 0.0, -10.0};  
        FloatS RfLevel = -10.0; //dBm;
        FloatS RfFreq = 1e9;//GHz;
        FloatS loOffset = 150e6; //MHz;
        FloatS NhDigFs = 125e6;//MHz;
        UnsignedS NhDigN = NhDigFs / 10000.0; // 16384;
        NH_TRACE( "levelsdBm[0]", levelsdBm[0] )
        NH_TRACE( "levelsdBm[1]", levelsdBm[1] )
        NH_TRACE( "RfLevel", RfLevel )
        NH_TRACE( "loOffset", loOffset )
        NH_TRACE( "NhDigFs", NhDigFs )
        NH_TRACE( "NhDigN", NhDigN )

        NH_TRACE( "RF.SetSource( nhRfPinM, RfLevel, RfFreq);", "")
        RF.SetSource( nhRfPinM, RfLevel, RfFreq);

        NH_TRACE( "RF.SetMeasureUser( nhRfPinM, RF_LOOPBACK, RfLevel-20.0, RfFreq, -LOOffset, RF_FILTER_LOW_PASS, 200e6, 200e6);", "")
        RF.SetMeasureUser( nhRfPinM, RF_LOOPBACK, RfLevel-20.0, RfFreq, -LOOffset, RF_FILTER_LOW_PASS, 200e6, 200e6); //200MHz, 200MHz);

        NH_TRACE( "RF.SetDigitizer( nhRfPinM, NhDigFs, NhDigN, 200e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);", "")
        RF.SetDigitizer( nhRfPinM, NhDigFs, NhDigN, 200e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);

        NH_TRACE( "RF.Prepare();", "" )
        RF.Prepare();

        // Connect NH to DIGHB
        NH_TRACE( "RF.ConnectIFOutput(nhRfPinM, RF_IF_EXTERNAL);", "" )
        RF.ConnectIFOutput(nhRfPinM, RF_IF_EXTERNAL);

        PinM digHBPinM = digHBPins[iDig]; 
        NH_TRACE( "digHBPinM", digHBPinM )

        digInfoString = GetDIGHBInfo( digHBPinM, iBrick==0);
        NH_TRACE( "digInfoString", digInfoString )

        NH_TRACE( "DSP.Initialize( digHBPinM);", "" )
        DSP.Initialize( digHBPinM);


        // digitize and measure with range of sample rates
        for (int sampleRateIndex = 0; sampleRateIndex < sizeof(sampleRates)/sizeof(double); ++sampleRateIndex )
        {
            FloatS1D timeData;
            refPower = DigitizeAndMeasurePower(iBrick, digHBPinM, LOOffset, sampleRates[sampleRateIndex], DSP_FILTER_BYPASS, 50e6, timeData);

            // Plot
            NH_TRACE( "bEnablePlots", bEnablePlots )
            if(bEnablePlots)
            {
                StringS plotTitle;
                IO.Print(plotTitle, " %s, Sample rate = %.0f MHz", digInfoString, (FloatS)sampleRates[sampleRateIndex]/1e6);
                PlotFrequencyDomain(
                                   timeData,                   	// the FloatS1D inArray
                                   "SampleRateMag",             // plotFileName,
                                   plotTitle,                   // plotTitle,
                                   sampleRates[sampleRateIndex] // sampleRate,
                                   );
            }

            // Datalog
            DiagSupportLib::GetTaskLimits("DIGHBSamples_Power", expected, loTol, hiTol, expected, loTol, hiTol);
            IO.Print(commentString, "sampleRate = %.0f MHz, %s, %.1f dBm, %.1f GHz", (FloatS)sampleRates[sampleRateIndex]/1e6, digInfoString, RfLevel, RfFreq / (FloatS)1e9);
            testPassed &= pDatalogger->DLog(testID++, digHBPinM, refPower, expected, expected + loTol, expected + hiTol, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM, commentString, numDigits);
        }

    } // for iDig

    if (!SYS.TesterSimulated()) RF.Initialize(RF_INITIALIZE_PARTIAL);
    if (!SYS.TesterSimulated()) TIME.Wait(3e-3);

    pDlogTestResult |= testPassed;

    return testPassed ? TM_PASS : TM_FAIL;
}

static TMResultM CheckDIGHBFilters(unsigned int iBrick)
{
    TMResultM   TestResult     = TM_PASS;
    bool            testPassed(true);
    double          refPower;
    double          openPower;
    double          expected = 0.0;
    double          loTol;
    double          hiTol;
    double          loLimit;
    double  	    hiLimit;
    int             testID;
    StringS         digInfoString;
    FloatS          frequency = 1e9;    // source frequency
    StringS         commentString = "";
    int             numDigits = 3;
    unsigned int    numDig = 4;

    double LOOffset = 1.11e6; //1.101e6;

    // Get Characterization Parameters
    //GetCharParameters();

    //--------------------------------------------------------------------------------------------------------
    // DIGHB Filters Test.
    //--------------------------------------------------------------------------------------------------------
    const unsigned int NUM_FREQS = 5;
    const unsigned int NUM_FILTERS = 1;
    double numSteps = 50.0;
    struct filterTest
    {
        StringS			nameStr;
        DSPFilterTypeS	filter;
        double			LOOffsetArray[NUM_FREQS];  // FC, FLL, FL, FH, & FHH
        StringS			freqPosStr[NUM_FREQS];     // FC, FLL, FL, FH, & FHH
    }
    filterTest[NUM_FILTERS] =
    {
//        { "DIGHB_FILTER_BYPASS",            DSP_FILTER_BYPASS,   { 150.0e6,   20.0e6,  100.0e6,  200.0e6,  400.0e6 },   { "FC", "FLL", "FL", "FH", "FHH" } },
        { "DIGHB_FILTER_BANDPASS_150MHz",   DSP_FILTER_BANDPASS, { 150.0e6,   84.0e6,   97.0e6,  188.0e6,  215.0e6 },   { "FC", "FLL", "FL", "FH", "FHH" } },
//        { "DIGHB_FILTER_BANDPASS_300MHz",   DSP_FILTER_BANDPASS, { 300.0e6,  170.0e6,  200.0e6,  400.0e6,  450.0e6 },   { "FC", "FLL", "FL", "FH", "FHH" } },
    };
    for (int filterIdx = 0; filterIdx < NUM_FILTERS; ++filterIdx)
    {
        // allow for skipping non-selected filters
        //if( SelectedFilter!=0 && (SelectedFilter!=(filterIdx+1))) continue;

        // Get task test frequency parameters from xml if they exist and replace in LOOffsetArray
        for (int fposIdx = 1; fposIdx < NUM_FREQS; ++fposIdx)
        {
            double testFreq = 0.0;
            const char *paramStr = filterTest[filterIdx].nameStr + StringS("_") + filterTest[filterIdx].freqPosStr[fposIdx] + StringS("_Freq");
            if (DiagSupportLib::GetTaskParameter(paramStr, testFreq, testFreq))
            {
                filterTest[filterIdx].LOOffsetArray[fposIdx] = testFreq;
            }

        }
        DSPFilterTypeS filterType = filterTest[filterIdx].filter;
        double filterFreq = filterTest[filterIdx].LOOffsetArray[0];
        double startFreq = bEnablePlots ? 5e6 : filterTest[filterIdx].LOOffsetArray[1];
        double stopFreq  = bEnablePlots ? 100e6 + filterTest[filterIdx].LOOffsetArray[NUM_FREQS - 1] : filterTest[filterIdx].LOOffsetArray[NUM_FREQS - 1];
        double stepFreq  = (stopFreq - startFreq) / numSteps;
        int numFreqs = (
                        bEnablePlots
                        ? ((stopFreq - startFreq + stepFreq) / stepFreq)
                        : (sizeof(filterTest[filterIdx].LOOffsetArray) / sizeof(filterTest[filterIdx].LOOffsetArray[0]))
                        );
        FloatS1D LOOffsetS1D(numFreqs);
        if (bEnablePlots)
        {
            int freqIdx = 0;
            for (double freq = startFreq; freq < stopFreq; freq += stepFreq)
            {
                LOOffsetS1D[freqIdx++] = freq;
            }
        }
        else
        {
            LOOffsetS1D = filterTest[filterIdx].LOOffsetArray;
        }
        int plotArrayWidth = numDig + 3;    // 0=Xaxis, 1..6 digOptions, 7=LoLimit, 8=HiLimits
        int plotArrayLength = numFreqs;
        double plotArrayEmptyVal = 0.0;
        FloatS2D plotArray(plotArrayWidth, plotArrayLength, plotArrayEmptyVal);
        plotArray[0] = LOOffsetS1D;
        StringS1D seriesSuffixArray(numDig + 1); // index = 0 is not used

        int digIdx = 0;

        // Loop through the digitizers
        for (int iDig = 0; iDig < numDig; iDig++)
        {
            testID = (iBrick + 1) * 1000 + (iDig + 1) * 100;

            // Internally connect NH Measure to Source
            // Source NH RF
            PinM nhRfPinM = rfNHPins[iDig];
            PinM nhdigPinM = digNHPins[iDig];
            NH_TRACE("nhRfPinM", nhRfPinM)

            RF.DefineSetup("Setup", nhRfPinM, RF_SOURCE_CW);
            RF.DefineSetup("Setup", nhRfPinM, RF_MEASURE);
            RF.ResolveSetup("Setup");
            RF.SelectSetup("Setup");

            double levelsdBm[2] =  { 0.0, -10.0 };
            FloatS RfLevel = -10.0; //dBm;
            FloatS RfFreq = 1e9; //GHz;
            FloatS loOffset = 150e6; //MHz;
            FloatS NhDigFs = 125e6; //MHz;
            UnsignedS NhDigN = 16384;
            NH_TRACE("RfLevel", RfLevel)
            NH_TRACE("loOffset", loOffset)
            NH_TRACE("NhDigFs", NhDigFs)
            NH_TRACE("NhDigN", NhDigN)

            NH_TRACE("RF.SetSource( nhRfPinM, RfLevel, RfFreq);", "")
            RF.SetSource(nhRfPinM, RfLevel, RfFreq);

            //NH_TRACE( "RF.SetMeasureUser( nhRfPinM, RF_LOOPBACK, RfLevel-20.0, RfFreq, -LOOffset, RF_FILTER_LOW_PASS, 200e6, 200e6);", "")
            //RF.SetMeasureUser( nhRfPinM, RF_LOOPBACK, RfLevel-20.0, RfFreq, -LOOffset, RF_FILTER_LOW_PASS, 200e6, 200e6); //200MHz, 200MHz);

            NH_TRACE("RF.SetDigitizer( nhRfPinM, NhDigFs, NhDigN, 200e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);", "")
            RF.SetDigitizer(nhRfPinM, NhDigFs, NhDigN, 200e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);

            NH_TRACE("RF.Prepare();", "")
            RF.Prepare();

            // Connect NH to DIGHB
            NH_TRACE("RF.ConnectIFOutput(nhRfPinM, RF_IF_EXTERNAL);", "")
            RF.ConnectIFOutput(nhRfPinM, RF_IF_EXTERNAL);

            PinM digHBPinM = digHBPins[iDig];
            NH_TRACE("digHBPinM", digHBPinM)

            digInfoString = GetDIGHBInfo(digHBPinM, iBrick == 0);
            NH_TRACE("digInfoString", digInfoString)

            NH_TRACE("DSP.Initialize( digHBPinM);", "")
            DSP.Initialize(digHBPinM);

            digIdx++;

            seriesSuffixArray[digIdx] = digInfoString; // index = 0 is not used

            FloatM refPower(0.0);
            for (int freqIdx = 0; freqIdx < numFreqs; ++freqIdx)
            {
                // setup the RF source and measure
                NH_TRACE("RF.SetMeasureUser( nhRfPinM, RF_LOOPBACK, RfLevel-20.0, RfFreq, -LOOffset, RF_FILTER_LOW_PASS, 200e6, 200e6);", "")
                RF.SetMeasureUser(nhRfPinM, RF_LOOPBACK, RfLevel - 20.0, RfFreq, -LOOffsetS1D[freqIdx], RF_FILTER_LOW_PASS, 200e6, 200e6); //200MHz, 200MHz);

                // Set port module IF to use bypass path by flipping PortModule IF switches

                FloatS1D timeData;
                FloatS sampleRate(384e6);
                FloatM power = DigitizeAndMeasurePower(iBrick, digHBPinM, LOOffsetS1D[freqIdx], sampleRate, filterType, filterFreq, timeData);

                // Unset port module IF bypass path by flipping PortModule IF switches again

                if (LOOffsetS1D[freqIdx] == filterFreq) // The reference level is taken at the filter center frequency
                    refPower = power; // set reference power to power measured by in band frequency

                // Dlog
                testID = (filterIdx + 1) * 1000 + (freqIdx + 1) * 100;
                if (bEnablePlots)
                {
                    int posIdx = 0;
                    if (LOOffsetS1D[freqIdx] == filterTest[filterIdx].LOOffsetArray[0])
                    {
                        posIdx = 0;
                    }
                    if (LOOffsetS1D[freqIdx] == filterTest[filterIdx].LOOffsetArray[2])
                    {
                        posIdx = 2;
                    }
                    if (LOOffsetS1D[freqIdx] == filterTest[filterIdx].LOOffsetArray[3])
                    {
                        posIdx = 3;
                    }
                    if (LOOffsetS1D[freqIdx] < filterTest[filterIdx].LOOffsetArray[2])
                    {
                        posIdx = 1;
                    }
                    if (LOOffsetS1D[freqIdx] > filterTest[filterIdx].LOOffsetArray[3])
                    {
                        posIdx = 4;
                    }
                    expected = RfLevel;
                    loLimit = -120.0;
                    hiLimit = 0.0;
                    plotArray[digIdx][freqIdx] = power[SITE_1];
                    plotArray[plotArrayWidth - 2][freqIdx] = loLimit;
                    plotArray[plotArrayWidth - 1][freqIdx] = hiLimit;
                    IO.Print(commentString, "%s, %s %iMHz, %s ", filterTest[filterIdx].nameStr, filterTest[filterIdx].freqPosStr[posIdx], (UnsignedS)(LOOffsetS1D[freqIdx] / 1e6), digInfoString);
                    testPassed &= pDatalogger->DLog(testID, digHBPinM, power[SITE_1], expected, loLimit, hiLimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM, commentString, numDigits);
                }
                else
                {
                    DiagSupportLib::GetTaskLimits(filterTest[filterIdx].nameStr + StringS("_") + filterTest[filterIdx].freqPosStr[freqIdx], expected, loTol, hiTol, expected, loTol, hiTol);
                    loLimit = expected + loTol;
                    hiLimit = expected + hiTol;
                    DCV::DLOG_UNIT_ENUM dlogUnit = freqIdx == 0 ? DCV::DLOG_UNIT_DBM : DCV::DLOG_UNIT_DB; // corner and out of band frequencies measured in dB
                    if (freqIdx == 0)
                    {
                        IO.Print(commentString, "Power PassBand %s %iMHz, %s, %s ", filterTest[filterIdx].freqPosStr[freqIdx], (UnsignedS)(LOOffsetS1D[freqIdx] / 1e6), filterTest[filterIdx].nameStr, digInfoString);
                    }
                    else
                    {
                        power = refPower - power; // subtract power measured for corner and out of band frequencies from reference power measured in pass band
                        IO.Print(commentString, "Attenuation %s %iMHz, %s, %s ", filterTest[filterIdx].freqPosStr[freqIdx], (UnsignedS)(LOOffsetS1D[freqIdx] / 1e6), filterTest[filterIdx].nameStr, digInfoString);
                    }
                    if (SYS.TesterSimulated())
                        power[SITE_1] = expected;
                    testPassed &= pDatalogger->DLog(testID, digHBPinM, power[SITE_1], expected, loLimit, hiLimit, DCV::DLOG_SCALE_NONE, dlogUnit, commentString, numDigits);
                }

            } // for (int freqIdx

        } // for iDig

        if (bEnablePlots)
        {
            PlotFloatS2DArray(plotArray, plotArrayWidth, plotArrayLength, plotArrayEmptyVal,
                              filterTest[filterIdx].nameStr,                    // plotFileName,
                              filterTest[filterIdx].nameStr,                    // plotTitle,
                              StringS("IF LOOffset Frequency (Hz)"),            // XLabel,
                              StringS("Level (dBm)"),                           // YLabel,
                              StringS(" (dBm vs Hz)"),                          // Series Description
                              StringS(""),                                      // SeriesPrefix,
                              true,                                             // ShowGrid,
                              0,                                                // LinesPointsStyle
                              seriesSuffixArray,                                // SeriesSuffixArray,
                              true                                              // enablePlot,
                              );
        }

    } // for (int filterIdx


    if (!SYS.TesterSimulated()) RF.Initialize(RF_INITIALIZE_PARTIAL);
    if (!SYS.TesterSimulated()) TIME.Wait(3e-3);

    pDlogTestResult |= testPassed;

    return testPassed ? TM_PASS : TM_FAIL;
}

static TMResultM CheckDIGHBSyncBus(unsigned int iBrick)
{
    TMResultM   TestResult     = TM_PASS;

    bool            testPassed(true);
    double          power;
    double          refPower;
    double          expected = 0.0;
    double          loTol;
    double          hiTol;
    int             testID;
    StringS         digInfoString;
    FloatS          frequency = 1e9;    // source frequency
    StringS         commentString = "";
    int             numDigits = 3;
    PinM            rfPin;
    PinML           rfPinML;
    RFGeneratorM1D  GeneratorID;
    StringS         syncTableName;
    double          LOOffset = 1.101e6;
    double          sampleRate = 125e6;


    // Loop through the digitizers
    for (int iDig = 0; iDig < 4; iDig++)
    {
        testID = (iBrick + 1) * 1000 + (iDig + 1) * 100;

        // Internally connect NH Measure to Source
        // Source NH RF
        PinM nhRfPinM = rfNHPins[iDig];
        PinM nhdigPinM = digNHPins[iDig];
        NH_TRACE("nhRfPinM", nhRfPinM)


        RF.DefineSetup("Setup", nhRfPinM, RF_SOURCE_CW);
        RF.DefineSetup("Setup", nhRfPinM, RF_MEASURE);
        RF.ResolveSetup("Setup");
        RF.SelectSetup("Setup");

        double levelsdBm[2] =  { 0.0, -10.0 };
        FloatS RfLevel = -10.0; //dBm;
        FloatS RfFreq = 1e9; //GHz;
        FloatS NhDigFs = 125e6; //MHz;
        UnsignedS NhDigN = NhDigFs / 10000.0; // 16384;
        NH_TRACE("levelsdBm[0]", levelsdBm[0])
        NH_TRACE("levelsdBm[1]", levelsdBm[1])
        NH_TRACE("RfLevel", RfLevel)
        NH_TRACE("LOOffset", LOOffset)
        NH_TRACE("NhDigFs", NhDigFs)
        NH_TRACE("NhDigN", NhDigN)

        NH_TRACE("RF.SetSource( nhRfPinM, RfLevel, RfFreq);", "")
        RF.SetSource(nhRfPinM, RfLevel, RfFreq);

        NH_TRACE("RF.SetMeasureUser( nhRfPinM, RF_LOOPBACK, RfLevel-20.0, RfFreq, -LOOffset, RF_FILTER_LOW_PASS, 200e6, 200e6);", "")
        RF.SetMeasureUser(nhRfPinM, RF_LOOPBACK, RfLevel - 20.0, RfFreq, -LOOffset, RF_FILTER_LOW_PASS, 200e6, 200e6); //200MHz, 200MHz);

        NH_TRACE("RF.SetDigitizer( nhRfPinM, NhDigFs, NhDigN, 200e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);", "")
        RF.SetDigitizer(nhRfPinM, NhDigFs, NhDigN, 200e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);

        NH_TRACE("RF.Prepare();", "")
        RF.Prepare();

        // Connect NH to DIGHB
        NH_TRACE("RF.ConnectIFOutput(nhRfPinM, RF_IF_EXTERNAL);", "")
        RF.ConnectIFOutput(nhRfPinM, RF_IF_EXTERNAL);

        PinM digHBPinM = digHBPins[iDig];
        NH_TRACE("digHBPinM", digHBPinM)

        IntM digSlot = digHBPinM.GetSlotNumber();
        NH_TRACE( "digSlot;", digSlot)
        g_sync->syncBusInit(digSlot[SITE_1].GetScalarValue());

        digInfoString = GetDIGHBInfo(digHBPinM, iBrick == 0);
        NH_TRACE("digInfoString", digInfoString)

        NH_TRACE("DSP.Initialize( digHBPinM);", "")
        DSP.Initialize(digHBPinM);

        // system trigger pins
        PinML sysTrigOutPins("ALL_SYSTRIGOUT"); // All 8 trigger pins from adapter board.
        if (bNhTrace) cout << "\t sysTrigOutPins = " << sysTrigOutPins << ", numPins = " << sysTrigOutPins.GetNumPins() << endl;

        //-----------------------------------------------------------------------------------------------------------
        // loop on sync_line
        //-----------------------------------------------------------------------------------------------------------
        for (int sync_line = 0; sync_line < 8; ++sync_line)
        {
            // digitize and measure
            FloatS1D timeData;
            refPower = DigitizeAndMeasurePower(iBrick, digHBPinM, LOOffset, sampleRate, DSP_FILTER_BYPASS, 50e6, timeData, sync_line);

            // Datalog
            DiagSupportLib::GetTaskLimits("DIGHBSyncBus_Power", expected, loTol, hiTol, expected, loTol, hiTol);
            IO.Print(commentString, "%s, %s, sampleRate = %.0f MHz", sysTrigOutPins[sync_line].GetName(), digInfoString, (FloatS)sampleRate / 1e6);
            testPassed &= pDatalogger->DLog(testID++, digHBPinM, refPower, expected, expected + loTol, expected + hiTol, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM, commentString, numDigits);
        }

    } // for iDig

    if (!SYS.TesterSimulated()) RF.Initialize(RF_INITIALIZE_PARTIAL);
    if (!SYS.TesterSimulated()) TIME.Wait(3e-3);

    pDlogTestResult |= testPassed;

    return testPassed ? TM_PASS : TM_FAIL;
}

static TMResultM CheckDIGHBConnection(unsigned int iBrick)
{
    TMResultM   TestResult     = TM_PASS;


    for (int iDig = 0; iDig < 4; iDig++)
    {
        for (int iLevel = 0; iLevel < 1; iLevel++) // TODO: multiple levels
        {
            CheckDIGHB(iBrick, iDig, iLevel);
        }
    }

    if (!SYS.TesterSimulated()) RF.Initialize(RF_INITIALIZE_PARTIAL);
    if (!SYS.TesterSimulated()) TIME.Wait(3e-3);

    return TestResult;
}

static TMResultM CheckDIGHB(unsigned int iBrick, unsigned int iDig, unsigned int ilevel)
{
    TMResultM   TestResult     = TM_PASS;

// Internally connect NH Measure to Source
// Source NH RF
    PinM nhRfPinM = rfNHPins[iDig];
    PinM nhdigPinM = digNHPins[iDig];
    NH_TRACE("nhRfPinM", nhRfPinM)

    RF.DefineSetup("LoopbackSetup", nhRfPinM, RF_SOURCE_CW);
    RF.DefineSetup("LoopbackSetup", nhRfPinM, RF_MEASURE);
    RF.ResolveSetup("LoopbackSetup");
    RF.SelectSetup("LoopbackSetup");

    double levelsdBm[2] =  { 0.0, -10.0 };
    FloatS RfLevel = -10.0; //levelsdBm[ilevel]; //dBm;
    FloatS RfFreq = 1e9; //GHz;
    FloatS loOffset = 150e6; //MHz;
    FloatS NhDigFs = 125e6; //MHz;
    UnsignedS NhDigN = 16384;
    NH_TRACE("levelsdBm[0]", levelsdBm[0])
    NH_TRACE("levelsdBm[1]", levelsdBm[1])
    NH_TRACE("RfLevel", RfLevel)
    NH_TRACE("loOffset", loOffset)
    NH_TRACE("NhDigFs", NhDigFs)
    NH_TRACE("NhDigN", NhDigN)

    NH_TRACE("RF.SetSource( nhRfPinM, RfLevel, RfFreq);", "")
    RF.SetSource(nhRfPinM, RfLevel, RfFreq);

    NH_TRACE("RF.SetMeasureUser( nhRfPinM, RF_LOOPBACK, RfLevel-20.0, RfFreq, -loOffset, RF_FILTER_LOW_PASS, 200e6, 200e6);", "")
    RF.SetMeasureUser(nhRfPinM, RF_LOOPBACK, RfLevel - 20.0, RfFreq, -loOffset, RF_FILTER_LOW_PASS, 200e6, 200e6); //200MHz, 200MHz);

    NH_TRACE("RF.SetDigitizer( nhRfPinM, NhDigFs, NhDigN, 200e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);", "")
    RF.SetDigitizer(nhRfPinM, NhDigFs, NhDigN, 200e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);

    NH_TRACE("RF.Prepare();", "")
    RF.Prepare();

    // Connect NH to DIGHB
    NH_TRACE("RF.ConnectIFOutput(nhRfPinM, RF_IF_EXTERNAL);", "")
    RF.ConnectIFOutput(nhRfPinM, RF_IF_EXTERNAL);
    // Measure NH IF with DIGHB

    PinM digHBPinM = digHBPins[iDig];
    NH_TRACE("digHBPinM", digHBPinM)

    FloatS hbDigFs = 384e6; //125e6; //100MHz;
    UnsignedS hbDigN = hbDigFs / 10000.0;; //81920;  163840/125e6 =  1.31ms
    NH_TRACE("hbDigN", hbDigN)
    NH_TRACE("hbDigFs", hbDigFs)

    StringS digInfoString = GetDIGHBInfo(digHBPinM, iBrick == 0);
    NH_TRACE("digInfoString", digInfoString)

    NH_TRACE("DSP.Initialize( digHBPinM);", "")
    DSP.Initialize(digHBPinM);
    // digitize and measure
    FloatS1D timeData;
    FloatS sampleRate(384e6);
    FloatS leveldBm = DigitizeAndMeasurePower(iBrick, digHBPinM, loOffset, hbDigFs, DSP_FILTER_BANDPASS, 150e6, timeData);
    // FloatS1D timeDomainM1D[SITE_1] = timeData;

    // Default Limts
    double targ  = -2.0; // raw measure offset from programmed source
    double hLim  = +6.0; // twice
    double lLim  = -6.0; // half
                         //double value = levelPP;
    // Get Limits
    DiagSupportLib::GetTaskLimits("DIGHB Connection Level", targ, lLim, hLim, targ, hLim, hLim);
    targ = targ;
    hLim = targ + hLim;
    lLim = targ + lLim;
    double value = leveldBm;
    NH_TRACE("targ", targ)
    NH_TRACE("hLim", hLim)
    NH_TRACE("lLim", lLim)
    NH_TRACE("value", value)

    // Datalog
    BoolM TestFailed = false;
    StringS dlogString =  "CheckDIGHBConnection " + digInfoString;
    TestResult |= DLOG.Value(FloatS(value), FloatS(lLim), FloatS(hLim),  UTL_VOID, dlogString, "NullBin", TestFailed, UTL_VOID);
    testID = 100 * iBrick + 10 * ilevel + iDig;
    pDlogTestResult |= pDatalogger->DLog(++testID, digHBPinM, value, targ, lLim, hLim, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM, dlogString);

    NH_TRACE("RF.DisconnectIFOutput( nhRfPinM);", "")
    RF.DisconnectIFOutput(nhRfPinM);

#if 0
    NH_TRACE("bEnablePlots", bEnablePlots)
    if (bEnablePlots)
    {
        // NH_PLOT.TimeArray("DIGHB", "TimeDomain", dlogString, timeDomainM1D[SITE_1]);

        NH_TRACE("Plotting TimeDomain", "")

        // plot time domain
        StringS plotTitle = "TimeDomain" + dlogString;
        GNUPlotSV tPlot("TimeDomain");
        tPlot.SetTitle(plotTitle);
        tPlot.SetBinaryDataFileMode(false);
        tPlot.SetPersist(true);
        tPlot.PlotYSeries(0, (timeDomainM1D[SITE_1]).Slice(0, 256)); // FloatS X_Increment = 1, StringS SeriesName = "", StringS FileName = "", BoolS PlotNow = true
        tPlot.Close();

        NH_TRACE("Calculating FreqDomain", "")

        // Calculate the Power Freq Domain dBm
        FloatS1D pwrFFTS1D(hbDigN);
        FloatS1D pwrFFTdBmS1D(hbDigN);
        pwrFFTS1D = MATH.PowerFFT(timeDomainM1D[SITE_1]);
        NH_TRACE("pwrFFTS1D", pwrFFTS1D)

        NH_TRACE("Plotting FreqDomain", "")

        // Convert to dBm
        pwrFFTdBmS1D = 10 * MATH.Log(pwrFFTS1D / 50 / 0.001 + 1e-18);
        NH_TRACE("pwrFFTdBmS1D", pwrFFTdBmS1D)

        plotTitle  = "FreqDomain" + dlogString;
        GNUPlotSV fPlot("FreqDomain");
        fPlot.SetTitle(plotTitle);
        fPlot.SetBinaryDataFileMode(false);
        fPlot.SetPersist(true);
        fPlot.PlotYSeries(0, pwrFFTdBmS1D);
        fPlot.Close();
    }
#endif
    return TestResult;
}

//------------------------------------------------------------------------
// CheckDIGHB support functions
//------------------------------------------------------------------------
static FloatS DigitizeAndMeasurePower(int iBrick, PinM digpin, FloatS LOOffset, FloatS sampleRate, DSPFilterTypeS filterType, FloatS filterFreq, FloatS1D& timeData, int sync_line)
{
    if (bNhTrace)
        cout << "---------------------------DigitizeAndMeasurePower( " << "iBrick " <<  iBrick << ", " << digpin << ", LOOffset " <<  LOOffset << ", sampleRate " <<  sampleRate << ", filterType " <<  filterType << ", filterFreq " <<  filterFreq << ", sync_line " <<  sync_line << ")----------------------- " << endl;

    FloatS      power;
    int         numSamples = sampleRate / 10000.0; //1000;
    FloatM1D 	TimeDataM1D;
    FloatM1D 	FreqDataM1D;
    FloatM1D 	simTimeData;
    FloatM1D 	simFreqData;
    IntM        digSlot = digpin.GetSlotNumber();

    int sampleBin =  CalculateBin(numSamples, sampleRate, LOOffset);	           

    NH_TRACE( "DSP.DefineWaveform();", "")
    DSP.DefineWaveform("DIGHBWaveform",  digpin);

    NH_TRACE( "DSP.Connect();", "")
    DSP.Connect(digpin, iBrick == 0 ? DSP_TO_COAX1 : DSP_TO_COAX2, DSP_MODE_SE);

    int ratio = (sampleRate > 125e6 ? 1 : 2);
    NH_TRACE( "DSP.SetDecimationRatio();", "")
    DSP.SetDecimationRatio("DIGHBWaveform", ratio);

    NH_TRACE( "DSP.SetSampleRate();", "")
    DSP.SetSampleRate("DIGHBWaveform", sampleRate);

    NH_TRACE( "DSP.SetFilter();", "")
    DSP.SetFilter("DIGHBWaveform", filterType, filterFreq); //MHz);

    NH_TRACE( "DSP.SetUTPAveraging();", "")
    DSP.SetUTPAveraging("DIGHBWaveform", 16);

    NH_TRACE( "DSP.DisableDownconversionMode();", "")
    DSP.DisableDownconversionMode( digpin);
    //DSP.EnableDownconversionMode(digpin, LOOffset, 0.0);

    UnsignedS hbDigN = numSamples;
    NH_TRACE( "DSP.SetPoints();", "")
    DSP.SetPoints("DIGHBWaveform", UnsignedM((unsigned)(hbDigN)));

    NH_TRACE( "DSP.Select();", "")
    DSP.Select("DIGHBWaveform", digpin);

    if (sync_line > -1)
    {
        // Setup to Drive DIGHB SyncBus Line
        NH_TRACE( "g_sync->syncBusMasterEnable();", sync_line)
        NH_TRACE( "digSlot;", digSlot)
        g_sync->syncBusMasterEnable(digSlot[SITE_1].GetScalarValue(), sync_line);

        NH_TRACE( "DSPDIAG.ConnectTrigger();", sync_line)
        DSPDIAG.ConnectTrigger (digpin, sync_line);
    }

    NH_TRACE( "DSP.Prepare();", "")
    DSP.Prepare();

    TIME.Wait(10e-3); //ms);

    DSP.Start(digpin);

    if (sync_line > -1)
    {
        // generate trigger
        NH_TRACE( "g_sync->syncBusCPUTrigger();", sync_line)
        g_sync->syncBusCPUTrigger(digSlot[SITE_1].GetScalarValue(), sync_line);
        if (!SYS.TesterSimulated()) TIME.Wait(2e-3);

        NH_TRACE( "DSPDIAG.DisconnectTrigger();", "")
        DSPDIAG.DisconnectTrigger  (digpin, DSP_TRIGGER_START);
        NH_TRACE( "g_sync->syncBusMasterDisable();", "")
        g_sync->syncBusMasterDisable(digSlot[SITE_1].GetScalarValue(), sync_line);
    }

    BoolM1D timeoutM1D = DSP.Wait(digpin);

    if (timeoutM1D[0] == true)
    {
        cout << "DIGHB Timeout Error" << endl;
    }

    // Read the TimeDomain
    FloatM1D timeDomainM1D(hbDigN, 0.1);
    FloatM1D simDomainM1D(hbDigN, 0.1);
    NH_TRACE("DSP.ReadWaveform( DIGHBWaveform, digpin, timeDomainM1D, simDomainM1D);", "")
    DSP.ReadWaveform("DIGHBWaveform", digpin, timeDomainM1D, simDomainM1D);

    FreqDataM1D = 10 * MATH.Log( MATH.PowerFFT(timeDomainM1D) + 1e-21);   // added offset (10log(1e-21)) to prevent a log answer to go lower than -210dBm
    timeData = timeDomainM1D[SITE_1];
    power = (double)FreqDataM1D[SITE_1][sampleBin];
    if (bNhTrace)
    {
        cout << "FreqDataM1D[" << sampleBin - 1 << "] = " << FreqDataM1D[SITE_1][sampleBin - 1] << endl;
        cout << "FreqDataM1D[" << sampleBin << "] = " << FreqDataM1D[SITE_1][sampleBin] << endl;
        cout << "FreqDataM1D[" << sampleBin + 1 << "] = " << FreqDataM1D[SITE_1][sampleBin + 1] << endl;
    }

    bool is_nan = (power != power);
    if (bNhTrace)
        cout << "is_nan " << is_nan << endl;
    if (is_nan)
    {
        power = -999999.0;
    }

    return power;
}

//------------------------------------------------------------------------
// Calculate Bin
//------------------------------------------------------------------------
int CalculateBin(int    N,       // (in)    number of samples
                 double Fs,      // (in)    sampling frequency
                 double Ftone)   // (in)    desired tone frequency
{
    double Mtemp     = 0.0;
    double M_local   = 0.0;
    int    M         = 0;   // (out)   bin number
    int    NyqRegion = 1;   //  0< Region1 <F2/2 ,  Fs/2<Region2<1Fs;
                            // Fs< Region3 <3F2/2, 3Fs/2<Region4<2Fs;
                            //2Fs< Region5 <5F2/2, 5Fs/2<Region6<3Fs;
                            //3Fs< Region7 <7F2/2, 7Fs/2<Region8<4Fs;
    M_local =  (Ftone * (double)(N)) / Fs;         // calculate fractional M:
    M  =  (int)(M_local + 0.5);                 // round to get an integer value for M:
    Mtemp = M;

    while (Mtemp > (N / 2))
    {
        Mtemp = N - Mtemp;
        NyqRegion = NyqRegion + 1;
        if (Mtemp < 0)
        {
            Mtemp = (Mtemp * (-1));
        }
    }
    M = (int)Mtemp;
    return M;
} // CalculateBin

static void PlotFrequencyDomain(
   FloatS1D& inArray,                  // the FloatS1D inArray
   const StringS& plotFileName,        // plotFileName,
   const StringS& title,               // plotTitle,
   const FloatS& sampleRate            // sampleRate,
   )
{

    IntS mySeries = 0;
    GNUPlotSV  plotSV(plotFileName, title);
    plotSV.SetPersist(true);
    plotSV.PlotdBm(mySeries, inArray, sampleRate, title);
    plotSV.Close();

} // PlotFrequencyDomain()

static StringS GetDIGHBInfo(PinM digpin, BoolS IsBrick1)
{
	StringS digInfoString;
        UnsignedS channel;

	utl_IPinML internal_pin = UTL_GetInternalPinML(digpin);
	utl_IPinMLIter ipinsIter = internal_pin.Begin();
	if (!ipinsIter.End())
	{
		if (bNhTrace) cout << "\tdigpin = " << digpin << endl;

		UnsignedS slot = (*ipinsIter).GetBoardSlot();
		channel = (*ipinsIter).GetBoardChannel();
		StringS coaxS = IsBrick1 ? "B-NH1_AUX" : "A-NH2_AUX";
		if (slot > 128 || channel > 4)
		{
			IO.Print(digInfoString, "*** CONFIGURATION ERROR - Invalid Digitizer Slot %u Channel %u", slot, channel);
		}
		else
		{
			IO.Print(digInfoString, "DigSlot%uCh%u%s%u", slot, channel, coaxS, channel);
		}
	}
	else
	{
            IO.Print(digInfoString, "*** ERROR - Invalid Digitizer Pin : %s", digpin);
	} //if( !ipinsIter.End())

	return (digInfoString);
}

static void PlotFloatS2DArray(
   const UTL::FloatS2D& inArray,          // the S2D inArray
   const UTL::IntS width,                 // dim1, Columns, 1 xaxis + N yaxis + 2 limits
   const UTL::IntS length,                // dim2, Rows, length of inArray
   const UTL::FloatS emptyVal,            // initial value to be used to identify empty rows
   const UTL::StringS plotFileName,       // plotFileName,
   const UTL::StringS plotTitle,          // plotTitle,
   const UTL::StringS plotXLabel,         // XLabel,
   const UTL::StringS plotYLabel,         // YLabel,
   const UTL::StringS plotDescription,    // Series 0 description
   const UTL::StringS plotSeriesPrefix,   // SeriesPrefix,
   const UTL::BoolS plotShowGrid,         // Show Grid
   const UTL::IntS plotLinesPointsStyle,  // LinesPointsStyle
   const UTL::StringS1D& plotSeriesSuffixArray,
   const UTL::BoolS enablePlot
   )
{
    NH_TRACE("PlotFloatS2DArray();", plotTitle)
    NH_TRACE("inArray", inArray)

    // Create a new array without the empty rows and plot it

    // count the rows that are not empty
    int rowCount = 0;
    for (int i_row = 0; i_row < length; i_row++)
    {
        if (inArray[0][i_row] != emptyVal)
        {
            rowCount++;
            //if( DCVTrace )	cout << "count i_row=" << i_row << endl;
        }
        // Check for reset until generic datalogger or system throws an exception
        if (tr_sp->reset_flag != EVs_RUN_MODE)
            throw std::exception();
    }
    NH_TRACE("rowCount", rowCount)
    // don't try to plot unless there at least 2 non-empty rows
    if (rowCount >= 2)
    {
        // create and fill the new array
        FloatS2D plotArray(width, rowCount);
        int i_plot_row = 0;
        for (int i_row = 0; i_row < length; i_row++)
        {

            if (inArray[0][i_row] != emptyVal)
            {
                for (int i_col = 0; i_col < width; i_col++)
                {
                    if (i_plot_row < rowCount)
                        plotArray[i_col][i_plot_row] =  inArray[i_col][i_row];
                }
                i_plot_row++;
            }
            // Check for reset until generic datalogger or system throws an exception
            if (tr_sp->reset_flag != EVs_RUN_MODE)
                throw std::exception();
        }
        // Plot the new array
        StringS TesterNameString = getenv("LTX_TESTER");
        GNUPlotSV  plotSV(plotFileName + StringS("_") + TesterNameString);
        plotSV.SetTitle(plotTitle);
        plotSV.SetBinaryDataFileMode(false);  // Hardware engineers have scripts to analyze the text files that are generated
        plotSV.SetPersist(true);
        plotSV.SetXLabel(plotXLabel  + StringS(" (") + TesterNameString + StringS(")"));
        plotSV.SetYLabel(plotYLabel);
        StringS1D seriesLabels(width);
        seriesLabels[0] = plotDescription;
        if (plotSeriesSuffixArray.Valid())
        {
            for (IntS i = 1; i < (width - 2); ++i) seriesLabels[i] = plotSeriesPrefix + i.GetText() + plotSeriesSuffixArray[i];
        }
        else
        {
            for (IntS i = 1; i < (width - 2); ++i) seriesLabels[i] = plotSeriesPrefix + i.GetText();
        }
        seriesLabels[width - 2] = "LoLimit";
        seriesLabels[width - 1] = "HiLimit";
        plotSV.SetGrid(plotShowGrid);
        plotSV.SetLinesPointsStyle(plotLinesPointsStyle); // 0=line, 1=point, 2=linepoint
        if (enablePlot)
            plotSV.PlotXY(plotArray, seriesLabels);
        if (true)
            WriteSVArray(plotArray, seriesLabels, StringS("/tmp/") + plotFileName + StringS("_") + TesterNameString  + ".txt");
        plotSV.Close();
    } // if( rowCount>2 )
    else
    {
        NH_TRACE(" Skipping Plot since Array has less than 2 rows of data.", "")
    }

} // PlotFloatS2DArray()


//------------------------------------------------------------------------
// CheckDIGHB support functions END
//------------------------------------------------------------------------


static TMResultM CheckBaseboardMemory(IntS NumAwgMemBlocks, IntS NumDigMemBlocks){

   StringS rfTitle = "RFNH Check BaseBand Memory";
   pDatalogger->DLogTestTitle( rfTitle );

   testID = checkBBMemory_BaseTestID;

        if(nhBrickEnum==RF_BRICK_1)
        {
            testPin = "Slot216_RF_1";         
        }
        else if(nhBrickEnum==RF_BRICK_2)
        {
            testPin = "Slot217_RF_1";         
        }






   TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    BoolS       DebugMemTest   = false; //true;

    if(NumAwgMemBlocks>256 || NumAwgMemBlocks<1){
        pDatalogger->DLogTestMessage(0,"Maximum memory size for AWG is 256Mb...");
        NumAwgMemBlocks=1;
    }
    if(NumDigMemBlocks>512 || NumDigMemBlocks<1){
        pDatalogger->DLogTestMessage(0,"Maximum memory size for DIG is 512Mb...");    
        NumDigMemBlocks=1;
    }
    
    //check AWG memories
    unsigned AwgMemStartAddr = 0;
    unsigned NumMemPntsAwg   = 1024*1024;
      pDatalogger->DLogTestMessage(0," ");
      pDatalogger->DLogTestMessage(0,"NH AWG Memory " + CONV.IntToString(IntS(NumAwgMemBlocks)) + "MB" + "  " + nhBrickEnum);
    //std::cout<<"NH AWG Memory "<<dec<<NumAwgMemBlocks<<"MB"<<std::endl;
   
    //All 0xFFFF's
    UnsignedS1D WriteAwgMemArray (NumMemPntsAwg, 0xFFFF);
    UnsignedS1D ReadAwgMemArray  (NumMemPntsAwg, 0x0000);
    unsigned *writeptrAwg, *dummyAwg;
    unsigned *readptrAwg;
    FloatS AwgMemTest = 0; 
    int i, StepThruMem;

    CheckAwgMemory(WriteAwgMemArray, NumAwgMemBlocks, AwgMemStartAddr, AwgMemTest);
    TestResult |= DLOG.Value(AwgMemTest, 0.0 , 0.0,  UTL_VOID, "AWG Memory Test All 0xFFFF "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
  
      double   d_value = AwgMemTest;
      double   d_hilimit = 0.0;
      double   d_lolimit = 0.0;
      double   d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
      StringS   dlogString = "AWG Memory Test All 0xFFFF "  + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,dlogString);



    //All 0xAAAA's
    WriteAwgMemArray = 0xAAAA;
    CheckAwgMemory(WriteAwgMemArray, NumAwgMemBlocks, AwgMemStartAddr, AwgMemTest);
    TestResult |= DLOG.Value(AwgMemTest, 0.0 , 0.0,  UTL_VOID, "AWG Memory Test All 0xAAAA "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
      d_value = AwgMemTest;
      d_hilimit = 0.0;
      d_lolimit = 0.0;
      d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
      dlogString =  "AWG Memory Test All 0xAAAA "  + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,dlogString);


    //All 0x5555's
    WriteAwgMemArray = 0x5555;
    CheckAwgMemory(WriteAwgMemArray, NumAwgMemBlocks, AwgMemStartAddr, AwgMemTest);
    TestResult |= DLOG.Value(AwgMemTest, 0.0 , 0.0,  UTL_VOID, "AWG Memory Test All 0x5555 "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
      d_value = AwgMemTest;
      d_hilimit = 0.0;
      d_lolimit = 0.0;
      d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
      dlogString = "AWG Memory Test All 0x5555 "  + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,dlogString);

    //Triangle wave
    WriteAwgMemArray = MATH.GenerateTriangle(NumMemPntsAwg, FloatS(0), MATH.Pow(FloatS(2),FloatS(16))-FloatS(1), (NumMemPntsAwg/2-1));
    CheckAwgMemory(WriteAwgMemArray, NumAwgMemBlocks, AwgMemStartAddr, AwgMemTest);
    TestResult |= DLOG.Value(AwgMemTest, 0.0 , 0.0,  UTL_VOID, "AWG Memory Test Triangle Wave "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

       d_value = AwgMemTest;
       d_hilimit = 0.0;
       d_lolimit = 0.0;
       d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
       dlogString =  "AWG Memory Test Triangle Wave "  + dlogNHBoxString;
       pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,dlogString);

   //Ramp
    unsigned    NumMemPntsAwg64k = 1024*64;
    UnsignedS1D WriteAwgMemArray64k (NumMemPntsAwg64k, 0x0000);
    //NumMemPntsAwg = MATH.Pow(FloatS(2),FloatS(16));
    //VP.GenerateRamp(0, FloatS(1), WriteAwgMemArray, 1, NumMemPntsAwg);
    WriteAwgMemArray64k = MATH.GenerateRamp(NumMemPntsAwg64k, 0, MATH.Pow(FloatS(2),FloatS(16))-FloatS(1));
    CheckAwgMemory(WriteAwgMemArray64k, NumAwgMemBlocks, AwgMemStartAddr, AwgMemTest);
    TestResult |= DLOG.Value(AwgMemTest, 0.0 , 0.0,  UTL_VOID, "AWG Memory Test Ramp 64k "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

       d_value = AwgMemTest;
       d_hilimit = 0.0;
       d_lolimit = 0.0;
       d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
       dlogString =   "AWG Memory Test Ramp 64k "  + dlogNHBoxString;
       pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,dlogString);
    //sine
    FloatS1D WriteAwgMemArrayFloat64k (NumMemPntsAwg64k, 0.0);
      WriteAwgMemArrayFloat64k = MATH.SineFrequency(64e6, NumMemPntsAwg64k, (MATH.Pow(FloatS(2),FloatS(16))/FloatS(2)) -FloatS(1), FloatS(1e3)) + MATH.Pow(FloatS(2),FloatS(16))/FloatS(2);
    WriteAwgMemArray64k = UnsignedS1D(WriteAwgMemArrayFloat64k);    
    CheckAwgMemory(WriteAwgMemArray64k, NumAwgMemBlocks, AwgMemStartAddr, AwgMemTest);
    TestResult |= DLOG.Value(AwgMemTest, 0.0 , 0.0,  UTL_VOID, "AWG Memory Test Sine 64k "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
      d_value = AwgMemTest;
      d_hilimit = 0.0;
      d_lolimit = 0.0;
      d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
      dlogString =   "AWG Memory Test Sine 64k "  + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,dlogString);
    //NH_PLOT.TimeArray("BLAH", "BLAHBLAH", "BLAHBLAHBLAH", WriteAwgMemArray64k);
    //NH_PLOT.TimeArray("BLAH", "BLAHBLAH", "READREAD", ReadAwgMemArray64k);

    //All 0's
    WriteAwgMemArray = 0x0000;   
    CheckAwgMemory(WriteAwgMemArray, NumAwgMemBlocks, AwgMemStartAddr, AwgMemTest);
    TestResult |= DLOG.Value(AwgMemTest, 0.0 , 0.0,  UTL_VOID, "AWG Memory Test All 0x0000 "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

      d_value = AwgMemTest;
      d_hilimit = 0.0;
      d_lolimit = 0.0;
      d_target =( d_hilimit-d_lolimit)/2 + d_lolimit ;
      dlogString = "AWG Memory Test All 0x0000"  + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,dlogString);





    //check DIG memories
    unsigned DigMemStartAddr = 0;
    unsigned NumMemPntsDig   = 1024*1024;
    //std::cout<<"NH DIG Memory "<<NumDigMemBlocks<<"MB"<<std::endl;
      pDatalogger->DLogTestMessage(0," ");
      pDatalogger->DLogTestMessage(0,"NH DIG Memory " + CONV.IntToString(IntS(NumDigMemBlocks))+"MB" + "  " + nhBrickEnum);
    
    //All 0xFFFF's
    UnsignedS1D WriteDigMemArray (NumMemPntsDig, 0xFFFF);
    UnsignedS1D ReadDigMemArray  (NumMemPntsDig, 0x0000);
    unsigned *writeptrDig, *dummyDig;
    unsigned *readptrDig;
    FloatS DigMemTest = 0;   
    CheckDigMemory(WriteDigMemArray, NumDigMemBlocks, DigMemStartAddr, DigMemTest); 
    TestResult |= DLOG.Value(DigMemTest, 0.0 , 0.0,  UTL_VOID, "Dig Memory Test All 0xFFFF "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
      d_value = DigMemTest;
      d_hilimit = 0.0;
      d_lolimit = 0.0;
      d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
      dlogString =  "Dig Memory Test All 0xFFFF "  + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,dlogString);

    //NH_PLOT.TimeArray("BLAH", "BLAHBLAH", "BLAHBLAHBLAH", WriteDigMemArray);
    //NH_PLOT.TimeArray("BLAH", "BLAHBLAH", "READREAD", ReadDigMemArray);
    //return TestResult;

    //All 0xAAAA's
    WriteDigMemArray = 0xAAAA;
    CheckDigMemory(WriteDigMemArray, NumDigMemBlocks, DigMemStartAddr, DigMemTest); 
    TestResult |= DLOG.Value(DigMemTest, 0.0 , 0.0,  UTL_VOID, "Dig Memory Test All 0xAAAA "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

      d_value = DigMemTest;
      d_hilimit = 0.0;
      d_lolimit = 0.0;
      d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
      dlogString =  "Dig Memory Test All 0xAAAA "  + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,dlogString);
     //All 0x5555's
    WriteDigMemArray = 0x5555;
    CheckDigMemory(WriteDigMemArray, NumDigMemBlocks, DigMemStartAddr, DigMemTest); 
    TestResult |= DLOG.Value(DigMemTest, 0.0 , 0.0,  UTL_VOID, "Dig Memory Test All 0x5555 "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    
      d_value = DigMemTest;
      d_hilimit = 0.0;
      d_lolimit = 0.0;
      d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
      dlogString =   "Dig Memory Test All 0x5555 "  + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,dlogString);

    //Triangle wave
    WriteDigMemArray = MATH.GenerateTriangle(NumMemPntsDig, FloatS(0), MATH.Pow(FloatS(2),FloatS(16))-FloatS(1), (NumMemPntsDig/2-1));
    CheckDigMemory(WriteDigMemArray, NumDigMemBlocks, DigMemStartAddr, DigMemTest); 
    TestResult |= DLOG.Value(DigMemTest, 0.0 , 0.0,  UTL_VOID, "Dig Memory Test Triangle Wave "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

      d_value = DigMemTest;
      d_hilimit = 0.0;
      d_lolimit = 0.0;
      d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
      dlogString =  "Dig Memory Test Triangle Wave "  + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,dlogString);


    //Ramp
    unsigned    NumMemPntsDig64k = 1024*64;
    UnsignedS1D WriteDigMemArray64k (NumMemPntsDig64k, 0x0000);
    UnsignedS1D ReadDigMemArray64k  (NumMemPntsDig64k, 0xFFFF);
    //NumMemPntsDig = MATH.Pow(FloatS(2),FloatS(16));
    //VP.GenerateRamp(0, FloatS(1), WriteDigMemArray, 1, NumMemPntsDig);
    WriteDigMemArray64k = MATH.GenerateRamp(NumMemPntsDig64k, 0, MATH.Pow(FloatS(2),FloatS(16))-FloatS(1));
    CheckDigMemory(WriteDigMemArray64k, NumDigMemBlocks, DigMemStartAddr, DigMemTest); 
    TestResult |= DLOG.Value(DigMemTest, 0.0 , 0.0,  UTL_VOID, "Dig Memory Test Ramp 64k "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

      d_value = DigMemTest;
      d_hilimit = 0.0;
      d_lolimit = 0.0;
      d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
      dlogString =  "Dig Memory Test Ramp 64k "  + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,dlogString);

    //sine
    FloatS1D WriteDigMemArrayFloat64k (NumMemPntsDig64k, 0.0);
      WriteDigMemArrayFloat64k = MATH.SineFrequency(64e6, NumMemPntsDig64k, (MATH.Pow(FloatS(2),FloatS(16))/FloatS(2)) -FloatS(1), FloatS(1e3)) + MATH.Pow(FloatS(2),FloatS(16))/FloatS(2);
    WriteDigMemArray64k = UnsignedS1D(WriteDigMemArrayFloat64k);     
    CheckDigMemory(WriteDigMemArray64k, NumDigMemBlocks, DigMemStartAddr, DigMemTest); 
    TestResult |= DLOG.Value(DigMemTest, 0.0 , 0.0,  UTL_VOID, "Dig Memory Test Sine 64k "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID); 
      d_value = DigMemTest;
      d_hilimit = 0.0;
      d_lolimit = 0.0;
      d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
      dlogString =  "Dig Memory Test Sine 64k "  + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,dlogString);

    //NH_PLOT.TimeArray("BLAH", "BLAHBLAH", "BLAHBLAHBLAH", WriteDigMemArray64k);
    //NH_PLOT.TimeArray("BLAH", "BLAHBLAH", "READREAD", ReadDigMemArray64k);
    //return TestResult;

    //All 0x0000's
    WriteDigMemArray = 0x0000;
    CheckDigMemory(WriteDigMemArray, NumDigMemBlocks, DigMemStartAddr, DigMemTest); 
    TestResult |= DLOG.Value(DigMemTest, 0.0 , 0.0,  UTL_VOID, "Dig Memory Test All 0x0000 "+ dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
      d_value = DigMemTest;
      d_hilimit = 0.0;
      d_lolimit = 0.0;
      d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
      dlogString =   "Dig Memory Test All 0x0000 "   + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,dlogString);

    return TestResult;
}

/* obsolete
static TMResultM CheckADCsPowerOn(void){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    
    TestResult |= CheckSynthAdc();

    TestResult |= CheckAwgAdc();
  
    TestResult |= CheckSourceAdc();

    return TestResult;
}
*/

static FloatS CalculateLogDetectTemp(FloatS ADCfloat){
    FloatS ADCtemp;    
    ADCtemp = ((ADCfloat-600e-3)/2e-3)+25.0; //600mV=25C, 2mV/C
    return ADCtemp;
}

static FloatS    CalculateRmsDetPow(FloatS ADCfloat){
    FloatS RmsDetPow;
    RmsDetPow =  (ADCfloat/RmsDetectorVoltsToDb); // + RmsDetTapPowerLoss;
    return RmsDetPow;
}

static TMResultM CheckSourceAdc(void){



    StringS rfTitle = "RFNH Check Source Adc";
    pDatalogger->DLogTestTitle( rfTitle );
    testID = checkSourceAdc_BaseTestID;   



    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    UnsignedS ADCword;
    FloatS    ADCfloat;
    FloatS    ADCtemp;  
    ADCword = 0; //initialize
    ADCfloat= 0;
    ADCtemp = 0;
    UnsignedS DSA = 0; 
    FloatS SrcLevel =  M_4DBM; 
    StringS dlogString;
      FloatS SrcLO = 100e6;




        if(nhBrickEnum==RF_BRICK_1)
        {
            testPin = "Slot216_RF_1";      
        }
        else if(nhBrickEnum==RF_BRICK_2)
        {
           testPin = "Slot217_RF_1";      
        }      





    //set awg dc output to optimal level for source modulator
    FloatS VoltsOutI, VoltsOutQ;
      SetAwgDcOutput(200e-3, 200e-3,VoltsOutI, VoltsOutQ, MainDAC);                   
    RFDIAG.SetNighthawkAwgPath(nhBrickEnum, OUTPUT_TO_SRC_MOD);
  
    /*Source ADC AWG Source on*/
      pDatalogger->DLogTestMessage(0," ");
      pDatalogger->DLogTestMessage(0,"NH Source " + nhBrickEnum);
    DSA = 48; //to prevent compression of source amplifiers LNA1 and LNA2 when measuring current
    RFDIAG.SetNighthawkSrcDsa(nhBrickEnum, SRC_1     , DSA);
    RFDIAG.SetNighthawkSrcDsa(nhBrickEnum, SRC_2     , DSA); 
    RFDIAG.SetNighthawkSrcDsa(nhBrickEnum, SRC_BOTH  , DSA);
        
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 1+PortNumIndex, 0);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 2+PortNumIndex, 0);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 3+PortNumIndex, 0);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 4+PortNumIndex, 0);
         
    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, SrcLO);
    RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_GAIN_GAIN_LF);//<4.4GHz  
    dlogString = " " + CONV.FloatToString(SrcLO) + " "  + dlogNHBoxString;
    
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, LG_DET_TEMP, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 0.55 , 0.7,  "V", "Source ADC LG_DET_TEMP " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
      double d_value = ADCfloat;
      double d_hilimit = 0.7;
      double d_lolimit =  0.55;
      double d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
      dlogString =  "Source ADC LG_DET_TEMP "  + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    ADCtemp = CalculateLogDetectTemp(ADCfloat);
    TestResult |= DLOG.Value(ADCtemp, 20 , 55,  "C", "Source Temperature " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);    


      d_value = ADCtemp;
      d_hilimit =55;
      d_lolimit =  20;
      d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
      dlogString =   "Source Temperature "  + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DEGREE,dlogString);


    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, IQ_CM, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.6 , 1.7,  "V", "Source ADC IQ_CM " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

      d_value = ADCfloat;
      d_hilimit = 1.7;
      d_lolimit = 1.6;
      d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
      dlogString =    "Source ADC IQ_CM "  + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, P3_3V, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 3.135 , 3.465,  "V", "Source ADC P3_3V " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

      d_value = ADCfloat;
      d_hilimit = 3.465;
      d_lolimit = 3.135;
      d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
      dlogString =     "Source ADC P3_3V "  + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, P5V_IQ_DIV2, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat*2, 4.75 , 5.25,  "V", "Source ADC P5V_IQ " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

      d_value = ADCfloat*2;
      d_hilimit = 5.25;
      d_lolimit =  4.75;
      d_target =( d_hilimit-d_lolimit)/2 + d_lolimit ;
      dlogString =     "Source ADC P5V_IQ "  + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, P5V_PA2, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat/2, 0.08 , 0.11,  "A", "Source ADC P5V_PA2 SRC_GAIN_GAIN_LF " + dlogNHBoxString , "NullBin", TestFailed, UTL_VOID);
      d_value = ADCfloat/2;
      d_hilimit =  0.11;
      d_lolimit =   0.08;
      d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
      dlogString =     "Source ADC P5V_PA2 SRC_GAIN_GAIN_LF "+ dlogString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP,dlogString);

      //check source bypass filter path
      RFDIAG.SetNighthawkSrcFilter(nhBrickEnum, RF_I_FILTER_BYPASS);
      RFDIAG.SetNighthawkSrcFilter(nhBrickEnum, RF_Q_FILTER_BYPASS);
      TIME.Wait(10e-3);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, IQ_LG_DET, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET Filter Bypass " + dlogNHBoxString , "NullBin", TestFailed, UTL_VOID);
      d_value = ADCfloat;
      d_hilimit =  2.0;
      d_lolimit =  1.0;
      d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
      dlogString =    "Source ADC IQ_LG_DET Filter Bypass " + dlogString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    //check source 50MHz Low Pass filter path 
    RFDIAG.SetNighthawkSrcFilter(nhBrickEnum, RF_I_FILTER_50MHZ_LP);
    RFDIAG.SetNighthawkSrcFilter(nhBrickEnum, RF_Q_FILTER_50MHZ_LP);
      TIME.Wait(10e-3);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, IQ_LG_DET, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET Filter 50MHz LPF " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
      d_value = ADCfloat;
      d_hilimit =  2.0;
      d_lolimit =  1.0;
      d_target =( d_hilimit-d_lolimit)/2 + d_lolimit ;
      dlogString =    "Source ADC IQ_LG_DET Filter 50MHz LPF " + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    //check source harmonic filter
      RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, 100e6);
      TIME.Wait(10e-3);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, IQ_LG_DET, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 100MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
      d_value = ADCfloat;
      d_hilimit =  2.0;
      d_lolimit =  1.0;
      d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
      dlogString =   "Source ADC IQ_LG_DET 100e6 " + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, IQ_LG_DET, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 200MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
      d_hilimit =  2.0;
      d_lolimit =  1.0;
      d_target =( d_hilimit-d_lolimit)/2 + d_lolimit ;
      dlogString =  "Source ADC IQ_LG_DET 200MHz " + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


      RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, 700e6);
      TIME.Wait(10e-3);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, IQ_LG_DET, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 600MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
      d_value = ADCfloat;
      d_hilimit =  2.0;
      d_lolimit =  1.0;
      d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
      dlogString =   "Source ADC IQ_LG_DET 600MHz " + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


      RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, 1e9);
      TIME.Wait(10e-3);       
      ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, IQ_LG_DET, NUMAVG1);
      TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 1GHZ", "NullBin", TestFailed, UTL_VOID);
      d_value = ADCfloat;
      d_hilimit =  2.0;
      d_lolimit =  1.0;
      d_target =( d_hilimit-d_lolimit)/2 + d_lolimit ;
      dlogString =    "Source ADC IQ_LG_DET 1GHZ " + dlogNHBoxString;
      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, 2.5e9);
    TIME.Wait(10e-3);       
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 1GHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, IQ_LG_DET, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 2.5GHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  2.0;
    d_lolimit =  1.0;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =   "Source ADC IQ_LG_DET 2.5GHz " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, 3e9);
    TIME.Wait(10e-3);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, IQ_LG_DET, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 3GHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  2.0;
    d_lolimit =  1.0;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =  "Source ADC IQ_LG_DET 3GHz " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, 4e9);
    TIME.Wait(10e-3);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, IQ_LG_DET, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 4GHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  2.0;
    d_lolimit =  1.0;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =  "Source ADC IQ_LG_DET 4GHz " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);



    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, 5.2e9);
    TIME.Wait(10e-3);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, IQ_LG_DET, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 5GHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  2.0;
    d_lolimit =  1.0;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =  "Source ADC IQ_LG_DET 5GHz "  + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, 6e9);
    TIME.Wait(10e-3);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, IQ_LG_DET, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 6GHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  2.0;
    d_lolimit =  1.0;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =  "Source ADC IQ_LG_DET 6GHz "  + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, 2e9);
    TIME.Wait(10e-3);       
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, IQ_LG_DET, NUMAVG1);
    //FloatS IQLogDetVol = ADCfloat;
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", "Source ADC IQ_LG_DET 2GHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  2.0;
    d_lolimit =  1.0;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString = "Source ADC IQ_LG_DET 2GHz "  + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_THRU_GAIN_LF);//<4.4GHz  
    TIME.Wait(10e-3);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, P8V_LNA1, NUMAVG1);
    dlogString = " " + CONV.FloatToString(SrcLO)+" " + dlogNHBoxString;
    TestResult |= DLOG.Value(ADCfloat/2, 0.08 , 0.120,  "A", "Source ADC P8V_LNA1 SRC_THRU_GAIN_LF "+dlogString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat/2;
    d_hilimit = 0.12;
    d_lolimit =  0.08;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString = "Source ADC P8V_LNA1 SRC_THRU_GAIN_LF "+  dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP,dlogString);


    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, P8V_LNA2, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat/2, 0.08 , 0.120,  "A", "Source ADC P8V_LNA2 SRC_THRU_GAIN_LF "+dlogString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat/2;
    d_hilimit = 0.12;
    d_lolimit =  0.08;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString = "Source ADC P8V_LNA2 SRC_THRU_GAIN_LF " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP,dlogString);


    RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_GAIN_GAIN_LF);//<4.4GHz  
    TIME.Wait(10e-3);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, P8V_LNA1, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat/2, 0.08 , 0.120,  "A", "Source ADC P8V_LNA1 SRC_GAIN_GAIN_LF "+dlogString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat/2;
    d_hilimit = 0.12;
    d_lolimit =  0.08;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString = "Source ADC P8V_LNA1 SRC_GAIN_GAIN_LF " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP,dlogString);

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, P8V_LNA2, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat/2, 0.08 , 0.120,  "A", "Source ADC P8V_LNA2 SRC_GAIN_GAIN_LF "+dlogString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat/2;
    d_hilimit = 0.12;
    d_lolimit =  0.08;
    d_target =( d_hilimit-d_lolimit)/2+ d_lolimit;
    dlogString = "Source ADC P8V_LNA2 SRC_GAIN_GAIN_LF " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP,dlogString);


    RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_THRU_GAIN_HF);//>4.4GHz  
    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, 5.2e9);
    TIME.Wait(10e-3);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, P8V_LNA1, NUMAVG1);
    dlogString = " " + CONV.FloatToString((FloatS)5.2)+"GHz " + dlogNHBoxString;
    TestResult |= DLOG.Value(ADCfloat/2, 0.08 , 0.120,  "A", "Source ADC P8V_LNA1 SRC_THRU_GAIN_HF "+dlogString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat/2;
    d_hilimit = 0.12;
    d_lolimit =  0.08;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString = "Source ADC P8V_LNA1 SRC_THRU_GAIN_HF " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP,dlogString);


    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, P8V_LNA2, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat/2, 0.08 , 0.120,  "A", "Source ADC P8V_LNA2 SRC_THRU_GAIN_HF "+dlogString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat/2;
    d_hilimit = 0.12;
    d_lolimit =  0.08;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString = "Source ADC P8V_LNA2 SRC_THRU_GAIN_HF " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP,dlogString);

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, P5V_PA2, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat/2, 0.14 , 0.170,  "A", "Source ADC P5V_PA2  SRC_THRU_GAIN_HF "+dlogString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat/2;
    d_hilimit = 0.170;
    d_lolimit =  0.14;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString = "Source ADC P5V_PA2  SRC_THRU_GAIN_HF " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP,dlogString);


    RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_GAIN_GAIN_HF);//>4.4GHz  
    TIME.Wait(10e-3);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, P8V_LNA1, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat/2, 0.08 , 0.120,  "A", "Source ADC P8V_LNA1 SRC_GAIN_GAIN_HF "+dlogString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat/2;
    d_hilimit = 0.12;
    d_lolimit =  0.08;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString = "Source ADC P8V_LNA1 SRC_GAIN_GAIN_HF " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP,dlogString);

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, P8V_LNA2, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat/2, 0.08 , 0.120,  "A", "Source ADC P8V_LNA2 SRC_GAIN_GAIN_HF "+dlogString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat/2;
    d_hilimit = 0.12;
    d_lolimit =  0.08;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString = "Source ADC P8V_LNA2 SRC_GAIN_GAIN_HF " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP,dlogString);

    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, P5V_PA2, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat/2, 0.14 , 0.170,  "A", "Source ADC P5V_PA2  SRC_GAIN_GAIN_HF "+dlogString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat/2;
    d_hilimit = 0.170;
    d_lolimit =  0.14;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString = "Source ADC P8V_LNA2 SRC_GAIN_GAIN_HF " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP,dlogString);

    RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_GAIN_GAIN_LF);//<4.4GHz  
    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, 2e9);//set back to previous source freq
    TIME.Wait(10e-3);
        
    /*Check AWG I/Q Cable connections to Source*/  
    SetAwgDcOutput(200e-3, 200e-3, VoltsOutI, VoltsOutQ, MainDAC);
    RFDIAG.SetNighthawkAwgPath(nhBrickEnum, OUTPUT_TO_SRC_MOD);
    TIME.Wait(10e-3);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, IQ_LG_DET, NUMAVG1);
    FloatS IQon = ADCfloat; //check difference to make sure IQ cables OK
    TestResult |= DLOG.Value(IQon, 1.0 , 2.0,  "V", "AWG I/Q Cable Check I/Q on " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = IQon;
    d_hilimit = 2.0;
    d_lolimit =  1.0;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString = "AWG I/Q Cable Check I/Q on " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_DAC, 0); //shut off I, Q on
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, 0.0); 
    TIME.Wait(10e-3);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, IQ_LG_DET, NUMAVG1);
    FloatS IoffQon = IQon-ADCfloat;
    TestResult |= DLOG.Value(IoffQon, -0.100 , -0.040,  "V", "AWG I/Q Cable Check I   off Q on  delta " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = IoffQon;
    d_hilimit = -0.040;
    d_lolimit =  -0.100;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString = "AWG I/Q Cable Check I   off Q on  delta " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    SetAwgDcOutput(200e-3, 200e-3, VoltsOutI, VoltsOutQ, MainDAC);
    RFDIAG.SetNighthawkAwgPath(nhBrickEnum, OUTPUT_TO_SRC_MOD);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_DAC, 0); //shut off Q, I on
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, 0.0); 
    TIME.Wait(10e-3);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, IQ_LG_DET, NUMAVG1);
    FloatS IonQoff = IQon-ADCfloat;
    TestResult |= DLOG.Value(IonQoff, -0.100 , -0.040,  "V", "AWG I/Q Cable Check I   on  Q off delta " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = IonQoff;
    d_hilimit = -0.040;
    d_lolimit =  -0.100;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString = "AWG I/Q Cable Check I   on  Q off delta " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_DAC, 0); //shutt off I/Q
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, 0.0); 
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, 0.0); 
    TIME.Wait(10e-3);
    ADCfloat = RFDIAG.GetNighthawkSrcAdc(nhBrickEnum, IQ_LG_DET, NUMAVG1);
    FloatS IoffQoff = IQon-ADCfloat;
    TestResult |= DLOG.Value(IoffQoff, -0.80 , -0.30,  "V", "AWG I/Q Cable Check I   off Q off delta " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = IoffQoff;
    d_hilimit = -0.3;
    d_lolimit =  -0.8;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString ="AWG I/Q Cable Check I   off Q off delta " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    SetAwgDcOutput(200e-3, 200e-3, VoltsOutI, VoltsOutQ, MainDAC);
    RFDIAG.SetNighthawkAwgPath(nhBrickEnum, OUTPUT_TO_SRC_MOD);

    return TestResult;
}

static TMResultM CheckSynthAdc(void){

    StringS rfTitle = "RFNH Check Synth Adc";
    pDatalogger->DLogTestTitle( rfTitle );

testID = checkSynthAdc_BaseTestID;   



   TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    UnsignedS ADCword;
    FloatS    ADCfloat;
    FloatS    ADCtemp;
    ADCword = 0; //initialize
    ADCfloat= 0;
    ADCtemp = 0;
    UnsignedS PortNum;
    UnsignedS rmsDetNum;
    UnsignedS DSA = 0;
    FloatS MsrLevel =  P_5DBM; 
    FloatS SrcLevel =  M_4DBM;
    StringS dlogString;

    
    /*Synthesizer ADC Source, Measure, RefClk on*/
    pDatalogger->DLogTestMessage(0," ");    
    pDatalogger->DLogTestMessage(0,"NH Synthesizer Measure LO 100MHz, Source LO 100MHz, RefClk 100MHz "+ nhBrickEnum);
  
    //pDatalogger->DLogTestMessage(0,"NH Measure LO 100MHz, Source LO 100MHz, RefClk 100MHz");
    RFDIAG.SetNighthawkSynthMsr(nhBrickEnum, MsrLevel, 100e6); 
    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, 100e6);
    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, 100e6);
    DSA = 127; //0= +15dBm,127= -15dBm
    RFDIAG.SetNighthawkSynthDutDsa(nhBrickEnum, DSA);
    TIME.Wait(10e-3);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, P5VA,  NUMAVG1); //P5V_MSB_MON
    TestResult |= DLOG.Value(ADCfloat*2, 4.75 , 5.25,  "V", "Synth ADC P5V_MSB_MON " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    double d_value = ADCfloat*2;
    double d_hilimit = 5.25;
    double d_lolimit =  4.75;
    double d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;




    //DiagSupportLib::GetTaskLimits ("Synth ADC P5V_MSB_MON", d_target, d_lolimit, d_hilimit, 5,4.99999,5.000001);


    dlogString = "Synth ADC P5V_MSB_MON " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, P3V3A,  NUMAVG1); //P3V3A_PLL_MON
    //TestResult |= DLOG.Value(ADCfloat, 3.315 , 3.465,  "V", "Synth ADC P3V3A_PLL_MON", "NullBin", TestFailed, UTL_VOID);
    TestResult |= DLOG.Value(ADCfloat, 3.2 , 3.465,  "V", "Synth ADC P3V3A_PLL_MON " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    //change lower limit until synth 3.3v is fixed
    d_value = ADCfloat;
    d_hilimit = 3.465;
    d_lolimit =  3.2;
    d_target =( d_hilimit-d_lolimit)/2  + d_lolimit;
    dlogString = "Synth ADC P3V3A_PLL_MON " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, P2V3A,  NUMAVG1); //P2V3A_MON, changed to 2.8v
        //TestResult |= DLOG.Value(ADCfloat, 2.66 , 2.94,  "V", "Synth ADC P2V8A_MON", "NullBin", TestFailed, UTL_VOID);
    if(nhUnitPartNumber=="979-1455-00")
    {
       TestResult |= DLOG.Value(ADCfloat, 2.6 , 2.94,  "V", "Synth ADC P2V8A_MON " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
       d_value = ADCfloat;
       d_hilimit =   2.94;
       d_lolimit = 2.6;
       d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    }
    else if( ((nhUnitPartNumber=="979-1455-01") && (nhUnitRevision=="BA")) || ((nhUnitPartNumber=="979-1455-01") && (nhUnitRevision=="BB")) )
   {
       TestResult |= DLOG.Value(ADCfloat, 2.6 , 2.94, "V", "Synth ADC P2V8A_MON " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID); //change lower limit until baseboard 2.8v is fixed
       d_value = ADCfloat;
       d_hilimit =  2.94;
       d_lolimit = 2.6;
       d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;

   }
    else if((nhUnitPartNumber=="979-1455-01") && (nhUnitRevision=="HA"))
   {
       TestResult |= DLOG.Value(ADCfloat, 2.9 , 3.28, "V", "Synth ADC P2V8A_MON " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
       d_value = ADCfloat;
       d_hilimit =  3.38;
       d_lolimit = 2.9;
       d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    }

    else
   {
       TestResult |= DLOG.Value(ADCfloat, 2.9 , 3.28, "V", "Synth ADC P2V8A_MON " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID); //change lower limit until baseboard 2.8v is fixed
       d_value = ADCfloat;
       d_hilimit =  3.28;
       d_lolimit = 2.9;
       d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;

    }
    dlogString = "Synth ADC P2V8A_MON " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


     
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, P8VA,  NUMAVG1); //P8V3A_MON
    TestResult |= DLOG.Value(ADCfloat*4, 7.6 , 8.4,  "V", "Synth ADC P8VA_MON " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat*4;
    d_hilimit =  8.4;
    d_lolimit =   7.6;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString = "Synth ADC P8VA_MON " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);
    

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_TS,  NUMAVG1); //DET_TEMP_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.55 , 0.7,  "V", "Synth ADC DET_TEMP_SRC", "NullBin", TestFailed, UTL_VOID);   
    d_value = ADCfloat;
    d_hilimit =  0.7;
    d_lolimit =   0.55;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =  "Synth ADC DET_TEMP_SRC " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);




    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_TS,  NUMAVG1); //DET_TEMP_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.55 , 0.7,  "V", "Synth ADC DET_TEMP_SRC " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);   
    ADCtemp = CalculateLogDetectTemp(ADCfloat); 
    TestResult |= DLOG.Value(ADCtemp, 20 , 55,  "C", "Synth Source Temperature " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);    
    d_value = ADCtemp;
    d_hilimit =  55;
    d_lolimit =   20;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString = "Synth Source Temperature " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DEGREE,dlogString);









    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.7 , 1.4,  "V", "Synth ADC DET_RF_VOUT_SRC " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.4;
    d_lolimit =   0.7;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString = "Synth ADC DET_RF_VOUT_SRC " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, LCKD_S,  NUMAVG1); //LCKDET_SOURCE
    TestResult |= DLOG.Value(ADCfloat, 1.8 , 2.2,  "V", "Synth ADC LCKDET_SOURCE " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  2.2;
    d_lolimit =  1.8;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString = "Synth ADC LCKDET_SOURCE " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);



    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_TM,  NUMAVG1); //DET_TEMP_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.55 , 0.7,  "V", "Synth ADC DET_TEMP_MSR " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);   
    d_value = ADCfloat;
    d_hilimit =  0.7;
    d_lolimit =  0.55;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString = "Synth ADC DET_TEMP_MSR " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

     
    ADCtemp = CalculateLogDetectTemp(ADCfloat); 
    TestResult |= DLOG.Value(ADCtemp, 20.0 , 55.0,  "C", "Synth Measure Temperature " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCtemp;
    d_hilimit =  55;
    d_lolimit =  20;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString = "Synth Measure Temperature " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DEGREE,dlogString);


    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.75 , 1.25,  "V", "Synth ADC DET_RF_VOUT_MSR " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.25;
    d_lolimit =  0.75;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString ="Synth ADC DET_RF_VOUT_MSR " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);






    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, LCKD_M,  NUMAVG1); //LCKDET_MEASURE
    TestResult |= DLOG.Value(ADCfloat, 1.8 , 2.2,  "V", "Synth ADC LCKDET_MEASURE " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  2.2;
    d_lolimit =  1.8;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString ="Synth ADC LCKDET_MEASURE " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

 
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_TL,  NUMAVG1); //DET_TEMP_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.55 , 0.7,  "V", "Synth ADC DET_TEMP_LJC " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  0.7;
    d_lolimit =  0.55;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString ="Synth ADC LCKDET_MEASURE " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    ADCtemp = CalculateLogDetectTemp(ADCfloat);  
    TestResult |= DLOG.Value(ADCtemp, 20 , 55,  "C", "Synth LJC Temperature " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);    
    d_value = ADCtemp;
    d_hilimit =  55;
    d_lolimit =  20;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =  "Synth LJC Temperature " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DEGREE,dlogString);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 1.3 , 2.0,  "V", "Synth ADC DET_RF_VOUT_LJC " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  2.0;
    d_lolimit =  1.3;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString ="Synth ADC DET_RF_VOUT_LJC " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

      
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, P7_LAN1,  NUMAVG1); //P7A_LNA1_MON
    TestResult |= DLOG.Value(ADCfloat/2, 0.045 , 0.065,  "A", "Synth ADC P7A_LNA1_MON " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat/2;
    d_hilimit =  0.065;
    d_lolimit =  0.045;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString = "Synth ADC P7A_LNA1_MON " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP,dlogString);


    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, P7_LAN2,  NUMAVG1); //P7A_LNA2_MON
    TestResult |= DLOG.Value(ADCfloat/2, 0.045 , 0.065,  "A", "Synth ADC P7A_LNA2_MON " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat/2;
    d_hilimit =  0.065;
    d_lolimit =  0.045;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString = "Synth ADC P7A_LNA2_MON " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP,dlogString);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, P7_LAN3,  NUMAVG1); //P7A_LNA3_MON
    TestResult |= DLOG.Value(ADCfloat/2, 0.045 , 0.065,  "A", "Synth ADC P7A_LNA3_MON " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat/2;
    d_hilimit =  0.065;
    d_lolimit =  0.045;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString = "Synth ADC P7A_LNA3_MON " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP,dlogString);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, P7_LAN4,  NUMAVG1); //P7A_LNA4_MON
    TestResult |= DLOG.Value(ADCfloat/2, 0.045 , 0.065,  "A", "Synth ADC P7A_LNA4_MON " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat/2;
    d_hilimit =  0.065;
    d_lolimit =  0.045;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =  "Synth ADC P7A_LNA4_MON " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP,dlogString);
      
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, P7_LAN5,  NUMAVG1); //P7A_LNA5_MON
    TestResult |= DLOG.Value(ADCfloat/2, 0.038 , 0.058,  "A", "Synth ADC P7A_LNA5_MON " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat/2;
    d_hilimit =  0.058;
    d_lolimit =  0.038;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =  "Synth ADC P7A_LNA5_MON " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP,dlogString);
      
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, P7_LAN6,  NUMAVG1); //P7A_LNA6_MON
    TestResult |= DLOG.Value(ADCfloat/2, 0.045 , 0.065,  "A", "Synth ADC P7A_LNA6_MON " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat/2;
    d_hilimit =  0.065;
    d_lolimit =  0.045;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =  "Synth ADC P7A_LNA6_MON " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP,dlogString);
 
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, P7_LAN8,  NUMAVG1); //P7A_LNA8_MON
    TestResult |= DLOG.Value(ADCfloat/2, 0.07 , 0.09,  "A", "Synth ADC P7A_LNA8_MON " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat/2;
    d_hilimit =  0.09;
    d_lolimit =  0.07;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =  "Synth ADC P7A_LNA6_MON " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP,dlogString);
       
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, GND_ADC,  NUMAVG1); //GND
    TestResult |= DLOG.Value(ADCfloat, -0.001 , 0.001,  "V", "Synth ADC GND " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  0.001;
    d_lolimit =  -0.001;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =  "Synth ADC GND " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, GND_MUX1,  NUMAVG1); //GND
    TestResult |= DLOG.Value(ADCfloat, -0.001 , 0.001,  "V", "Synth ADC GND " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  0.001;
    d_lolimit =  -0.001;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =  "Synth ADC GND " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, GND_MUX2_A,  NUMAVG1); //GND
    TestResult |= DLOG.Value(ADCfloat, -0.001 , 0.001,  "V", "Synth ADC GND " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  0.001;
    d_lolimit =  -0.001;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =  "Synth ADC GND " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);
      
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, VT_1074,  NUMAVG1); //VTUNE_1074
    TestResult |= DLOG.Value(ADCfloat, 0 , 0.2,  "mV", "Synth ADC VTUNE_1074 " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  0.2;
    d_lolimit =  0.0;
    d_target =( d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =   "Synth ADC VTUNE_1074 " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    pDatalogger->DLogTestMessage(0," ");    
    pDatalogger->DLogTestMessage(0,"Check Sythesizer Power Levels... ");    
  
    //check source power levels
    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, P_5DBM, 76e6);
    TIME.Wait(10e-3);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 78MHz  P_5DBM " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.5;
    d_lolimit =  0.9;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =   "Synth Source power 78MHz  P_5DBM " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);







    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, P_5DBM, 100e6);
    TIME.Wait(10e-3);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 100MHz P_5DBM " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.5;
    d_lolimit =  0.9;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =   "Synth Source power 100MHz P_5DBM " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, P_2DBM, 100e6);      
    TIME.Wait(10e-3);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 100MHz P_2DBM " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.5;
    d_lolimit =  0.9;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =   "Synth Source power 100MHz P_2DBM " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, M_1DBM, 100e6);      
    TIME.Wait(10e-3);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 100MHz M_1DBM " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.5;
    d_lolimit =  0.9;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =   "Synth Source power 100MHz M_1DBM " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, M_4DBM, 100e6);      
    TIME.Wait(10e-3);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 100MHz M_4DBM " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.5;
    d_lolimit =  0.9;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =    "Synth Source power 100MHz M_4DBM " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, 600e6);
    TIME.Wait(10e-3);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 600MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.5;
    d_lolimit =  0.9;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =    "Synth Source power 600MHz " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, 1e9);
    TIME.Wait(10e-3);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 1GHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.5;
    d_lolimit =  0.9;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =    "Synth Source power 1GHz " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, 2.5e9);
    TIME.Wait(10e-3);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 2.5GHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.5;
    d_lolimit =  0.9;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =     "Synth Source power 2.5GHz " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, 4e9);
    TIME.Wait(10e-3);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 4GHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.5;
    d_lolimit =  0.9;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =     "Synth Source power 4GHz " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, 5e9);
    TIME.Wait(10e-3);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 5GHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.5;
    d_lolimit =  0.9;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =    "Synth Source power 5GHz " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, 6e9);
    TIME.Wait(10e-3);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 6GHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.5;
    d_lolimit =  0.9;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =    "Synth Source power 6GHz " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, 2e9);
    TIME.Wait(10e-3);
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFS, NUMAVG1); //DET_RF_VOUT_SRC
    TestResult |= DLOG.Value(ADCfloat, 0.9 , 1.5,  "V", "Synth Source power 2GHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.5;
    d_lolimit =  0.9;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =   "Synth Source power 2GHz " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    //check measure path using log detect
    RFDIAG.SetNighthawkSynthMsr(nhBrickEnum, P_5DBM, 76e6);
    TIME.Wait(10e-3);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.3,  "V", "Synth Measure Power 78MHz  P_5DBM " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.3;
    d_lolimit =  0.6;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =   "Synth Measure Power 78MHz  P_5DBM " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);






    RFDIAG.SetNighthawkSynthMsr(nhBrickEnum, P_5DBM, 100e6);
    TIME.Wait(10e-3);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.3,  "V", "Synth Measure Power 100MHz P_5DBM " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.3;
    d_lolimit =  0.6;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =   "Synth Measure Power 100MHz P_5DBM " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    RFDIAG.SetNighthawkSynthMsr(nhBrickEnum, P_2DBM, 100e6);
    TIME.Wait(10e-3);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.3,  "V", "Synth Measure Power 100MHz P_2DBM " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.3;
    d_lolimit =  0.6;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =    "Synth Measure Power 100MHz P_2DBM " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthMsr(nhBrickEnum, M_1DBM, 100e6);
    TIME.Wait(10e-3);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.3,  "V", "Synth Measure Power 100MHz M_1DBM " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.3;
    d_lolimit =  0.6;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =   "Synth Measure Power 100MHz M_1DBM " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    RFDIAG.SetNighthawkSynthMsr(nhBrickEnum, M_4DBM, 100e6);
    TIME.Wait(10e-3);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.3,  "V", "Synth Measure Power 100MHz M_4DBM " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.3;
    d_lolimit =  0.6;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =  "Synth Measure Power 100MHz M_4DBM " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthMsr(nhBrickEnum, MsrLevel, 1e9);
    TIME.Wait(10e-3);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.0,  "V", "Synth Measure Power 1GHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.0;
    d_lolimit =  0.6;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =  "Synth Measure Power 1GHz " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthMsr(nhBrickEnum, MsrLevel, 2.5e9);
    TIME.Wait(10e-3);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.0,  "V", "Synth Measure Power 2.5GHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.0;
    d_lolimit =  0.6;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =  "Synth Measure Power 2.5GHz " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthMsr(nhBrickEnum, MsrLevel, 3e9);
    TIME.Wait(10e-3);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.0,  "V", "Synth Measure Power 3GHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.0;
    d_lolimit =  0.6;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =  "Synth Measure Power 3GHz " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthMsr(nhBrickEnum, MsrLevel, 4e9);
    TIME.Wait(10e-3);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.0,  "V", "Synth Measure Power 4GHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.0;
    d_lolimit =  0.6;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =   "Synth Measure Power 4GHz " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthMsr(nhBrickEnum, MsrLevel, 5e9);
    TIME.Wait(10e-3);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.0,  "V", "Synth Measure Power 5GHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.0;
    d_lolimit =  0.6;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =    "Synth Measure Power 5GHz " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthMsr(nhBrickEnum, MsrLevel, 6e9);
    TIME.Wait(10e-3);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.0,  "V", "Synth Measure Power 6GHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.0;
    d_lolimit =  0.6;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =     "Synth Measure Power 6GHz " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthMsr(nhBrickEnum, MsrLevel, 2.0e9);
    TIME.Wait(10e-3);   
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFM,  NUMAVG1); //DET_RF_VOUT_MSR
    TestResult |= DLOG.Value(ADCfloat, 0.6 , 1.0,  "V", "Synth Measure Power 2.0GHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit =  1.0;
    d_lolimit =  0.6;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =     "Synth Measure Power 2.0GHz " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);
   
    pDatalogger->DLogTestMessage(0,"NH DUT Reference Clock  "); // + CONV.FloatToString(DutClk));    
    //RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, DutClk);
    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, 26e6);
    TIME.Wait(10e-3);  

    //measure LJC min and max power levels
    DSA = 127; //0= +15dBm,127= -15dBm
    RFDIAG.SetNighthawkSynthDutDsa(nhBrickEnum, DSA);
    TIME.Wait(10e-3);  
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.5,  "V", "Synth LJC Min Power 26MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit = 2.5;
    d_lolimit = 1.0;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =     "Synth LJC Min Power 26MHz " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

 
    DSA = 0;  //0= +15dBm,127= -15dBm
    RFDIAG.SetNighthawkSynthDutDsa(nhBrickEnum, DSA);
    TIME.Wait(10e-3);  
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    //TestResult |= DLOG.Value(ADCfloat, 0.5 , 0.9,  "V", "Synth LJC Max Power 26MHz", "NullBin", TestFailed, UTL_VOID);
  /*  d_value = ADCfloat;
    d_hilimit = 0.9;
    d_lolimit = 0.5;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =     "Synth LJC Max Power 26MHz";
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);
*/


    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, 2e6);
    TIME.Wait(10e-3);  
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 2MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit = 1.5;
    d_lolimit = 0.5;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =     "Synth LJC Max Power 2MHz "  + dlogNHBoxString;;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, (26.0/3.0)*1.0e6);
    TIME.Wait(10e-3);  
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 8.667MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit = 1.5;
    d_lolimit = 0.5;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =    "Synth LJC Max Power 8.667MHz "  + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, 10e6);
    TIME.Wait(10e-3);  
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 10MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit = 1.5;
    d_lolimit = 0.5;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =   "Synth LJC Max Power 10MHz  "  + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, 13e6);
    TIME.Wait(10e-3);  
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 13MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit = 1.5;
    d_lolimit = 0.5;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =  "Synth LJC Max Power 13MHz "  + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, 16e6);
    TIME.Wait(10e-3);  
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 16MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit = 1.5;
    d_lolimit = 0.5;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =  "Synth LJC Max Power 16MHz "  + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, 16.368e6);
    TIME.Wait(10e-3);  
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 16.368MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit = 1.5;
    d_lolimit = 0.5;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =   "Synth LJC Max Power 16.368MHz "  + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, 19.2e6);
    TIME.Wait(10e-3);  
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 19.2MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit = 1.5;
    d_lolimit = 0.5;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =   "Synth LJC Max Power 19.2MHz "  + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, 20e6);
    TIME.Wait(10e-3);  
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    FloatS Pow20MHz = ADCfloat;
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 20MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit = 1.5;
    d_lolimit = 0.5;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =    "Synth LJC Max Power 20MHz "  + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, 26e6);
    TIME.Wait(10e-3);  
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 26MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit = 1.5;
    d_lolimit = 0.5;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =    "Synth LJC Max Power 26MHz "  + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, 33.6e6);
    TIME.Wait(10e-3);  
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 33.6MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit = 1.5;
    d_lolimit = 0.5;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =    "Synth LJC Max Power 33.6MHz "  + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, 38.2e6);
    TIME.Wait(10e-3);  
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 38.2MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit = 1.5;
    d_lolimit = 0.5;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =    "Synth LJC Max Power 38.2MHz "  + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, 40e6);
    TIME.Wait(10e-3);  
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    FloatS Pow40MHz = ADCfloat;
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 40MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit = 1.5;
    d_lolimit = 0.5;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =     "Synth LJC Max Power 40MHz "  + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, 44e6);
    TIME.Wait(10e-3);  
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 44MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit = 1.5;
    d_lolimit = 0.5;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =     "Synth LJC Max Power 44MHz "  + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, 80e6);
    TIME.Wait(10e-3);  
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.5,  "V", "Synth LJC Max Power 80MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit = 1.5;
    d_lolimit = 0.5;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =     "Synth LJC Max Power 80MHz "  + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, 100e6);
    TIME.Wait(10e-3);  
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.75,  "V", "Synth LJC Max Power 100MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit = 1.5;
    d_lolimit = 0.5;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =     "Synth LJC Max Power 100MHz "  + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, 150e6);
    TIME.Wait(10e-3);  
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.75,  "V", "Synth LJC Max Power 150MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit = 1.75;
    d_lolimit = 0.5;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =     "Synth LJC Max Power 150MHz "  + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, 200e6);
    TIME.Wait(10e-3);  
    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
    TestResult |= DLOG.Value(ADCfloat, 0.5 , 1.75,  "V", "Synth LJC Max Power 200MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat;
    d_hilimit = 1.75;
    d_lolimit = 0.5;
    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
    dlogString =     "Synth LJC Max Power 200MHz "  + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

//    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, 250e6);
//    TIME.Wait(10e-3);  
//    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
//    FloatS Pow250MHz = ADCfloat;    
//    TestResult |= DLOG.Value(ADCfloat, 0.75 , 1.75,  "V", "Synth LJC Max Power 250MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
//    d_value = ADCfloat;
//    d_hilimit = 1.75;
//    d_lolimit = 0.75;
//    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
//    dlogString =     "Synth LJC Max Power 250MHz "  + dlogNHBoxString;
//    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

//    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, 300e6);
//    TIME.Wait(10e-3);  
//    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
//    FloatS Pow300MHz = ADCfloat;     
//    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.5,  "V", "Synth LJC Max Power 300MHZ", "NullBin", TestFailed, UTL_VOID);
//    d_value = ADCfloat;
//    d_hilimit = 2.5;
//    d_lolimit = 1.0;
//    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
//    dlogString =     "Synth LJC Max Power 300MHz "  + dlogNHBoxString;
//    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


//    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, 400e6);
//    TIME.Wait(10e-3);  
//    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
//    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.5,  "V", "Synth LJC Max Power 400MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
//    d_value = ADCfloat;
//    d_hilimit = 2.5;
//    d_lolimit = 1.0;
//    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
//    dlogString =     "Synth LJC Max Power 400MHz "  + dlogNHBoxString;
//    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    RFDIAG.SetNighthawkSynthDutClk(nhBrickEnum, 400e6);
    DSA = 127;  //48; //0= +15dBm,127= -15dBm
    RFDIAG.SetNighthawkSynthDutDsa(nhBrickEnum, DSA);
    TIME.Wait(10e-3);  
//    ADCfloat = RFDIAG.GetNighthawkSynthAdc(nhBrickEnum, DET_RFL,  NUMAVG1); //DET_RF_VOUT_LJC
//    TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.5,  "V", "Synth LJC Min Power 400MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
//    d_value = ADCfloat;
//    d_hilimit = 2.5;
//    d_lolimit = 1.0;
//    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
//    dlogString =     "Synth LJC Min Power 400MHz "  + dlogNHBoxString;
//    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);
 
//    FloatS FilterRollOff;
//    FilterRollOff = Pow300MHz - Pow20MHz;
//    TestResult |= DLOG.Value(FilterRollOff, 0.5 , 2.0,  "V", "Synth LJC 200MHz Filter RollOff @300MHz " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
//    d_value = FilterRollOff;
//    d_hilimit = 2.0;
//    d_lolimit = 0.5;
//    d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
//    dlogString =     "Synth LJC 200MHz Filter RollOff @300MHz "  + dlogNHBoxString;
//    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString); 


   return TestResult;
}


 static TMResultM  CheckFemRmsDet(FloatS SourceFreq){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    double    d_value;  
    double    d_hilimit;
    double    d_lolimit;
    double    d_target;

    FloatS    ADCfloat;
    FloatS RmsDetPow[8], RmsDetPowIsol;   
    UnsignedS PortNum;
    UnsignedS rmsDetNum;
    FloatS MsrLevel  = P_5DBM;
    FloatS SrcLevel  = M_4DBM;
    FloatS MsrLO     = SourceFreq + 41e6;
    StringS dlogString, dlogSrcPathString, dlogSrcFilterString;
   
    pDatalogger->DLogTestMessage(0," ");
    pDatalogger->DLogTestMessage(0,"NH Recv RMS Detector Source Frequency="+ CONV.FloatToString(SourceFreq));

    //SetRFsource(SourceFreq, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, FE_LOOPBACK);
    FloatS VoltsOutI, VoltsOutQ;
    SetAwgDcOutput(200e-3, 200e-3, VoltsOutI, VoltsOutQ, MainDAC);
    RFDIAG.SetNighthawkAwgPath(nhBrickEnum, OUTPUT_TO_SRC_MOD);

    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, SourceFreq);
    RFDIAG.SetNighthawkSynthMsr(nhBrickEnum, MsrLevel, MsrLO);
 
    RFDIAG.SetNighthawkSrcFilter(nhBrickEnum, RF_I_FILTER_50MHZ_LP);
    RFDIAG.SetNighthawkSrcFilter(nhBrickEnum, RF_Q_FILTER_50MHZ_LP);  
    dlogSrcFilterString = "50MHZ_LP";
    if(SourceFreq<4.4e9)
    {
        RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_GAIN_GAIN_LF);//<4.4GHz     
        dlogSrcPathString = " SRC_GAIN_GAIN_LF ";
    }
    else
    {
        RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_GAIN_GAIN_HF);//>4.4GHz   
        dlogSrcPathString = " SRC_GAIN_GAIN_HF ";
    }
    if((SourceFreq>=300e6) && (SourceFreq<800e6)){
        SetSourceDsaAttenuation(12.0, 12.0, 21.0); //dsa1, dsa2, dsa3, these are in dB    
    }
    else if((SourceFreq>=800e6) && (SourceFreq<1.6e9))  {
        SetSourceDsaAttenuation(12.0, 12.0, 18.0); //dsa1, dsa2, dsa3, these are in dB
    }
    else if((SourceFreq>=1.6e9) && (SourceFreq<2.2e9)){
        SetSourceDsaAttenuation(12.0, 12.0, 10.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else if((SourceFreq>=2.2e9) && (SourceFreq<3e9)){
        SetSourceDsaAttenuation(12.0, 10.0, 6.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else if((SourceFreq>=3e9) && (SourceFreq<5.3e9)){
        SetSourceDsaAttenuation(6.0, 12.0, 6.0); //dsa1, dsa2, dsa3, these are in dB    
    }
    else{
        SetSourceDsaAttenuation(6.0, 6.0, 6.0); //dsa1, dsa2, dsa3, these are in dB
    }
 
    //Set Receive Path
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_LOOPBACK, IF_ISOL, 1+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_LOOPBACK, IF_ISOL, 2+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_LOOPBACK, IF_ISOL, 3+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_LOOPBACK, IF_ISOL, 4+PortNumIndex);
    SetMeasureDsaAttenuation(12.0, 12.0); // IF dsa, RX dsa, these are in dB
    TIME.Wait(20e-3);
            

   

    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); ++PortNum)
    {
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(P7V, PortNum, NUMAVG1);
        dlogString = "Recv ADC P7V SRC " + dlogSrcFilterString + dlogSrcPathString + CONV.FloatToString(SourceFreq) + " " + CONV.UnsignedToString(PortNum)  + " " +  dlogNHBoxString;
        TestResult |= DLOG.Value(ADCfloat/2, 0.14 , 0.20,  "A", dlogString, "NullBin", TestFailed, UTL_VOID);
        d_value = ADCfloat/2;
        d_hilimit = 0.2;
        d_lolimit = 0.140;
        d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
        testPin = testPinArray[PortNum-1];      
        pDlogTestResult |= pDatalogger->DLog( testID,testPin , d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP,dlogString);

   }
    ++testID;
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); ++PortNum)
    {
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(P5V, PortNum, NUMAVG1);
        dlogString = "Recv ADC P5V SRC "+ dlogSrcFilterString + dlogSrcPathString + CONV.FloatToString(SourceFreq) + " " + CONV.UnsignedToString(PortNum) + " " +   dlogNHBoxString;
        TestResult |= DLOG.Value(ADCfloat/2, 0.14 , 0.20,  "A", dlogString, "NullBin", TestFailed, UTL_VOID);
        d_value = ADCfloat/2;
        d_hilimit = 0.2;
        d_lolimit = 0.140;
        d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
        testPin = testPinArray[PortNum-1];
        pDlogTestResult |= pDatalogger->DLog( testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_AMP,dlogString);

    }   
++testID;
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); ++PortNum)
    {
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG1);
        RmsDetPow[PortNum-1] = CalculateRmsDetPow(ADCfloat);
        dlogString = "Recv ADC RMS DET SRC "+ dlogSrcFilterString + dlogSrcPathString + CONV.FloatToString(SourceFreq) + " " + CONV.UnsignedToString(PortNum) + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(RmsDetPow[PortNum-1], 8.0 , 28.0,  "dB", dlogString, "NullBin", TestFailed, UTL_VOID);
        d_value = RmsDetPow[PortNum-1];
        d_hilimit = 28.0;
        d_lolimit = 8.0;
        d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
        testPin = testPinArray[PortNum-1];
        pDlogTestResult |= pDatalogger->DLog( testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DB,dlogString);

    }
++testID;

//    if(SourceFreq<4.4GHz)
//    {
//        RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_THRU_GAIN_LF);//<4.4GHz        
//        dlogSrcPathString = " SRC_THRU_GAIN_LF ";
//    }
//    else
//    {
//        RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_THRU_GAIN_HF);//>4.4GHz         
//        dlogSrcPathString = " SRC_THRU_GAIN_HF ";
//    }
//    TIME.Wait(10ms);
//    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); ++PortNum){   
//        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG1);
//        RmsDetPow = (ADCfloat/RmsDetectorVoltsToDb) - 20.0;
//        dlogString = "Recv ADC RMS DET SRC " + dlogSrcFilterString + dlogSrcPathString + CONV.FloatToString(SourceFreq) + " " + CONV.UnsignedToString(PortNum);
//        //TestResult |= DLOG.Value(ADCfloat, 1.0 , 2.0,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);
//        TestResult |= DLOG.Value(RmsDetPow, -16.0 , -4.0,  "dB", dlogString, "NullBin", TestFailed, UTL_VOID);
//    }
//
//    RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_THRU_THRU);        
//    dlogSrcPathString = " SRC_THRU_THRU ";
//    TIME.Wait(10ms);
//    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); ++PortNum){   
//        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG1);
//        RmsDetPow = CalculateRmsDetPow(ADCfloat);
//        dlogString = "Recv ADC RMS DET SRC " + dlogSrcFilterString + dlogSrcPathString + CONV.FloatToString(SourceFreq) + " " + CONV.UnsignedToString(PortNum);
//        TestResult |= DLOG.Value(RmsDetPow, -50.0 , -10.0,  "dB", dlogString, "NullBin", TestFailed, UTL_VOID);
//    }

    SetSourceDsaAttenuation(0.0, 0.0, 0.0); //dsa1, dsa2, dsa3, these are in dB
    RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_ISOL);  
    dlogSrcPathString = " SRC_ISOL ";
    TIME.Wait(20e-3);
    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); ++PortNum)
    {
        ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, PortNum, NUMAVG1);
        RmsDetPowIsol = CalculateRmsDetPow(ADCfloat);
        dlogString = "Recv ADC RMS DET SRC " + dlogSrcFilterString + dlogSrcPathString + CONV.FloatToString(SourceFreq) + " " + CONV.UnsignedToString(PortNum)  + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(RmsDetPowIsol-RmsDetPow[PortNum-1], -28.0 , -8.0, "dB", dlogString, "NullBin", TestFailed, UTL_VOID);
        d_value = RmsDetPowIsol-RmsDetPow[PortNum-1];
        d_hilimit = -8.0;
        d_lolimit = -28.0;
        d_target =(d_hilimit-d_lolimit)/2 + d_lolimit;
        testPin = testPinArray[PortNum-1];
        pDlogTestResult |= pDatalogger->DLog( testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DB,dlogString);

    }  
++testID;    
    //check Recv mux
//    pDatalogger->DLogTestMessage(0," ");
//    pDatalogger->DLogTestMessage(0,"Check Recv ADC Mux using RMS Detectors "+ CONV.FloatToString(SourceFreq));
//
//    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 1+PortNumIndex);
//    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 2+PortNumIndex);
//    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 3+PortNumIndex);
//    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 4+PortNumIndex);   
//    
//    for(PortNum=(1+PortNumIndex); PortNum<(MaxPortNum + UnsignedS(1)+PortNumIndex); ++PortNum){  
//        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_LOOPBACK, IF_ISOL, PortNum);
//        TIME.Wait(10ms);
//        for(rmsDetNum=(1+PortNumIndex); rmsDetNum<(MaxRmsDetNum + UnsignedS(1)+PortNumIndex); rmsDetNum++){
//            ADCfloat = RFDIAG.GetNighthawkRecvAdc(RMS, rmsDetNum, NUMAVG1);
//            RmsDetPow = (ADCfloat/RmsDetectorVoltsToDb) - 20.0;
//            if(rmsDetNum==PortNum)
//            {
//                dlogString = "Recv ADC RMS DET SRC FE_LOOPBACK MUX " + dlogSrcFilterString + dlogSrcPathString  + CONV.FloatToString(SourceFreq) + " " + CONV.UnsignedToString(rmsDetNum);
//                //TestResult |= DLOG.Value(ADCfloat, 3.5 , 4.096,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);
//                TestResult |= DLOG.Value(RmsDetPow, -6.0 , 6.0,  "dB", dlogString, "NullBin", TestFailed, UTL_VOID);
//            }
//            else
//            {
//                dlogString = "Recv ADC RMS DET SRC FE_ISOL MUX " + dlogSrcFilterString + dlogSrcPathString  + CONV.FloatToString(SourceFreq) + " "  + CONV.UnsignedToString(rmsDetNum);
//                //TestResult |= DLOG.Value(ADCfloat, 0.3 , 2.2,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);            
//                TestResult |= DLOG.Value(RmsDetPow, -50.0 , -10.0,  "dB", dlogString, "NullBin", TestFailed, UTL_VOID);            
//            }
//        }
//        RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, PortNum);
//    }
//    
//    //set back to loopback
//    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_LOOPBACK, IF_ISOL, 1+PortNumIndex);
//    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_LOOPBACK, IF_ISOL, 2+PortNumIndex);
//    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_LOOPBACK, IF_ISOL, 3+PortNumIndex);
//    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_LOOPBACK, IF_ISOL, 4+PortNumIndex);
    
   return TestResult;
}

static TMResultM  CheckAwgAdc(void){

StringS rfTitle = "RFNH Check Awg Adc";
pDatalogger->DLogTestTitle( rfTitle );
testID = checkAwgAdc_BaseTestID;   



   TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

    double    d_value;  
    double    d_hilimit;
    double    d_lolimit;
    double    d_target;
    StringS     dlogString;





    FloatS      AwgAdcWaitTime = 10e-3;

    UnsignedS ADCword;
    FloatS    ADCfloat;
    ADCword = 0; //initialize
    ADCfloat= 0;
    UnsignedS PortNum;
    FloatS VoltsOut;
    
    
    /*Setup AWG*/
    //RFDIAG.WriteNighthawkRegister (nhBrickEnum, 0x32,0x7); //close all relays on AWG
    //RFDIAG.SetNighthawkAwgPath(nhBrickEnum, OUTPUT_TO_BB);
    //RFDIAG.SetNighthawkAwgPath(nhBrickEnum, OUTPUT_TO_SRC_MOD);
    RFDIAG.SetNighthawkAwgPath(nhBrickEnum, OUTPUT_TO_CAL);
    RFDIAG.SetNighthawkAwgMode(nhBrickEnum, DC);
    //Offset voltage is cached in driver and gets set when Gain is set.
    //So call SetNighthawkAwgOffset before calling SetNighthawkAwgGain
    
    RFDIAG.SetNighthawkAwgOffset(nhBrickEnum,I_DAC, 0);    
    RFDIAG.SetNighthawkAwgOffset(nhBrickEnum,Q_DAC, 0);    
    
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_CORR_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_CORR_DAC, 0);

    //Should be called after offset & Gain have been set
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, 0);
    TIME.Wait(AwgAdcWaitTime);   
    //RFDIAG.DumpNighthawkAwgDacRegisters(nhBrickEnum);
    
     /*AWG ADC*/
    pDatalogger->DLogTestMessage(0," ");
    pDatalogger->DLogTestMessage(0,"NH AWG ADC " + nhBrickEnum);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, IQ_DAC_3V, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat*2, 3.135 , 3.465,  "V", "AWG ADC IQ_DAC_3V " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat*2;  
    d_hilimit = 3.465;
    d_lolimit = 3.135;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC IQ_DAC_3V " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);




    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, IQ_DAC_1P8V_ANLG, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.71 , 1.89,  "V", "AWG ADC IQ_DAC_1P8V_ANLG " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
        
    d_value = ADCfloat;  
    d_hilimit =  1.89;
    d_lolimit =  1.71;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC IQ_DAC_1P8V_ANLG " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, IQ_DAC_1P8V_DIG, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.71 , 1.89,  "V", "AWG ADC IQ_DAC_1P8V_DIG " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = ADCfloat;  
    d_hilimit =  1.89;
    d_lolimit =  1.71;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC IQ_DAC_1P8V_DIG " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);






    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, CORR_DAC_3V, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat*2, 3.135 , 3.465,  "V", "AWG ADC CORR_DAC_3V " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = ADCfloat*2;  
    d_hilimit =  3.465;
    d_lolimit =  3.135;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC CORR_DAC_3V " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);




   
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, CORR_DAC_1P8V_ANLG, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.71 , 1.89,  "V", "AWG ADC CORR_DAC_1P8V_ANLG " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = ADCfloat;  
    d_hilimit =  1.89;
    d_lolimit =  1.71;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC CORR_DAC_1P8V_ANLG " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, CORR_DAC_1P8V_DIG, NUMAVG1);
    TestResult |= DLOG.Value(ADCfloat, 1.71 , 1.89,  "V", "AWG ADC CORR_DAC_1P8V_DIG " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = ADCfloat;  
    d_hilimit =  1.89;
    d_lolimit =  1.71;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC CORR_DAC_1P8V_DIG " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    //check 0v offset
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG10);
    VoltsOut = (2.0499*ADCfloat -2.148); //James equation for voltage
    TestResult |= DLOG.Value(VoltsOut, -0.020 , 0.020,  "V", "AWG ADC I_DAC_DC_OFFSET 0V " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =   0.020;
    d_lolimit =  -0.020;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC I_DAC_DC_OFFSET 0V " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);












    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG10);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.015 , 0.015,  "V", "AWG ADC Q_DAC_DC_OFFSET 0V " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =   0.020;
    d_lolimit =  -0.020;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC Q_DAC_DC_OFFSET 0V " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);








    //change awg offset
    RFDIAG.SetNighthawkAwgOffset(nhBrickEnum,I_DAC, -1);    
    RFDIAG.SetNighthawkAwgOffset(nhBrickEnum,Q_DAC, -1);  
    TIME.Wait(AwgAdcWaitTime);
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.200 , -0.10,  "V", "AWG ADC I_DAC_DC_OFFSET MIN " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
 
    d_value = VoltsOut;  
    d_hilimit =   -0.10;
    d_lolimit =  -0.200;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC I_DAC_DC_OFFSET MIN " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.200 , -0.10,  "V", "AWG ADC Q_DAC_DC_OFFSET MIN " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =   -0.10;
    d_lolimit =  -0.200;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC Q_DAC_DC_OFFSET MIN " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);



    RFDIAG.SetNighthawkAwgOffset(nhBrickEnum,I_DAC, 1);    
    RFDIAG.SetNighthawkAwgOffset(nhBrickEnum,Q_DAC, 1);  
    TIME.Wait(AwgAdcWaitTime);
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.10 , 0.20,  "V", "AWG ADC I_DAC_DC_OFFSET MAX", "NullBin", TestFailed, UTL_VOID);
 
    d_value = VoltsOut;  
    d_hilimit =  0.20;
    d_lolimit =   0.10;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC I_DAC_DC_OFFSET MAX " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

 
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.10 , 0.20,  "V", "AWG ADC Q_DAC_DC_OFFSET MAX " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =  0.20;
    d_lolimit =   0.10;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC Q_DAC_DC_OFFSET MAX " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);







    //change awg offset opposite
    RFDIAG.SetNighthawkAwgOffset(nhBrickEnum,I_DAC, -1);    
    RFDIAG.SetNighthawkAwgOffset(nhBrickEnum,Q_DAC,  1);  
    TIME.Wait(AwgAdcWaitTime);
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.200 , -0.10,  "V", "AWG ADC I_DAC_DC_OFFSET MIN " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
 
    d_value = VoltsOut;  
    d_hilimit =  -0.10;
    d_lolimit =   -0.200;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString = "AWG ADC I_DAC_DC_OFFSET MIN " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);



    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut,  0.10 , 0.20  ,  "V", "AWG ADC Q_DAC_DC_OFFSET MAX " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =  0.20;
    d_lolimit =  0.10;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC Q_DAC_DC_OFFSET MAX " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);






    RFDIAG.SetNighthawkAwgOffset(nhBrickEnum,I_DAC,  1);    
    RFDIAG.SetNighthawkAwgOffset(nhBrickEnum,Q_DAC, -1);  
    TIME.Wait(AwgAdcWaitTime);
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.10 , 0.20,  "V", "AWG ADC I_DAC_DC_OFFSET MAX", "NullBin", TestFailed, UTL_VOID);
 
    d_value = VoltsOut;  
    d_hilimit =  0.20;
    d_lolimit =  0.10;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC I_DAC_DC_OFFSET MAX " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);






 
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.20 , -0.10,  "V", "AWG ADC Q_DAC_DC_OFFSET MIN " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);


    d_value = VoltsOut;  
    d_hilimit =  -0.10;
    d_lolimit =  -0.20;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC Q_DAC_DC_OFFSET MIN " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);





    //set awg dc offset to 0
    RFDIAG.SetNighthawkAwgOffset(nhBrickEnum,I_DAC, 0);    
    RFDIAG.SetNighthawkAwgOffset(nhBrickEnum,Q_DAC, 0);  
 
    //change static DC output
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_CORR_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_CORR_DAC, 0);

    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, 1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, 1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, 0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC I_DAC_DC_OUTPUT MAX " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =   0.85;
    d_lolimit =  0.65;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC I_DAC_DC_OUTPUT MAX " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);







    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC Q_DAC_DC_OUTPUT MAX", "NullBin", TestFailed, UTL_VOID);
 
    d_value = VoltsOut;  
    d_hilimit =   0.85;
    d_lolimit =  0.65;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC Q_DAC_DC_OUTPUT MAX " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

 
    //change static DC
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, 0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC I_DAC_DC_OUTPUT MIN " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);


    d_value = VoltsOut;  
    d_hilimit =   -0.65;
    d_lolimit =   -0.85;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC I_DAC_DC_OUTPUT MIN " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);




    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC Q_DAC_DC_OUTPUT MIN", "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =   -0.65;
    d_lolimit =   -0.85;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC Q_DAC_DC_OUTPUT MIN " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);






    //change static DC output opposite
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC,  1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, -1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, 0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC I_DAC_DC_OUTPUT MAX " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =   0.85;
    d_lolimit =    0.65;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC I_DAC_DC_OUTPUT MAX " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC Q_DAC_DC_OUTPUT MIN", "NullBin", TestFailed, UTL_VOID);
 
    d_value = VoltsOut;  
    d_hilimit =   -0.65;
    d_lolimit =    -0.85;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC Q_DAC_DC_OUTPUT MIN " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


 
    //change static DC opposite
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, -1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC,  1);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, 0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC I_DAC_DC_OUTPUT MIN " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =   -0.65;
    d_lolimit =    -0.85;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC I_DAC_DC_OUTPUT MIN " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);




    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC Q_DAC_DC_OUTPUT MAX " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =  0.85;
    d_lolimit =  0.65;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString = "AWG ADC Q_DAC_DC_OUTPUT MAX " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);





    //change static DC output Correction DAC MAX
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_CORR_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_CORR_DAC, 1);

    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, 1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, 1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC I_DAC_CORR_DC_OUTPUT MAX " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =  0.85;
    d_lolimit =  0.65;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC I_DAC_CORR_DC_OUTPUT MAX " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);






    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC Q_DAC_CORR_DC_OUTPUT MAX " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =  0.85;
    d_lolimit =  0.65;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC Q_DAC_CORR_DC_OUTPUT MAX " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


 
    //change static DC Correction DAC MIN
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, 0.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, 0.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, -1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, -1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC I_DAC_CORR_DC_OUTPUT MIN " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =   -0.65;
    d_lolimit =  -0.85;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC I_DAC_CORR_DC_OUTPUT MIN " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);



    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC Q_DAC_CORR_DC_OUTPUT MIN " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =   -0.65;
    d_lolimit =  -0.85;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC Q_DAC_CORR_DC_OUTPUT MIN " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);





    //change static DC output Correction DAC opposite
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC,  1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, -1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC I_DAC_CORR_DC_OUTPUT MAX " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =   0.85;
    d_lolimit =  0.65;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC I_DAC_CORR_DC_OUTPUT MAX " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC Q_DAC_CORR_DC_OUTPUT MIN " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
 
    d_value = VoltsOut;  
    d_hilimit =  -0.65;
    d_lolimit =   -0.85;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC Q_DAC_CORR_DC_OUTPUT MIN " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);




 
    //change static DC Correction DAC opposite
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, 0.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, 0.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, -1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC,  1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -0.85 , -0.65,  "V", "AWG ADC I_DAC_CORR_DC_OUTPUT MIN " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =  -0.65;
    d_lolimit =   -0.85;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC I_DAC_CORR_DC_OUTPUT MIN " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);









    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 0.65 , 0.85,  "V", "AWG ADC Q_DAC_CORR_DC_OUTPUT MAX " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =   0.85;
    d_lolimit =   0.65;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC Q_DAC_CORR_DC_OUTPUT MAX " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);




    //change static DC output ALL DAC MAX
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_CORR_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_CORR_DAC, 1);

    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, 1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, 1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MAX " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =    1.6;
    d_lolimit =   1.2;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC I_DAC_ALL_DC_OUTPUT MAX " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);







    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MAX " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
 
    d_value = VoltsOut;  
    d_hilimit =    1.6;
    d_lolimit =   1.2;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC Q_DAC_ALL_DC_OUTPUT MAX " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);






 
    //change static DC ALL DAC MIN
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, -1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, -1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MIN " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =    -1.2;
    d_lolimit =   -1.6;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC I_DAC_ALL_DC_OUTPUT MIN " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);




    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MIN " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =    -1.2;
    d_lolimit =   -1.6;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC Q_DAC_ALL_DC_OUTPUT MIN " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);





    //change static DC output ALL DAC MAX MIN opposite
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_CORR_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_CORR_DAC, 1);

    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, 1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, -1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MAX " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =   1.6;
    d_lolimit =   1.2;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC I_DAC_ALL_DC_OUTPUT MAX " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);



    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MIN " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
 
    d_value = VoltsOut;  
    d_hilimit =   -1.2;
    d_lolimit =   -1.6;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC Q_DAC_ALL_DC_OUTPUT MIN " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);




 
    //change static DC ALL DAC MIN MAX opposite 
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, -1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, 1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MIN " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =   -1.2;
    d_lolimit =   -1.6;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC I_DAC_ALL_DC_OUTPUT MIN " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);





    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MAX " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =   1.6;
    d_lolimit =  1.2;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC Q_DAC_ALL_DC_OUTPUT MAX " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);



    //change static DC output ALL DAC MAX MIN opposite AVG 1
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_CORR_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_CORR_DAC, 1);

    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, 1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, -1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MAX AVG1 " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =   1.6;
    d_lolimit =  1.2;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC I_DAC_ALL_DC_OUTPUT MAX AVG1 " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);




    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MIN AVG1 " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);


    d_value = VoltsOut;  
    d_hilimit =   -1.2;
    d_lolimit =  -1.6 ;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC Q_DAC_ALL_DC_OUTPUT MIN AVG1 " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    //change static DC ALL DAC MIN MAX opposite AVG 1
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, -1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, 1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MIN AVG1 " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =   -1.2;
    d_lolimit =  -1.6 ;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC I_DAC_ALL_DC_OUTPUT MIN AVG1 " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);



    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MAX AVG1 " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =    1.6;
    d_lolimit =   1.2 ;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC Q_DAC_ALL_DC_OUTPUT MAX AVG1 " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);




    //change static DC output ALL DAC MAX MIN opposite AVG 100
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_CORR_DAC, 1);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_CORR_DAC, 1);

    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, 1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, -1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG100);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MAX AVG100 " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =    1.6;
    d_lolimit =   1.2 ;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC I_DAC_ALL_DC_OUTPUT MAX AVG100 " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);






    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG100);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MIN AVG100 " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);

    d_value = VoltsOut;  
    d_hilimit =    -1.2;
    d_lolimit =    -1.6  ;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC Q_DAC_ALL_DC_OUTPUT MIN AVG100 " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);




    //change static DC ALL DAC MIN MAX opposite AVG 1
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, -1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, 1.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, -1.0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, 1.0);
    TIME.Wait(AwgAdcWaitTime);
    
    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG100);
    VoltsOut = (2.0499*ADCfloat -2.148);  
    TestResult |= DLOG.Value(VoltsOut, -1.6 , -1.2,  "V", "AWG ADC I_DAC_ALL_DC_OUTPUT MIN AVG100 " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = VoltsOut;  
    d_hilimit =    -1.2;
    d_lolimit =    -1.6  ;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC I_DAC_ALL_DC_OUTPUT MIN AVG100 " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    ADCfloat = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG100);
    VoltsOut = (2.0499*ADCfloat -2.148);
    TestResult |= DLOG.Value(VoltsOut, 1.2 , 1.6,  "V", "AWG ADC Q_DAC_ALL_DC_OUTPUT MAX AVG100 " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = VoltsOut;  
    d_hilimit =    1.6;
    d_lolimit =    1.2  ;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC Q_DAC_ALL_DC_OUTPUT MAX AVG100 " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);




    //change static DC  DACs to 0
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, 0.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, 0.0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, 0);
 
    //set awg dc output to optimal level for source modulator
    FloatS VoltsOutI, VoltsOutQ;
    SetAwgDcOutput(200e-3, 200e-3, VoltsOutI, VoltsOutQ, MainDAC);
    TestResult |= DLOG.Value(VoltsOutI, 0.130 , 0.150,  "V", "AWG ADC I_DAC Output Optimal SourceModV " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID); // 200mV/sqrt(2)

    d_value = VoltsOutI;  
    d_hilimit =     0.150;
    d_lolimit =     0.130;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC I_DAC Output Optimal SourceModV " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    TestResult |= DLOG.Value(VoltsOutQ, 0.130 , 0.150,  "V", "AWG ADC Q_DAC Output Optimal SourceModV " + dlogNHBoxString, "NullBin", TestFailed, UTL_VOID);
    d_value = VoltsOutQ;  
    d_hilimit =     0.150;
    d_lolimit =     0.130;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    dlogString ="AWG ADC Q_DAC Output Optimal SourceModV " + dlogNHBoxString;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    return TestResult;
}

static void SetAwgDcOutput(FloatS VoltsI, FloatS VoltsQ, FloatS &VoltsOutI, FloatS &VoltsOutQ, BoolS useMainDAC){
    FloatS AwgDcOutputWait = 10e-3;
    FloatS ADCfloat, OffsetI, OffsetQ, DacOffsetI, DacOffsetQ;
    FloatS Ioffset, Qoffset, Islope, Qslope;
    FloatS VoltsOutIMax, VoltsOutIMin, VoltsOutQMax, VoltsOutQMin;
    FloatS VoltsOutIMinOffset, VoltsOutQMinOffset, VoltsOutIMaxOffset, VoltsOutQMaxOffset;    
    double awgIoffset, awgQoffset;
    double awgIdacOffset, awgQdacOffset;
    double SetIRatio, SetQRatio;
    

    //connnect awg output to adc
    RFDIAG.SetNighthawkAwgUpconverter(nhBrickEnum, IQ_BOTH_DACS, 0.0, 100e6);//turn off upconversion
    RFDIAG.SetNighthawkAwgMode(nhBrickEnum, DC);   
    RFDIAG.SetNighthawkAwgPath(nhBrickEnum, OUTPUT_TO_CAL);

    //setup AWG offset, gain and dc output
    RFDIAG.SetNighthawkAwgOffset(nhBrickEnum,I_DAC, 0);  
    RFDIAG.SetNighthawkAwgOffset(nhBrickEnum,Q_DAC, 0);       
    
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_CORR_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_CORR_DAC, 0);
    //Should be called after offset & Gain have been set
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, 0);
    TIME.Wait(AwgDcOutputWait);
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    OffsetI = (2.0499*ADCfloat -2.148); //James equation for voltage
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    OffsetQ = (2.0499*ADCfloat -2.148); 

    /*cal awg dc offset, awg min dc offset */
    RFDIAG.SetNighthawkAwgOffset(nhBrickEnum,I_DAC, -1);  
    RFDIAG.SetNighthawkAwgOffset(nhBrickEnum,Q_DAC, -1);       
    
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_CORR_DAC, 0);
    RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_CORR_DAC, 0);
    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, 0);
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, 0);    
    RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, 0); 
    TIME.Wait(AwgDcOutputWait);
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    VoltsOutIMinOffset = (2.0499*ADCfloat -2.148); //James equation for voltage
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOutQMinOffset = (2.0499*ADCfloat -2.148); 
 
    //awg max dc offset
    RFDIAG.SetNighthawkAwgOffset(nhBrickEnum,I_DAC, 1);  
    RFDIAG.SetNighthawkAwgOffset(nhBrickEnum,Q_DAC, 1);       
    TIME.Wait(AwgDcOutputWait);
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    VoltsOutIMaxOffset = (2.0499*ADCfloat -2.148); //James equation for voltage
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOutQMaxOffset = (2.0499*ADCfloat -2.148); 

    awgIoffset = -1.0*(VoltsOutIMaxOffset+VoltsOutIMinOffset)/(VoltsOutIMaxOffset-VoltsOutIMinOffset);
    awgQoffset = -1.0*(VoltsOutQMaxOffset+VoltsOutQMinOffset)/(VoltsOutQMaxOffset-VoltsOutQMinOffset);
 
    if((awgIoffset<-1.0) || (awgIoffset>1.0))
    {
        std::cout<<"AWG I DC offset too big...."<<std::endl;  
        awgIoffset=0.0; //set to nominal
    }
    if((awgQoffset<-1.0) || (awgQoffset>1.0))
    {
        std::cout<<"AWG Q DC offset too big...."<<std::endl;  
        awgQoffset=0.0; //set to nominal
    }

    //apply dc offset
    RFDIAG.SetNighthawkAwgOffset(nhBrickEnum,I_DAC, awgIoffset);  
    RFDIAG.SetNighthawkAwgOffset(nhBrickEnum,Q_DAC, awgQoffset);  
    TIME.Wait(AwgDcOutputWait);
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    VoltsOutI = (2.0499*ADCfloat -2.148); //James equation for voltage
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOutQ = (2.0499*ADCfloat -2.148); 
  
//calibrate main dac dc output
    if(MainDAC){
        RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_DAC, 0.75 ); //use gain <1 to avoid compression etc
        RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_DAC, 0.75 );
        RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_CORR_DAC, 0);
        RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_CORR_DAC, 0);

        RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, -1);
        RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, -1);
        RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, 0);    
        RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, 0);
        TIME.Wait(AwgDcOutputWait);
        ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
        VoltsOutIMin = (2.0499*ADCfloat -2.148); //James equation for voltage
        ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
        VoltsOutQMin = (2.0499*ADCfloat -2.148); 
    
        RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, 1);
        RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, 1);
        RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, 0);    
        RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, 0);
      }
    else
    {
        RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_DAC, 0 ); //use gain <1 to avoid compression etc
        RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_DAC, 0 );
        RFDIAG.SetNighthawkAwgGain(nhBrickEnum,I_CORR_DAC, 0.75);
        RFDIAG.SetNighthawkAwgGain(nhBrickEnum,Q_CORR_DAC, 0.75);

        RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, 0);
        RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, 0);
        RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, -1);    
        RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, -1);
        TIME.Wait(AwgDcOutputWait);
        ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
        VoltsOutIMin = (2.0499*ADCfloat -2.148); //James equation for voltage
        ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
        VoltsOutQMin = (2.0499*ADCfloat -2.148); 
    
        RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, 0);
        RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, 0);
        RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, 1);    
        RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, 1);       
    }      



        TIME.Wait(AwgDcOutputWait);
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    VoltsOutIMax = (2.0499*ADCfloat -2.148); //James equation for voltage
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOutQMax = (2.0499*ADCfloat -2.148); 
  
    Ioffset = (VoltsOutIMax+VoltsOutIMin)/2.0;
    Qoffset = (VoltsOutQMax+VoltsOutQMin)/2.0;
    Islope = (VoltsOutIMax-VoltsOutIMin)/2.0;
    Qslope = (VoltsOutQMax-VoltsOutQMin)/2.0;
 
    double awgDCOutputI = (double)(((VoltsI/MATH.Sqrt(FloatS(2.0)))-Ioffset)/Islope);
    double awgDCOutputQ = (double)(((VoltsQ/MATH.Sqrt(FloatS(2.0)))-Qoffset)/Qslope);
    if((awgDCOutputI<-1.0) || (awgDCOutputI>1.0))
    {
        std::cout<<"AWG I DC output too big...."<<std::endl;  
        awgDCOutputI=0.0; //set to nominal
    }
    if((awgDCOutputQ<-1.0) || (awgDCOutputQ>1.0))
    {
        std::cout<<"AWG Q DC output too big...."<<std::endl;  
        awgDCOutputQ=0.0; //set to nominal
    }

   if(MainDAC){
        RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_DAC, awgDCOutputI);   
        RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_DAC, awgDCOutputQ);
   }
   else
   {
        RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,I_CORR_DAC, awgDCOutputI);   
        RFDIAG.SetNighthawkAwgDCOutput(nhBrickEnum,Q_CORR_DAC, awgDCOutputQ);  
   }
    TIME.Wait(AwgDcOutputWait);
    //measure to see if set to correct voltage
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, I_DAC_DC_OUT, NUMAVG1);
    VoltsOutI = (2.0499*ADCfloat -2.148); 
    ADCfloat  = RFDIAG.GetNighthawkAwgAdc(nhBrickEnum, Q_DAC_DC_OUT, NUMAVG1);
    VoltsOutQ = (2.0499*ADCfloat -2.148); 
}


static TMResultM CheckAwgIQCables(FloatS SourceFreq, FloatS IFfreq, BoolS IleadsQ, FloatS BBfreq, FloatS awgFs, FloatS awgNumPoints, UnsignedS awgInterpolationRatio, BoolS awgZeroHold, FloatS digFs, UnsignedS digNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    double    d_value;  
    double    d_hilimit;
    double    d_lolimit;
    double    d_target;

    FloatM lowLimit, highLimit;
    FloatM lowLimLsbPow, highLimLsbPow, lowLimUsbPow, highLimUsbPow, lowLimLsbUsbSup, highLimLsbUsbSup, lowLimUsbCarSup, highLimUsbCarSup, lowLimLsbCarSup, highLimLsbCarSup ;
    if(IleadsQ){
        lowLimit  = IFfreq - (BBfreq) - 1e3;
        highLimit = IFfreq - (BBfreq) + 1e3;
        lowLimLsbPow  = -6.0;
        highLimLsbPow =  6.0;
        lowLimUsbPow  = -90.0;
        highLimUsbPow = -10.0;   
        lowLimLsbUsbSup  = 10.0;
        highLimLsbUsbSup = 90.0;
        lowLimUsbCarSup  = -10.0;
        highLimUsbCarSup = 30.0;
        lowLimLsbCarSup  = 15.0;
        highLimLsbCarSup = 90.0;
    }
    else
    {
        lowLimit  = IFfreq + (BBfreq) - 1e3;
        highLimit = IFfreq + (BBfreq) + 1e3;
        lowLimLsbPow  = -90.0;
        highLimLsbPow = -10.0;
        lowLimUsbPow  = -6.0;
        highLimUsbPow =  6.0;   
        lowLimLsbUsbSup  = -90.0;
        highLimLsbUsbSup = -10.0; 
        lowLimUsbCarSup  =   15.0;
        highLimUsbCarSup =  90.0;
        lowLimLsbCarSup  = -10.0;
        highLimLsbCarSup =  30.0;
    }

    FloatS MeasFreq  = SourceFreq-IFfreq;
    FloatS SrcLevel  = M_4DBM;
    FloatS MsrLevel  = P_5DBM;

    pDatalogger->DLogTestMessage(0," ");
    pDatalogger->DLogTestMessage(0,"Check AWG IQ cables RF=" + SourceFreq + " IF=" + IFfreq + " SB=" + BBfreq + " " + "IleadsQ=" +StringS(IleadsQ ? "TRUE" : "FALSE") + " InterpolationRatio="+awgInterpolationRatio +" zeroHold="+StringS(awgZeroHold ? "TRUE" : "FALSE") + " " + dlogNHBoxString);

    //create and load AWG waveform and modulate onto carrier
    setAwgSourceModRF(SourceFreq, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, IleadsQ, BBfreq, awgFs, awgNumPoints, awgInterpolationRatio, awgZeroHold);
    
    RFDIAG.SetNighthawkSynthMsr(nhBrickEnum, MsrLevel, MeasFreq);

    //Set Measure Path
    SetMeasureDsaAttenuation(16.0, 12.0); //IF dsa, RX dsa, these are in dB

    if(SourceFreq<1.6e9)
    {
       RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
       RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
       RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
       RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);  
    }
    else if(SourceFreq>=1.6e9 && SourceFreq<3.1e9)
    {
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);
    }
    else if(SourceFreq>=3.1e9)
    {
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);    
    }
    else
    {
        RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);
    }
    
    RFDIAG.ConnectNighthawkDigIF(1+PortNumIndex);
    RFDIAG.ConnectNighthawkDigIF(2+PortNumIndex);
    RFDIAG.ConnectNighthawkDigIF(3+PortNumIndex);
    RFDIAG.ConnectNighthawkDigIF(4+PortNumIndex);
 
    /* setup DIG variables */
    StringS  dlogString;
    UnsignedS DigChan;   
    FloatS   ResBW      = (digFs/numDecRatio)/digNumPoints;
    FloatS   CarrierBin = IFfreq/ResBW;
    FloatS   usbBin      = CarrierBin + ((BBfreq)/ResBW);
    FloatS   lsbBin      = CarrierBin - ((BBfreq)/ResBW);
    FloatS   carrierPow, lsbPow, usbPow, awgSnr, summedPFFTbins;
    FloatS1D MeasDigFreq;
    FloatS   MeasDigPow;
    FloatS1D MeasDigSpectrum(digNumPoints/2+1);
    FloatS1D MeasDigPFFT(digNumPoints/2+1);
    FloatS2D DigData(MaxDigChan, digNumPoints);
    FloatS1D FreqArray(digNumPoints);
    FloatS1D DigSimData(digNumPoints);
    double *dummydig;
    double *digptr;
    FloatS1D hack(DigData.GetSize());    
    DigData.GetPointers(digptr, dummydig);
 
    TIME.Wait(10e-3);
    CaptureDigitizerDiagPar(DigData, digFs, digNumPoints, numUtpAvgs, numDecRatio, 0, false);   

    int tempTestID = testID;
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
       testID = tempTestID;
        MeasDigPFFT     = MATH.PowerFFT(DigData[DigChan]);
        MeasDigSpectrum = MATH.Log(MeasDigPFFT+(1.0*10e-18))*10.0;    

        lsbPow          = CONV.VoltsTodBm(MATH.Sqrt(MATH.Sum(MeasDigPFFT.Slice(lsbBin-3, lsbBin+3))/2.0)+(1.0*10e-18), 50.0);
        carrierPow      = CONV.VoltsTodBm(MATH.Sqrt(MATH.Sum(MeasDigPFFT.Slice(CarrierBin-3, CarrierBin+3))/2.0)+(1.0*10e-18), 50.0);
        usbPow          = CONV.VoltsTodBm(MATH.Sqrt(MATH.Sum(MeasDigPFFT.Slice(usbBin-3, usbBin+3))/2.0)+(1.0*10e-18), 50.0);
        
        MeasureFrequencyResultsS MeasDigResults;   
        MeasDigResults = MATH.MeasureFrequency(DigData[DigChan],digFs/(double)numDecRatio,0);  
        MeasDigPow     = CONV.VoltsTodBm(MeasDigResults.InterpolatedCarrierMagnitudeRMS+(1.0*10e-18), 50.0);

        dlogString = "LB LSB Pow     " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " iRatio=" + CONV.UnsignedToString(awgInterpolationRatio) + " IleadsQ=" +StringS(IleadsQ ? "TRUE" : "FALSE") + " zHold=" + StringS(awgZeroHold ? "TRUE" : "FALSE") + " BBFreq=" + BBfreq + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(lsbPow, lowLimLsbPow , highLimLsbPow,  "dBm", dlogString, "NullBin", TestFailed, UTL_VOID);
        d_value = lsbPow;  
        d_hilimit =  highLimLsbPow[SITE_1];
        d_lolimit =   lowLimLsbPow[SITE_1];
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM,dlogString);


        dlogString = "LB Car Pow     " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " iRatio=" + CONV.UnsignedToString(awgInterpolationRatio) + " IleadsQ=" +StringS(IleadsQ ? "TRUE" : "FALSE") + " zHold=" + StringS(awgZeroHold ? "TRUE" : "FALSE") + " BBFreq=" + BBfreq  + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(carrierPow, -90.0 , -15.0,  "dBm", dlogString, "NullBin", TestFailed, UTL_VOID);
        d_value = carrierPow;  
        d_hilimit =  -15.0;
        d_lolimit =   -90.0;
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM,dlogString);




        //dlogString = "LB USB Pow     " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " iRatio=" + CONV.UnsignedToString(awgInterpolationRatio) + " IleadsQ=" +StringS(IleadsQ ? "TRUE" : "FALSE") + " zHold=" + StringS(awgZeroHold ? "TRUE" : "FALSE") + " BBFreq=" + BBfreq  + " " + dlogNHBoxString;
        //TestResult |= DLOG.Value(usbPow, lowLimUsbPow , highLimUsbPow,  "dBm", dlogString, "NullBin", TestFailed, UTL_VOID);
        //d_value = usbPow;  
        //d_hilimit =     highLimUsbPow[SITE_1]; 
        //d_lolimit =  lowLimUsbPow[SITE_1];
        //d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        //testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
        //pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM,dlogString);




        //dlogString = "LB LSB/USB Sup " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " iRatio=" + CONV.UnsignedToString(awgInterpolationRatio) + " IleadsQ=" +StringS(IleadsQ ? "TRUE" : "FALSE") + " zHold=" + StringS(awgZeroHold ? "TRUE" : "FALSE") + " BBFreq=" + BBfreq  + " " + dlogNHBoxString;
        //TestResult |= DLOG.Value(lsbPow - usbPow, lowLimLsbUsbSup , highLimLsbUsbSup,  "dBc", dlogString, "NullBin", TestFailed, UTL_VOID);
        //d_value = lsbPow - usbPow;  
        //d_hilimit =  highLimLsbUsbSup[SITE_1]; 
        //d_lolimit =  lowLimLsbUsbSup[SITE_1];
        //d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        //testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
        //pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBC,dlogString);




        //dlogString = "LB LSB/Car Sup " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " iRatio=" + CONV.UnsignedToString(awgInterpolationRatio) + " IleadsQ=" +StringS(IleadsQ ? "TRUE" : "FALSE") + " zHold=" + StringS(awgZeroHold ? "TRUE" : "FALSE") + " BBFreq=" + BBfreq  + " " + dlogNHBoxString;
        //TestResult |= DLOG.Value(lsbPow - carrierPow, lowLimLsbCarSup , highLimLsbCarSup,  "dBc", dlogString, "NullBin", TestFailed, UTL_VOID);
        //d_value =lsbPow - carrierPow;  
        //d_hilimit =  highLimLsbCarSup[SITE_1];
        //d_lolimit =   lowLimLsbCarSup[SITE_1];
        //d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        //testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
        ///pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBC,dlogString);


        //dlogString = "LB USB/Car Sup " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " iRatio=" + CONV.UnsignedToString(awgInterpolationRatio) + " IleadsQ=" +StringS(IleadsQ ? "TRUE" : "FALSE") + " zHold=" + StringS(awgZeroHold ? "TRUE" : "FALSE") + " BBFreq=" + BBfreq  + " " + dlogNHBoxString;
        //TestResult |= DLOG.Value(usbPow - carrierPow, lowLimUsbCarSup , highLimUsbCarSup,  "dBc", dlogString, "NullBin", TestFailed, UTL_VOID);
        //d_value =usbPow - carrierPow;  
        //d_hilimit =  highLimUsbCarSup[SITE_1];
        //d_lolimit =   lowLimUsbCarSup[SITE_1];
        //d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        //testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
        //pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBC,dlogString);





        dlogString = "LB SB Freq     " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " iRatio=" + CONV.UnsignedToString(awgInterpolationRatio) + " IleadsQ=" +StringS(IleadsQ ? "TRUE" : "FALSE") + " zHold=" + StringS(awgZeroHold ? "TRUE" : "FALSE") + " BBFreq=" + BBfreq  + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(MeasDigResults.InterpolatedFrequencyOfTheCarrier, lowLimit , highLimit,  "MHz", dlogString, "NullBin", TestFailed, UTL_VOID);
        d_value =MeasDigResults.InterpolatedFrequencyOfTheCarrier;  
        d_hilimit =  highLimit[SITE_1];
        d_lolimit =   lowLimit[SITE_1];
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_MEGA, DCV::DLOG_UNIT_HZ,dlogString);








        //summedPFFTbins = MATH.Sum(MeasDigPFFT) - MATH.Sum(MeasDigPFFT.Slice(lsbBin-3,lsbBin+3)) - MATH.Sum(MeasDigPFFT.Slice(CarrierBin-3,CarrierBin+3)) - MATH.Sum(MeasDigPFFT.Slice(usbBin-3,usbBin+3));
        //if(IleadsQ)
        //{
        //    awgSnr = CONV.VoltsTodBm((MATH.Sum(MeasDigPFFT.Slice(lsbBin-3,lsbBin+3))/(summedPFFTbins))/2+(1.0*10e-18), 50.0);    
        //}
        //else
        //{
        //    awgSnr = CONV.VoltsTodBm((MATH.Sum(MeasDigPFFT.Slice(usbBin-3,usbBin+3))/(summedPFFTbins))/2+(1.0*10e-18), 50.0);    
        //}
        //dlogString = "LB AWG MOD SNR " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " iRatio=" + CONV.UnsignedToString(awgInterpolationRatio) + " IleadsQ=" +StringS(IleadsQ ? "TRUE" : "FALSE") + " zHold=" + StringS(awgZeroHold ? "TRUE" : "FALSE") + " BBFreq=" + BBfreq  + " " + dlogNHBoxString;
        //TestResult |= DLOG.Value(awgSnr, 50 , 100,  "dB", dlogString, "NullBin", TestFailed, UTL_VOID);
        //d_value =awgSnr;  
        //d_hilimit =  100;
        //d_lolimit =   50;
        //d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        //testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
        //pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DB,dlogString);
    
    }

    RFDIAG.StopNighthawkAwg(nhBrickEnum);
    RFDIAG.StopNighthawkDig(nhBrickEnum);
    
    return TestResult;
}

static void setAwgSourceModRF(FloatS SourceFreq, RFNHSourceFilterS sourceFilterI, RFNHSourceFilterS sourceFilterQ, BoolS IleadsQ, FloatS BBfreq, FloatS Fs, UnsignedS numPoints, UnsignedS awgInterpolationRatio, BoolS awgZeroHold){

    RFDIAG.StopNighthawkAwg(nhBrickEnum);
    
    FloatS SrcLevel  = M_4DBM;
    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, SourceFreq);
 
    //set awg dc output to optimal level for source modulator
    FloatS VoltsOutI, VoltsOutQ;   
    SetAwgDcOutput(200e-3, 200e-3, VoltsOutI, VoltsOutQ, MainDAC); //set awg dc output to optimal level for source modulator
    
    //RFDIAG.SetNighthawkAwgPath(nhBrickEnum, OUTPUT_TO_BB);
    RFDIAG.SetNighthawkAwgPath(nhBrickEnum, OUTPUT_TO_SRC_MOD);
    RFDIAG.SetNighthawkAwgMode(nhBrickEnum, NORMAL); //works with CW
   
    CreateLoadStartAwgWaveform(IleadsQ, BBfreq, Fs, numPoints, awgInterpolationRatio, awgZeroHold, MainDAC);
       
    RFDIAG.SetNighthawkSrcFilter(nhBrickEnum, sourceFilterI);
    RFDIAG.SetNighthawkSrcFilter(nhBrickEnum, sourceFilterQ);  

    if(SourceFreq<4.4e9)
    {
        //RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_THRU_GAIN_LF); //<4.4GHz  
        RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_GAIN_GAIN_LF); //<4.4GHz  
        if(SourceFreq<1e9)
            SetSourceDsaAttenuation(16.0, 10.0, 24.0);       
        else
            SetSourceDsaAttenuation(16.0, 10.0, 10.0);
    }
    else
    { 
        //RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_THRU_GAIN_HF); //>4.4GHz
        RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_GAIN_GAIN_HF); //>4.4GHz
        SetSourceDsaAttenuation(16.0, 6.0, 6.0);
    }
 
    //RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_SOURCE, IF_ISOL, 1+PortNumIndex);
    //RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_SOURCE, IF_ISOL, 2+PortNumIndex);
    //RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_SOURCE, IF_ISOL, 3+PortNumIndex);
    //RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_SOURCE, IF_ISOL, 4+PortNumIndex);
}

static void CreateLoadStartAwgWaveform(BoolS IleadsQ, FloatS BBfreq, FloatS Fs, UnsignedS numPoints, UnsignedS awgInterpolationRatio, BoolS awgZeroHold, BoolS useMainDAC){

    /* M/N=Ft/Fs */
    UnsignedS M = (BBfreq/Fs)*numPoints*awgInterpolationRatio;
    //pDatalogger->DLogTestMessage(0," M = "+ CONV.UnsignedToString(M));

    //create Ramp, store in memory and play out
    unsigned    *readptrAwg,     *writeptrAwg,     *dummyAwg;
    double      *readptrAwgSine, *writeptrAwgSine, *dummyAwgSine;
    unsigned    AwgMemStartAddr  = 0;
    unsigned    NumMemPntsAwg    = numPoints; //1024*128;
    UnsignedS1D WriteAwgMemArray (NumMemPntsAwg*4, 0x0000);
    UnsignedS1D ReadAwgMemArray  (NumMemPntsAwg*4, 0xFFFF);
    FloatS1D    WriteAwgSineArray(NumMemPntsAwg*4, 0);
    FloatS1D    ReadAwgSineArray (NumMemPntsAwg*4, 0);
    FloatS      AwgMemTest;
    
    //NumMemPntsAwg = MATH.Pow(FloatS(2),FloatS(16));
    VP.GenerateRamp(0, FloatS(1), WriteAwgMemArray, 1, NumMemPntsAwg);

    int awgMemLocI, awgMemLocQ;
     if(useMainDAC){
        if(IleadsQ){
            awgMemLocI = 0;
            awgMemLocQ = 2;
        }
        else
        {
            awgMemLocI = 2;
            awgMemLocQ = 0;
        }
    }
    else
    {
         if(IleadsQ){
            awgMemLocI = 1;
            awgMemLocQ = 3;
        }
        else
        {
            awgMemLocI = 3;
            awgMemLocQ = 1;
        }  
    }



    //I Channel
    VP.Sin((FloatS1D(WriteAwgMemArray)/MATH.Pow(FloatS(2),FloatS(16)))*(float)M*MATH.Rad(FloatS(180)), 1, WriteAwgSineArray.Slice(awgMemLocI, NumMemPntsAwg*4-1), 4, NumMemPntsAwg);
  
    //Q Channel
    VP.Cos((FloatS1D(WriteAwgMemArray)/MATH.Pow(FloatS(2),FloatS(16)))*(float)M*MATH.Rad(FloatS(180)), 1, WriteAwgSineArray.Slice(awgMemLocQ, NumMemPntsAwg*4-1), 4, NumMemPntsAwg);
    
    unsigned bit = 1;
    bit<<=15;
    for(int i = 0;i<WriteAwgSineArray.GetSize();++i)
    {
        WriteAwgSineArray[i] = ((0.5*WriteAwgSineArray[i])+0.5)*65535;
        WriteAwgMemArray[i]  = UnsignedS((unsigned)ceil(WriteAwgSineArray[i]));
        WriteAwgMemArray[i] ^= bit;
        
       // printf("Data = %i    %u\n", i, WriteAwgMemArray64k[i]);
   
    }
    
    //WriteAwgMemArray64k = MATH.GenerateRamp(NumMemPntsAwg64k, 0, MATH.Pow(FloatS(2),FloatS(16))-FloatS(1));
    //WriteAwgSineArray64k.GetPointers(writeptrAwgSine, dummyAwgSine);
    WriteAwgMemArray.GetPointers(writeptrAwg, dummyAwg);
    ReadAwgMemArray.GetPointers (readptrAwg,  dummyAwg);

    RFDIAG.WriteNighthawkAwgMemory(nhBrickEnum, AwgMemStartAddr, writeptrAwg, WriteAwgMemArray.GetSize());    
//    RFDIAG.ReadNighthawkAwgMemory (nhBrickEnum, AwgMemStartAddr, readptrAwg,  ReadAwgMemArray.GetSize());
//    NH_PLOT.TimeArray("OrigData", "Data",  "FloatData", WriteAwgSineArray64k);
//    NH_PLOT.TimeArray("OrigData", "Write", "Written",   WriteAwgMemArray64k);
//    NH_PLOT.TimeArray("OrigData", "Read",  "Read",      ReadAwgMemArray64k); 

    RFDIAG.SetNighthawkAwgSampleRate(nhBrickEnum, Fs, awgInterpolationRatio, awgZeroHold);        
    RFDIAG.StartNighthawkAwg(nhBrickEnum, 0, (WriteAwgMemArray.GetSize())/4, 0xffff);
}

static void SetAwgNco(FloatS BBfreq, FloatS awgFs, UnsignedS awgInterpolationRatio, BoolS awgZeroHold, FloatS IawgMemValue, FloatS QawgMemValue){
    UnsignedS numPoints = 1024*128;
    
    RFDIAG.SetNighthawkAwgSampleRate(nhBrickEnum, awgFs, awgInterpolationRatio, awgZeroHold);       
    LoadAwgMemNco(numPoints, IawgMemValue, QawgMemValue);
    RFDIAG.SetNighthawkAwgMode(nhBrickEnum, UPCONVERSION);
    RFDIAG.SetNighthawkAwgUpconverter(nhBrickEnum, IQ_DAC, BBfreq, awgFs);  
    RFDIAG.StartNighthawkAwg(nhBrickEnum, 0, numPoints, 0xffff);
    //IQ_DAC,        //Only valid for Upconversion
    //IQ_CORR_DAC,   //Only valid for Upconversion
    //IQ_BOTH_DACS,  //Only valid for Upconversion 
}

static void LoadAwgMemNco(UnsignedS numPoints, FloatS IawgMemValue, FloatS QawgMemValue){
    unsigned    AwgMemStartAddr  = 0;
    UnsignedS1D WriteAwgMemArray (numPoints*4, 0x0000);
    UnsignedS1D ReadAwgMemArray  (numPoints*4, 0xFFFF);
    FloatS1D    WriteAwgSineArray(numPoints*4, 0);
    unsigned    *writeptrAwg,     *dummyAwg;
    
    for(int j = 0;j<WriteAwgSineArray.GetSize();j+=4)
    {
        WriteAwgSineArray[j]  = IawgMemValue; 
        WriteAwgSineArray[j+2]= QawgMemValue;          
    }
  
    unsigned bit = 1;
    bit<<=15;
    for(int i = 0;i<WriteAwgSineArray.GetSize();++i)
    {
        WriteAwgSineArray[i] = ((0.5*WriteAwgSineArray[i])+0.5)*65535;
        WriteAwgMemArray[i]  = UnsignedS((unsigned)ceil(WriteAwgSineArray[i]));
        WriteAwgMemArray[i] ^= bit;      
        // printf("Data = %i    %u\n", i, WriteAwgMemArray64k[i]);  
    } 
    
    WriteAwgMemArray.GetPointers(writeptrAwg, dummyAwg);
    RFDIAG.WriteNighthawkAwgMemory(nhBrickEnum, AwgMemStartAddr, writeptrAwg, WriteAwgMemArray.GetSize());    
}


static void SetRFsource(FloatS SourceFreq, RFNHSourceFilterS sourceFilterI, RFNHSourceFilterS sourceFilterQ, RFNHRecvFEPathS recvFePath){
    FloatS SrcLevel = M_4DBM;
    
    //set awg dc output to optimal level for source modulator
    FloatS VoltsOutI, VoltsOutQ;
    SetAwgDcOutput(200e-3, 200e-3, VoltsOutI, VoltsOutQ, MainDAC);
        
    //connect AWG to Source modulator
    RFDIAG.SetNighthawkAwgPath(nhBrickEnum, OUTPUT_TO_SRC_MOD);

    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, SourceFreq);
    
    RFDIAG.SetNighthawkSrcFilter(nhBrickEnum, sourceFilterI);
    RFDIAG.SetNighthawkSrcFilter(nhBrickEnum, sourceFilterQ);
    
    //Set Source Path
    //UnsignedS Src_SRC_1_DSA, Src_SRC_2_DSA;
    if(SourceFreq<4.4e9)
    {
        //RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_THRU_GAIN_LF); //<4.4GHz  
        RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_GAIN_GAIN_LF); //<4.4GHz  
        //RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_THRU_THRU); //<4.4GHz  
    }
    else
    { 
        //RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_THRU_GAIN_HF); //>4.4GHz
        RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_GAIN_GAIN_HF); //>4.4GHz
        //RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_THRU_THRU); //>4.4GHz
    }

    SetSourceDsaAttenuation(12.0, 6.0, 6.0); //dsa1, dsa2, dsa3, these are in dB
    //SetMeasureDsaAttenuation(20.0, 20.0); // IF dsa, RX dsa, these are in dB

    //RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, recvFePath, IF_ISOL, 1+PortNumIndex);
    //RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, recvFePath, IF_ISOL, 2+PortNumIndex);
    //RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, recvFePath, IF_ISOL, 3+PortNumIndex);
    //RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, recvFePath, IF_ISOL, 4+PortNumIndex);
}


static void ConnectRFsource(UnsignedS PortNum, RFNHRecvFEPathS recvFePath){
   RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, recvFePath, IF_ISOL, PortNum+PortNumIndex);
}


static StringS GetNHBoxString ( RFBrickS nhBrickEnum){
   if(nhBrickEnum==RF_BRICK_1)
        return "RF_BRICK_1";
    else if(nhBrickEnum==RF_BRICK_2)
        return "RF_BRICK_2";
    else
        return "No NH Box String Defined";
}

static StringS GetDigBBGainString(RFNHDigBBGainS digBBGain){   
    if(digBBGain==NH_BB_GAIN_1P55)
        return "NH_BB_GAIN_1P55";
    else if(digBBGain==NH_BB_GAIN_4)
        return "NH_BB_GAIN_4";
    else if(digBBGain==NH_BB_GAIN_16)
        return "NH_BB_GAIN_16";
    else
        return "No Dig BB Gain String Defined";
}

static StringS GetDigBBImpedanceString(RFNHDigBBImpedanceS digBBImpedance){   
   if(digBBImpedance==NH_BB_HIZ)
        return "NH_BB_HIZ";
    else if(digBBImpedance==NH_BB_LOZ)
        return "NH_BB_LOZ";
    else
        return "No Dig BB Impedance String Defined";
}

static StringS GetDigBBOffsetString (RFNHDigBBOffsetS digBBOffset){
   if(digBBOffset==NH_BB_GND)
        return "NH_BB_GND";
    else if(digBBOffset==NH_BB_DUT)
        return "NH_BB_DUT";
    else
        return "No Dig BB Offset String Defined";
}

static TMResultM CheckDigBBOffsetGain(UnsignedS1D &digOffset, FloatS1D &digForwardGain, RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, RFNHDigBBOffsetS digBBOffset, FloatS Fs, UnsignedS numPoints, UnsignedS numUtpAvgs, UnsignedS numDecRatio, BoolS printOffsetResults)
{
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    double    d_value;  
    double    d_hilimit;
    double    d_lolimit;
    double    d_target;

    digOffset.Resize(MaxDigChan);
    digForwardGain.Resize(MaxDigChan);
    
    StringS dlogBBOffsetTermString;
    StringS dlogString;
    StringS dlogDigBBImpedanceString, dlogDigBBGainString, dlogDigBBOffsetString;
    UnsignedS DigChan;
    FloatS llim, hlim;
    int tempTestID;


    FloatS2D DigData(MaxDigChan, numPoints);
    FloatS   DigDataLowBB, DigDataHighBB; 
    FloatS1D LowPointBB(MaxDigChan), HighPointBB(MaxDigChan);
    FloatS1D DigSlopeAllBB(MaxDigChan);
    FloatS   DigSlopeBB;
    FloatS1D DigOffsetBB(MaxDigChan);
    FloatS   DACv;
    FloatS   BBGain, BBOffset; 
    FloatS1D BBOffset1(MaxDigChan), BBOffset2(MaxDigChan), BBv1(MaxDigChan), BBv2(MaxDigChan);
    FloatS1D BBGainDCNull(MaxDigChan), BBOffsetDCNull(MaxDigChan);
    UnsignedS calDac = 1024; //0.125V

    //make sure no IF input
    RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_ISOL);  
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 1+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 2+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 3+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 4+PortNumIndex);
    TIME.Wait(10e-3);
  
    /*check BB offset cal path */
    if(printOffsetResults)
    {
       pDatalogger->DLogTestMessage(0,"  ");  
       pDatalogger->DLogTestMessage(0,"Check Digitizer BB Gain and Offset " + nhBrickEnum);
    }
    
    dlogDigBBGainString      = GetDigBBGainString(digBBGain);
    dlogDigBBImpedanceString = GetDigBBImpedanceString(digBBImpedance);
    dlogDigBBOffsetString    = GetDigBBOffsetString(digBBOffset);
    dlogBBOffsetTermString   = dlogDigBBOffsetString + " " + dlogDigBBImpedanceString + " " + dlogDigBBGainString;  //" BB Offset Term LoZ";   


        if(digBBGain==0)       
            calDac=1024; //4096; //0.5v
        else if(digBBGain==1)
            calDac/=4;   //1024; //0.125v
        else
            calDac/=16;  //256;  //0.03125v
 
        RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 1, 32767+calDac); //16bit DAC
        RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 2, 32767+calDac); //0=-4V,32767=0V,65535=4V
        RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 3, 32767+calDac); 
        RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 4, 32767+calDac); 


        RFDIAG.ConnectNighthawkDigCalBBOffset(digBBGain , digBBImpedance, 1+DigNumIndex, digBBOffset);
        RFDIAG.ConnectNighthawkDigCalBBOffset(digBBGain , digBBImpedance, 2+DigNumIndex, digBBOffset);
        RFDIAG.ConnectNighthawkDigCalBBOffset(digBBGain , digBBImpedance, 3+DigNumIndex, digBBOffset);
        RFDIAG.ConnectNighthawkDigCalBBOffset(digBBGain , digBBImpedance, 4+DigNumIndex, digBBOffset);    
        
        CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false); 
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {
                DACv = (MATH.Average(DigData[DigChan])); 
                BBOffset1[DigChan] = DACv;
                if(printOffsetResults)
                {
                   dlogString = "BB DC Null raw +V " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex)  + " " + dlogNHBoxString;
                   TestResult |= DLOG.Value(DACv, 0.01 , 0.25,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);            
                   d_value =DACv;  
                   d_hilimit =  0.25;
                   d_lolimit =   0.01;
                   d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
                   testPin = testPinArray[(unsigned)DigChan + DigNumIndex];
                   pDlogTestResult |= pDatalogger->DLog( testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString); 
                }
        }
        ++testID;

        RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 1, 32767-calDac); //16bit DAC
        RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 2, 32767-calDac); //0=-4V,32767=0V,65535=4V
        RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 3, 32767-calDac); 
        RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 4, 32767-calDac); 

        CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false); 
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {
                DACv = (MATH.Average(DigData[DigChan])); 
                BBOffset2[DigChan] = DACv;
              if(printOffsetResults)
                {
                   dlogString = "BB DC Null raw -V " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex)  + " " + dlogNHBoxString;
                   TestResult |= DLOG.Value(DACv, -0.25 , -0.01,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);                                   
                   d_value =DACv;  
                   d_hilimit =  -0.01;
                   d_lolimit =   -0.25;
                   d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
                   testPin = testPinArray[(unsigned)DigChan + DigNumIndex];
                   pDlogTestResult |= pDatalogger->DLog( testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);
                }
        }
         ++testID;

        //set BB path 0V
        RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 1, 32767); //16bit DAC
        RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 2, 32767); //0=-4V,32767=0V,65535=4V
        RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 3, 32767); 
        RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 4, 32767); 

        CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false); 
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {
                DACv = (MATH.Average(DigData[DigChan])); 
                if(printOffsetResults)
                {
                   dlogString = "BB DC Null raw 0V " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex)  + " " + dlogNHBoxString;
                   TestResult |= DLOG.Value(DACv, -0.1 , 0.1,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);                
                   d_value =DACv;  
                   d_hilimit =  0.1;
                   d_lolimit =   -0.1 ;
                   d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
                   testPin = testPinArray[(unsigned)DigChan + DigNumIndex];
                   pDlogTestResult |= pDatalogger->DLog( testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);
                }
       }
        ++testID;
        //Calculate BB Gain & offset
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {    
            BBGain = (BBOffset1[DigChan]-BBOffset2[DigChan])/((calDac-(-calDac))/8192.0);  
            if(digBBGain==0){
                llim = 0.25;
                hlim = 1.5;  
            }
            else if(digBBGain==1){
                 llim = 3.0;
                 hlim = 5.0;                  
            }
            else if(digBBGain==2){
               llim = 15.0;
                hlim = 20.0;                 
            }
               
            BBGainDCNull[DigChan] = BBGain;
           if(printOffsetResults)
            {
               dlogString = "BB DC Null Gain " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex)  + " " + dlogNHBoxString;
               TestResult |= DLOG.Value(BBGain, llim , hlim,  UTL_VOID, dlogString, "NullBin", TestFailed, UTL_VOID);                       
               d_value =BBGain;  
               d_hilimit =  hlim;
               d_lolimit =  llim;
               d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
               testPin = testPinArray[(unsigned)DigChan + DigNumIndex];
               pDlogTestResult |= pDatalogger->DLog( testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);
           }
        }
        ++testID;
    
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {    
            BBOffset = (BBGainDCNull[DigChan]*(calDac/8192.0) - BBOffset1[DigChan])/BBGainDCNull[DigChan];
                 
            BBOffsetDCNull[DigChan] = BBOffset;
            if((BBOffsetDCNull[DigChan]>1) || (BBOffsetDCNull[DigChan]<-1)){
                BBOffsetDCNull[DigChan] = 0;
                std::cout<<"BB Digitizer offset too big...."<<std::endl;
            }           
            if(printOffsetResults)
            {
               dlogString = "BB DC Null Offset " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex)  + " " + dlogNHBoxString;
               TestResult |= DLOG.Value(BBOffset, -0.1 , 0.1,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);                       
               
               d_value =BBOffset;  
               d_hilimit =   0.1;
               d_lolimit =  -0.1;
               d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
               testPin = testPinArray[(unsigned)DigChan + DigNumIndex];
               pDlogTestResult |= pDatalogger->DLog( testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString); 
            }
        }
         ++testID;

        //set BB DC path 0V calibrated
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {    
            digOffset[DigChan] = (MATH.Round(BBOffsetDCNull[DigChan]/8.192*65535+(calDac/8192)));
            //RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, DigChan+1, 32767+(MATH.Round(BBOffsetDCNull[DigChan]/8.192*65535+(calDac/8192)))); //16bit DAC, 0=-4V,32767=0V,65535=4V
            RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, DigChan+1, 32767+digOffset[DigChan]); //16bit DAC, 0=-4V,32767=0V,65535=4V
        }

        CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false); 
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {
                DACv = (MATH.Average(DigData[DigChan])); 
                if(printOffsetResults)
                {
                   dlogString = "BB DC Null Offset Calibrated 0v " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex)  + " " + dlogNHBoxString;
                   TestResult |= DLOG.Value(DACv, -0.01 , 0.01,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);                
                   d_value =DACv;  
                   d_hilimit = 0.01;
                   d_lolimit = -0.01;
                   d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
                   testPin = testPinArray[(unsigned)DigChan + DigNumIndex];
                   pDlogTestResult |= pDatalogger->DLog( testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);
                }
        }
        ++testID;

        //check forward gain 
        tempTestID = testID;
        for(IntS bbDac=0; bbDac<2; ++bbDac)
        {
            testID = tempTestID;
            if(bbDac==0)
            {
                RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 1, 32767+(MATH.Round(BBOffsetDCNull[0]/8.192*65535+(calDac/8192)))); //16bit DAC, 0=-4V,32767=0V,65535=4V
                RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 2, 32767+(MATH.Round(BBOffsetDCNull[1]/8.192*65535+(calDac/8192))));
                RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 3, 32767+calDac);  
                RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 4, 32767+(MATH.Round(BBOffsetDCNull[3]/8.192*65535+(calDac/8192)))); 
            }
            else if(bbDac==1)
            {
                RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 1, 32767+(MATH.Round(BBOffsetDCNull[0]/8.192*65535+(calDac/8192))));
                RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 2, 32767+calDac); 
                RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 3, 32767+(MATH.Round(BBOffsetDCNull[2]/8.192*65535+(calDac/8192)))); 
                RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 4, 32767+(MATH.Round(BBOffsetDCNull[3]/8.192*65535+(calDac/8192)))); 
            }

            
            RFDIAG.ConnectNighthawkDigCalBBGainImpedance(digBBGain , digBBImpedance, 1+DigNumIndex, digBBOffset);
            RFDIAG.ConnectNighthawkDigCalBBGainImpedance(digBBGain , digBBImpedance, 2+DigNumIndex, digBBOffset);
            RFDIAG.ConnectNighthawkDigCalBBGainImpedance(digBBGain , digBBImpedance, 3+DigNumIndex, digBBOffset);
            RFDIAG.ConnectNighthawkDigCalBBGainImpedance(digBBGain , digBBImpedance, 4+DigNumIndex, digBBOffset);      
//            RFDIAG.ConnectNighthawkDigCalBBGainImpedance(digBBGain , digBBImpedance, 1+DigNumIndex);
//            RFDIAG.ConnectNighthawkDigCalBBGainImpedance(digBBGain , digBBImpedance, 2+DigNumIndex);
//            RFDIAG.ConnectNighthawkDigCalBBGainImpedance(digBBGain , digBBImpedance, 3+DigNumIndex);
//            RFDIAG.ConnectNighthawkDigCalBBGainImpedance(digBBGain , digBBImpedance, 4+DigNumIndex);               
//            RFDIAG.DumpNighthawkDigConnections(nhBrickEnum);     

            CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);         
            if(bbDac==0)
            {
                 for(DigChan=0; DigChan<(UnsignedS)2; ++DigChan)
                 {
                    DACv = (MATH.Average(DigData[DigChan])); 
                    BBv1[DigChan] = DACv; 
                    if(printOffsetResults)
                    {
                        dlogString = "BB DAC +V " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex)  + " " + dlogNHBoxString;
                        TestResult |= DLOG.Value(DACv, 0.05 , 0.25,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);            
                         d_value =DACv;  
                         d_hilimit = 0.25;
                         d_lolimit = 0.05;
                         d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
                         testPin = testPinArray[(unsigned)DigChan + DigNumIndex];
                         pDlogTestResult |= pDatalogger->DLog( testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);
                    }
                }
                ++testID;
            }
            else
            {
                CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);       
                for(DigChan=2; DigChan<MaxDigChan; ++DigChan)
                {
                    DACv = (MATH.Average(DigData[DigChan])); 
                    BBv1[DigChan] = DACv;
                     if(printOffsetResults)
                    {
                        dlogString = "BB DAC +V " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex)  + " " + dlogNHBoxString;
                        TestResult |= DLOG.Value(DACv, 0.05 , 0.25,  "V", dlogString, "NullBin", TestFailed, UTL_VOID); 
                        d_value =DACv;  
                         d_hilimit = 0.25;
                         d_lolimit = 0.05;
                         d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
                         testPin = testPinArray[(unsigned)DigChan + DigNumIndex];
                         pDlogTestResult |= pDatalogger->DLog( testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);
                    }
                }
                ++testID;
            }
            if(bbDac==0)
            {
                RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 1, 32767+(MATH.Round(BBOffsetDCNull[0]/8.192*65535+(calDac/8192)))); //16bit DAC, 0=-4V,32767=0V,65535=4V
                RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 2, 32767+(MATH.Round(BBOffsetDCNull[1]/8.192*65535+(calDac/8192))));
                RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 3, 32767-calDac);  
                RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 4, 32767+(MATH.Round(BBOffsetDCNull[3]/8.192*65535+(calDac/8192)))); 
            }
            else if(bbDac==1)
            {
                RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 1, 32767+(MATH.Round(BBOffsetDCNull[0]/8.192*65535+(calDac/8192))));
                RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 2, 32767-calDac); 
                RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 3, 32767+(MATH.Round(BBOffsetDCNull[2]/8.192*65535+(calDac/8192)))); 
                RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 4, 32767+(MATH.Round(BBOffsetDCNull[3]/8.192*65535+(calDac/8192)))); 
            }

            CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);   
            if(bbDac==0)
            {
                for(DigChan=0; DigChan<(UnsignedS)2; ++DigChan)
                {
                    DACv = (MATH.Average(DigData[DigChan])); 
                    BBv2[DigChan] = DACv; 
                    if(printOffsetResults)
                    {
                       dlogString = "BB DAC -V " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex)  + " " + dlogNHBoxString;
                       TestResult |= DLOG.Value(DACv, -0.25 , -0.05,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);  

                       d_value =DACv;  
                       d_hilimit = -0.05;
                       d_lolimit =  -0.25;
                       d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
                       testPin = testPinArray[(unsigned)DigChan + DigNumIndex];
                       pDlogTestResult |= pDatalogger->DLog( testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);
                   }
                }
                ++testID;
            }
            else
            {
                CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);     
                for(DigChan=2; DigChan<MaxDigChan; ++DigChan)
                {
                    DACv = (MATH.Average(DigData[DigChan])); 
                    BBv2[DigChan] = DACv; 
                   if(printOffsetResults)
                   {
                      dlogString = "BB DAC -V " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex)  + " " + dlogNHBoxString;
                      TestResult |= DLOG.Value(DACv, -0.25 , -0.05,  "V", dlogString, "NullBin", TestFailed, UTL_VOID); 
                      d_value =DACv;  
                      d_hilimit = -0.05;
                      d_lolimit =  -0.25;
                      d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
                      testPin = testPinArray[(unsigned)DigChan + DigNumIndex];
                      pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

                   }
                }
                ++testID;
            }
        }
               
        //Calculate BB Gain
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {    
            BBGain = (BBv1[DigChan]-BBv2[DigChan])/((calDac-(-calDac))/8192.0); 
            digForwardGain[DigChan] = BBGain;
            if(digBBGain==0)
            {
                llim = 1.2;
                hlim = 1.7;
            }
            else if(digBBGain==1)
            {
                llim = 2.75;
                hlim = 4.75;
            }
            else if(digBBGain==2)
            {
                llim = 11.0;
                hlim = 17.0;
            }
            if(printOffsetResults)
            {
               dlogString = "BB Gain " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex)  + " " + dlogNHBoxString;
               TestResult |= DLOG.Value(BBGain, llim , hlim,  UTL_VOID, dlogString, "NullBin", TestFailed, UTL_VOID);                       
               d_value =BBGain;  
               d_hilimit = hlim;
               d_lolimit = llim;
               d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
               testPin = testPinArray[(unsigned)DigChan + DigNumIndex];
               pDlogTestResult |= pDatalogger->DLog( testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);
            }
        }
        ++testID;

    //set cal dac to null offset values 
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {    
        RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, DigChan+1, 32767+digOffset[DigChan]); //16bit DAC, 0=-4V,32767=0V,65535=4V
    }  
    return TestResult;
}
 

static TMResultM CheckDigBBRelativeAccuracy(UnsignedS1D &digOffset, FloatS1D &digForwardGain, RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, RFNHDigBBOffsetS digBBOffset, FloatS Fs, UnsignedS numPoints, UnsignedS numUtpAvgs, UnsignedS numDecRatio, BoolS printOffsetResults)
{

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    double    d_value;  
    double    d_hilimit;
    double    d_lolimit;
    double    d_target;

    digOffset.Resize(MaxDigChan);
    digForwardGain.Resize(MaxDigChan);
    
    StringS dlogBBOffsetTermString;
    StringS dlogString;
    StringS dlogDigBBImpedanceString, dlogDigBBGainString, dlogDigBBOffsetString;
    UnsignedS DigChan;
    FloatS llim, hlim;
    int tempTestID;

    

    testPin = testPinArray[1 + (nhBrickEnum -1) *4];


    FloatS2D DigData(MaxDigChan, numPoints);
    FloatS   DigDataLowBB, DigDataHighBB; 
    FloatS1D LowPointBB(MaxDigChan), HighPointBB(MaxDigChan);
    FloatS1D DigSlopeAllBB(MaxDigChan);
    FloatS   DigSlopeBB;
    FloatS1D DigOffsetBB(MaxDigChan);
    FloatS   DACv;
    FloatS   BBGain, BBOffset; 
    FloatS1D BBOffset1(MaxDigChan), BBOffset2(MaxDigChan), BBv1(MaxDigChan), BBv2(MaxDigChan);




    FloatS1D BBGainDCNull(MaxDigChan), BBOffsetDCNull(MaxDigChan);
    UnsignedS calDac = 1024; //0.125V
     
    //make sure no IF input
    RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_ISOL);  
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 1+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 2+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 3+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(RECV_ISOL, DISC_NO_FILTER, FE_ISOL, IF_ISOL, 4+PortNumIndex);
    TIME.Wait(10e-3);
  
    /*check BB offset cal path */
    if(printOffsetResults)
    {
       pDatalogger->DLogTestMessage(0,"  ");  
       pDatalogger->DLogTestMessage(0,"Check Digitizer BB Relative Accuracy " + nhBrickEnum);
    }
    
    dlogDigBBGainString      = GetDigBBGainString(digBBGain);
    dlogDigBBImpedanceString = GetDigBBImpedanceString(digBBImpedance);
    dlogDigBBOffsetString    = GetDigBBOffsetString(digBBOffset);
    dlogBBOffsetTermString   = dlogDigBBOffsetString + " " + dlogDigBBImpedanceString + " " + dlogDigBBGainString;  //" BB Offset Term LoZ";   

    FloatS nh_dig_range;
    UnsignedS gainEnum;



        if(digBBGain==NH_BB_GAIN_1P55)
        {
            calDac= 3000;
            nh_dig_range = 0.5;
            gainEnum = 0;
            //cout<<"NH_BB_GAIN_1P55"<<endl;
        }
         
        else if(digBBGain==NH_BB_GAIN_4)
        {
           calDac = 1024;
           nh_dig_range = 0.125;
           gainEnum = 1;
           //cout<<"NH_BB_GAIN_4"<<endl;
        }
        else
        {
           calDac = 200;
           nh_dig_range = 0.03125;
           gainEnum = 2;
           //cout<<"NH_BB_GAIN_16"<<endl;
        }


    StringS  impedString;
    FloatS dutImped;
    FloatS dutImpEnum;
    if (digBBImpedance == NH_BB_LOZ)
    {
       impedString = "NH_BB_LOZ";
       dutImped = 50;
       dutImpEnum =0;
    }
    else
    {
       impedString = "NH_BB_HIZ";
       dutImped = 200;
       dutImpEnum = 1;
    }


        //+Full Scale
        RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 1, 32767+calDac); //16bit DAC
        RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 2, 32767+calDac); //0=-4V,32767=0V,65535=4V
        RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 3, 32767+calDac); 
        RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 4, 32767+calDac); 

        RFDIAG.ConnectNighthawkDigCalBBOffset(digBBGain , digBBImpedance, 1+DigNumIndex, digBBOffset);
        RFDIAG.ConnectNighthawkDigCalBBOffset(digBBGain , digBBImpedance, 2+DigNumIndex, digBBOffset);
        RFDIAG.ConnectNighthawkDigCalBBOffset(digBBGain , digBBImpedance, 3+DigNumIndex, digBBOffset);
        RFDIAG.ConnectNighthawkDigCalBBOffset(digBBGain , digBBImpedance, 4+DigNumIndex, digBBOffset);    
        

        FloatM2D DigDataM,digSimData2D;
        DSP.DefineWaveform("CheckDig", digNHPins);
        DSP.SetSampleRate("CheckDig", Fs);
        DSP.SetPoints("CheckDig", numPoints);
        DSP.SetRange("CheckDig", nh_dig_range);
        DSP.Select("CheckDig", digNHPins); 
        DSP.Prepare();
        TIME.Wait(1e-3);
        DSP.Start(digNHPins);
        TIME.Wait(1e-3);
        DSP.ReadWaveform("CheckDig", digNHPins, DigDataM, digSimData2D);
        DigData= DigDataM[SITE_1];


        FloatS1D  BBPosSpan(MaxDigChan), BBNegSpan(MaxDigChan);
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {
           BBPosSpan[DigChan] = MATH.Average(DigData[DigChan]); 
        }
         
        //-Full Scale
        RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 1, 32767 - calDac ); //16bit DAC
        RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 2, 32767 - calDac); //0=-4V,32767=0V,65535=4V
        RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 3, 32767 - calDac); 
        RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 4, 32767 - calDac); 


        DSP.Start(digNHPins);
        TIME.Wait(1e-3);
        DSP.ReadWaveform("CheckDig", digNHPins, DigDataM, digSimData2D);
        DigData= DigDataM[SITE_1];


FloatS bbGainCalfactor;


        FloatS max,min;
        FloatS1D span(MaxDigChan);
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {
           bbGainCalfactor = RFDIAG.GetNighthawkBBGainCalFactor(1, DigChan, dutImpEnum, gainEnum);
           //cout<<"Chan: "<< DigChan +1  <<"\tImped: " << impedString <<  "\tGain range: " << nh_dig_range  <<"\tBB Gain Calfactor: " <<  bbGainCalfactor <<endl; 
           BBNegSpan[DigChan] = MATH.Average(DigData[DigChan]); 
           span[DigChan] = BBPosSpan[DigChan] - BBNegSpan[DigChan];
           //cout <<"Chan: " << DigChan   <<"\tBBPosSpan: " << BBPosSpan[DigChan] <<"\tBBNegSpan: " << BBNegSpan[DigChan] <<endl; 
           //cout <<"Before Cal Factor. Chan: " << DigChan   <<"\tSpan: " << 20 * MATH.Log (span[DigChan]) <<endl; 
           span[DigChan] /= bbGainCalfactor;
           //cout <<"After Cal Factor. Chan: " << DigChan   <<"\tSpan: " <<  20 * MATH.Log (span[DigChan])  <<endl; 
        }

        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {
           max = MATH.Max(span);
           min = MATH.Min(span);
        }

       double levelError = 20 * MATH.Log (max) - 20 * MATH.Log (min);

       if(printOffsetResults)
       {
          dlogString = "BB DC Max Relative Gain Error " + dlogBBOffsetTermString + " Dig " + CONV.UnsignedToString((unsigned)DigNumIndex)  + " " + dlogNHBoxString;
          d_hilimit = 1.0;
          d_lolimit = -1.0;
          d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;


          if (nhBrickEnum ==  RF_BRICK_1)
             testPin = testPinArray[0];
          else
             testPin = testPinArray[4];
          pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, levelError, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DB,dlogString); 
       }

        //Cleanup. set cal dac to null offset values 
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {    
           RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, DigChan+1, 32767+digOffset[DigChan]); //16bit DAC, 0=-4V,32767=0V,65535=4V
        }  


/*
 
 
SPR 165079 
This test will falsely fail about 20% of the time. 
It will fail 100% of the time if there is a phase shift between digitizers. 
A phase check has been implemented for external loopback. 
If an internal phasde check is required then this test can be renabled understanding the limitations explained above. 
 
 
 
// ****************************************************
// ****************   Check Phase *********************
// ****************************************************
        int points = 1024;
        int failCount =0;
        for (int n =0; n<100; n= n+1)
        {


           //RESET P9 Sequence Broadcast AD9255
       //    RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 0, 0x0D, 0x16);
           //Enable the P9 Sequence Broadcast AD9255
        //   RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 0, 0x0D, 0x6);

           DSP.DefineWaveform("digCapture", digNHPins); //"ALL_DIGNH"    
           DSP.SetPoints("digCapture", points);
           DSP.SetSampleRate("digCapture", Fs);
           DSP.Select("digCapture", digNHPins);
           DSP.Prepare();
           TIME.Wait(1e-3);


           //RESET P9 Sequence Broadcast AD9255
           RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 0, 0x0D, 0x16);
           //Enable the P9 Sequence Broadcast AD9255
           RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 0, 0x0D, 0x6);

           DSP.Start(digNHPins);
           TIME.Wait(1e-3);

           DSP.Start(digNHPins);
           TIME.Wait(1e-3);



           FloatM2D DigDataMx;

           if (DSP.ReadOverrangeFlag(digNHPins).AnyEqual(true)) 
           {
              std::cout << "WARNING: DIG over range" << std::endl;
           }


           DSP.ReadWaveform("digCapture", digNHPins, DigDataMx, digSimData2D);


           FloatS2D DigDataX;
           DigDataX = DigDataMx[SITE_1];
           FloatS DigDataHighLimit;
           FloatS DigDataLowLimit;


           DigDataHighLimit = DigDataX[0][0] + 1e-6;
           DigDataLowLimit  = DigDataX[0][0] - 1e-6;
           //cout<< n << " ," <<  DigDataX[0][0] << " ," << DigDataX[1][0] << " ," << DigDataX[2][0] << " ," << DigDataX[3][0] << endl;
           //cout<<"Val High Limit: " << DigDataHighLimit  <<"\tVal Low Limit: " << DigDataLowLimit  <<endl;     

           if ((DigDataX[0][0] > DigDataHighLimit) || (DigDataX[0][0] < DigDataLowLimit) || 
               (DigDataX[1][0] > DigDataHighLimit) || (DigDataX[1][0] < DigDataLowLimit) ||
               (DigDataX[2][0] > DigDataHighLimit) || (DigDataX[2][0] < DigDataLowLimit) ||
               (DigDataX[3][0] > DigDataHighLimit) || (DigDataX[3][0] < DigDataLowLimit))
               {
                 failCount = failCount +1;
               }
           //Turn AD9255 Test pattern off 
           RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 0, 0x0D, 0x0);
     }//For

     cout<< "**********   Fail Count = "<< dec << failCount  <<endl;
     unsigned slot;
     slot = RFDIAG.GetBrickSlot( nhBrickEnum );
     if (failCount > 90) 
     {
        pDatalogger->DLogFailMessage(216, 0, ++testID, "Dig Channels not in sync", "");
        TestResult |= TM_FAIL;
     }
     else
     {
        pDatalogger->DLogPassMessage(216, 0, ++testID,  "Dig Channels in sync", "");
        TestResult|= TM_PASS;
     }

*/


    return TestResult;
}


















static  TMResultM CheckDigIF(FloatS Fs, FloatS numPoints, UnsignedS numUtpAvgs, UnsignedS numDecRatio){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    double    d_value;  
    double    d_hilimit;
    double    d_lolimit;
    double    d_target;

    StringS dlogString;   
    UnsignedS DigChan;
    FloatS2D DigData(MaxDigChan, numPoints);
    FloatS   DigDataLow,DigDataHigh; 
    FloatS1D LowPoint(MaxDigChan), HighPoint(MaxDigChan);
    FloatS1D DigSlopeAll(MaxDigChan);
    FloatS1D DigOffset(MaxDigChan);
    FloatS   DACv;
    IntS     DigSlope;
    
    pDatalogger->DLogTestMessage(0,"  ");  
    pDatalogger->DLogTestMessage(0,"Check Digitizer Calibration DAC IF " + nhBrickEnum);

    /*NH Digitzer*/
    //static void SetNighthawkDigCalDac(const RFBrickS& Brick, const RFNHDigDeviceS& device, const UnsignedS& chan, const UnsignedS& value);
    //  DIG_2704_DAC,
    //  DIG_9912_DDS,
    //  DIG_9255_ADC
    RFDIAG.ConnectNighthawkDigCalBBOffset(NH_BB_GAIN_1P55 , NH_BB_HIZ, 1+DigNumIndex);
    RFDIAG.ConnectNighthawkDigCalBBOffset(NH_BB_GAIN_1P55 , NH_BB_HIZ, 2+DigNumIndex);
    RFDIAG.ConnectNighthawkDigCalBBOffset(NH_BB_GAIN_1P55 , NH_BB_HIZ, 3+DigNumIndex);
    RFDIAG.ConnectNighthawkDigCalBBOffset(NH_BB_GAIN_1P55 , NH_BB_HIZ, 4+DigNumIndex);

    RFDIAG.ConnectNighthawkDigCalIF(1+DigNumIndex);
    RFDIAG.ConnectNighthawkDigCalIF(2+DigNumIndex);
    RFDIAG.ConnectNighthawkDigCalIF(3+DigNumIndex);
    RFDIAG.ConnectNighthawkDigCalIF(4+DigNumIndex);
 
    RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 1, 32767+8192); //16bit DAC
    RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 2, 32767+8192); //0=-4V,32767=0V,65535=4V
    RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 3, 32767+8192); 
    RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 4, 32767+8192); 

   CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);   
   for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
   {
        DigDataLow = MATH.Average(DigData[DigChan]);
        LowPoint[DigChan] = DigDataLow; 
        dlogString = "DIG CAL DAC raw +1v IF " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex)  + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(DigDataLow, -0.3 , 0.3,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);

        d_value =DigDataLow;  
        d_hilimit = 0.5;
        d_lolimit =  -0.5;
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[(unsigned)DigChan + DigNumIndex];
        pDlogTestResult |= pDatalogger->DLog( testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);
  }   
   ++testID;

    RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 1, 32767-8192); //16bit DAC
    RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 2, 32767-8192); //0=-4V,32767=0V,65535=4V
    RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 3, 32767-8192); 
    RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 4, 32767-8192); 

    CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);   
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
        DigDataHigh = MATH.Average(DigData[DigChan]);
        HighPoint[DigChan] = DigDataHigh; 
        dlogString = "DIG CAL DAC raw -1v IF " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex) + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(DigDataHigh, -0.3 , 0.3,  "V" , dlogString, "NullBin", TestFailed, UTL_VOID);
        d_value =DigDataHigh;  
        d_hilimit = 0.5;
        d_lolimit =  -0.5;
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[(unsigned)DigChan + DigNumIndex];
        pDlogTestResult |= pDatalogger->DLog( testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    }
    ++testID;

    //calculate slope
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan){   
        DigSlopeAll[DigChan] = ((32767+8192)-(32767-8192))/(HighPoint[DigChan]-LowPoint[DigChan]);
        DigSlope = int(DigSlopeAll[DigChan]);
        //dlogString = "DIG CAL DAC IF Slope " + CONV.UnsignedToString((unsigned)DigChan+1);
        //TestResult |= DLOG.Value(DigSlope, 90000 , 100000,  UTL_VOID , dlogString, "NullBin", TestFailed, UTL_VOID);
    }
   
    RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 1, 32767); //16bit DAC
    RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 2, 32767); //0=-4V,32767=0V,65535=4V
    RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 3, 32767); 
    RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 4, 32767); 

    CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);   
                
    //pDatalogger->DLogTestMessage(0,"  ");  
    //pDatalogger->DLogTestMessage(0,"Calculating Digitizer offset in codes to get 0V... " + nhBrickEnum);
    //calculate digitizer offset for 0V
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
        //DACv = (MATH.Average(DigData[DigChan]))*8192; 
        DACv = (MATH.Average(DigData[DigChan])); 
        dlogString = "DIG CAL DAC 0v IF " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex) + " " + dlogNHBoxString;
        //TestResult |= DLOG.Value(DACv, -500 , 500,  UTL_VOID, dlogString, "NullBin", TestFailed, UTL_VOID);
        TestResult |= DLOG.Value(DACv, -0.200 , 0.200,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);
        d_value =DACv;  
        d_hilimit = 0.300;
        d_lolimit =  -0.300;
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;

        testPin = testPinArray[(unsigned)DigChan + DigNumIndex];
        pDlogTestResult |= pDatalogger->DLog( testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

        DigOffset[DigChan]    = DigSlopeAll[DigChan]*LowPoint[DigChan] +(32767+8192);
        if((DigOffset[DigChan]>65535) || (DigOffset[DigChan]<0))
        {
            DigOffset[DigChan] = 65535;
            std::cout<<"IF Digitizer offset too big...."<<std::endl;
        }               
        //std::cout<<dec<<int(DigOffset[DigChan])<<std::endl;
        //NH_PLOT.TimeArray("MyPlot","MyGrid","MyTrace"+CONV.UnsignedToString((unsigned)DigChan),DigData);
    }
    ++testID;

    //check if zero
    RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 1, int(DigOffset[0])); //16bit DAC
    RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 2, int(DigOffset[1])); //0=-4V,32767=0V,65535=4V
    RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 3, int(DigOffset[2])); 
    RFDIAG.SetNighthawkDigCalDac(nhBrickEnum, DIG_2704_DAC, 4, int(DigOffset[3])); 

    CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);   
    
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
        //DACv = (MATH.Average(DigData[DigChan]))*8192; 
        DACv = (MATH.Average(DigData[DigChan])); 
        dlogString = "DIG CAL DAC 0v IF cal factor applied " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex)  + " " + dlogNHBoxString;
        //TestResult |= DLOG.Value(DACv, -2 , 2,  UTL_VOID, dlogString, "NullBin", TestFailed, UTL_VOID);  
        TestResult |= DLOG.Value(DACv, -0.002 , 0.002,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);  
        d_value =DACv;  
        d_hilimit = 0.002;
        d_lolimit = -0.002;
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[(unsigned)DigChan + DigNumIndex];
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);
    }
    ++testID;
    return TestResult;
}

static void      CaptureDigitizerDiag(FloatS1D &digData, UnsignedS DigChan, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, BoolS ShowPlot){  
    double *dummydig, *dummydigcomplex;
    double *digptr,   *digptrcomplex;
    digData.GetPointers(digptr, dummydig);
    UnsignedS numComplexPoints = numPoints*2;
    //FloatS1D digDataTemp(numPoints), digDataTempComplex(numComplexPoints);    
    //digDataTemp.GetPointers(digptr,dummydig);
    //digDataTempComplex.GetPointers(digptrcomplex,dummydigcomplex);      
    FloatS1D MeasDigSpectrum(numPoints/2+1), MeasDigSpectrumComplex(numComplexPoints/2+1);
    FloatS1D MeasDigPFFT(numPoints/2+1),     MeasDigPFFTComplex(numComplexPoints/2+1);  
    //FloatS1D hack(digDataTemp.GetSize()),    hackComplex(digDataTempComplex.GetSize());    
    FloatS1D hack(digData.GetSize()), hackComplex(digData.GetSize());    
    
    RFDIAG.SetNighthawkDigSampleRate(nhBrickEnum, Fs);          
    TIME.Wait(1e-3);   
    RFDIAG.StartNighthawkDig(nhBrickEnum, 0, numPoints, numUtpAvgs, numDecRatio, Fs, NcoFreq);//set NcoFreq to 0 to ignore DDC 
    //BoolS timedoot = RFDIAG.WaitNighthawkDig(nhBrickEnum, (5ms+(1.0/(Fs/numDecRatio))*numPoints*numUtpAvgs));
    //if(timedoot){
    //    printf("TIMEDOOT!\n");
    //}  
    BoolS timedoot = RFDIAG.WaitNighthawkDig(nhBrickEnum, (5e-3+(1.0/(Fs/numDecRatio))*numPoints*numUtpAvgs), DigChan+1);
    if(timedoot){
        printf("TIMEDOOT! DigChan %u \n", unsigned(DigChan)+1);
    }

    if (NcoFreq>0){     
        RFDIAG.ReadNighthawkWaveform(DigChan+1+DigNumIndex, 0, digptr, numComplexPoints,numUtpAvgs, false);         
        if(ShowPlot){
            MeasDigPFFTComplex     = MATH.ComplexPowerFFT(digData);
            MeasDigSpectrumComplex = MATH.Log(MeasDigPFFTComplex+(1.0*10e-18))*10.0;    
                
            VP.Pick(digData, 0, 1, hackComplex, 0, 1, digData.GetSize());//smart pointers not very smart, keep here for plotting          
            NH_PLOT.TimeArray("MyPlot","MyGrid", "MyTrace"+CONV.UnsignedToString((unsigned)DigChan),hackComplex);
            NH_PLOT.TimeArray("MyPlot","MyGrid2","MyTrace"+CONV.UnsignedToString((unsigned)DigChan),MeasDigSpectrumComplex); 
        }
    }
    else
    {        
        RFDIAG.ReadNighthawkWaveform(DigChan+1+DigNumIndex, 0, digptr, numPoints,numUtpAvgs, false);       
        if(ShowPlot){
            MeasDigPFFT     = MATH.PowerFFT(digData);
            MeasDigSpectrum = MATH.Log(MeasDigPFFT+(1.0*10e-18))*10.0;   
                
            VP.Pick(digData, 0, 1, hack, 0, 1, digData.GetSize());//smart pointers not very smart, keep here for plotting          
            NH_PLOT.TimeArray("MyPlot","MyGrid", "MyTrace"+CONV.UnsignedToString((unsigned)DigChan),hack);
            NH_PLOT.TimeArray("MyPlot","MyGrid2","MyTrace"+CONV.UnsignedToString((unsigned)DigChan),MeasDigSpectrum); 
        }
    }
}

static void      CaptureDigitizerDiagPar(FloatS2D &digData, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, BoolS ShowPlot){
    UnsignedS DigChan;  
    double *dummydig, *dummydigcomplex;
    double *digptr, *digptrcomplex;
    UnsignedS numComplexPoints = numPoints*2;
    FloatS1D digDataTemp(numPoints), digDataTempComplex(numComplexPoints);
    digDataTemp.GetPointers(digptr,dummydig);
    digDataTempComplex.GetPointers(digptrcomplex,dummydigcomplex);    
    FloatS1D MeasDigSpectrum(numPoints/2+1), MeasDigSpectrumComplex(numComplexPoints/2+1);
    FloatS1D MeasDigPFFT(numPoints/2+1),     MeasDigPFFTComplex(numComplexPoints/2+1);  
    FloatS1D hack(digDataTemp.GetSize()),    hackComplex(digDataTempComplex.GetSize());         
    BoolS timedoot;
    
    RFDIAG.SetNighthawkDigSampleRate(nhBrickEnum, Fs);          
    TIME.Wait(1e-3);   
    RFDIAG.StartNighthawkDig(nhBrickEnum, 0, numPoints, numUtpAvgs, numDecRatio, Fs, NcoFreq);//set NcoFreq to 0 to ignore DDC 
    //BoolS timedoot = RFDIAG.WaitNighthawkDig(nhBrickEnum, (5ms+(1.0/(Fs/numDecRatio))*numPoints*numUtpAvgs));   
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan){
        timedoot = RFDIAG.WaitNighthawkDig(nhBrickEnum, (5e-3+(1.0/(Fs/numDecRatio))*numPoints*numUtpAvgs), DigChan+1);
        if(timedoot){
            printf("TIMEDOOT! DigChan %u \n", unsigned(DigChan)+1);
        }
    }
    
    if (NcoFreq>0){        
         for(DigChan=0; DigChan<MaxDigChan; ++DigChan){          
            RFDIAG.ReadNighthawkWaveform(DigChan+1+DigNumIndex, 0, digptrcomplex, numComplexPoints,numUtpAvgs, false); 
            digData[DigChan]=digDataTempComplex;
            
            if(ShowPlot){
                MeasDigPFFTComplex     = MATH.ComplexPowerFFT(digData[DigChan]);
                MeasDigSpectrumComplex = MATH.Log(10.0*MeasDigPFFTComplex+(1.0*10e-18))*10.0;    
                
                VP.Pick(digDataTempComplex, 0, 1, hackComplex, 0, 1, digDataTempComplex.GetSize());//smart pointers not very smart, keep here for plotting          
                NH_PLOT.TimeArray("MyPlot","MyGrid", "MyTrace"+CONV.UnsignedToString((unsigned)DigChan),hackComplex);
                NH_PLOT.TimeArray("MyPlot","MyGrid2","MyTrace"+CONV.UnsignedToString((unsigned)DigChan),MeasDigSpectrumComplex); 
            }
        }   
    }
    else
    {    
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan){          
            RFDIAG.ReadNighthawkWaveform(DigChan+1+DigNumIndex, 0, digptr, numPoints,numUtpAvgs, false);       
            digData[DigChan]=digDataTemp; 
            
            if(ShowPlot){
                MeasDigPFFT     = MATH.PowerFFT(digData[DigChan]);
                MeasDigSpectrum = MATH.Log(10.0*MeasDigPFFT+(1.0*10e-18))*10.0;   
                
                VP.Pick(digDataTemp, 0, 1, hack, 0, 1, digDataTemp.GetSize());//smart pointers not very smart, keep here for plotting          
                NH_PLOT.TimeArray("MyPlot","MyGrid", "MyTrace"+CONV.UnsignedToString((unsigned)DigChan),hack);
                NH_PLOT.TimeArray("MyPlot","MyGrid2","MyTrace"+CONV.UnsignedToString((unsigned)DigChan),MeasDigSpectrum); 
            }
        }
    }
    
}


static TMResultM CheckDigAdcBitsDiag(FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    int    d_value;  
    int    d_hilimit;
    int    d_lolimit;
    int    d_target;
    int     numDigits = 0;


        if(nhBrickEnum==RF_BRICK_1)
        {
            testPin = "Slot216_RF_1";         
        }
        else if(nhBrickEnum==RF_BRICK_2)
        {
            testPin = "Slot217_RF_1";         
        }




    StringS dlogString, dlogStringParams;    
    pDatalogger->DLogTestMessage(0,"  ");  
    pDatalogger->DLogTestMessage(0,"Check Digitizer ADC bits Diag Fs " + CONV.FloatToString(Fs) + "  " + " Num Avg=" + CONV.FloatToString(numUtpAvgs) + " Decimation Ratio=" + numDecRatio + " " + nhBrickEnum);
    dlogStringParams =  " Fs=" + CONV.FloatToString(Fs) + " NumAvg=" + CONV.FloatToString(numUtpAvgs) + " DecRatio=" + numDecRatio;
    
    /* setup DIG variables */
    UnsignedS DigChan;
    FloatS2D DigData   (MaxDigChan, numPoints);
    FloatS1D glitchData (numPoints);
    FloatS1D glitchDataDel(glitchData.GetSize());
    FloatS1D glitchDataSum;
    FloatS1D glitchResults(4);
    FloatS1D ADC_Check_Results(4);
    UnsignedS max_loc; 
    UnsignedS min_loc; 
    FloatS glitch_min, glitch_max;

    FloatS LSB_Size = 2.0/16384.0;     
    FloatS convCodepFS,convCodenFS;

    double *dummydig;
    double *digptr;
    DigData.GetPointers(digptr, dummydig);

    if (numDecRatio>1)
    {
        convCodepFS = 8191;
        convCodenFS = 8192;     
    }
    else
    {
        convCodepFS = 8192;
        convCodenFS = 8192;
    }
        
    //This will set all ADC channels into a Bit Test Mode
    // Verify the ADC MidScale
    RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 1, 0x0D, 0x1);
    RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 2, 0x0D, 0x1);
    RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 3, 0x0D, 0x1);
    RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 4, 0x0D, 0x1);
    TIME.Wait(5e-3);
 
    CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);
    int tempTestID = testID;
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
       testID = tempTestID;
        ADC_Check_Results = MATH.Xtrm(DigData[DigChan]);
        //max_loc           = CONV.FloatToFractionalInt(ADC_Check_Results[DigChan,0]/LSB_Size,14,8192);
        //min_loc           = CONV.FloatToFractionalInt(ADC_Check_Results[DigChan,2]/LSB_Size,14,8192);     
        max_loc =   (unsigned)(ADC_Check_Results[0]*convCodepFS);
        min_loc =   (unsigned)(ADC_Check_Results[2]*convCodepFS);
 
        dlogString = "DIG ADC Bit Test Midscale Max " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex) + dlogStringParams  + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(max_loc, 0 , 0,  UTL_VOID, dlogString, "NullBin", TestFailed, UTL_VOID);                
        d_value =max_loc;  
        d_hilimit = 0;
        d_lolimit = 0;
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[DigChan + DigNumIndex];                
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,dlogString, numDigits);        
           
        dlogString = "DIG ADC Bit Test Midscale Min " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex) + dlogStringParams  + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(min_loc, 0 , 0,  UTL_VOID, dlogString, "NullBin", TestFailed, UTL_VOID);                
        d_value =min_loc;  
        d_hilimit = 0;
        d_lolimit = 0;
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[DigChan + DigNumIndex];              
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,dlogString, numDigits);

    }

    // Verify the ADC +FS
    RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 1, 0x0D, 0x2);
    RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 2, 0x0D, 0x2);
    RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 3, 0x0D, 0x2);
    RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 4, 0x0D, 0x2);
    TIME.Wait(5e-3);

    CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);
    tempTestID = testID;
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
        testID   = tempTestID;
        ADC_Check_Results = MATH.Xtrm(DigData[DigChan]); 
        //max_loc           = CONV.FloatToFractionalInt(ADC_Check_Results[DigChan,0]/LSB_Size,14,65535); //broken?
        //min_loc           = CONV.FloatToFractionalInt(ADC_Check_Results[DigChan,2]/LSB_Size,14,65535);                        

        max_loc =   (unsigned)(ADC_Check_Results[0]*convCodepFS);
        min_loc =   (unsigned)(ADC_Check_Results[2]*convCodepFS);
        dlogString = "DIG ADC Bit Test +FS Max " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex) + dlogStringParams  + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(max_loc, 8190 , 8190,  UTL_VOID, dlogString, "NullBin", TestFailed, UTL_VOID);                
        d_value =max_loc;  
        d_hilimit = 8190;
        d_lolimit = 8190;
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[DigChan + DigNumIndex];              
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,dlogString, numDigits);
 
                       
        dlogString = "DIG ADC Bit Test +FS Min " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex) + dlogStringParams  + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(min_loc, 8190 , 8190,  UTL_VOID, dlogString, "NullBin", TestFailed, UTL_VOID);                  
        d_value =min_loc;  
        d_hilimit = 8190;
        d_lolimit = 8190;
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[DigChan + DigNumIndex];             
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,dlogString, numDigits);                    
        //NH_PLOT.TimeArray("MyPlot","MyGrid", "MyTrace"+CONV.UnsignedToString((unsigned)DigChan),DigData);
    }

    // Verify the ADC -FS
    RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 1, 0x0D, 0x3);
    RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 2, 0x0D, 0x3);
    RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 3, 0x0D, 0x3);
    RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 4, 0x0D, 0x3);
    TIME.Wait(5e-3);

    CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);
    tempTestID = testID;
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
       testID   = tempTestID;
        ADC_Check_Results = MATH.Xtrm(DigData[DigChan]); 
        //max_loc           = CONV.FloatToFractionalInt(ADC_Check_Results[DigChan,0]/LSB_Size,14,65535);
        //min_loc           = CONV.FloatToFractionalInt(ADC_Check_Results[DigChan,2]/LSB_Size,14,65535);          
 
        max_loc =   (unsigned)(ADC_Check_Results[0]*convCodenFS);
        min_loc =   (unsigned)(ADC_Check_Results[2]*convCodenFS);
        dlogString = "DIG ADC Bit Test -FS Max " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex) + dlogStringParams  + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(max_loc, -8191, -8191,  UTL_VOID, dlogString, "NullBin", TestFailed, UTL_VOID);                
        d_value =max_loc;  
        d_hilimit = -8191;
        d_lolimit = -8191;
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[DigChan + DigNumIndex];           
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,dlogString, numDigits);


        
        
                       
        dlogString = "DIG ADC Bit Test -FS Min " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex) + dlogStringParams  + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(min_loc, -8191, -8191,  UTL_VOID, dlogString, "NullBin", TestFailed, UTL_VOID);                
        d_value =min_loc;  
        d_hilimit = -8191;
        d_lolimit = -8191;
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[DigChan + DigNumIndex];               
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,dlogString, numDigits);

    }
//this is where I stopped: this conditional will screw up testids. need to hardcode new test IDs for this block.

    if (numDecRatio==1) //with decimation>1 this will not work
    {
        // Verify the ADC Checker Board
        RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 1, 0x0D, 0x4);
        RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 2, 0x0D, 0x4);
        RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 3, 0x0D, 0x4);
        RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 4, 0x0D, 0x4);
        TIME.Wait(5e-3);
        
        CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);
#ifdef JAMES
        FloatS1D data = DigData[0];
        FloatS1D dataDel(data.GetSize());
        VP.PickElements(data, 1, 1, data.GetSize()-1, dataDel, 0, 1, data.GetSize());
        FloatS1D dataSum = data+dataDel;
        NH_PLOT.TimeArray("DelayTest", "testing", "blah", dataSum);
#endif
        if(false)
        {
            for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
            {
                glitchData = DigData[DigChan];
                VP.PickElements(glitchData, 1, 1, glitchData.GetSize()-1, glitchDataDel, 0, 1, glitchData.GetSize());        
                glitchDataSum = glitchData+glitchDataDel;
                glitchResults = MATH.Xtrm(glitchDataSum);
                glitch_max    = MATH.Round(glitchResults[2]);
                dlogString    = "DIG ADC Bit Test Checker Board Glitch Test " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex) + dlogStringParams  + " " + dlogNHBoxString;
                TestResult   |= DLOG.Value(glitch_max, 0 , 0,  UTL_VOID, dlogString, "NullBin", TestFailed, UTL_VOID);   
                d_value =glitch_max;  
                d_hilimit =0;
                d_lolimit = 0;
                d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
                testPin = testPinArray[DigChan + DigNumIndex];              
                pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,dlogString, numDigits);

            }
        }
        

        tempTestID = testID;
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan){       
            ADC_Check_Results = MATH.Xtrm(DigData[DigChan]); 
            testID= tempTestID;
            //max_loc           = CONV.FloatToFractionalInt(ADC_Check_Results[DigChan,0]/LSB_Size,14,8192);
            //min_loc           = CONV.FloatToFractionalInt(ADC_Check_Results[DigChan,2]/LSB_Size,14,8192);           

            max_loc =   (unsigned)(ADC_Check_Results[0]*convCodenFS);
            min_loc =   (unsigned)(ADC_Check_Results[2]*convCodepFS);
            dlogString = "DIG ADC Bit Test Checker Board Max " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex) + dlogStringParams  + " " + dlogNHBoxString;
            TestResult |= DLOG.Value(max_loc, 5460 , 5460,  UTL_VOID, dlogString, "NullBin", TestFailed, UTL_VOID);                
            d_value =max_loc;  
            d_hilimit =5460;
            d_lolimit = 5460;
            d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
            testPin = testPinArray[DigChan + DigNumIndex];               
            pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,dlogString, numDigits);

            
            
            
                          
            dlogString = "DIG ADC Bit Test Checker Board Min " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex) + dlogStringParams  + " " + dlogNHBoxString;
            TestResult |= DLOG.Value(min_loc, -5461 , -5461,  UTL_VOID, dlogString, "NullBin", TestFailed, UTL_VOID);   
            d_value =min_loc;  
            d_hilimit =-5461 ;
            d_lolimit = -5461 ;
            d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
            testPin = testPinArray[DigChan + DigNumIndex];              
            pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,dlogString, numDigits);

            //FloatS1D hack(DigData[DigChan].GetSize());
            //VP.Pick(DigData[DigChan], 0, 1, hack, 0, 1, DigData[DigChan].GetSize());//smart pointers not very smart, keep here for plotting          
            //NH_PLOT.TimeArray("MyPlot","MyGrid", "MyTrace"+CONV.UnsignedToString((unsigned)DigChan),hack);
        }
    }
    
    // Verify the ADC One/Zero Toggle
    RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 1, 0x0D, 0x7);
    RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 2, 0x0D, 0x7);
    RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 3, 0x0D, 0x7);
    RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 4, 0x0D, 0x7);
    TIME.Wait(5e-3);

    CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);

    tempTestID = testID;
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
        testID= tempTestID;
        ADC_Check_Results = MATH.Xtrm(DigData[DigChan]); 
        //max_loc           = CONV.FloatToFractionalInt(ADC_Check_Results[DigChan,0]/LSB_Size,14,8192);
        //min_loc           = CONV.FloatToFractionalInt(ADC_Check_Results[DigChan,2]/LSB_Size,14,8192);             

        max_loc =   (unsigned)(ADC_Check_Results[0]*convCodepFS);
        min_loc =   (unsigned)(ADC_Check_Results[2]*convCodepFS);
        dlogString = "DIG ADC Bit Test One/Zero Toggle Max " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex) + dlogStringParams  + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(max_loc, 0 , 0 ,  UTL_VOID, dlogString, "NullBin", TestFailed, UTL_VOID);                
        d_value =max_loc;  
        d_hilimit = 0;
        d_lolimit = 0;
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
         //      testPin = testPinArray[DigChan];        
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,dlogString, numDigits); 
                       
        dlogString = "DIG ADC Bit Test One/Zero Toggle Min " + CONV.UnsignedToString((unsigned)DigChan+1+DigNumIndex) + dlogStringParams  + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(min_loc, 0 , 0 ,  UTL_VOID, dlogString, "NullBin", TestFailed, UTL_VOID);                
        d_value =min_loc;  
        d_hilimit =0 ;
        d_lolimit = 0 ;
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[DigChan + DigNumIndex];               
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,dlogString, numDigits);
           
    }

    RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 1, 0x0D, 0x0); // This will reset ADC Output to Normal Operation
    RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 2, 0x0D, 0x0); // This will reset ADC Output to Normal Operation
    RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 3, 0x0D, 0x0); // This will reset ADC Output to Normal Operation
    RFDIAG.SetNighthawkDigAdcReg(nhBrickEnum, 4, 0x0D, 0x0); // This will reset ADC Output to Normal Operation

    return TestResult;
}


static TMResultM CheckSourceLOFilter (FloatS SourceFreq, FloatS IFfreq, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio)
{
TMResultM TestResult = TM_PASS;
BoolM TestFailed = false;

StringS dlogString;
UnsignedS DigChan;
FloatS MeasDigFreq;
FloatS MeasDigPow, MeasDigPowInband, MeasDigPowOutband;
FloatS measDigSnr;
FloatS2D DigData(MaxDigChan, DigNumPoints);
FloatS llim, hlim;

if (SourceFreq<250e6){
    hlim = -6.0;
    llim = -25.0;
}
else
{
    hlim = -25.0;
    llim = -70.0;
}

SetRFsource(SourceFreq, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, FE_LOOPBACK); //source signal equivalent to 2nd harm
if((SourceFreq>=78e6) && (SourceFreq<300e6)){
    SetSourceDsaAttenuation(12.0, 10.0, 6.0); //dsa1, dsa2, dsa3, these are in dB
}
else if((SourceFreq>=300e6) && (SourceFreq<810e6)){
    SetSourceDsaAttenuation(12.0, 12.0, 24.0); //dsa1, dsa2, dsa3, these are in dB
}
else if((SourceFreq>=810e6) && (SourceFreq<=2.3e9)) {
    SetSourceDsaAttenuation(12.0, 12.0, 21.0); //dsa1, dsa2, dsa3, these are in dB
}
else if(SourceFreq>2.3e9)
{
     SetSourceDsaAttenuation(12.0, 10.0, 10.0); //dsa1, dsa2, dsa3, these are in dB
}

SetMeasureDsaAttenuation(12.0, 6.0); // IF dsa, RX dsa, these are in dB
if(SourceFreq<1.6e9)
    ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_NO_FILTER);
else if(SourceFreq>=1.6e9 && SourceFreq<3.1e9)
    ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);
else if(SourceFreq>=3.1e9)
    ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);

TIME.Wait(5e-3);
CaptureDigitizerDiagPar(DigData, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, 0, false);
for(DigChan=0; DigChan<MaxDigChan; ++DigChan){
    CalcPowerFreq(DigData[DigChan], MeasDigPowInband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, 0, 0);
}

RFDIAG.SetNighthawkSrcLOFilter(nhBrickEnum, SourceFreq/2.0 );
TIME.Wait(5e-3);
CaptureDigitizerDiagPar(DigData, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, 0, false);

int tempTestID = testID;
for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
{
        testID=tempTestID;
        CalcPowerFreq(DigData[DigChan], MeasDigPowOutband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, 0, 0);
        dlogString = "LB Power Source LO " +CONV.FloatToString(SourceFreq/2.0) + " LPF " + " @" + CONV.FloatToString(SourceFreq) + " "+ CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
        TestResult |= DLOG.Value(MeasDigPowOutband-MeasDigPowInband, llim , hlim, "dB", dlogString, "NullBin", TestFailed, UTL_VOID);


        double d_value =MeasDigPowOutband-MeasDigPowInband;  
        double d_hilimit = hlim;
        double d_lolimit = llim;
        double d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[DigChan + PortNumIndex];   
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DB,dlogString);
}

return TestResult;
}


















static TMResultM Check50MhzSourceFilter(FloatS SourceFreq, FloatS IFfreq, FloatS AwgFs, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, UnsignedS AwgNumPoints, FloatS AwgNcoFreq){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
            double    d_value;  
    double    d_hilimit;
    double    d_lolimit;
    double    d_target;
     
    StringS dlogString;
    UnsignedS DigChan;
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow, MeasDigPowInband, MeasDigPowOutband;
    FloatS   measDigSnr;
    FloatS2D DigData(MaxDigChan, DigNumPoints);
    FloatS   AwgNcoTestFreq = 35e6;

    SetRFsource(SourceFreq, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, FE_LOOPBACK);    
    if(SourceFreq<1.6e9)  
    {
        SetSourceDsaAttenuation(12.0, 12.0, 21.0); //dsa1, dsa2, dsa3, these are in dB
    }
    else if((SourceFreq>=1.6e9) && (SourceFreq<2.3e9))
    {
         SetSourceDsaAttenuation(12.0, 12.0, 12.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else if((SourceFreq>2.3e9) && (SourceFreq<3e9))
    {
         SetSourceDsaAttenuation(12.0, 10.0, 10.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else
    {
        SetSourceDsaAttenuation(6.0, 12.0, 6.0); //dsa1, dsa2, dsa3, these are in dB
    }    

    FloatS IawgMemValue = 1.0/MATH.Sqrt(2.0);    
    FloatS QawgMemValue = 1.0/MATH.Sqrt(2.0);    
    SetAwgNco(AwgNcoTestFreq, AwgFs, 1, false, IawgMemValue, QawgMemValue);
    SetMeasureDsaAttenuation(12.0, 6.0); // IF dsa, RX dsa, these are in dB     
    ConnectRFmeasure(SourceFreq+AwgNcoTestFreq, IFfreq, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_NO_FILTER);
    TIME.Wait(5e-3);
    CaptureDigitizerDiagPar(DigData, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, 0, false);  
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
        CalcPowerFreq(DigData[DigChan], MeasDigPowInband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, 0, 0);
    }

    SetAwgNco(AwgNcoTestFreq*2, AwgFs, 1, false, IawgMemValue, QawgMemValue);   
    ConnectRFmeasure(SourceFreq+AwgNcoTestFreq*2, IFfreq, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_NO_FILTER);
    TIME.Wait(5e-3);
    CaptureDigitizerDiagPar(DigData, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, 0, false);  
    int tempTestID = testID;
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
         testID = tempTestID;
        CalcPowerFreq(DigData[DigChan], MeasDigPowOutband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, 0, 0);
            dlogString = "LB Power Source 50MHz  LPF Rolloff "+ CONV.FloatToString(AwgNcoTestFreq*2) + " AwgFs=" + CONV.FloatToString(AwgFs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " " +dlogNHBoxString ;
            TestResult |= DLOG.Value(MeasDigPowOutband-MeasDigPowInband, -25.0 , -10.0,  "dB", dlogString, "NullBin", TestFailed, UTL_VOID);
         d_value =MeasDigPowOutband-MeasDigPowInband;  
         d_hilimit =-10.0;
         d_lolimit = -25.0;
         d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[DigChan + PortNumIndex];         
         pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DB,dlogString);
    }

    return TestResult;
}

static TMResultM Check200MhzAwgFilter(FloatS SourceFreq, FloatS IFfreq, FloatS AwgFs, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, UnsignedS AwgNumPoints, FloatS AwgNcoFreq){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
            double    d_value;  
    double    d_hilimit;
    double    d_lolimit;
    double    d_target;
     
    StringS dlogString;
    UnsignedS DigChan;
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow, MeasDigPowInband, MeasDigPowOutband;
    FloatS   measDigSnr;
    FloatS2D DigData(MaxDigChan, DigNumPoints);
    FloatS   AwgNcoTestFreq = 110e6;
    
    SetRFsource(SourceFreq, RF_I_FILTER_BYPASS, RF_Q_FILTER_BYPASS, FE_LOOPBACK);     
    if(SourceFreq<1.6e9)  
    {
        SetSourceDsaAttenuation(12.0, 12.0, 21.0); //dsa1, dsa2, dsa3, these are in dB
    }
    else if((SourceFreq>=1.6e9) && (SourceFreq<2.3e9))
    {
         SetSourceDsaAttenuation(12.0, 12.0, 12.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else if((SourceFreq>2.3e9) && (SourceFreq<3e9))
    {
         SetSourceDsaAttenuation(12.0, 10.0, 10.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else
    {
        SetSourceDsaAttenuation(6.0, 12.0, 6.0); //dsa1, dsa2, dsa3, these are in dB
    }    
 
    FloatS IawgMemValue = 1.0/MATH.Sqrt(2.0);    
    FloatS QawgMemValue = 1.0/MATH.Sqrt(2.0);    
    SetAwgNco(AwgNcoTestFreq, AwgFs, 1, false, IawgMemValue, QawgMemValue);    
    SetMeasureDsaAttenuation(12.0, 6.0); // IF dsa, RX dsa, these are in dB     
    ConnectRFmeasure(SourceFreq+AwgNcoTestFreq, IFfreq, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_NO_FILTER);
    TIME.Wait(5e-3);
    CaptureDigitizerDiagPar(DigData, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, 0, false);  
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
        CalcPowerFreq(DigData[DigChan], MeasDigPowInband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, 0, 0);
    }

    SetAwgNco(AwgNcoTestFreq*2, AwgFs, 1, false, IawgMemValue, QawgMemValue);    
    ConnectRFmeasure(SourceFreq+AwgNcoTestFreq*2, IFfreq, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_NO_FILTER);
    TIME.Wait(5e-3);
    CaptureDigitizerDiagPar(DigData, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, 0, false);  
    int tempTestID = testID;
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
       testID = tempTestID;
        CalcPowerFreq(DigData[DigChan], MeasDigPowOutband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, 0, 0);
            dlogString = "LB Power AWG    200MHz LPF Rolloff "+ CONV.FloatToString(AwgNcoTestFreq*2) + " AwgFs=" + CONV.FloatToString(AwgFs) +" " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " " +dlogNHBoxString ;
            TestResult |= DLOG.Value(MeasDigPowOutband-MeasDigPowInband, -20.0 , -6.0,  "dB", dlogString, "NullBin", TestFailed, UTL_VOID);
            d_value =MeasDigPowOutband-MeasDigPowInband;  
            d_hilimit =-6.0;
            d_lolimit = -20.0;
            d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
            testPin = testPinArray[DigChan + PortNumIndex];
            pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DB,dlogString);

    }

    return TestResult;
}

static TMResultM Check65MHzIFFilter(FloatS SourceFreq, FloatS IFfreq, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    double    d_value;  
    double    d_hilimit;
    double    d_lolimit;
    double    d_target;
     
    StringS dlogString;
    UnsignedS DigChan;
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow, MeasDigPowInband, MeasDigPowOutband;
    FloatS   measDigSnr;
    FloatS2D DigData       (MaxDigChan, DigNumPoints);
    FloatS2D DigDataComplex(MaxDigChan, DigNumPoints*2);
   
    SetRFsource(SourceFreq, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, FE_LOOPBACK);   
    if(SourceFreq<1.6e9)  
    {
        SetSourceDsaAttenuation(12.0, 12.0, 21.0); //dsa1, dsa2, dsa3, these are in dB
    }
    else if((SourceFreq>=1.6e9) && (SourceFreq<2.3e9))
    {
         SetSourceDsaAttenuation(12.0, 12.0, 12.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else if((SourceFreq>2.3e9) && (SourceFreq<3e9))
    {
         SetSourceDsaAttenuation(12.0, 10.0, 10.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else
    {
        SetSourceDsaAttenuation(6.0, 12.0, 6.0); //dsa1, dsa2, dsa3, these are in dB
    }
 
    
    SetMeasureDsaAttenuation(12.0, 6.0); // IF dsa, RX dsa, these are in dB     
    ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_NO_FILTER);
    TIME.Wait(5e-3);
    CaptureDigitizerDiagPar(DigDataComplex, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, false);  
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
        CalcPowerFreqComplex(DigDataComplex[DigChan], MeasDigPowInband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, 1);
    }
   
    ConnectRFmeasure(SourceFreq, IFfreq*2, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_NO_FILTER);
    TIME.Wait(5e-3);
    CaptureDigitizerDiagPar(DigDataComplex, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq*2, false);  
    int tempTestID = testID;
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
       testID = tempTestID;
        CalcPowerFreqComplex(DigDataComplex[DigChan], MeasDigPowOutband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, 1);
 
            dlogString = "LB Power IF     65MHz  LPF Rolloff "+ CONV.FloatToString(IFfreq*2) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex)  + " " +dlogNHBoxString ;
            TestResult |= DLOG.Value(MeasDigPowOutband-MeasDigPowInband, -20.0 , -6.0,  "dB", dlogString, "NullBin", TestFailed, UTL_VOID);
            d_value =MeasDigPowOutband-MeasDigPowInband;  
            d_hilimit =-6.0;
            d_lolimit = -20.0;
            d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
            testPin = testPinArray[DigChan + PortNumIndex];
            pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DB,dlogString);

    }

    return TestResult;
}

static TMResultM Check200MHzIFFilter(FloatS SourceFreq, FloatS IFfreq, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    double    d_value;  
    double    d_hilimit;
    double    d_lolimit;
    double    d_target;
     
    StringS dlogString;
    UnsignedS DigChan;
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow, MeasDigPowInband, MeasDigPowOutband;
    FloatS   measDigSnr;
    FloatS2D DigData       (MaxDigChan, DigNumPoints);
    FloatS2D DigDataComplex(MaxDigChan, DigNumPoints*2);
   
    SetRFsource(SourceFreq, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, FE_LOOPBACK);    
    if(SourceFreq<1.6e9)  
    {
        SetSourceDsaAttenuation(12.0, 12.0, 21.0); //dsa1, dsa2, dsa3, these are in dB
    }
    else if((SourceFreq>=1.6e9) && (SourceFreq<2.3e9))
    {
         SetSourceDsaAttenuation(12.0, 12.0, 12.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else if((SourceFreq>2.3e9) && (SourceFreq<3e9))
    {
         SetSourceDsaAttenuation(12.0, 10.0, 10.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else
    {
        SetSourceDsaAttenuation(6.0, 12.0, 6.0); //dsa1, dsa2, dsa3, these are in dB
    }
   
    SetMeasureDsaAttenuation(12.0, 6.0); // IF dsa, RX dsa, these are in dB     
    ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_200_MHZ, DISC_NO_FILTER);
    TIME.Wait(5e-3);    
    CaptureDigitizerDiagPar(DigDataComplex, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, false);  
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
        CalcPowerFreqComplex(DigDataComplex[DigChan], MeasDigPowInband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, 1);
    }
   
    ConnectRFmeasure(SourceFreq, IFfreq*2, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_200_MHZ, DISC_NO_FILTER);
    TIME.Wait(5e-3);
    CaptureDigitizerDiagPar(DigDataComplex, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq*2, false);  
    int tempTestID = testID;
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
       testID = tempTestID;
        CalcPowerFreqComplex(DigDataComplex[DigChan], MeasDigPowOutband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, 1);
 
            dlogString = "LB Power IF     200MHz LPF Rolloff "+ CONV.FloatToString(IFfreq*2) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex)  + " " +dlogNHBoxString ;
            TestResult |= DLOG.Value(MeasDigPowOutband-MeasDigPowInband, -20.0 , -6.0,  "dB", dlogString, "NullBin", TestFailed, UTL_VOID);
            d_value =MeasDigPowOutband-MeasDigPowInband;  
            d_hilimit =-6.0;
            d_lolimit = -20.0;
            d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
            testPin = testPinArray[DigChan + PortNumIndex];
            pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DB,dlogString);

    }
 
    return TestResult;
}

static TMResultM Check1p6GHzHPF(FloatS SourceFreq, FloatS SourceFreqOffset, FloatS IFfreq, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    double    d_value;  
    double    d_hilimit;
    double    d_lolimit;
    double    d_target;
    
    StringS dlogString;
    UnsignedS DigChan;
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow, MeasDigPowInband, MeasDigPowOutband;
    FloatS   measDigSnr;
    FloatS2D DigData       (MaxDigChan, DigNumPoints);
    FloatS2D DigDataComplex(MaxDigChan, DigNumPoints*2);
    FloatS   AwgFs;
   
    SetRFsource(SourceFreq, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, FE_LOOPBACK);    
    SetSourceDsaAttenuation(12.0, 12.0, 12.0); //dsa1, dsa2, dsa3, these are in dB     
    SetMeasureDsaAttenuation(12.0, 6.0); // IF dsa, RX dsa, these are in dB     
    ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);
    TIME.Wait(5e-3);
    
    CaptureDigitizerDiagPar(DigDataComplex, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, false);  
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
        CalcPowerFreqComplex(DigDataComplex[DigChan], MeasDigPowInband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, 1);
    }
    //std::cout<<"1st meas "<<dec<<MeasDigPowInband<<std::endl; 
    
    SetRFsource(SourceFreq-SourceFreqOffset, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, FE_LOOPBACK);     
    SetSourceDsaAttenuation(12.0, 12.0, 12.0); //dsa1, dsa2, dsa3, these are in dB     
    SetMeasureDsaAttenuation(12.0, 6.0); // IF dsa, RX dsa, these are in dB     
    ConnectRFmeasure(SourceFreq-SourceFreqOffset, IFfreq, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);
    TIME.Wait(5e-3);
    
    CaptureDigitizerDiagPar(DigDataComplex, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, false);  
    int tempTestID = testID;
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
       testID = tempTestID;
        CalcPowerFreqComplex(DigDataComplex[DigChan], MeasDigPowOutband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, 1);
 
            dlogString = "LB Power 1.6GHz HPF Rolloff "+ CONV.FloatToString(SourceFreq-SourceFreqOffset) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex)  + " " +dlogNHBoxString ;
            TestResult |= DLOG.Value(MeasDigPowOutband-MeasDigPowInband, -70.0 , -40.0,  "dB", dlogString, "NullBin", TestFailed, UTL_VOID);
            d_value =MeasDigPowOutband-MeasDigPowInband;  
            d_hilimit =-40.0;
            d_lolimit = -70.0;
            d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
            testPin = testPinArray[DigChan + PortNumIndex];
            pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DB,dlogString);

    }
    //std::cout<<"2nd meas "<<dec<<MeasDigPowOutband<<std::endl; 

    return TestResult;
}

static TMResultM Check3p1GHzHPF(FloatS SourceFreq, FloatS SourceFreqOffset, FloatS IFfreq, FloatS DigFs, UnsignedS DigNumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    double    d_value;  
    double    d_hilimit;
    double    d_lolimit;
    double    d_target;
    
    StringS dlogString;
    UnsignedS DigChan;
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow, MeasDigPowInband, MeasDigPowOutband;
    FloatS   measDigSnr;
    FloatS2D DigData       (MaxDigChan, DigNumPoints);
    FloatS2D DigDataComplex(MaxDigChan, DigNumPoints*2);
    FloatS   AwgFs;
   
    SetRFsource(SourceFreq, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, FE_LOOPBACK);    
    SetSourceDsaAttenuation(12.0, 10.0, 10.0); //dsa1, dsa2, dsa3, these are in dB       
    SetMeasureDsaAttenuation(12.0, 6.0); // IF dsa, RX dsa, these are in dB     
    ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);
    TIME.Wait(5e-3);
    
    CaptureDigitizerDiagPar(DigDataComplex, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, false);  
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
        CalcPowerFreqComplex(DigDataComplex[DigChan], MeasDigPowInband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, 1);
    }
    //std::cout<<"1st meas "<<dec<<MeasDigPowInband<<std::endl; 
    
    SetRFsource(SourceFreq-SourceFreqOffset, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, FE_LOOPBACK);     
    SetSourceDsaAttenuation(12.0, 10.0, 10.0); //dsa1, dsa2, dsa3, these are in dB     
    SetMeasureDsaAttenuation(12.0, 6.0); // IF dsa, RX dsa, these are in dB     
    ConnectRFmeasure(SourceFreq-SourceFreqOffset, IFfreq, FE_LOOPBACK, RECV_THRU_GAIN, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);
    TIME.Wait(5e-3);
    
    CaptureDigitizerDiagPar(DigDataComplex, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, false);  

    int tempTestID = testID;
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
       testID = tempTestID;
        CalcPowerFreqComplex(DigDataComplex[DigChan], MeasDigPowOutband, MeasDigFreq, measDigSnr, IFfreq, DigFs, DigNumPoints, numUtpAvgs, numDecRatio, IFfreq, 1);
 
            dlogString = "LB Power 3.1GHz HPF Rolloff "+ CONV.FloatToString(SourceFreq-SourceFreqOffset) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex)  + " " +dlogNHBoxString ;
            TestResult |= DLOG.Value(MeasDigPowOutband-MeasDigPowInband, -40.0 , -10.0,  "dB", dlogString, "NullBin", TestFailed, UTL_VOID);
            d_value =MeasDigPowOutband-MeasDigPowInband;  
            d_hilimit =-10.0;
            d_lolimit = -40.0;
            d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
            testPin = testPinArray[DigChan + PortNumIndex];
            pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DB,dlogString);

    }
    //std::cout<<"2nd meas "<<dec<<MeasDigPowOutband<<std::endl; 

    return TestResult;
}

static void ConnectRFmeasure(FloatS SourceFreq, FloatS IFfreq, RFNHRecvFEPathS recvFePath, RFNHRecvGainS recvGain, RFNHRecvIFFilterS recvIfFilter, RFNHRecvDiscS recvDisc){

    FloatS MeasFreq; 
    if(SourceFreq<(6e9-IFfreq))
       MeasFreq = SourceFreq+IFfreq;
   else
       MeasFreq = SourceFreq-IFfreq;

    FloatS MsrLevel  = P_5DBM;
    RFDIAG.SetNighthawkSynthMsr(nhBrickEnum, MsrLevel, MeasFreq);

    RFDIAG.ConnectNighthawkDigIF(1+PortNumIndex);
    RFDIAG.ConnectNighthawkDigIF(2+PortNumIndex);
    RFDIAG.ConnectNighthawkDigIF(3+PortNumIndex);
    RFDIAG.ConnectNighthawkDigIF(4+PortNumIndex);
 
    RFDIAG.SetNighthawkRecvPath(recvGain, recvDisc, recvFePath, recvIfFilter, 1+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(recvGain, recvDisc, recvFePath, recvIfFilter, 2+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(recvGain, recvDisc, recvFePath, recvIfFilter, 3+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(recvGain, recvDisc, recvFePath, recvIfFilter, 4+PortNumIndex); 

}

static void ConnectRFmeasureSingle(UnsignedS PortNum, FloatS SourceFreq, FloatS IFfreq, RFNHRecvFEPathS recvFePath, RFNHRecvGainS recvGain, RFNHRecvIFFilterS recvIfFilter, RFNHRecvDiscS recvDisc){
    FloatS MeasFreq  = SourceFreq-IFfreq;
    FloatS MsrLevel  = P_5DBM;
    RFDIAG.SetNighthawkSynthMsr(nhBrickEnum, MsrLevel, MeasFreq);
    RFDIAG.ConnectNighthawkDigIF(PortNum+PortNumIndex);
    RFDIAG.SetNighthawkRecvPath(recvGain, recvDisc, recvFePath, recvIfFilter, PortNum+PortNumIndex);
}


static TMResultM LoopBackDsaStepTest(FloatS SourceFreq, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    double    d_value;  
    double    d_hilimit;
    double    d_lolimit;
    double    d_target;
    int tempTestID;

    FloatS lowPowLimit, highPowLimit;   
    FloatM lowLimit, highLimit;
    lowLimit = IFfreq  - 0.1e6;
    highLimit = IFfreq + 0.1e6;

    FloatS MeasFreq  = SourceFreq-IFfreq;
    FloatS SrcLevel  = M_4DBM;
    FloatS MsrLevel  = P_5DBM;
   
    //set awg dc output to optimal level for source modulator
    FloatS VoltsOutI, VoltsOutQ;
    SetAwgDcOutput(200e-3, 200e-3, VoltsOutI, VoltsOutQ, MainDAC);
       
    //connect AWG to Source modulator
    RFDIAG.SetNighthawkAwgPath(nhBrickEnum, OUTPUT_TO_SRC_MOD);

    //Set Source Filter
    //RFDIAG.SetNighthawkSrcFilter(nhBrickEnum, RF_I_FILTER_BYPASS);
    //RFDIAG.SetNighthawkSrcFilter(nhBrickEnum, RF_Q_FILTER_BYPASS);
    RFDIAG.SetNighthawkSrcFilter(nhBrickEnum, RF_I_FILTER_50MHZ_LP);
    RFDIAG.SetNighthawkSrcFilter(nhBrickEnum, RF_Q_FILTER_50MHZ_LP);

    //Set Source Path
    UnsignedS Src_SRC_1_DSA, Src_SRC_2_DSA;
    if(SourceFreq<4.4e9)
    {
        RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_GAIN_GAIN_LF); //<4.4GHz  
        SetSourceDsaAttenuation(12.0, 24.0, 0.0); //dsa1, dsa2, dsa3, these are in dB
    }
    else
    { 
        RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_GAIN_GAIN_HF); //>4.4GHz
        SetSourceDsaAttenuation(6.0, 24.0, 0.0); //dsa1, dsa2, dsa3, these are in dB
    }

    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel,  SourceFreq);
    RFDIAG.SetNighthawkSynthMsr(nhBrickEnum, MsrLevel, MeasFreq);

    //Set Receive Path 
    SetMeasureDsaAttenuation(3.0, 31.0); // IF dsa, RX dsa, these are in dB

    if(SourceFreq<1.6e9)
    {
       RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
       RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
       RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
       RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_NO_FILTER, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);  
    }
    else if(SourceFreq>=1.6e9 && SourceFreq<3.1e9)
    {
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);
    }
    else if(SourceFreq>=3.1e9)
    {
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_GAIN_GAIN, DISC_HPF_3_1_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);    
    }
    else
    {
        RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 1+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 2+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 3+PortNumIndex);
        RFDIAG.SetNighthawkRecvPath(RECV_THRU_THRU, DISC_HPF_1_6_GHZ, FE_LOOPBACK, IF_LPF_65_MHZ, 4+PortNumIndex);
    }
     
    RFDIAG.ConnectNighthawkDigIF(1+PortNumIndex);
    RFDIAG.ConnectNighthawkDigIF(2+PortNumIndex);
    RFDIAG.ConnectNighthawkDigIF(3+PortNumIndex);
    RFDIAG.ConnectNighthawkDigIF(4+PortNumIndex);
 
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow, measDigSnr;
    UnsignedS DigChan;  
    FloatS2D DigData(MaxDigChan, numPoints);
    UnsignedS numComplexPoints = numPoints*2;    
    FloatS2D DigDataComplex(MaxDigChan, numComplexPoints);
    FloatS1D FirstMeasDigPow(MaxDigChan), FirstLowPowLimit, FirstHighPowLimit;
    FloatS DSA_STEP;
    StringS dlogString; 
    
    //check IF DSA 1dB steps      
#ifdef dbstep
    for(FloatS IF_DSA_STEP=0.0;IF_DSA_STEP<32;IF_DSA_STEP++)
    {
        DSA_STEP = (IF_DSA_STEP)*4.0;
                
        RFDIAG.SetNighthawkRecvDsa(IF_DSA, 1+PortNumIndex, DSA_STEP); 
        RFDIAG.SetNighthawkRecvDsa(IF_DSA, 2+PortNumIndex, DSA_STEP); 
        RFDIAG.SetNighthawkRecvDsa(IF_DSA, 3+PortNumIndex, DSA_STEP); 
        RFDIAG.SetNighthawkRecvDsa(IF_DSA, 4+PortNumIndex, DSA_STEP);
        TIME.Wait(5e-3);
        RFDIAG.SetNighthawkRecvDsa(RX_DSA, 1+PortNumIndex, 31*4); //repeat same value to catch possible dsa gremlins
        RFDIAG.SetNighthawkRecvDsa(RX_DSA, 2+PortNumIndex, 31*4); 
        RFDIAG.SetNighthawkRecvDsa(RX_DSA, 3+PortNumIndex, 31*4); 
        RFDIAG.SetNighthawkRecvDsa(RX_DSA, 4+PortNumIndex, 31*4);
        TIME.Wait(5e-3);
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 1+PortNumIndex, 0 ); //repeat same value to catch possible dsa gremlins
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 2+PortNumIndex, 0 ); 
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 3+PortNumIndex, 0 ); 
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 4+PortNumIndex, 0 ); 
        TIME.Wait(10e-3);
        
        if(NcoFreq>0.0) //if using Digital Down converter math is complex, double the number of points.  Decimation Ration must be 2 or greater when using DDC!!!!  
            CaptureDigitizerDiagPar(DigDataComplex, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);  
        else
            CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);   
                                   
        tempTestID = testID;
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {
            testID =tempTestID;
            if(NcoFreq>0.0)
                CalcPowerFreqComplex(DigDataComplex[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, 0);
            else      
                CalcPowerFreq(DigData[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, 0, 0);

            dlogString = "LB Power IF DSA atten " + DSA_STEP/4 + "dBm" + " " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " " + dlogNHBoxString;
            if(IF_DSA_STEP==0.0){
                FirstMeasDigPow[DigChan] = MeasDigPow;
             }
            else
            {         
                lowPowLimit  = (IF_DSA_STEP) - 0.75 ;
                highPowLimit = (IF_DSA_STEP) + 0.75 ;  
                TestResult |= DLOG.Value(FirstMeasDigPow[DigChan]-MeasDigPow, lowPowLimit , highPowLimit,  "dBm", dlogString, "NullBin", TestFailed, UTL_VOID);
                d_value =MFirstMeasDigPow[DigChan]-MeasDigPow;  
                d_hilimit =highPowLimit;
                d_lolimit = lowPowLimit;
                d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
                testPin = testPinArray[DigChan+PortNumIndex];
                pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM,dlogString);

            }
        }
    }
#endif 
    //check IF DSA          
    for(FloatS IF_DSA_STEP=0.25;IF_DSA_STEP<64;IF_DSA_STEP*=2)
    {
        if(IF_DSA_STEP==0.25)
            DSA_STEP=0;
        else
            DSA_STEP = (IF_DSA_STEP)*4.0/2.0;
                
        RFDIAG.SetNighthawkRecvDsa(IF_DSA, 1+PortNumIndex, DSA_STEP); 
        RFDIAG.SetNighthawkRecvDsa(IF_DSA, 2+PortNumIndex, DSA_STEP); 
        RFDIAG.SetNighthawkRecvDsa(IF_DSA, 3+PortNumIndex, DSA_STEP); 
        RFDIAG.SetNighthawkRecvDsa(IF_DSA, 4+PortNumIndex, DSA_STEP);
        TIME.Wait(5e-3);
        RFDIAG.SetNighthawkRecvDsa(RX_DSA, 1+PortNumIndex, 31*4); //repeat same value to catch possible dsa gremlins
        RFDIAG.SetNighthawkRecvDsa(RX_DSA, 2+PortNumIndex, 31*4); 
        RFDIAG.SetNighthawkRecvDsa(RX_DSA, 3+PortNumIndex, 31*4); 
        RFDIAG.SetNighthawkRecvDsa(RX_DSA, 4+PortNumIndex, 31*4);
        TIME.Wait(5e-3);
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 1+PortNumIndex, 0 ); //repeat same value to catch possible dsa gremlins
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 2+PortNumIndex, 0 ); 
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 3+PortNumIndex, 0 ); 
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 4+PortNumIndex, 0 ); 
        TIME.Wait(10e-3);  
        
        if(NcoFreq>0.0) //if using Digital Down converter math is complex, double the number of points.  Decimation Ration must be 2 or greater when using DDC!!!!  
            CaptureDigitizerDiagPar(DigDataComplex, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);  
        else
            CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);   
                                   
        tempTestID = testID;
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {
           testID = tempTestID;
            if(NcoFreq>0.0)
                CalcPowerFreqComplex(DigDataComplex[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, 0);
            else      
                CalcPowerFreq(DigData[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, 0, 0);

            dlogString = "LB Power IF DSA atten " + DSA_STEP/4 + "dBm" + " " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " " + dlogNHBoxString;
            if(IF_DSA_STEP==0.25){
                FirstMeasDigPow[DigChan] = MeasDigPow;
             }
            else
            {
                if((IF_DSA_STEP==0.5) ||(IF_DSA_STEP==1.0)){
                    lowPowLimit  = 0.25 - 0.25/2 ;
                    highPowLimit = 0.25 + 0.25/2 ;                  
                }
                else if(IF_DSA_STEP==2.0){
                    lowPowLimit  = (DSA_STEP/4)/2 - (DSA_STEP/4)/8 - 0.05; //shift for Cpk
                    highPowLimit = (DSA_STEP/4)/2 + (DSA_STEP/4)/8 - 0.05;                  
                }		
                else
                {               
                    lowPowLimit  = (DSA_STEP/4)/2 - (DSA_STEP/4)/8 ;
                    highPowLimit = (DSA_STEP/4)/2 + (DSA_STEP/4)/8 ;    
                }
                TestResult |= DLOG.Value(FirstMeasDigPow[DigChan]-MeasDigPow, lowPowLimit , highPowLimit,  "dBm", dlogString, "NullBin", TestFailed, UTL_VOID);
                d_value =FirstMeasDigPow[DigChan]-MeasDigPow;  
                d_hilimit =highPowLimit;
                d_lolimit = lowPowLimit;
                d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
                testPin = testPinArray[DigChan+PortNumIndex];
                pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM,dlogString);



                FirstMeasDigPow[DigChan] = MeasDigPow;
            }
        }
    }
    //Set Receive Path
    SetMeasureDsaAttenuation(31.0, 3.0); // IF dsa, RX dsa, these are in dB    
    TIME.Wait(5e-3);
    
    //check RX DSA          
    for(FloatS RX_DSA_STEP=0.25;RX_DSA_STEP<64;RX_DSA_STEP*=2)
    {
        if(RX_DSA_STEP==0.25)
            DSA_STEP=0;
        else
            DSA_STEP = (RX_DSA_STEP)*4.0/2.0;
            
        RFDIAG.SetNighthawkRecvDsa(RX_DSA, 1+PortNumIndex, DSA_STEP); 
        RFDIAG.SetNighthawkRecvDsa(RX_DSA, 2+PortNumIndex, DSA_STEP); 
        RFDIAG.SetNighthawkRecvDsa(RX_DSA, 3+PortNumIndex, DSA_STEP); 
        RFDIAG.SetNighthawkRecvDsa(RX_DSA, 4+PortNumIndex, DSA_STEP);
        TIME.Wait(5e-3);
        RFDIAG.SetNighthawkRecvDsa(IF_DSA, 1+PortNumIndex, 31*4); //repeat same value to catch possible dsa gremlins
        RFDIAG.SetNighthawkRecvDsa(IF_DSA, 2+PortNumIndex, 31*4); 
        RFDIAG.SetNighthawkRecvDsa(IF_DSA, 3+PortNumIndex, 31*4); 
        RFDIAG.SetNighthawkRecvDsa(IF_DSA, 4+PortNumIndex, 31*4);
        TIME.Wait(5e-3);
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 1+PortNumIndex, 0 ); //repeat same value to catch possible dsa gremlins
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 2+PortNumIndex, 0 ); 
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 3+PortNumIndex, 0 ); 
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 4+PortNumIndex, 0 ); 
        TIME.Wait(10e-3);
        
        if(NcoFreq>0.0) //if using Digital Down converter math is complex, double the number of points.  Decimation Ration must be 2 or greater when using DDC!!!!  
            CaptureDigitizerDiagPar(DigDataComplex, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);  
        else
            CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);   
                                   
        tempTestID = testID;
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {
           testID = tempTestID;
            if(NcoFreq>0.0)
                CalcPowerFreqComplex(DigDataComplex[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, 0);
            else      
                CalcPowerFreq(DigData[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, 0, 0);

            dlogString = "LB Power RX DSA atten " + DSA_STEP/4 + "dBm" + " " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex)  + " " + dlogNHBoxString;
            if(RX_DSA_STEP==0.25){
                 FirstMeasDigPow[DigChan] = MeasDigPow;
             }
            else
            {
                if((RX_DSA_STEP==0.5) ||(RX_DSA_STEP==1.0)){
                    lowPowLimit  = 0.25 - 0.25/2 ;
                    highPowLimit = 0.25 + 0.25/2 ;                   
                }
                else if(RX_DSA_STEP==2.0){
                    lowPowLimit  = (DSA_STEP/4)/2 - (DSA_STEP/4)/8 - 0.05; //shift for Cpk
                    highPowLimit = (DSA_STEP/4)/2 + (DSA_STEP/4)/8 - 0.05;                  
                }                		
                else
                {
                    lowPowLimit  = (DSA_STEP/4)/2 - (DSA_STEP/4)/8 ;
                    highPowLimit = (DSA_STEP/4)/2 + (DSA_STEP/4)/8 ;   
                }
                TestResult |= DLOG.Value(FirstMeasDigPow[DigChan]-MeasDigPow, lowPowLimit , highPowLimit,  "dBm", dlogString, "NullBin", TestFailed, UTL_VOID);
                d_value = FirstMeasDigPow[DigChan]-MeasDigPow;  
                d_hilimit =highPowLimit;
                d_lolimit = lowPowLimit;
                d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
                testPin = testPinArray[DigChan+PortNumIndex];
                pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM,dlogString);

                FirstMeasDigPow[DigChan] = MeasDigPow;
            }
         }
    }
 
     //Set Receive Path
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 1+PortNumIndex, 0 ); 
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 2+PortNumIndex, 0 ); 
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 3+PortNumIndex, 0 ); 
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 4+PortNumIndex, 0 ); 
 
    SetMeasureDsaAttenuation(3.0, 31.0); // IF dsa, RX dsa, these are in dB
    TIME.Wait(5e-3);
    
    //check SRC_RX DSA
    for(FloatS SRC_DSA_STEP=0.25;SRC_DSA_STEP<64;SRC_DSA_STEP*=2)
    {
        if(SRC_DSA_STEP==0.25)
            DSA_STEP=0;
        else
            DSA_STEP = (SRC_DSA_STEP)*4.0/2.0;
            
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 1+PortNumIndex, DSA_STEP); 
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 2+PortNumIndex, DSA_STEP); 
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 3+PortNumIndex, DSA_STEP); 
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 4+PortNumIndex, DSA_STEP);
        TIME.Wait(5e-3);
        RFDIAG.SetNighthawkRecvDsa(RX_DSA, 1+PortNumIndex, 31*4); //repeat same value to catch possible dsa gremlins
        RFDIAG.SetNighthawkRecvDsa(RX_DSA, 2+PortNumIndex, 31*4); 
        RFDIAG.SetNighthawkRecvDsa(RX_DSA, 3+PortNumIndex, 31*4); 
        RFDIAG.SetNighthawkRecvDsa(RX_DSA, 4+PortNumIndex, 31*4);
        TIME.Wait(5e-3);
        RFDIAG.SetNighthawkRecvDsa(IF_DSA, 1+PortNumIndex, 3*4); //repeat same value to catch possible dsa gremlins
        RFDIAG.SetNighthawkRecvDsa(IF_DSA, 2+PortNumIndex, 3*4); 
        RFDIAG.SetNighthawkRecvDsa(IF_DSA, 3+PortNumIndex, 3*4); 
        RFDIAG.SetNighthawkRecvDsa(IF_DSA, 4+PortNumIndex, 3*4);
        TIME.Wait(10e-3);
        
        if(NcoFreq>0.0) //if using Digital Down converter math is complex, double the number of points.  Decimation Ration must be 2 or greater when using DDC!!!!  
            CaptureDigitizerDiagPar(DigDataComplex, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);  
        else
            CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);   
                                   
        tempTestID = testID;
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {
           testID = tempTestID;
            if(NcoFreq>0.0)
                CalcPowerFreqComplex(DigDataComplex[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, 0);
            else      
                CalcPowerFreq(DigData[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, 0, 0);
 
            dlogString = "LB Power Recv SRC DSA atten " + DSA_STEP/4 + "dBm" + " " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex)  + " " + dlogNHBoxString;
            if(SRC_DSA_STEP==0.25){
                 FirstMeasDigPow[DigChan] = MeasDigPow;
             }
            else
            {
                if((SRC_DSA_STEP==0.5) ||(SRC_DSA_STEP==1.0)){
                    lowPowLimit  = 0.25 - 0.25/2 ; 
                    highPowLimit = 0.25 + 0.25/2 + 0.05;     //.425             
                }
                else if(SRC_DSA_STEP==2.0){
                    lowPowLimit  = (DSA_STEP/4)/2 - (DSA_STEP/4)/8 - 0.05; //shift for Cpk
                    highPowLimit = (DSA_STEP/4)/2 + (DSA_STEP/4)/8 + 0.05; //shift for Cpk                 
                }		
                else
                {
                    lowPowLimit  = (DSA_STEP/4)/2 - (DSA_STEP/4)/8 ;
                    highPowLimit = (DSA_STEP/4)/2 + (DSA_STEP/4)/8 ;  
                }
                TestResult |= DLOG.Value(FirstMeasDigPow[DigChan]-MeasDigPow, lowPowLimit , highPowLimit,  "dBm", dlogString, "NullBin", TestFailed, UTL_VOID);
                d_value =FirstMeasDigPow[DigChan]-MeasDigPow;  
                d_hilimit =highPowLimit;
                d_lolimit = lowPowLimit;
                d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
                testPin = testPinArray[DigChan+PortNumIndex];
                pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM,dlogString);




                FirstMeasDigPow[DigChan] = MeasDigPow;
            }
        }
    }
 
    //check source dsa's
    //Set Source Path
    if(SourceFreq<4.4e9)
    {
        RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_GAIN_GAIN_LF); //<4.4GHz  
    }
    else
    { 
        RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_GAIN_GAIN_HF); //>4.4GHz
    }
    SetSourceDsaAttenuation(31.0, 0.0, 0.0); //dsa1, dsa2, dsa3, these are in dB
    
    //Set Receive Path 
    SetMeasureDsaAttenuation(3.0, 31.0); // IF dsa, RX dsa, these are in dB
    TIME.Wait(5e-3);
 
    //check SRC_2_DSA         
    for(FloatS SRC_DSA_STEP=0.25;SRC_DSA_STEP<64;SRC_DSA_STEP*=2)
    {
        if(SRC_DSA_STEP==0.25)
            DSA_STEP=0;
        else
            DSA_STEP = (SRC_DSA_STEP)*4.0/2.0;

        RFDIAG.SetNighthawkSrcDsa(nhBrickEnum, SRC_2     , DSA_STEP);            
        TIME.Wait(5e-3);
        RFDIAG.SetNighthawkSrcDsa(nhBrickEnum, SRC_1     , 31*4); //repeat same value to catch possible dsa gremlins   
        TIME.Wait(10e-3);

        if(NcoFreq>0.0) //if using Digital Down converter math is complex, double the number of points.  Decimation Ration must be 2 or greater when using DDC!!!!  
            CaptureDigitizerDiagPar(DigDataComplex, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);  
        else
            CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);   
                                   
        tempTestID = testID;
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {
           testID = tempTestID;
            if(NcoFreq>0.0)
                CalcPowerFreqComplex(DigDataComplex[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, 0);
            else      
                CalcPowerFreq(DigData[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, 0, 0);

            dlogString = "LB Power SRC2 DSA atten " + DSA_STEP/4 + "dBm" + " " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex)  + " " + dlogNHBoxString;
            if(SRC_DSA_STEP==0.25){
                 FirstMeasDigPow[DigChan] = MeasDigPow;
             }
            else
            {
                if((SRC_DSA_STEP==0.5) ||(SRC_DSA_STEP==1.0)){
                    lowPowLimit  = 0.25 - 0.25/2 ;
                    highPowLimit = 0.25 + 0.25/2 ;                 
                }
                else if(SRC_DSA_STEP==2.0){
                    lowPowLimit  = (DSA_STEP/4)/2 - (DSA_STEP/4)/8 - 0.05; //shift for Cpk
                    highPowLimit = (DSA_STEP/4)/2 + (DSA_STEP/4)/8 - 0.05;                  
                }		
                else
                {
                    lowPowLimit  = (DSA_STEP/4)/2 - (DSA_STEP/4)/8 ;
                    highPowLimit = (DSA_STEP/4)/2 + (DSA_STEP/4)/8 ;  
                }
                TestResult |= DLOG.Value(FirstMeasDigPow[DigChan]-MeasDigPow, lowPowLimit , highPowLimit,  "dBm", dlogString, "NullBin", TestFailed, UTL_VOID);
                d_value =FirstMeasDigPow[DigChan]-MeasDigPow;  
                d_hilimit =highPowLimit;
                d_lolimit = lowPowLimit;
                d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
                testPin = testPinArray[DigChan+PortNumIndex];
                pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM,dlogString);
                FirstMeasDigPow[DigChan] = MeasDigPow;
            }
         }
    }

    //Set Source Path
    if(SourceFreq<4.4e9)
    {
        RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_THRU_GAIN_LF); //<4.4GHz  
    }
    else
    { 
        RFDIAG.SetNighthawkSrcPath(nhBrickEnum, SRC_THRU_GAIN_HF); //>4.4GHz
    }
    SetSourceDsaAttenuation(0.0, 12.0, 0.0); //dsa1, dsa2, dsa3, these are in dB    
    
    //check SRC_1_DSA    
    for(FloatS SRC_DSA_STEP=0.25;SRC_DSA_STEP<64;SRC_DSA_STEP*=2)
    {
        if(SRC_DSA_STEP==0.25)
            DSA_STEP=0;
        else
            DSA_STEP = (SRC_DSA_STEP)*4.0/2.0;

        RFDIAG.SetNighthawkSrcDsa(nhBrickEnum, SRC_1     , DSA_STEP);            
        TIME.Wait(5e-3);
        RFDIAG.SetNighthawkSrcDsa(nhBrickEnum, SRC_2     , 12*4); //repeat same value to catch possible dsa gremlins           
        TIME.Wait(10e-3);

        if(NcoFreq>0.0) //if using Digital Down converter math is complex, double the number of points.  Decimation Ration must be 2 or greater when using DDC!!!!  
            CaptureDigitizerDiagPar(DigDataComplex, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);  
        else
            CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);   
                                   
         tempTestID = testID;
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {
           testID = tempTestID;
            if(NcoFreq>0.0)
                CalcPowerFreqComplex(DigDataComplex[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, 0);
            else      
                CalcPowerFreq(DigData[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, 0, 0);
 
            dlogString = "LB Power SRC1 DSA atten " + DSA_STEP/4 + "dBm" + " " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex)  + " " + dlogNHBoxString;
            if(SRC_DSA_STEP==0.25){
                FirstMeasDigPow[DigChan] = MeasDigPow;
             }
            else
            {
                if((SRC_DSA_STEP==0.5) ||(SRC_DSA_STEP==1.0)){
                    lowPowLimit  = 0.25 - 0.25/2 -.05;//shift for Cpk 
                    highPowLimit = 0.25 + 0.25/2 +.05;//shift for Cpk              
                }
                else if(SRC_DSA_STEP==2.0){
                    lowPowLimit  = (DSA_STEP/4)/2 - (DSA_STEP/4)/8 - 0.05; //shift for Cpk
                    highPowLimit = (DSA_STEP/4)/2 + (DSA_STEP/4)/8 + 0.05; //shift for Cpk                 
                }		
                else
                {           
                    lowPowLimit  = (DSA_STEP/4)/2 - (DSA_STEP/4)/8 ;
                    highPowLimit = (DSA_STEP/4)/2 + (DSA_STEP/4)/8 ; 
                }
                TestResult |= DLOG.Value(FirstMeasDigPow[DigChan]-MeasDigPow, lowPowLimit , highPowLimit,  "dBm", dlogString, "NullBin", TestFailed, UTL_VOID);
                d_value =FirstMeasDigPow[DigChan]-MeasDigPow;  
                d_hilimit =highPowLimit;
                d_lolimit = lowPowLimit;
                d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
                testPin = testPinArray[DigChan+PortNumIndex];
                pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM,dlogString);



                FirstMeasDigPow[DigChan] = MeasDigPow;
            }
         }
    }
  
    RFDIAG.StopNighthawkDig(nhBrickEnum);
    
    return TestResult;
}


static TMResultM LoopBackInternalParDiag(FloatS SourceFreq, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq)
{

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    double    d_value;  
    double    d_hilimit;
    double    d_lolimit;
    double    d_target;
    
    FloatM lowLimit, highLimit;
    lowLimit = IFfreq  - 0.1e6;
    highLimit = IFfreq + 0.1e6;

    FloatM snrLowLimit, snrHighLimit;
    snrLowLimit = 70;
    snrHighLimit= 150;
    
    FloatS MeasFreq  = SourceFreq-IFfreq;
    FloatS SrcLevel  = M_4DBM;
    FloatS MsrLevel  = P_5DBM;

    SetRFsource(SourceFreq, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, FE_LOOPBACK);
    if((SourceFreq>=78e6) && (SourceFreq<300e6))
    {
        SetSourceDsaAttenuation(12.0, 10.0, 6.0); //dsa1, dsa2, dsa3, these are in dB       
    }
    else if((SourceFreq>=300e6) && (SourceFreq<800e6)){
        SetSourceDsaAttenuation(12.0, 12.0, 24.0); //dsa1, dsa2, dsa3, these are in dB    
    }
    else if((SourceFreq>=800e6) && (SourceFreq<1.6e9))  {
        SetSourceDsaAttenuation(12.0, 12.0, 21.0); //dsa1, dsa2, dsa3, these are in dB
    }
    else if((SourceFreq>=1.6e9) && (SourceFreq<2.3e9)){
        SetSourceDsaAttenuation(12.0, 12.0, 12.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else if((SourceFreq>=2.3e9) && (SourceFreq<2.9e9)){
        SetSourceDsaAttenuation(12.0, 10.0, 10.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else if((SourceFreq>=2.9e9) && (SourceFreq<3.1e9)){
        SetSourceDsaAttenuation(12.0, 10.0, 6.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else if((SourceFreq>=3.1e9) && (SourceFreq<5.3e9)){
        //SetSourceDsaAttenuation(6.0, 12.0, 6.0); //dsa1, dsa2, dsa3, these are in dB    
    	SetSourceDsaAttenuation(6.0, 10.0, 6.0); //dsa1, dsa2, dsa3, these are in dB    
    }
    else{
        SetSourceDsaAttenuation(6.0, 6.0, 6.0); //dsa1, dsa2, dsa3, these are in dB
    }
 
    //Set Receive Path
    SetMeasureDsaAttenuation(12.0, 12.0); // IF dsa, RX dsa, these are in dB
    
    if(SourceFreq<1.6e9)
        ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_NO_FILTER);
    else if(SourceFreq>=1.6e9 && SourceFreq<3.1e9)
        ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);
    else if(SourceFreq>=3.1e9)
        ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);
       
    StringS dlogString;
    UnsignedS DigChan;  
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow;
    FloatS   measDigSnr;
    FloatS2D DigData(MaxDigChan, numPoints);
 
    //complex definitions
    UnsignedS numComplexPoints = numPoints*2;
    FloatS2D DigDataComplex(MaxDigChan,numComplexPoints);
    FloatS   measDigPowerComplex;
    FloatS1D   llimDdc(MaxDigChan), hlimDdc(MaxDigChan);
    
    CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);
#ifdef JAMES
        FloatS1D data = DigData[0];
        FloatS1D dataDel(data.GetSize());
        VP.PickElements(data, 1, 1, data.GetSize()-1, dataDel, 0, 1, data.GetSize());
        FloatS1D dataSum = data+dataDel;
        NH_PLOT.TimeArray("DelayTest", "testing", "blah", dataSum);
#endif


    int tempTestID = testID;
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
        testID = tempTestID;
        CalcPowerFreq(DigData[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, 0, 0);
             
        dlogString = "LB Power " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(MeasDigPow, -6.0 , 6.0,  "dBm", dlogString, "NullBin", TestFailed, UTL_VOID);
        d_value =MeasDigPow;  
        d_hilimit =6.0;
        d_lolimit = -6.0;
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM,dlogString);

        dlogString = "LB IFreq " + CONV.FloatToString(SourceFreq) + " " + "Fs " + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(MeasDigFreq, lowLimit , highLimit,  "MHz", dlogString, "NullBin", TestFailed, UTL_VOID);
        d_value =MeasDigFreq;  
        d_hilimit = highLimit[SITE_1];
        d_lolimit = lowLimit[SITE_1];
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_MEGA, DCV::DLOG_UNIT_HZ,dlogString);

       // llimDdc[DigChan] = MeasDigPow - 6.0 - 0.5;//DDC rsults should be 6dB lower than normal
        //hlimDdc[DigChan] = MeasDigPow - 6.0 + 0.5;

llimDdc[DigChan] = -12.0 ;//DDC rsults should be 6dB lower than normal
hlimDdc[DigChan] = 0.0 ;


    }

    if(NcoFreq>0.0) //if using Digital Down converter math is complex, double the number of points.  Decimation Ration must be 2 or greater when using DDC!!!!
    {    
        CaptureDigitizerDiagPar(DigDataComplex, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);  

        int tempTestID = testID;
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {
           testID = tempTestID;
            CalcPowerFreqComplex(DigDataComplex[DigChan], measDigPowerComplex, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, 0);
    
            dlogString = "LB Pow " + CONV.FloatToString(SourceFreq) + " DecRatio=" + numDecRatio + " NCOFreq=" + CONV.FloatToString(NcoFreq) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " " + dlogNHBoxString;
            TestResult |= DLOG.Value(measDigPowerComplex, llimDdc[DigChan] , hlimDdc[DigChan],  "dBm", dlogString, "NullBin", TestFailed, UTL_VOID);
            d_value =measDigPowerComplex;  
            d_hilimit = hlimDdc[DigChan];
            d_lolimit = llimDdc[DigChan];
            d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
            testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
            pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM,dlogString);

            //using DDC should be 6dB less than normal
            dlogString = "LB SNR " + CONV.FloatToString(SourceFreq) + " DecRatio=" + numDecRatio + " NCOFreq=" + CONV.FloatToString(NcoFreq) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " " + dlogNHBoxString;
            TestResult |= DLOG.Value(measDigSnr, snrLowLimit , snrHighLimit,  "dB", dlogString, "NullBin", TestFailed, UTL_VOID);   
            d_value =measDigSnr;  
            d_hilimit = snrHighLimit[SITE_1];
            d_lolimit = snrLowLimit[SITE_1];
            d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
            testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
            pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DB,dlogString);
                           
        }  
    }
 
    RFDIAG.StopNighthawkDig(nhBrickEnum);
    
    return TestResult;
}

static TMResultM LoopBackInternalParDiagPhaseNoise(FloatS SourceFreq, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, UnsignedS numDecRatio, FloatS NcoFreq){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    double    d_value;  
    double    d_hilimit;
    double    d_lolimit;
    double    d_target;
    
    FloatM lowLimit, highLimit;
    lowLimit = IFfreq  - 0.1e6;
    highLimit = IFfreq + 0.1e6;
    
    FloatM snrLowLimit, snrHighLimit;
    snrLowLimit = 70;
    snrHighLimit= 150;
    
    FloatM pnLowLimit10KHz, pnLowLimit100KHz, pnLowLimit400KHz, pnHighLimit10KHz, pnHighLimit100KHz, pnHighLimit400KHz;
    if(SourceFreq>4.4e9){
        pnLowLimit10KHz  = -110.0;
        pnHighLimit10KHz = -70.0;  
        
        pnLowLimit100KHz  = -120.0;
        pnHighLimit100KHz = -70.0;  
        
        pnLowLimit400KHz  = -140.0;
        pnHighLimit400KHz = -90.0;     
    }
    else
    {
        pnLowLimit10KHz  = -120.0;
        pnHighLimit10KHz = -70.0;  
        
        pnLowLimit100KHz  = -130.0;
        pnHighLimit100KHz = -80.0;  
        
        pnLowLimit400KHz  = -140.0;
        pnHighLimit400KHz = -90.0;          
    }

    FloatS MeasFreq  = SourceFreq-IFfreq;
    FloatS SrcLevel  = M_4DBM;
    FloatS MsrLevel  = P_5DBM;
    FloatS numUtpAvgs = 1;
    
    SetRFsource(SourceFreq, RF_I_FILTER_50MHZ_LP, RF_Q_FILTER_50MHZ_LP, FE_LOOPBACK);    
    if((SourceFreq>=78e6) && (SourceFreq<300e6)){
        SetSourceDsaAttenuation(12.0, 10.0, 6.0); //dsa1, dsa2, dsa3, these are in dB       
    }
    else if((SourceFreq>=300e6) && (SourceFreq<800e6)){
        SetSourceDsaAttenuation(12.0, 12.0, 24.0); //dsa1, dsa2, dsa3, these are in dB    
    }
    else if((SourceFreq>=800e6) && (SourceFreq<1.6e9))  {
        SetSourceDsaAttenuation(12.0, 12.0, 21.0); //dsa1, dsa2, dsa3, these are in dB
    }
    else if((SourceFreq>=1.6e9) && (SourceFreq<2.3e9)){
        SetSourceDsaAttenuation(12.0, 12.0, 12.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else if((SourceFreq>=2.3e9) && (SourceFreq<2.9e9)){
        SetSourceDsaAttenuation(12.0, 10.0, 10.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else if((SourceFreq>=2.9e9) && (SourceFreq<3.1e9)){
        SetSourceDsaAttenuation(12.0, 10.0, 6.0); //dsa1, dsa2, dsa3, these are in dB   
    }
    else if((SourceFreq>=3.1e9) && (SourceFreq<5.3e9)){
        //SetSourceDsaAttenuation(6.0, 12.0, 6.0); //dsa1, dsa2, dsa3, these are in dB    
        SetSourceDsaAttenuation(6.0, 10.0, 6.0); //dsa1, dsa2, dsa3, these are in dB    
    }
    else{
        SetSourceDsaAttenuation(6.0, 6.0, 6.0); //dsa1, dsa2, dsa3, these are in dB
    }
 
    //Set Receive Path
    SetMeasureDsaAttenuation(12.0, 12.0); // IF dsa, RX dsa, these are in dB
    
    if(SourceFreq<1.6e9)
        ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_NO_FILTER);
    else if(SourceFreq>=1.6e9 && SourceFreq<3.1e9)
        ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_1_6_GHZ);
    else if(SourceFreq>=3.1e9)
        ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, RECV_GAIN_GAIN, IF_LPF_65_MHZ, DISC_HPF_3_1_GHZ);
       
    StringS dlogString;
    UnsignedS DigChan;  
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow;
    FloatS   measDigSnr;
    FloatS2D DigData(MaxDigChan, numPoints);
 
    //complex definitions
    UnsignedS numComplexPoints = numPoints*2;
    FloatS2D DigDataComplex(MaxDigChan,numComplexPoints);
    FloatS   measDigPowerComplex;
    FloatS1D   llimDdc(MaxDigChan), hlimDdc(MaxDigChan);
    
    UnsignedS numPhaseNoiseFreqs = 3;
    FloatS1D PhaseNoiseResults(numPhaseNoiseFreqs);
    FloatS1D OffsetFreqArray(numPhaseNoiseFreqs);// = {10KHz, 100KHz, 400KHz};
    OffsetFreqArray[0] = 10e3;
    OffsetFreqArray[1] = 100e3;
    OffsetFreqArray[2] = 400e3;
    
    FloatS1D IntPhaseNoiseResults(2);   
    FloatS1D IntOffsetFreqArray(2); //start and end frequencies for integrated phase noise measurement
    IntOffsetFreqArray[0] = 10e3;
    IntOffsetFreqArray[1] = 500e3;

    TIME.Wait(10e-3);    
    CaptureDigitizerDiagPar(DigData, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);


    int tempTestID = testID;
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
       testID = tempTestID;
        CalcPowerFreq(DigData[DigChan], MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, 0, 0);
             
        dlogString = "LB Power " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " SRC_GAIN_GAIN" + " RECV_GAIN_GAIN" + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(MeasDigPow, -6.0 , 6.0,  "dBm", dlogString, "NullBin", TestFailed, UTL_VOID);
        d_value =MeasDigPow;  
        d_hilimit = 6.0;
        d_lolimit = -6.0;
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM,dlogString);
       //llimDdc[DigChan] = MeasDigPow - 6.0 - 0.5;//DDC rsults should be 6dB lower than normal
        //hlimDdc[DigChan] = MeasDigPow - 6.0 + 0.5;

        llimDdc[DigChan] = -12.0;//DDC rsults should be 6dB lower than normal
        hlimDdc[DigChan] = 0.0;


        
        PhaseNoiseResults = EVM.PhaseNoiseCalc(DigData[DigChan], Fs, MeasDigFreq, 10e3, OffsetFreqArray, true, 3);
        dlogString = "LB PhaseNoise Offset=" + CONV.FloatToString(OffsetFreqArray[0]) + " " + CONV.FloatToString(SourceFreq) + " DecRatio=" + numDecRatio + " " + "Fs=" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " SRC_GAIN_GAIN" + " RECV_GAIN_GAIN"  + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(FloatS(PhaseNoiseResults[0]), pnLowLimit10KHz , pnHighLimit10KHz,  "dBc/Hz", dlogString, "NullBin", TestFailed, UTL_VOID);
        d_value =FloatS(PhaseNoiseResults[0]);  
        d_hilimit =pnHighLimit10KHz[SITE_1];
        d_lolimit = pnLowLimit10KHz[SITE_1];
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DB,dlogString);





        dlogString = "LB PhaseNoise Offset=" + CONV.FloatToString(OffsetFreqArray[1]) + " " + CONV.FloatToString(SourceFreq) + " DecRatio=" + numDecRatio + " " + "Fs=" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " SRC_GAIN_GAIN" + " RECV_GAIN_GAIN"  + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(FloatS(PhaseNoiseResults[1]), pnLowLimit100KHz , pnHighLimit100KHz,  "dBc/Hz", dlogString, "NullBin", TestFailed, UTL_VOID);
        d_value =FloatS(PhaseNoiseResults[1]);  
        d_hilimit =pnHighLimit100KHz[SITE_1];
        d_lolimit = pnLowLimit100KHz[SITE_1];
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DB,dlogString);







        dlogString = "LB PhaseNoise Offset=" + CONV.FloatToString(OffsetFreqArray[2]) + " " + CONV.FloatToString(SourceFreq) + " DecRatio=" + numDecRatio + " " + "Fs=" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " SRC_GAIN_GAIN" + " RECV_GAIN_GAIN"  + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(FloatS(PhaseNoiseResults[2]), pnLowLimit400KHz , pnHighLimit400KHz,  "dBc/Hz", dlogString, "NullBin", TestFailed, UTL_VOID);
        d_value =FloatS(PhaseNoiseResults[2]);  
        d_hilimit =pnHighLimit400KHz[SITE_1];
        d_lolimit = pnLowLimit400KHz[SITE_1];
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DB,dlogString);



        //dlogString = "LB IFreq " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex);
        //TestResult |= DLOG.Value(MeasDigFreq, lowLimit , highLimit,  "MHz", dlogString, "NullBin", TestFailed, UTL_VOID);

        IntPhaseNoiseResults = EVM.PhaseNoiseCalc(DigData[DigChan], Fs, MeasDigFreq, 10e3, IntOffsetFreqArray, true, 4);
        dlogString = "LB Integrated PhaseNoise Start=" + CONV.FloatToString(IntOffsetFreqArray[0]) + " Stop=" + CONV.FloatToString(IntOffsetFreqArray[1]) + " " + CONV.FloatToString(SourceFreq) + " DecRatio=" + numDecRatio + " " + "Fs=" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " SRC_GAIN_GAIN" + " RECV_GAIN_GAIN" + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(FloatS(IntPhaseNoiseResults[1]), 0.0 , 2.0,  "Deg", dlogString, "NullBin", TestFailed, UTL_VOID);
        d_value =FloatS(IntPhaseNoiseResults[1]);  
        d_hilimit = 2.0;
        d_lolimit = 0.0 ;
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DEGREE,dlogString);

    }

    if(NcoFreq>0.0) //if using Digital Down converter math is complex, double the number of points.  Decimation Ration must be 2 or greater when using DDC!!!!
    {    
        CaptureDigitizerDiagPar(DigDataComplex, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);  


    int tempTestID = testID;


        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {
           testID = tempTestID;

           CalcPowerFreqComplex(DigDataComplex[DigChan], measDigPowerComplex, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, 0);
    
           dlogString = "LB Pow " + CONV.FloatToString(SourceFreq) + " DecRatio=" + numDecRatio + " NCOFreq=" + CONV.FloatToString(NcoFreq) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " SRC_GAIN_GAIN" + " RECV_GAIN_GAIN"  + " " + dlogNHBoxString;
            TestResult |= DLOG.Value(measDigPowerComplex, llimDdc[DigChan] , hlimDdc[DigChan],  "dBm", dlogString, "NullBin", TestFailed, UTL_VOID); //using DDC should be 6dB less than normal
            d_value =measDigPowerComplex;  
            d_hilimit =hlimDdc[DigChan];
            d_lolimit = llimDdc[DigChan];
            d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
            testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
            pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM,dlogString);







            dlogString = "LB SNR " + CONV.FloatToString(SourceFreq) + " DecRatio=" + numDecRatio + " NCOFreq=" + CONV.FloatToString(NcoFreq) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " SRC_GAIN_GAIN" + " RECV_GAIN_GAIN"  + " " + dlogNHBoxString;
            TestResult |= DLOG.Value(measDigSnr, snrLowLimit , snrHighLimit,  "dB", dlogString, "NullBin", TestFailed, UTL_VOID);     
            d_value =measDigSnr;  
            d_hilimit =snrHighLimit[SITE_1];
            d_lolimit = snrLowLimit[SITE_1];
            d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
            testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
            pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DB,dlogString);

        }  
    }
 
    RFDIAG.StopNighthawkDig(nhBrickEnum);
    
    return TestResult;
}


static void      CalcTHD(FloatS1D DigData, FloatS &measDigTHD, FloatS IFfreq, FloatS digFs, UnsignedS dignumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, UnsignedS awgInterpolationRatio){
    FloatS   ResBW      = (digFs/numDecRatio)/dignumPoints;
    FloatS   CarrierBin = IFfreq/ResBW;
    FloatS1D MeasDigSpectrum(dignumPoints/2+1);
    FloatS1D MeasDigPFFT;
    
    MeasDigPFFT     = MATH.PowerFFT(DigData);
    //MeasDigSpectrum = MATH.Log(MeasDigPFFT+(1.0*10e-18))*10.0;    
          
    FloatS harmPow = (MeasDigPFFT[CarrierBin*2]+MeasDigPFFT[CarrierBin*3]+MeasDigPFFT[CarrierBin*5]+MeasDigPFFT[CarrierBin*7]);
    measDigTHD = CONV.VoltsTodBm((harmPow/MeasDigPFFT[CarrierBin])/2+(1.0*10e-18), 50.0);    
}

static void      CalcPowerFreq(FloatS1D DigData, FloatS &measPow, FloatS &measFreq, FloatS &measDigSnr, FloatS IFfreq, FloatS digFs, UnsignedS dignumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, UnsignedS awgInterpolationRatio){
    FloatS   ResBW      = (digFs/numDecRatio)/dignumPoints;
    FloatS   CarrierBin = IFfreq/ResBW;
    FloatS1D MeasDigSpectrum(dignumPoints/2+1);
    FloatS1D MeasDigPFFT;

    //DigData    *= MATH.RosenfeldWindow(NumPoints);
    //MeasDigPFFT = MATH.PowerFFT(DigData*MATH.RosenfeldWindow(NumPoints))+(1.0*10e-18);
    MeasDigPFFT     = MATH.PowerFFT(DigData);
    //MeasDigSpectrum = MATH.Log(MeasDigPFFT+(1.0*10e-18))*10.0;    
    
    //MeasDigPow = MATH.Sum(MeasDigPFFT.Slice(CarrierBin-3, CarrierBin+3));   //Summed power Vpk^2
    //MeasDigPow = CONV.VoltsTodBm(MATH.Sqrt(MATH.Sum(MeasDigPFFT.Slice(CarrierBin-3, CarrierBin+3))/2.0)+(1.0*10e-18), 50.0);
    //std::cout<<"Power "<<dec<<MeasDigPow<<std::endl;    
    //MeasDigFreq = MATH.MeasureFrequency(DigData,Fs,0Hz,FreqArray);
    //std::cout<<"Freq  "<<dec<<MeasDigFreq[0]<<std::endl; 
    
    MeasureFrequencyResultsS MeasDigResults;   
    MeasDigResults = MATH.MeasureFrequency(DigData,digFs/double(numDecRatio),0);  
    measFreq   = MeasDigResults.InterpolatedFrequencyOfTheCarrier;
    measPow    = CONV.VoltsTodBm(MeasDigResults.InterpolatedCarrierMagnitudeRMS+(1.0*10e-18), 50.0);
    measDigSnr = CONV.VoltsTodBm(((MeasDigPFFT[CarrierBin])/(MATH.Sum(MeasDigPFFT.Slice(CarrierBin+1,dignumPoints/2))))/2+(1.0*10e-18), 50.0);    
    //FloatS harmPow = (MeasDigPFFT[CarrierBin*2]);
    //measDigSnr = CONV.VoltsTodBm((harmPow/MeasDigPFFT[CarrierBin])/2+(1.0*10e-18), 50.0);    
    //std::cout<<"Power  "<<dec<<MeasDigResults.InterpolatedCarrierMagnitudeRMS<<std::endl; 
    //std::cout<<"Freq   "<<dec<<MeasDigResults.InterpolatedFrequencyOfTheCarrier[<<std::endl; 

//Calculating Power the good'ol way with Cadence
//     ifSpectrum[si] = power_fft(measArray[si,1:samples_used])
//     ifSignal[si]   = ifSpectrum[si,bin+1]+1.0e-12
//     pout1[si]      = 10.0 * log (ifSignal[si]*10.0)
//     pout1[si]      = volts_to_dbm (sqr(ifSignal[si]/2.0), 50.0)
//     pout1[si]      = 20.0 * log(sqr(ifSignal[si]/2.0)/(1.0/sqr(20.0)))
}

static void      CalcPowerFreqComplex(FloatS1D DigDataComplex, FloatS &measPow, FloatS &measFreq, FloatS &measDigSnr, FloatS IFfreq, FloatS digFs, UnsignedS dignumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, UnsignedS awgInterpolationRatio){
    FloatS   ResBW      = (digFs/numDecRatio)/dignumPoints;
    FloatS   CarrierBin = IFfreq/ResBW;
    FloatS1D MeasDigPFFTComplex;
    FloatS   ddcBin;
    UnsignedS startBin, stopBin;
    
    if((IFfreq-NcoFreq)>=0.0)
    {
        ddcBin = (IFfreq-NcoFreq)/ResBW;
        startBin = unsigned(ddcBin) + 1;
        stopBin  = dignumPoints/2;
    }
    else
    {
        ddcBin = dignumPoints - (MATH.Abs(IFfreq-NcoFreq)/ResBW);
        startBin = (dignumPoints/2) + 1; 
        stopBin  = unsigned(ddcBin) - 1;
    }
    
    MeasDigPFFTComplex     = MATH.ComplexPowerFFT(DigDataComplex);  
    measPow                = CONV.VoltsTodBm(MATH.Sqrt(MeasDigPFFTComplex[ddcBin]/(FloatS)2.0)+(1.0*10e-18), 50.0);
//    measDigSnr = CONV.VoltsTodBm(((MeasDigPFFTComplex[ddcBin])/((MATH.Sum(MeasDigPFFTComplex.Slice(ddcBin+1,numPoints-1)))/((numPoints/2)-1)))+(1.0*10e-18), 50.0);

//    measDigSnr = CONV.VoltsTodBm((MeasDigPFFTComplex[ddcBin])/(MATH.Sum(MeasDigPFFTComplex.Slice(ddcBin+1,dignumPoints/2)))+(1.0*10e-18), 50.0);
    measDigSnr = CONV.VoltsTodBm((MeasDigPFFTComplex[ddcBin])/(MATH.Sum(MeasDigPFFTComplex.Slice(startBin,stopBin)))+(1.0*10e-18), 50.0);
}





static StringS GetRecvGainString(RFNHRecvGainS recvGain){
    if(recvGain==RECV_THRU_GAIN)  
        return "RECV_THRU_GAIN";
    else if(recvGain==RECV_GAIN_THRU)
        return "RECV_GAIN_THRU";
    else if(recvGain==RECV_THRU_THRU)  
         return "RECV_THRU_THRU";
    else if(recvGain==RECV_GAIN_GAIN)  
         return "RECV_GAIN_GAIN";  
    else
        return "No RECV String Defined";
}

static StringS GetSrcString(RFNHSourcePathS sourcePath){   
    if(sourcePath==SRC_THRU_GAIN_LF)
        return "SRC_THRU_GAIN_LF";
    else if(sourcePath==SRC_GAIN_GAIN_LF)
        return "SRC_GAIN_GAIN_LF";
    else if(sourcePath==SRC_THRU_GAIN_HF)
        return "SRC_THRU_GAIN_HF";
    else if(sourcePath==SRC_GAIN_GAIN_HF)
        return "SRC_GAIN_GAIN_HF";
    else if(sourcePath==SRC_THRU_THRU)
        return "SRC_THRU_THRU";
    else
        return "No SRC String Defined";
}

static StringS GetRecvIFFilterString(RFNHRecvIFFilterS recvIfFilter){
    if(recvIfFilter==IF_LPF_65_MHZ)
        return "IF_LPF_65_MHZ";
    else if(recvIfFilter==IF_LPF_200_MHZ)
        return "IF_LPF_200_MHZ";
    else
        return "No RECV IF Filter String Defined";
 }        
    
static StringS GetRecvDiscString(RFNHRecvDiscS recvDisc){
    if(recvDisc==DISC_NO_FILTER)
        return "DISC_NO_FILTER";
    else if(recvDisc==DISC_HPF_1_6_GHZ)
        return "DISC_HPF_1_6_GHZ";
    else if(recvDisc==DISC_HPF_3_1_GHZ)
        return "DISC_HPF_3_1_GHZ";
    else
        return "No RECV Disc String Defined";
}     
      



static TMResultM LoopBackInternalSingle(FloatS SourceFreq, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, RFNHSourcePathS sourcePath, RFNHSourceFilterS sourceFilterI, RFNHSourceFilterS sourceFilterQ, RFNHRecvGainS recvGain, RFNHRecvIFFilterS recvIfFilter, RFNHRecvDiscS recvDisc  ){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
    double    d_value;  
    double    d_hilimit;
    double    d_lolimit;
    double    d_target;

    FloatS MeasFreq  = SourceFreq-IFfreq;
    FloatS SrcLevel  = M_4DBM;
    FloatS MsrLevel  = P_5DBM;
 
    FloatM freqLowLimit, freqHighLimit, powLowLimit, powHighLimit;
    freqLowLimit  = IFfreq - 0.1e6;
    freqHighLimit = IFfreq + 0.1e6;
    powLowLimit   = -6.0;
    powHighLimit  =  6.0;
 

    StringS srcString, rcvString, recvDiscString, recvIFFilterString;
    srcString = GetSrcString(sourcePath);
    rcvString = GetRecvGainString(recvGain);
    recvDiscString = GetRecvDiscString(recvDisc);
    recvIFFilterString = GetRecvIFFilterString(recvIfFilter);

    if((recvGain==RECV_THRU_GAIN) || (recvGain==RECV_GAIN_THRU))//gain-thru, thru-gain
    {  
        if(SourceFreq<4.4e9)
        {
            powLowLimit   -= 16;
            powHighLimit  -= 16;
        }
        else
        {
            powLowLimit   -= 16; //13;
            powHighLimit  -= 16; //13;       
        }
    }
    else if(recvGain==RECV_THRU_THRU)//thru-thru
    {
         if(SourceFreq<4.4e9)
        {
            powLowLimit   -= 16*2;
            powHighLimit  -= 16*2;
        }
        else
        {
            powLowLimit   -= 13*2;
            powHighLimit  -= 13*2;       
        }   
    }
  
    if((sourcePath==SRC_THRU_GAIN_LF) || (sourcePath==SRC_THRU_GAIN_HF)) //Thru-Gain
    {
        if(SourceFreq<4.4e9)
        {
            powLowLimit   -= 20;
            powHighLimit  -= 20;    
        }
        else
        {
            powLowLimit   -= 12; //15;
            powHighLimit  -= 12; //15;            
        }
    }
    else if(sourcePath==SRC_THRU_THRU) //Thru-Thru
    {
         if(SourceFreq<4.4e9)
        {
            powLowLimit   -= 25*2;
            powHighLimit  -= 20*2;    
        }
        else
        {
            powLowLimit   -= 22*2;
            powHighLimit  -= 18*2; //12*2;            
        }     
    }

    //set awg dc output to optimal level for source modulator
    FloatS VoltsOutI, VoltsOutQ;
    SetAwgDcOutput(200e-3, 200e-3, VoltsOutI, VoltsOutQ, MainDAC);
       
    RFDIAG.SetNighthawkAwgPath(nhBrickEnum, OUTPUT_TO_SRC_MOD);
    RFDIAG.SetNighthawkSynthSrc(nhBrickEnum, SrcLevel, SourceFreq);

    RFDIAG.SetNighthawkSrcFilter(nhBrickEnum, sourceFilterI);
    RFDIAG.SetNighthawkSrcFilter(nhBrickEnum, sourceFilterQ);
    UnsignedS Recv_RX_DSA, Recv_IF_DSA, Recv_SRC_DSA; 
    if(SourceFreq<4.4e9)
    {
        RFDIAG.SetNighthawkSrcPath(nhBrickEnum, sourcePath); //<4.4GHz
        if(SourceFreq<1.0e9)    
        {
            //Set Receive Path DSA
            Recv_SRC_DSA = 84; //96;    
            SetSourceDsaAttenuation(12, 12.0, 21.0); //dsa1, dsa2, dsa3, these are in dB
        }
        else
        {
            Recv_SRC_DSA = 36; //64;  
            SetSourceDsaAttenuation(12, 12.0, 9.0); //dsa1, dsa2, dsa3, these are in dB
        }       
        //set RX Path DSA
        Recv_RX_DSA = 48;
        //Set IF Path DSA
        Recv_IF_DSA = 48;
    }
    else
    {  
        RFDIAG.SetNighthawkSrcPath(nhBrickEnum, sourcePath); //>4.4GHz
         //Set Receive source dsa 
        UnsignedS Recv_SRC_DSA = 48; //96; 
        SetSourceDsaAttenuation(12, 10.0, 12); //dsa1, dsa2, dsa3, these are in dB
        //Set RX Path DSA
        Recv_RX_DSA = 48;
        //Set IF Path DSA
        Recv_IF_DSA = 48; 
    }

    ConnectRFmeasure(SourceFreq, IFfreq, FE_LOOPBACK, recvGain, recvIfFilter, recvDisc);

    /* setup DIG variables */
    FloatS   ResBW      = (Fs/numDecRatio)/numPoints;
    FloatS   CarrierBin = IFfreq/ResBW;
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow;
    FloatS1D MeasDigSpectrum(numPoints/2+1);
    FloatS1D MeasDigPFFT(numPoints/2+1);
    FloatS1D DigData(numPoints);
    FloatS1D FreqArray(numPoints);
    FloatS1D DigSimData(numPoints);
    StringS dlogString;
    UnsignedS DigChan; 
    double *dummydig;
    double *digptr;
    DigData.GetPointers(digptr, dummydig);
 
    //complex definitions
    UnsignedS numComplexPoints = numPoints*2;
    FloatS2D DigDataComplex(MaxDigChan, numComplexPoints);
    FloatS1D MeasDigPFFTComplex(numComplexPoints/2+1);
    FloatS1D MeasDigSpectrumComplex(numComplexPoints/2+1);
    FloatS   measDigPowerComplex, measDigSnr;
    //FloatS1D   llimDdc(MaxDigChan), hlimDdc(MaxDigChan);
    FloatM llimDdc, hlimDdc;
    double *dummydigcomplex;
    double *digptrcomplex;
    DigDataComplex.GetPointers(digptrcomplex, dummydigcomplex);
    FloatS ddcBin = MATH.Abs(IFfreq-NcoFreq)/ResBW;

    FloatS1D hack(DigData.GetSize());    
    FloatS1D hackcomplex(DigDataComplex.GetSize());    
       
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 1+PortNumIndex, 127);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 2+PortNumIndex, 127);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 3+PortNumIndex, 127);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 4+PortNumIndex, 127);

    SetMeasureDsaAttenuation(31.75, 31.75); // IF dsa, RX dsa, these are in dB

    int tempTestID = testID;
    for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
    {
        testID = tempTestID;
        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, DigChan+1+PortNumIndex, Recv_SRC_DSA);
        RFDIAG.SetNighthawkRecvDsa(RX_DSA,  DigChan+1+PortNumIndex, Recv_RX_DSA);
        RFDIAG.SetNighthawkRecvDsa(IF_DSA,  DigChan+1+PortNumIndex, Recv_IF_DSA);
        TIME.Wait(5e-3);
 
        CaptureDigitizerDiag(DigData, DigChan, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);           
        CalcPowerFreq(DigData, MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, 0, 1);
       
        dlogString = "LB Power " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex)  + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(MeasDigPow, powLowLimit , powHighLimit,  "dBm", dlogString, "NullBin", TestFailed, UTL_VOID);
        d_value =MeasDigPow;  
        d_hilimit =powHighLimit[SITE_1];
        d_lolimit = powLowLimit[SITE_1];
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM,dlogString);




        dlogString = "LB IFreq " + CONV.FloatToString(SourceFreq) + " " + "Fs" + CONV.FloatToString(Fs) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " " + dlogNHBoxString;
        TestResult |= DLOG.Value(MeasDigFreq, freqLowLimit , freqHighLimit,  "MHz", dlogString, "NullBin", TestFailed, UTL_VOID);
        d_value =MeasDigFreq;  
        d_hilimit =freqHighLimit[SITE_1];
        d_lolimit = freqLowLimit[SITE_1];
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
        testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
        pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_MEGA, DCV::DLOG_UNIT_HZ,dlogString);



        //llimDdc[DigChan] = MeasDigPow - 6.0 - 0.5;//DDC rsults should be 6dB lower than normal
        //hlimDdc[DigChan] = MeasDigPow - 6.0 + 0.5;
        llimDdc = powLowLimit - 6.0 ;//DDC rsults should be 6dB lower than normal
        hlimDdc = powHighLimit - 6.0;

        RFDIAG.SetNighthawkRecvDsa(SRC_DSA, DigChan+1+PortNumIndex, 127);
        RFDIAG.SetNighthawkRecvDsa(RX_DSA,  DigChan+1+PortNumIndex, 127);
        RFDIAG.SetNighthawkRecvDsa(IF_DSA,  DigChan+1+PortNumIndex, 127);
    }

    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 1+PortNumIndex, Recv_SRC_DSA);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 2+PortNumIndex, Recv_SRC_DSA);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 3+PortNumIndex, Recv_SRC_DSA);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 4+PortNumIndex, Recv_SRC_DSA);

    SetMeasureDsaAttenuation(Recv_IF_DSA/4, Recv_RX_DSA/4); // IF dsa, RX dsa, these are in dB

    if(NcoFreq>0.0) //if using Digital Down converter math is complex, double the number of points.  Decimation Ration must be 2 or greater when using DDC!!!!
    {    
        CaptureDigitizerDiagPar(DigDataComplex, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);  
        tempTestID = testID;
        for(DigChan=0; DigChan<MaxDigChan; ++DigChan)
        {
            testID = tempTestID;
            CalcPowerFreqComplex(DigDataComplex[DigChan], measDigPowerComplex, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, 0);
                 
            dlogString = "LB Pow "+ CONV.FloatToString(SourceFreq) + " DDC " + numDecRatio + " NCOFreq " + CONV.FloatToString(NcoFreq) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " " + dlogNHBoxString;
            //TestResult |= DLOG.Value(measDigPowerComplex, llimDdc[DigChan] ,hlimDdc[DigChan],  "dBm", dlogString, "NullBin", TestFailed, UTL_VOID); //using DDC should be 6dB less than normal
            TestResult |= DLOG.Value(measDigPowerComplex, llimDdc , hlimDdc, "dBm", dlogString, "NullBin", TestFailed, UTL_VOID); //using DDC should be 6dB less than normal
            d_value = measDigPowerComplex;  
            d_hilimit = hlimDdc[SITE_1];
            d_lolimit = llimDdc[SITE_1];
            d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
            testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
            pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DBM,dlogString);




            dlogString = "LB SNR "+ CONV.FloatToString(SourceFreq) + " DDC " + numDecRatio + " NCOFreq " + CONV.FloatToString(NcoFreq) + " " + CONV.UnsignedToString((unsigned)DigChan+1+PortNumIndex) + " " + dlogNHBoxString;
            TestResult |= DLOG.Value(measDigSnr, 50 , 150,  "dB", dlogString, "NullBin", TestFailed, UTL_VOID); 
            d_value =measDigSnr;  
            d_hilimit =150;
            d_lolimit = 50;
            d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
            testPin = testPinArray[(unsigned)DigChan + PortNumIndex];
            pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_DB,dlogString);

        }  
    }
 
    RFDIAG.StopNighthawkDig(nhBrickEnum);
 
    return TestResult;

}

static FloatS MeasureRFpower(UnsignedS DigChan, FloatS IFfreq, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq){

   /* setup DIG variables */
    FloatS   ResBW      = (Fs/numDecRatio)/numPoints;
    FloatS   CarrierBin = IFfreq/ResBW;
    FloatS   MeasDigFreq;
    FloatS   MeasDigPow;
    FloatS1D DigData(numPoints);
    double *dummydig;
    double *digptr;
    DigData.GetPointers(digptr, dummydig);
 
    //complex definitions
    UnsignedS numComplexPoints = numPoints*2;
    FloatS1D DigDataComplex(numComplexPoints);
    FloatS   measDigPowerComplex, measDigSnr;
    double *dummydigcomplex;
    double *digptrcomplex;
    DigDataComplex.GetPointers(digptrcomplex, dummydigcomplex);
 
    if(NcoFreq==0.0){
        CaptureDigitizerDiag(DigData, DigChan-1, Fs, numPoints, numUtpAvgs, numDecRatio, 0, false);           
        CalcPowerFreq(DigData, MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, 0, 1);
    }     
    else//if using Digital Down converter math is complex, double the number of points.  Decimation Ration must be 2 or greater when using DDC!!!!
    {    
        CaptureDigitizerDiag(DigDataComplex, DigChan-1, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, false);                                    
        CalcPowerFreqComplex(DigDataComplex, MeasDigPow, MeasDigFreq, measDigSnr, IFfreq, Fs, numPoints, numUtpAvgs, numDecRatio, NcoFreq, 0);                
    }
 
    RFDIAG.StopNighthawkDig(nhBrickEnum);
    
    return MeasDigPow;

}


static TMResultM CheckBoardInfo(void){
    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;


    StringS dlogString;
    FloatS  dlogValue;
     StringS AwgPartNumber, AwgSerialNumber, AwgRevision;
    StringS SynPartNumber, SynSerialNumber, SynRevision;
    StringS SrcPartNumber, SrcSerialNumber, SrcRevision;
    StringS RecvPartNumber, RecvSerialNumber, RecvRevision;
    StringS DigPartNumber, DigSerialNumber, DigRevision;
    StringS ClockBoardPartNumber, ClockBoardSerialNumber, ClockBoardRevision;
    StringS LedBoardPartNumber, LedBoardSerialNumber, LedBoardRevision;

    //std::cout<<"\tNighthawk Brick "<<dec<<nhBrickEnum<<std::endl;


    pDatalogger->DLogTestMessage(0," ");
   RFDIAG.GetNighthawkAWGBoardInfo(nhBrickEnum, AwgPartNumber, AwgSerialNumber, AwgRevision);
   pDatalogger->DLogTestMessage(0,"\tNighthawk AWG Part Number " + AwgPartNumber);
   pDatalogger->DLogTestMessage(0,"\tNighthawk AWG Serial Number " + AwgSerialNumber);
   pDatalogger->DLogTestMessage(0,"\tNighthawk AWG Revision " + AwgRevision);




    pDatalogger->DLogTestMessage(0," "); 
    RFDIAG.GetNighthawkSynBoardInfo(nhBrickEnum, SynPartNumber, SynSerialNumber, SynRevision);
    pDatalogger->DLogTestMessage(0,"\tNighthawk Synthesizer Part   Number " + SynPartNumber);    
    pDatalogger->DLogTestMessage(0,"\tNighthawk Synthesizer Serial Number " + SynSerialNumber);    
    pDatalogger->DLogTestMessage(0,"\tNighthawk Synthesizer Revision      " + SynRevision);    

    pDatalogger->DLogTestMessage(0," "); 
	  RFDIAG.GetNighthawkSrcBoardInfo(nhBrickEnum, SrcPartNumber, SrcSerialNumber, SrcRevision);
    pDatalogger->DLogTestMessage(0,"\tNighthawk Source      Part   Number " + SrcPartNumber);    
    pDatalogger->DLogTestMessage(0,"\tNighthawk Source      Serial Number " + SrcSerialNumber);    
    pDatalogger->DLogTestMessage(0,"\tNighthawk Source      Revision      " + SrcRevision);    

    pDatalogger->DLogTestMessage(0," "); 
	  RFDIAG.GetNighthawkRecvBoardInfo(nhBrickEnum, RecvPartNumber, RecvSerialNumber, RecvRevision);
    pDatalogger->DLogTestMessage(0,"\tNighthawk Receive     Part   Number " + RecvPartNumber);    
    pDatalogger->DLogTestMessage(0,"\tNighthawk Receive     Serial Number " + RecvSerialNumber);    
    pDatalogger->DLogTestMessage(0,"\tNighthawk Receive     Revision      " + RecvRevision);    

    pDatalogger->DLogTestMessage(0," "); 
    RFDIAG.GetNighthawkDigBoardInfo(nhBrickEnum, DigPartNumber, DigSerialNumber, DigRevision);
    pDatalogger->DLogTestMessage(0,"\tNighthawk Digitizer   Part   Number " + DigPartNumber);    
    pDatalogger->DLogTestMessage(0,"\tNighthawk Digitizer   Serial Number " + DigSerialNumber);    
    pDatalogger->DLogTestMessage(0,"\tNighthawk Digitizer   Revision      " + DigRevision);    


   pDatalogger->DLogTestMessage(0," "); 
   RFDIAG.GetNighthawkClockBoardInfo(nhBrickEnum, ClockBoardPartNumber, ClockBoardSerialNumber, ClockBoardRevision);
   pDatalogger->DLogTestMessage(0,"\tNighthawk ClockBoard Part Number " + ClockBoardPartNumber);
   pDatalogger->DLogTestMessage(0,"\tNighthawk ClockBoard Serial Number " + ClockBoardSerialNumber);
   pDatalogger->DLogTestMessage(0,"\tNighthawk ClockBoard Revision " + ClockBoardRevision);

   pDatalogger->DLogTestMessage(0," "); 
   RFDIAG.GetNighthawkLEDBoardInfo(nhBrickEnum, LedBoardPartNumber, LedBoardSerialNumber, LedBoardRevision);
   pDatalogger->DLogTestMessage(0,"\tNighthawk LED Board Part Number " + LedBoardPartNumber);
   pDatalogger->DLogTestMessage(0,"\tNighthawk LED Board Serial Number " + LedBoardSerialNumber);
   pDatalogger->DLogTestMessage(0,"\tNighthawk LED Board Revision " + LedBoardRevision);
   pDatalogger->DLogTestMessage(0," "); 













    return TestResult; 
}

static TMResultM NighthawkReadPowerStats(void){


   StringS rfTitle = "RFNH Check Power Stats";
   pDatalogger->DLogTestTitle( rfTitle );
   testID = checkReadPwrStats_BaseTestID;




   TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;
        double    d_value;  
    double    d_hilimit;
    double    d_lolimit;
    double    d_target;

    StringS dlogString;
    FloatS  dlogValue;

    FloatS1D max16046VoltageMonitorResults(12,0);
    RFDIAG.GetNighthawkPowerStats(nhBrickEnum, max16046VoltageMonitorResults);

    pDatalogger->DLogTestMessage(0,"NH Baseboard Regulated Voltages via Voltage Monitor  "+nhBrickEnum);

    dlogString = "P0p9V_MON MAX16046 " + dlogNHBoxString;
    dlogValue  = max16046VoltageMonitorResults[0];
    TestResult |= DLOG.Value(dlogValue, 0.850 , 0.945,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);
    d_value =dlogValue;  
    d_hilimit =0.945;
    d_lolimit =  0.850;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    dlogString = "P1p0V_MON MAX16046 "+ dlogNHBoxString;
    dlogValue  = max16046VoltageMonitorResults[1];
    TestResult |= DLOG.Value(dlogValue, 0.95 , 1.05,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);
    d_value =dlogValue;  
    d_hilimit =1.05;
    d_lolimit =  0.95;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

   
    dlogString = "P2p5V_MON MAX16046 "+ dlogNHBoxString;
    dlogValue  = max16046VoltageMonitorResults[2];
    TestResult |= DLOG.Value(dlogValue, 2.375 , 2.625,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);
    d_value =dlogValue;  
    d_hilimit = 2.625;
    d_lolimit = 2.375;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);






    dlogString = "P2p8V_MON MAX16046 "+ dlogNHBoxString;
    dlogValue  = max16046VoltageMonitorResults[3];
    TestResult |= DLOG.Value(dlogValue, 2.66 , 2.94,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);
    d_value =dlogValue;  
    d_hilimit = 2.94;
    d_lolimit = 2.66;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);



    
    dlogString = "P1p8V_MON MAX16046 "+ dlogNHBoxString;
    dlogValue  = max16046VoltageMonitorResults[4];
    TestResult |= DLOG.Value(dlogValue, 1.71 , 1.89,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);
    d_value =dlogValue;  
    d_hilimit = 1.89;
    d_lolimit = 1.71;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);



    dlogString = "P1p5V_MON MAX16046 "+ dlogNHBoxString;
    dlogValue  = max16046VoltageMonitorResults[5];
    TestResult |= DLOG.Value(dlogValue, 1.425 , 1.575,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);
    d_value =dlogValue;  
    d_hilimit = 1.575;
    d_lolimit =1.425;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);


    dlogString = "P1p5V_Xilinx_MON MAX16046 "+ dlogNHBoxString;
    dlogValue  = max16046VoltageMonitorResults[6];
    TestResult |= DLOG.Value(dlogValue, 1.425 , 1.575,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);
    d_value =dlogValue;  
    d_hilimit = 1.575;
    d_lolimit =1.425;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    dlogString = "P1p1V_MON MAX16046 "+ dlogNHBoxString;
    dlogValue  = max16046VoltageMonitorResults[7];
    if(nhUnitPartNumber=="979-1455-00")
    {
       TestResult |= DLOG.Value(dlogValue, 1.045 , 1.21,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);//change upper limit untl new motherboard is fixed for 1.1 instead of 1.2v
       d_value =dlogValue;  
       d_hilimit = 1.21;
       d_lolimit =1.045;
       d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    }

    else if( ((nhUnitPartNumber=="979-1455-01") && (nhUnitRevision=="BA")) || ((nhUnitPartNumber=="979-1455-01") && (nhUnitRevision=="BB")) )
    {
      TestResult |= DLOG.Value(dlogValue, 1.045 , 1.21, "V", dlogString, "NullBin", TestFailed, UTL_VOID);//change upper limit untl new motherboard is fixed for 1.1 instead of 1.2v
      d_value =dlogValue;  
      d_hilimit = 1.21;
      d_lolimit =1.045;
      d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    }

  else if((nhUnitPartNumber=="979-1455-01") && (nhUnitRevision=="HA"))
  {
     TestResult |= DLOG.Value(dlogValue, 1.045 , 1.155, "V", dlogString, "NullBin", TestFailed, UTL_VOID);
      d_value =dlogValue;  
      d_hilimit = 1.155;
      d_lolimit =1.045;
      d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
  }
  else
  {
      TestResult |= DLOG.Value(dlogValue, 1.045 , 1.155, "V", dlogString, "NullBin", TestFailed, UTL_VOID);
      d_value =dlogValue;  
      d_hilimit = 1.155;
      d_lolimit =1.045;
      d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
   }	   
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);

    
    dlogString = "P2p8V_Modules_MON MAX16046 "+ dlogNHBoxString;
    dlogValue  = max16046VoltageMonitorResults[8];
     if(nhUnitPartNumber=="979-1455-00")
    {
       TestResult |= DLOG.Value(dlogValue, 2.66 , 2.94,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);
       d_value =dlogValue;  
       d_hilimit = 2.94;
       d_lolimit =2.66;
       d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    }
    else if( ((nhUnitPartNumber=="979-1455-01") && (nhUnitRevision=="BA")) || ((nhUnitPartNumber=="979-1455-01") && (nhUnitRevision=="BB")) )
    {
       TestResult |= DLOG.Value(dlogValue, 2.66 , 2.94, "V", dlogString, "NullBin", TestFailed, UTL_VOID);
       d_value =dlogValue;  
       d_hilimit = 2.94;
       d_lolimit =2.66;
       d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    }
    else if((nhUnitPartNumber=="979-1455-01") && (nhUnitRevision=="HA"))
    {
         TestResult |= DLOG.Value(dlogValue, 2.9 , 3.28, "V", dlogString, "NullBin", TestFailed, UTL_VOID);
        d_value =dlogValue;  
        d_hilimit = 3.28;
        d_lolimit =2.9;
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    }

     else
    {
        TestResult |= DLOG.Value(dlogValue, 2.9 , 3.28, "V", dlogString, "NullBin", TestFailed, UTL_VOID);
        d_value =dlogValue;  
        d_hilimit = 3.28;
        d_lolimit =2.9;
        d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
     }

     pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);
    







    dlogString = "P8p0V_MON MAX16046 "+ dlogNHBoxString;
    //dlogValue  = max16046VoltageMonitorResults[9]*((60.4*10e+3)+(40.2*10e+3))/(40.2*10e+3); //resistive divider on baseboard
    if(nhUnitPartNumber=="979-1455-00")
    {
       dlogValue = max16046VoltageMonitorResults[9]*((6.19*10e+3)+(4.3*10e+3))/(4.3*10e+3); //resistive divider on baseboard 
    }
     else if( ((nhUnitPartNumber=="979-1455-01") && (nhUnitRevision=="BA")) || ((nhUnitPartNumber=="979-1455-01") && (nhUnitRevision=="BB")) )
    {
       dlogValue = max16046VoltageMonitorResults[9]*((6.04*10e+3)+(4.02*10e+3))/(4.02*10e+3); //resistive divider on baseboard
    }
     else if((nhUnitPartNumber=="979-1455-01") && (nhUnitRevision=="HA"))
     {
        dlogValue = max16046VoltageMonitorResults[9]*((6.04*10e+3)+(4.02*10e+3))/(4.02*10e+3); //resistive divider on baseboard
     }
    else
    {
        dlogValue = max16046VoltageMonitorResults[9]*((6.04*10e+3)+(4.02*10e+3))/(4.02*10e+3); //resistive divider on baseboard
    }
    TestResult |= DLOG.Value(dlogValue, 7.6 , 8.4,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);
    d_value =dlogValue;  
    d_hilimit = 8.4;
    d_lolimit =7.6;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);











    dlogString = "N8p0V_MON MAX16046 "+ dlogNHBoxString;
    dlogValue  = max16046VoltageMonitorResults[10]*(100.0/40.2)*(-1.0); //inverting op amp on baseboard
    TestResult |= DLOG.Value(dlogValue, -8.4 , -7.6,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);
    d_value =dlogValue;  
    d_hilimit = -7.6;
    d_lolimit =-8.4;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);




    dlogString = "P24p0V_MON MAX16046 "+ dlogNHBoxString;
    //dlogValue  = max16046VoltageMonitorResults[11]*((10.0*10e+3)+(69.8*10e+3))/(10.0*10e+3); //resistive divider on baseboard
    dlogValue  = max16046VoltageMonitorResults[11]*((1.0*10e+3)+(6.81*10e+3))/(1.0*10e+3); //resistive divider on baseboard
    TestResult |= DLOG.Value(dlogValue, 22.8 , 25.2,  "V", dlogString, "NullBin", TestFailed, UTL_VOID);
    d_value =dlogValue;  
    d_hilimit = 25.2;
    d_lolimit =22.8;
    d_target = (d_hilimit - d_lolimit)/2  + d_lolimit;
    pDlogTestResult |= pDatalogger->DLog( ++testID,testPin, d_value, d_target, d_lolimit , d_hilimit, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT,dlogString);




    return TestResult; 
}

static BoolS CheckDutInterconnectBoardPresent(void)
{
    BoolS installLBPromptDone = false;

	  StringS headType   = SYS.GetTestHeadType();
    if (headType == "DMD")
    {
        if (InventoryCheck("DIBU") || InventoryCheck("DIBUP5V"))
        {
            while (!installLBPromptDone)
            {
                if (SYS.DUTBoardPresent())
                {
                    BoardInfoStruct DutBoardInfo;
                    DutBoardInfo = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);

                    if (DutBoardInfo.PartNumber == 1553)
                    {
                        pDatalogger->DLogTestMessage(0, "******************************************************");
                        pDatalogger->DLogTestMessage(0, "Diamond Nighhawk Interconnect Check Board found....");
                        pDatalogger->DLogTestMessage(0, " " + CONV.UnsignedToString(DutBoardInfo.Prefix) + "-" + CONV.UnsignedToString(DutBoardInfo.PartNumber) + "-" + CONV.UnsignedToString(DutBoardInfo.Variation) + " " + DutBoardInfo.Revision + " SN " + DutBoardInfo.SerialNumber + " Date " + DutBoardInfo.Date);
                        pDatalogger->DLogTestMessage(0, "******************************************************");
                        pDatalogger->DLogTestMessage(0, " ");
                        dutInterconnectBoardPresent = true;
                        IOCheckAssignResourcesDMD();
                        installLBPromptDone = true;
                    }
                    else 
                {
                        pDatalogger->DLogTestMessage(0, "******************************************************");
                        pDatalogger->DLogTestMessage(0, "Diamond Nighhawk Interconnect Check Board Not found....");
                        pDatalogger->DLogTestMessage(0, " " + CONV.UnsignedToString(DutBoardInfo.Prefix) + "-" + CONV.UnsignedToString(DutBoardInfo.PartNumber) + "-" + CONV.UnsignedToString(DutBoardInfo.Variation) + " " + DutBoardInfo.Revision + " SN " + DutBoardInfo.SerialNumber + " is installed. ");
                        pDatalogger->DLogTestMessage(0, "******************************************************");
                        dutInterconnectBoardPresent = false;
                        installLBPromptDone = PromptUserForOk("\t EXIT the program.\n\t INSTALL Diamond Nighhawk Loadboard.\n\t RUN the Nighhawk Checker again.\n");
                    }
                }
                else
                {
                    pDatalogger->DLogTestMessage(0, "******************************************************");
                    pDatalogger->DLogTestMessage(0, "Diamond Nighhawk Interconnect Check Board Not found....");
                    pDatalogger->DLogTestMessage(0, "DUT Board NOT Present.                                 ");
                    pDatalogger->DLogTestMessage(0, "******************************************************");
                    dutInterconnectBoardPresent = false;
                    installLBPromptDone = PromptUserForOk("\t EXIT the program.\n\t INSTALL Diamond Nighhawk Loadboard.\n\t RUN the Nighhawk Checker again.\n");
                }
            } // while(installLBPromptDone && (dutInterconnectBoardPresent != true)
        }
        else
        {
            pDatalogger->DLogTestMessage(0, "DIBU not present ....");
            //InventoryDump();
        }
    }
    else if (headType == "DMDx")
    {
        if (SYS.TestHeadPowered())
        {
            if (InventoryCheck("SDU") || InventoryCheck("SDUP5V"))
            {
               StringS sduSerialNumber = SYSTEMDIAG.ReadSerialNumber(0);
               StringS sduPartNumber   = SYSTEMDIAG.ReadPartNumber(0);
               StringS sduBoardVersion = SYSTEMDIAG.ReadBoardVersion(0);
                StringS sduBoardRevision = SYSTEMDIAG.ReadBoardRevision(0);
	              //FloatS  sduTemperature  = SYSTEMDIAG.ReadTemperature(0);
                DLOG.Text("******************************************************");
                pDatalogger->DLogTestMessage(0, "******************************************************");
                DLOG.Text("SDU found " + sduPartNumber + "-" + sduBoardVersion + " " + sduBoardRevision + " SN=" + sduSerialNumber);
                pDatalogger->DLogTestMessage(0, "SDU found " + sduPartNumber + "-" + sduBoardVersion + " " + sduBoardRevision + " SN=" + sduSerialNumber);
                DLOG.Text("******************************************************");
                pDatalogger->DLogTestMessage(0, "******************************************************");
                DLOG.Text(" ");
                pDatalogger->DLogTestMessage(0, " ");

                while (!installLBPromptDone)
                {
                    if (SYS.DUTBoardPresent())
                    {
                        BoardInfoStruct DutBoardInfo;
                        DutBoardInfo = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);

                        if (DutBoardInfo.PartNumber == 1554)
                        {
                            pDatalogger->DLogTestMessage(0, "******************************************************");
                            pDatalogger->DLogTestMessage(0, "Diamondx Nighhawk Interconnect Check Board found....");
                            pDatalogger->DLogTestMessage(0, " " + CONV.UnsignedToString(DutBoardInfo.Prefix) + "-" + CONV.UnsignedToString(DutBoardInfo.PartNumber) + "-" + CONV.UnsignedToString(DutBoardInfo.Variation) + " " + DutBoardInfo.Revision + " SN " + DutBoardInfo.SerialNumber + " Date " + DutBoardInfo.Date);
                            pDatalogger->DLogTestMessage(0, "******************************************************");
                            pDatalogger->DLogTestMessage(0, " ");
                            dutInterconnectBoardPresent = true;
                            dutInterconnectCpeCpldPresent = true;
                            DLOG.Text("Assigning DMDx resources...");
                            pDatalogger->DLogTestMessage(0, "Assigning DMDx resources...");
                            DLOG.Text(" ");
                            pDatalogger->DLogTestMessage(0, " ");
                            IOCheckAssignResourcesDMDx();
                            installLBPromptDone = true;
                        }
                        else 
                        {
                            pDatalogger->DLogTestMessage(0, "******************************************************");
                            pDatalogger->DLogTestMessage(0, "Diamondx Nighhawk Interconnect Check Board Not found....");
                            pDatalogger->DLogTestMessage(0, " " + CONV.UnsignedToString(DutBoardInfo.Prefix) + "-" + CONV.UnsignedToString(DutBoardInfo.PartNumber) + "-" + CONV.UnsignedToString(DutBoardInfo.Variation) + " " + DutBoardInfo.Revision + " SN " + DutBoardInfo.SerialNumber + " is installed. ");
                            pDatalogger->DLogTestMessage(0, "******************************************************");
                            installLBPromptDone = PromptUserForOk("\t \t EXIT the program.\n\t INSTALL Diamondx Nighhawk Loadboard.\n\t RUN the Nighhawk Checker again.\n");
                            dutInterconnectBoardPresent = false;
                        }
                    }
                    else
                    {
                        pDatalogger->DLogTestMessage(0, "******************************************************");
                        pDatalogger->DLogTestMessage(0, "Diamondx Nighhawk Interconnect Check Board Not found....");
                        pDatalogger->DLogTestMessage(0, "DUT Board NOT Present.                                  ");
                        pDatalogger->DLogTestMessage(0, "******************************************************");
                        dutInterconnectBoardPresent = false;
                        installLBPromptDone = PromptUserForOk("\t \t EXIT the program.\n\t INSTALL Diamondx Nighhawk Loadboard.\n\t RUN the Nighhawk Checker again.\n");
                    }
                } // while( !installLBPromptDone)
            }
            else
            {
                pDatalogger->DLogTestMessage(0, "SDU2 not present ....");
             //InventoryDump();
          }
        }
        else
        {
            DLOG.Text("Test Head Power not present....");
            pDatalogger->DLogTestMessage(0, "Test Head Power not present....");
        }           
    }
    
    return dutInterconnectBoardPresent;
}
static void IOCheckAssignResourcesDMD(void){
    K1 = "Slot9_CBIT_2"; // LJC/AWG1 to DIG1
    K2 = "Slot9_CBIT_3"; // 3.3V/AWG1 to DIG2
    K3 = "Slot9_CBIT_4"; // LJC/AWG3 to DIG5
    K4 = "Slot9_CBIT_5"; // 3.3V/AWG3 to DIG6
    K5 = "Slot9_CBIT_6"; // ADC_DCIN_1
    K6 = "Slot9_CBIT_7"; // ADC_DCIN_2
    K7 = "Slot9_CBIT_8"; // ADC_DCIN_3
    K8 = "Slot9_CBIT_9"; // ADC_DCIN_4
    K9 = "Slot9_CBIT_10"; // ADC_DCIN_5
    K10 = "Slot9_CBIT_11";// ADC_DCIN_6
    K11 = "Slot9_CBIT_12";// ADC_DCIN_7
    K12 = "Slot9_CBIT_13";// ADC_DCIN_8
    K13 = "Slot9_CBIT_14";// AWG2 to DIG4
    K14 = "Slot9_CBIT_15";// LCRF_RDY to DIG4
    K15 = "Slot9_CBIT_16";// AWG4 to DIG7
    K16 = "Slot9_CBIT_17";// LCRF_RDY to DIG8
    K17 = "Slot9_CBIT_18";// 3.3V to TRIG_IN4_0
    K18 = "Slot9_CBIT_19";// 3.3V to TRIG_IN4_1
    ALL_CBIT = K1 + K2 + K3 + K4 + K5 + K6 + K7 + K8 + K9 + K10 + K11 + K12 + K13 + K14 + K15 + K16 + K17 + K18;
    NO_CBIT  = " ";
    P5V1     = "Slot9_P5V_1";
    R5V1     = "Slot9_R5V_1";
}

static void      IOCheckAssignResourcesDMDx(void)
{   
    K1 = "Slot0_CBIT_2"; // LJC/AWG1 to DIG1
    K2 = "Slot0_CBIT_3"; // 3.3V/AWG1 to DIG2
    K3 = "Slot0_CBIT_4"; // LJC/AWG3 to DIG5
    K4 = "Slot0_CBIT_5"; // 3.3V/AWG3 to DIG6
    K5 = "Slot0_CBIT_6"; // ADC_DCIN_1
    K6 = "Slot0_CBIT_7"; // ADC_DCIN_2
    K7 = "Slot0_CBIT_8"; // ADC_DCIN_3
    K8 = "Slot0_CBIT_9"; // ADC_DCIN_4
    K9 = "Slot0_CBIT_10"; // ADC_DCIN_5
    K10 = "Slot0_CBIT_11";// ADC_DCIN_6
    K11 = "Slot0_CBIT_12";// ADC_DCIN_7
    K12 = "Slot0_CBIT_13";// ADC_DCIN_8
    K13 = "Slot0_CBIT_14";// AWG2 to DIG4
    K14 = "Slot0_CBIT_15";// LCRF_RDY to DIG4
    K15 = "Slot0_CBIT_16";// AWG4 to DIG7
    K16 = "Slot0_CBIT_17";// LCRF_RDY to DIG8
    K17 = "Slot0_CBIT_18";// 3.3V to TRIG_IN4_0
    K18 = "Slot0_CBIT_19";// 3.3V to TRIG_IN4_1
    ALL_CBIT = K1 + K2 + K3 + K4 + K5 + K6 + K7 + K8 + K9 + K10 + K11 + K12 + K13 + K14 + K15 + K16 + K17 + K18;
    NO_CBIT  = " ";
    P5V1     = "Slot0_P5V_1";
    R5V1     = "Slot0_R5V_1";

}

static BoolS PromptUserForOk(std::string message)
{

    int returnval = 0;

    StringS stringval;
    IO.Print(IO.Stdout, "\n");
    IO.Print(IO.Stdout, "*******************************************************\n");
    IO.Print(IO.Stdout, "*******************************************************\n");
    IO.Print(IO.Stdout, "                                                       \n");
    IO.Print(IO.Stdout, StringS(message.c_str()));
    IO.Print(IO.Stdout, "                                                       \n");
    IO.Print(IO.Stdout, "*******************************************************\n");
    IO.Print(IO.Stdout, "*******************************************************\n");
    while( !(stringval == "ok" || stringval == "OK" || stringval == "Ok" || stringval == "oK") )
    {
        returnval = 0;
        IO.Print(IO.Stdout, "Type \"OK\" or \"ok\" and hit ENTER to AKNOWLEDGE and continue\n");
        IO.Print(IO.Stdout, "");
        returnval = IO.Scan(IO.Stdin, "%s", stringval);
        //if( stringval == "q" || stringval == "Q" )
        //{
        //    returnval = 0;
        //}
    }

    return (returnval);
}
static void SetSourceDsaAttenuation(FloatS Dsa1Atten, FloatS Dsa2Atten, FloatS Dsa3Atten){
    //set dsa in source module
    RFDIAG.SetNighthawkSrcDsa(nhBrickEnum, SRC_1     , Dsa1Atten*4); // 4 codes/dbm
    RFDIAG.SetNighthawkSrcDsa(nhBrickEnum, SRC_2     , Dsa2Atten*4); 
    //RFDIAG.SetNighthawkSrcDsa(nhBrickEnum, SRC_BOTH  , DSA);
 
    //set dsa in receive module
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 1+PortNumIndex, Dsa3Atten*4);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 2+PortNumIndex, Dsa3Atten*4);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 3+PortNumIndex, Dsa3Atten*4);
    RFDIAG.SetNighthawkRecvDsa(SRC_DSA, 4+PortNumIndex, Dsa3Atten*4);
    //pDatalogger->DLogTestMessage(0,nhBrickEnum + "  " + PortNumIndex + " dsa1 " + Dsa1Atten*4 + " dsa2 " + Dsa2Atten*4 + " dsa3 " + Dsa3Atten*4);
}

static void SetMeasureDsaAttenuation(FloatS ifAtten, FloatS rxAtten){
    //Set IF Path attenuation
    RFDIAG.SetNighthawkRecvDsa(IF_DSA, 1+PortNumIndex, ifAtten*4);
    RFDIAG.SetNighthawkRecvDsa(IF_DSA, 2+PortNumIndex, ifAtten*4);
    RFDIAG.SetNighthawkRecvDsa(IF_DSA, 3+PortNumIndex, ifAtten*4);
    RFDIAG.SetNighthawkRecvDsa(IF_DSA, 4+PortNumIndex, ifAtten*4);

    //Set Receive Path attenuation
    RFDIAG.SetNighthawkRecvDsa(RX_DSA, 1+PortNumIndex, rxAtten*4);
    RFDIAG.SetNighthawkRecvDsa(RX_DSA, 2+PortNumIndex, rxAtten*4);
    RFDIAG.SetNighthawkRecvDsa(RX_DSA, 3+PortNumIndex, rxAtten*4);
    RFDIAG.SetNighthawkRecvDsa(RX_DSA, 4+PortNumIndex, rxAtten*4);
}

IntS BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples)
{
    FloatS Nyquist = sample_rate/2.0;
    FloatS Fourier = sample_rate/FloatS((double)num_samples);
    FloatS aliasfreq;
    IntS NyquistBand = IntS((int)(MATH.Abs(signal_freq)/Nyquist));
    if((NyquistBand % 2) == 0)
        aliasfreq = MATH.Abs(signal_freq)-(FloatS((double)NyquistBand)*Nyquist);
    else
        aliasfreq = (FloatS((double)NyquistBand +1)*Nyquist)-MATH.Abs(signal_freq);

    return(MATH.Round(aliasfreq/Fourier));
}

