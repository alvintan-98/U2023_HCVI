// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "awgHsbTest.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void OffSetDacTest() 
{   // OffSetDac test channel1	
//{ TestScape Parameters Auto Generated

// Start writing your test function here.
  CString chStr;
  CString str;
  chStr = "Channel 1 ";
  int awgSlot = GetSlotNumber(AWGHSB);
  int awgChan  = tester->GetParmInt("CHANNEL");
  BOOL dualChan = tester->GetParmBool("DUAL_CHAN");
  float voltStart = tester->GetParmFloat("START_VOLT");//-5.0;
  float voltStop  = tester->GetParmFloat("STOP_VOLT");// 5.0;
  float voltStep  = tester->GetParmFloat("STEP_VOLT");// 1.0;
  int sizeArray = (int)((voltStop - voltStart)/voltStep) + 1; 

  int meterPresent = InitializeMeter();	
  float volt        = 0.0;
  float voltMeas    = 0.0;
  float voltOffset  = 0.0;
  int dualVar = 1;
  int dual    = 1;
  if (dualChan) {	dualVar = 2;}  
	
  for(dual = 1; dual<= dualVar; dual++)
  {
	AwgHsbBoardInit(awgSlot, TRUE, FALSE);
	//connect cal bus to DVM on SBA board
    sba->ConnectDVMVoltage(awgSlot);
	if(dual == 2){awgChan = 2; chStr = "Channel 2 ";}
	voltOffset = 0.0;
    awghsb->SetOffsetReference(awgSlot,awgChan,AWGHSB_OFFSET_DAC,voltOffset);
	tester->WaitmSec(50);
    AWGHSB_CONN_TYPE awgConnect = AWGHSB_CONN_CAL_SE_P;//AWGHSB_CONN_DUT_DIFF_A; //AWGHSB_CONN_DUT_DIFF_A;//
	AWGHSB_FILTER    awgFilter  = AWGHSB_FILTER_BYPASS; //AWGHSB_FILTER_50MHZ; //_70MHZ _100MHZ 
    double awgRange = 2.5;
	awghsb->Connect(awgSlot, awgChan, awgConnect, awgRange, awgFilter);
	//AwgHsbSetOutputConnect(awgSlot, awgChan, awgConnect,FALSE);
	tester->WaitmSec(50);
	//AwgHsbSetCompensationDacBits(awgSlot, awgChan, AWGHSB_COMPDAC_P, 0x0000);
	//AwgHsbSetCompensationDacBits(awgSlot, awgChan, AWGHSB_COMPDAC_N, 0x0000);
	//AwgHsbSetCompDcOutput
	//awghsb->SetDcOutput(awgSlot, awgChan, 0.0, FALSE);
    unsigned short dataLow = 0x8000;
	unsigned short dataMid = 0x0000;
	unsigned short dataHi  = 0x7FFF;
	//program volts on main DAC
	//awghsb->SetDcOutput(awgSlot, awgChan, 0.0, TRUE);
	//AwgHsbSetForceDacBits(awgSlot, awgChan, dataLow);
	//AwgHsbSetForceDacBits(awgSlot, awgChan, dataMid);
	//AwgHsbSetForceDacBits(awgSlot, awgChan, dataHi);
  	float *measArray = new float[sizeArray];
	float hiLimit = 5;
	float loLimit = -5;
	volt = 0.0;
    awghsb->SetOffsetReference(awgSlot,awgChan,AWGHSB_OFFSET_DAC,voltOffset);
    int i = 0;
	for(volt = voltStart, i = 0; volt <= voltStop; volt = volt + voltStep, i++ )
	{
      awghsb->SetOffsetReference(awgSlot,awgChan,AWGHSB_OFFSET_DAC,volt);
      voltMeas = meterMan->MeasureVoltageDC34401A(22,10,0.0001);
      measArray[i] = voltMeas/2;
	  str.Format("%s%s%lf%s%s%lf",chStr,"OffSet Dac expect = ",volt, "v", " error = ", (volt - voltMeas/2) );
	  loLimit = volt*(1-0.1);
	  hiLimit = volt*(1+0.1);
	  if(volt <0)
	  {
		float temp = hiLimit;
		hiLimit = loLimit;
		loLimit = temp;
	  }
	  if (volt == 0.0)
	  {
		hiLimit = 0.1;
		loLimit = -0.1;
	  }
	  tester->DLog(AUTONUM,str,measArray[i],loLimit,hiLimit,U_V);
	}
    awghsb->SetOffsetReference(awgSlot,awgChan,AWGHSB_OFFSET_DAC,0.0);
	awghsb->Disconnect(awgSlot,awgChan);
	AwgHsbBoardInit(awgSlot, TRUE, FALSE);
    sba->DisconnectDVM();
	delete[] measArray;
  }
}

