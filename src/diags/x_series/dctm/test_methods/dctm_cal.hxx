//-----------------------------------------------------------------------------
//
//  Module : dctm_cal.hxx
//  Purpose: Main Header file for dctm_cal class
//
//-----------------------------------------------------------------------------

#ifndef _DCTM_CAL_HXX_
#define _DCTM_CAL_HXX_

// IMPORT LIBRARIES ************************************************************

#include "UnisonVars.h"
#include "GlobalEnums.h"
#include "ObjectEnums.h"
#include "TMUEnums.h"
#include "typeinfo"
//#include <IDrivers/IDrivers.h>
//#include </vobs/src/include/ArrayMath.hxx>

//#include <tm_globals.hxx>
//#include <TMMid.hxx>
//#include <IDrivers/LTXdiags.hxx>


#include <diagDlogHelper.h>
#include <diagTestUtils.h>

//#include "UnisonDlog.h"

#include "dctm_dcv_connections.h" 
#include "dctm_class_specs.h"
#include "dctm_class_SpectralSrcMsr.h"
#include "dctm_class_TRMD.h"
#include "dctm_class_DNL2INL.h"
#include "GnuPlot.h"





// Global variables ************************************************************

// Local file variables ********************************************************

//static int valMR = 0;
// static UINT sbaSlot;                    // the slot of the sba instrument being tested
 
// For Debugging of Linearity Comparison
// static double gs_DNL2INLArray[513][5];
// static double gs_DVMINLArray[513][5];
// static double gs_hiINLArray[17][5];
// static double gs_dvmINLArray[17][5];


// Macro Definition ************************************************************
#define DCTM_INFO_STRING_LEN 1024

using namespace UTL;

// CLASS DECLARATION ***********************************************************

class dctm_cal
{
   public: 


       dctm_cal( void );
       ~dctm_cal( void );
      bool  Execute( int slot );

   public: 
      int                                 UserSelected_SlotNums;
      int                                 UserSelected_ChannelNums;
      int                                 UserSelected_RangeNums;
      bool                             UserSelected_SingleStepMode;
      int                                 UserSelected_BreakInTestNum;
      int                                 BoardBaseLineNum;
      bool                             UserSelected_Enable_AllTests;
      bool                             UserSelected_Enable_All_DCTests; 
      bool                             UserSelected_Enable_All_ACTests; 
      bool                             UserSelected_Enable_DC_CMRR_DAC;
      bool                             UserSelected_Enable_DC_CommonMode;
      bool                             UserSelected_Enable_DC_Source;
      bool                             UserSelected_Enable_DC_SourceLinearityDNL2INL;
      bool                             Enable_PWLAdjust;
      bool                             EnableDNL2INLDebugMode;
      bool                             UserSelected_Enable_DC_SourceLinearityMC2INL;
      bool                             UserSelected_Enable_DC_SourceLinearityDVM;
      bool                             UserSelected_Enable_DC_CommonModeOffsetCalAfterLinearityCal;
      bool                             UserSelected_Enable_DC_SourceOffsetCalAfterLinearityCal;
      bool                             UserSelected_Enable_DC_SourceLinearityCompare;
      bool                             UserSelected_Enable_DC_Meter;
      bool                             UserSelected_Enable_DC_MeterLinearity;
      bool                             UserSelected_Enable_DC_Meter_DNL;
      bool                             UserSelected_Enable_DC_MeterAndSource;
      bool                             UserSelected_Enable_DC_MeterAndSourceLinearity;
      int                                 Selected_DCSrcDiffMode;

      bool                             UserSelected_FactoryTestMode;

      bool                             UserSelected_Enable_ACMeter_Amplitude;
      bool                             UserSelected_Enable_ACNullMeter_Amplitude;
      bool                             UserSelected_Enable_ACSource_DiffAmplitudeImbalance;
      bool                             UserSelected_Enable_ACSource_ComModeDAC;
      bool                             UserSelected_Enable_ACSource_MainDACAmplitude;
      bool                             UserSelected_Enable_ACSource_HarmonicDACAmplitude;
      bool                             UserSelected_Enable_ACSource_DiffOffset;
      bool                             UserSelected_Enable_ACSource_NotchFilter;
      bool                             UserSelected_Enable_ACSource_Harmonics;
      bool                             UserSelected_Enable_ACMeter_Spectrum;
      bool                             UserSelected_Enable_ACNullMeter_Spectrum;
      bool                             UserSelected_Enable_ACSource_Spectrum;
      bool                             UserSelected_Enable_ACSource_CMRR;
      bool                             Enable_AWeight_THD_ACSource_Spectrum;
      bool                             Enable_AWeight_SNR_ACSource_Spectrum;
      bool                             Enable_AWeight_SINAD_ACSource_Spectrum;
      bool                             Enable_Nyquist_SNR_ACSource_Spectrum;
      bool                             Enable_Nyquist_SINAD_ACSource_Spectrum;
      bool                             Enable_Include_Skirt_ACSource_Spectrum;
      bool                             Enable_1MHz_MsrClock_ACSource_Spectrum;
      bool                             Enable_FFT_Average_ACSource_Spectrum;

      bool                             Use30DayLimits;
      bool                             Enable_ACInstrument;
      int                                 UserSelected_DUT_SlotNum;
      int                                 UserSelected_DUT_ChanNum;

      bool                             UseTestTool;
      bool                             DumpTestNameListToDataView;

      DctmPnuPlot*                            pPlot; 

      bool                             Plot_DC_CommonModeCMRR;
      bool                             Plot_DC_CommonModeMultiPointLinearity;
      bool                             Plot_DC_SourceLinearityNoise;
      bool                             Plot_DC_SourceMultiPointLinearity;
      bool                             Plot_DC_SourceLinearityDN2INL;
      bool                             Plot_DC_SourceLinearityMC2INL;
      bool                             Plot_DC_SourceLinearityDVM;
      bool                             Plot_DC_SourceLinearityCompare;
      bool                             Plot_DC_SourceLinearityCompareMultiZoom;
      bool                             Plot_DC_SourceLinearityCompareWorstCaseZoom;

      int                                 DC_SourceLinearityCompareFSNumPoints;
      int                                 DC_SourceLinearityCompareNumSamples;
      int                                 DC_SourceLinearityCompareNumRamps;
      int                                 DC_SourceLinearityCompareZoomNumPoints;
      int                                 CommonModeNumRamps;

      double                            NPLCMultiplier;

      bool                             Enable_ExtraDCSourceMultipointLinearity;
      int                                 ExtraDCSourceMultipointLinearitySegment;
      int                                 DCSourceMultipointLinearityFSNumPoints;

      double                            DCSourceNoiseSettlingSec;
      double                            DCSourceNoiseRangeV;
      int                                 DCSourceNoiseNumReadingsPerStep;
      int                                 DCSourceNoiseNumStepsAveraged;

      bool                             EnableTRMDServoCal;
      double                            TRMDCalServoSetPoint;
      bool                             EnableDCMeterAndSourceLinearityExtendedTests;

      const char*                               BuildID;
      bool                                IsActmPresent;

      unsigned short                      DctmBaseLineNumber; 

      EV_String                           DctmPartNumberString;
      EV_String                           DctmBoardVersionString;
      unsigned int                        DctmBoardVersionNumber;
      EV_String                           DctmBoardRevisionString;
      EV_String                           DctmBoardVersionRevisionString;
      EV_String                           DctmBoardSerialNumberString;
      int                                 DctmBoardSerialNumber;

      EV_String                           ActmPartNumberString;
      EV_String                           ActmBoardVersionString;
      unsigned int                        ActmBoardVersionNumber;
      EV_String                           ActmBoardRevisionString;
      EV_String                           ActmBoardVersionRevisionString;
      EV_String                           ActmBoardSerialNumberString;
      int                                 ActmBoardSerialNumber;
      char                                zStartTestTimeStr[24];

      double BoardTemp;
      double ThmdTemp;
      double HP3458ATemp;


      int                                 ProgramMode;
      enum                                EnumProgramMode
      {
         CAL_MODE=0,
         VERIFY_MODE
      }; // enum EnumProgramMode

      int                                 ConnectionMode;
      enum                                EnumConnectionMode
      {
         ONBOARD_MODE=0,
         SPECIALTY_MODE,
         BACKPLANE_MODE,
         BACKPLANEHCLB_MODE
      }; // enum EnumConnectionMode

      bool                             PlotAndReport_ACMeter_Amplitude;
      bool                             PlotAndReport_ACNullMeter_Amplitude;
      bool                             PlotAndReport_ACSource_DiffAmplitudeImbalance;
      bool                             PlotAndReport_ACSource_ComModeDAC;
      bool                             PlotAndReport_ACSource_MainDACAmplitude;
      bool                             PlotAndReport_ACSource_HarmonicDACAmplitude;
      bool                             PlotAndReport_ACSource_DiffOffset;
      bool                             PlotAndReport_ACSource_NotchFilter;
      bool                             PlotAndReport_ACSource_Harmonics;
      bool                             PlotAndReport_ACMeter_Spectrum;
      bool                             PlotAndReport_ACNullMeter_Spectrum;
      bool                             PlotAndReport_ACSource_Spectrum;
      bool                             PlotAndReport_ACSource_CMRR;
      bool                             PlotAndReport_Plot;
      bool                             PlotAndReport_Report;
      bool                             PlotAndReport_Verbose;

      int                                 DebugACMsrBitMask;
      //    Mask               Debug Function
      // ----------- ---------------------------------------------------
      // 1
      // 2
      // 4
      // 8
      // 16
      // 32
      // 64
      // 128
      // 256
      // 512
      // 1024
      // 2048
      // 4096
      // 8192
      // 16384

      int                                 DebugACSrcBitMask;
      //    Mask               Debug Function
      // ----------- ---------------------------------------------------
      // 1
      // 2
      // 4
      // 8
      // 16
      // 32
      // 64
      // 128
      // 256
      // 512
      // 1024
      // 2048
      // 4096
      // 8192
      // 16384

      int                                 DebugACInstrumentBitMask;
      //    Mask               Debug Function
      // ----------- ---------------------------------------------------
      // 1
      // 2
      // 4
      // 8
      // 16
      // 32
      // 64
      // 128
      // 256
      // 512
      // 1024
      // 2048
      // 4096
      // 8192
      // 16384

    int                                 DebugDCBitMask;
    //    Mask               Debug Function
    // ----------- ---------------------------------------------------
    // 1
    // 2
    // 4
    // 8
    // 16
    // 32
    // 64
    // 128
    // 256
    // 512
    // 1024
    // 2048
    // 4096
    // 8192
    // 16384

    int                                 Selected_FreqNum;
    int                                 Selected_ConnNum;
    int                                 Selected_ConfigNum;
    int                                 Selected_NotchNum;
    int                                 Selected_DirectionNum;
    int                                 Selected_AmplNum;
    int                                 Selected_FilterNum;

private:
      int                                 METER_BOX_GPIB_ADDR;  // assign to 24 in the constructor
      int                                 Test_SlotNum;
      int                                 Test_ChanNum;
      int                                 DUT_SlotNum;
      int                                 DUT_ChanNum;
      EV_String                           Test_Name;
      EV_String                           Parameter_Name;  // TODO: This should be for diagDlogHeler class
      PinM                                Dmm_Pin;
      bool                             IsTesterSimulated;

      // Points to Class Objects
      Dctm*                               pDctmDriver;
      //StiMeterMan*                        pMeterManDriver;
      //StiSba*                             pSbaDriver;
      DctmBoard*                          pDctmBoard;
      StiVi*                              pOviDriver;
      DctmCalibration*                    pDctmCalibration;
      DNL2INL*                            pDnl2InlAlgorithm;
      diagDlogHelper*                     pDlog;
      diagTestUtils*                      pUtil;
      DctmDcvConnections*                 pConnections;
      TRMD*                               pTRMDControl;
      SpectralSrcMsr*                     pACInstrument;
      DctmSpecs*                          pDCSpecs;
      DctmSpecs*                          pACSpecs;

      // Interface to the Test Method
      bool           IsUserSelectedSlot( int slotNum);
      bool           IsUserSelectedChannel( int chanNum);
      bool           IsUserSelectedTest();
      bool           IsUserSelectedRange( int rngNum );
      bool           HasUserRequestedReset();

      // Tester and Board Tests
      bool           TesterConfigurationChecks();
      bool           BoardIdentificationChecks();
      bool           BoardSafetyChecks();
      bool           TempLog();
      bool           Calibratable();
      bool           TRMDTemperatureControl();
      bool           DCPresent_HP3458A();
      bool           DCPresent_MeterCable();

      // DC Source Tests
      bool           DC_CMRR_DAC();
      bool           DC_CommonMode();
      bool           DC_Source();
      bool           DC_SourceLinearityDVM();
      bool           DC_CommonModeOffsetCalAfterLinearityCal();
      bool           DC_SourceOffsetCalAfterLinearityCal();
      bool           DC_SourceLinearityCompare();

      // DC Meter Tests
      bool           DC_MeterMod1();
      bool           DC_MeterLinearity();
      bool           DC_MeterAndSource();
      bool           DC_MeterAndSourceLinearity();
      bool           Read_DCTM_and_HP3458_Meters(int NumSamples,double *HP3458A,double *dctmMeter,double HP3458A_Range);
      bool           Read_DCTM_and_HP3458_Meters(int NumSamples,double* HP3458A,double* hiMeter,double* loMeter,double HP3458A_Range);

      // AC Meter Tests
      bool           ACMeter_Amplitude();
      bool           ACNullMeter_Amplitude();
      bool           ACMeter_Spectrum();
      bool           ACNullMeter_Spectrum();

      // AC Source Tests
      bool           ACSource_DiffAmplitudeImbalance();
      bool           ACSource_MainDACAmplitude();
      bool           ACSource_DiffOffset();
      bool           ACSource_ComModeDAC();
      bool           ACSource_Spectrum();
      bool           ACSource_CMRR();

      bool           ACInstrument();

      // Misc...
      void           Set_Meter_Config_Voltage_DC(double voltage, bool doReset, double nplc, int displayDigits);
      bool           MeterManConfigure3458AVoltageRMSAC(UINT box, double rngV, BOOL doReset, double nplc, int displayDigits);
      int               ZoomInArray( int zoomPoint, double *dataArray, double *zoomArray ); 
      bool              DebugPlotDNL2INLCalFactors();

      void              FillACSourceParameterStrings( char* paramSufix, char* descriptPrefix, DCTM_ASRC_FREQ freqEnum, int harm,  int amplEnum, DCTM_ASRC_DIRECTION directEnum, DCTM_ASRC_NOTCH notchEnum, DCTM_ASRC_CONN connEnum ); // TODO: remove
      //measure direct mode
      void              FillACMeterParameterStrings( char* paramSufix, char* descriptPrefix, DCTM_AMSR_CONN_DIRECT connEnum, DCTM_AMSR_FILTER filterEnum, int freqNum );

      //measure null mode
      void              FillACMeterParameterStrings( char* paramSufix, char* descriptPrefix, DCTM_AMSR_CONN_NULL connEnum, DCTM_AMSR_FILTER filterEnum, int freqNum );

      // Dctm Variables
      static const int  ACMsrNumRngs = DCTM_AMSR_RANGE_NUM;
      static const int  ACSrcNumRngs = DCTM_ASRC_RANGE_NUM;

      static const int  ACMsrNumFreqs = DCTM_AMSR_FREQ_NUM;
      static const int  ACSrcNumFreqs = DCTM_ASRC_FREQ_NUM;  // TODO: remove


      static const int  ACNotchNumFreqs = DCTM_ASRC_NOTCH_NUM;

      double ACMsrRngMaxV[ACMsrNumRngs+1];   // Initialize in constructor ( had all kinds of multiple definition compiler errors otherwise )
      double ACSrcRngMaxV[ACSrcNumRngs+1];   // Initialize in constructor ( had all kinds of multiple definition compiler errors otherwise ) 
                                                  
      double ACMsrFreqs[ACMsrNumFreqs+1]; // Initialize in constructor ( had all kinds of multiple definition compiler errors otherwise ) 
      double ACSrcFreqs[ACSrcNumFreqs+1]; // Initialize in constructor ( had all kinds of multiple definition compiler errors otherwise ) TODO: remove:
      double ACNotchFreqs[ACSrcNumFreqs+1]; // Initialize in constructor ( had all kinds of multiple definition compiler errors otherwise ) 

// functionality to support DCV defined frequencies
      static const int  ACSRC_MAX_NUM_FREQS  = 24;

      static const int  NUM_ACSRC_FREQS   = 15;
      double            ACSrcResponseFreqs[ACSRC_MAX_NUM_FREQS+1]; // Initialize in constructor ( had all kinds of multiple definition compiler errors otherwise ) TODO: remove:
      void              FillACSourceParameterStrings( char* paramSufix, char* descriptPrefix, int freqNum, int harm,  int amplEnum, DCTM_ASRC_DIRECTION directEnum, DCTM_ASRC_NOTCH notchEnum, DCTM_ASRC_CONN connEnum );

      static const int  NUM_ACMSR_FREQS   = 15;
      double            ACMsrResponseFreqs[ACSRC_MAX_NUM_FREQS+1]; // Initialize in constructor ( had all kinds of multiple definition compiler errors otherwise ) TODO: remove:

      static const int  NUM_ACNULL_FREQS   = 15;
      double            ACNullResponseFreqs[ACSRC_MAX_NUM_FREQS+1]; // Initialize in constructor ( had all kinds of multiple definition compiler errors otherwise ) TODO: remove:



}; // class dctm_cal */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~


#endif // _DCTM_CAL_HXX_

