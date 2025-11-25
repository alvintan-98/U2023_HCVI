//
// Copyright (C) LTX Corporation 2008
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: dctm_lib.hxx
// Created: May 05, 2008
// Description:
//

#ifndef DCTM_LIB_HXX
#define DCTM_LIB_HXX
//#include <IDrivers/InitTester.h>
/*
#include <breakInTest.hxx>
#include <breakOnFail.hxx>
#include <diagCriteria.hxx>
*/

//#include "diagDlogHelper.h"
//#include "diagTestUtils.h"

//#include "GnuPlot.h"
#include "LbSupport.h"          // For HVLB_SWITCHES

//extern	StiVi*                            pOviDriver;
//extern	StiSba*                           pSbaDriver;
extern	Dctm*                             pDctmDriver;
//extern	StiMeterMan*                      pMeterManDriver;

const unsigned int MAX_SAMPLE_SIZE = 2000000;
struct Opvar_struct
{
      int                                 MaxNumberDlogParameters;
      int                                 MaxNumberDlogFailures;
      int                                 SlotNums;
      int                                 ChannelNums;
      int                                 RangeNums;
      char*                               TestName;
      bool                             SingleStepMode;
      int                                 BreakInTestNum;
      int                                 BoardBaseLineNum;
      bool                             Enable_AllTests;
      bool                             Enable_TemplateTestSimple;
      bool                             Enable_TemplateTest;
      bool                             Enable_DC_Meter;
      bool                             Enable_Noise_Plots;
      bool                             Enable_Low_Frequency_Noise_Test;
      bool                             FactoryTestMode;
      bool                             UseTestTool;
      bool                             DumpTestNameListToDataView;
      bool                             TraceEnvisionEntryPoints;
      int                                 Test_SlotNum;
      int                                 Test_ChanNum;
      char*                               Test_Name;
      char*                               Test_Schematic;
      int                                 Test_BreakInTestNum;
};

struct HVLB_Map_struct
{
	int cage;
	int slot;
	int channel;
	HVLB_SWITCHES switchValue;
};

struct freqbin_struct
{
  double bin;
  double SineNoise;
  double CosineNoise;
};
struct local_struct
{
      int column;
      int genericInt;
      bool genericbool;
      char testname[256];
      bool debugCode;
      bool dumpRawData;
      int PlotEnable;
      bool PlotDataSource;
      bool PlotDCRemoved;
      bool ScaleX;
      bool ScaleY;
      double Plot_xMin;
      double Plot_xMax;
      double Plot_yMin;
      double Plot_yMax;
      bool raw_data_dump;
      int SrcRange;
      int SrcRange2;
      double SrcVolt;
      double SrcVolt2;
      double SrcComOffset;
      double SrcComOffset2;
      double SrcStartRateMeas;
      double SrcStopRateMeas;
      double SrcStepRateMeas;
      int SrcCMOffsetMode;
      int SrcCMOffsetMode2;
      int SrcMode;
      int MtrRange;
      int MtrFilter;
      int MtrMode;
      double BW_Lower;
      double BW_Upper;
      int Samplesize;
      int SampleFreq;
      int DelaybforeSample;
      int NoOfTrigger;
      int Source_to_DUT_Path;
      int Meter_to_DUT_Path;
      int Master_Slot;
      int Master_Pin;
      int Slave_Slot;
      int Slave_Pin;
};
//static double MtrRng[]= {
//      11.0,
//      0.02,
//      0.10,
//      0.20,
//      11.0
//};
//static double SrcRng[] = {
//      11.0 ,
//      1.375,
//      2.750,
//      5.50 ,
//      11.0
//};

//static DCTM_DSRC_DIFF_MODE SrcDiffMode[] = {
//   DCTM_DSRC_DIFF_MODE_PSEUDO,
//   DCTM_DSRC_DIFF_MODE_FULL
//};

//static DCTM_DMSR_FILTER MtrFilt[] = {
//   DCTM_DMSR_FILTER_LOWPASS_200KHZ,
//   DCTM_DMSR_FILTER_BYPASS,
//   DCTM_DMSR_FILTER_NUM,
//   DCTM_DMSR_FILTER_UNKNOWN
//};

//static DCTM_DMSR_CAPTURE_MODE MtrMd[] = {
//   DCTM_DMSR_CAPTURE_MODE_AVERAGE,
//   DCTM_DMSR_CAPTURE_MODE_ACQUIRE,
//   DCTM_DMSR_CAPTURE_MODE_NUM,
//   DCTM_DMSR_CAPTURE_MODE_UNKNOWN
//};

/*
void User_Select(Opvar_struct &Opt);
void Popup( char* message,  Severity flag = ERR_CONTINUE);
*/
void hvlb_switch_on(HVLB_SWITCHES selected_switch);
void hvlb_switch_off(HVLB_SWITCHES selected_switch);
void hclb_switch_on(HCLB_SWITCHES selected_switch);
void hclb_switch_off(HCLB_SWITCHES selected_switch);


/*
void connectDCLoadBusSPIO(int Test_SlotNum, int Test_ChanNum);
void connectDCMeasureBusSPIO(int Test_SlotNum, int Test_ChanNum);
bool IsUserSelectedRange( int rngNum  );  																					);
*/

/*
double ArrayConnect90Percent(const double *data,unsigned int size, double fv);
double ArrayDisconnect10Percent(const double *data,unsigned int size, double fv);
*/
/*
bool HasUserRequestedReset();
bool IsUserSelectedSlot(int opvar_slotNum, int slotNum);
void breakInTest( char* message, char* testname);
void breakOnFail( char* message, char* testname);
*/


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

