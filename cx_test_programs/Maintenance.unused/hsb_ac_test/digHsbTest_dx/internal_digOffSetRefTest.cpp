// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "digHsbTest.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void digOffSetRefTest() 
{   // OffSetDac test channel1	
//{ TestScape Parameters Auto Generated

  const double OFFSET_DAC_LO_LIMIT = 5.01;
  const double OFFSET_DAC_HI_LIMIT = 5.2;

  const unsigned int OFFSET_CAL_LO_TEST_VAL = 0x0000;
  const unsigned int OFFSET_CAL_HI_TEST_VAL = 0xFFFF;

// Start writing your test function here.
  CString chStr = "Channel 1 ";
  CString str;
  int digSlot  = GetSlotNumber(DIGHSB);//tester->GetModeVarInt("SLOT");	
  int digChan  = tester->GetParmInt("CHANNEL");
  BOOL dualChan = tester->GetParmBool("DUAL_CHAN");
  float startVolt = tester->GetParmFloat("START_VOLT");//-5.0;
  float stopVolt  = tester->GetParmFloat("STOP_VOLT");// 5.0;
  float stepVolt  = tester->GetParmFloat("STEP_VOLT");// 1.0;

  int meterPresent = InitializeMeter();	
  
  int sizeArray = (int)((stopVolt - startVolt)/stepVolt) + 1; 

  float voltExpect  = 0.0;
  float voltMeas    = 0.0;
  float voltOffset  = 0.0;
  int dualVar = 1;
  int dual    = 1;
  if( dualChan) {	dualVar = 2;}  
	
  for(dual = 1; dual<= dualVar; dual++)
  {
    float *offsetDacMeas = new float[sizeArray];
	//connect cal bus to DVM on SBA board
	sba->ConnectDVMVoltage(digSlot);
	if(dual == 2){digChan = 2; chStr = "Channel 2 ";}

 	//connect offset DAC to cal bus on HsbDig board
    DigHsbSetOffsetReference(digSlot,digChan, DIGHSB_OFFSET_DAC, 0.0);
    DigHsbConnectCalBus(digSlot, digChan, DIGHSB_CALBUS_OFFSET_DAC, false);
    //DigHsbDumpAllRelaysInfo(digSlot, digChan);	  
 	
	//set offset DAC to low test value
	DigHsbSetOffsetDacBits(digSlot, digChan, OFFSET_CAL_LO_TEST_VAL);
	tester->WaitmSec(1);
	//measure offset DAC output with DVM
	voltMeas = meterMan->MeasureVoltageDC34401A(22,10,0.0001);
	tester->WaitmSec(20);

    int i = 0;
	int inputCode = 0x0000;
	float volt = 0.0;
	float hiLimit = 5;
	float loLimit = -5;
	for(volt = startVolt, i = 0; volt<= stopVolt; volt = volt + stepVolt, i++ )
	{
		inputCode = (int)(((volt+5)/10.0)*0xFFFF);
		DigHsbSetOffsetDacBits(digSlot, digChan, inputCode);
		tester->WaitmSec(10);
		offsetDacMeas[i] = meterMan->MeasureVoltageDC34401A(22,10,0.0001);
		str.Format("%s%s%lf%s%s%lf",chStr,"OffSet Dac expect = ",volt, "v", " error = ", (volt - offsetDacMeas[i]) );
		loLimit = volt*(1-0.05);
		hiLimit = volt*(1+0.05);
		if(volt <0)
		{
			float temp = hiLimit;
			hiLimit = loLimit;
			loLimit = temp;
		}
		if (volt == 0.0)
		{
			hiLimit = 0.05;
			loLimit = -0.05;
		}
		tester->DLog(AUTONUM,str,offsetDacMeas[i],loLimit,hiLimit,U_V);
	}
	//disconnect digitizer from cal bus
	//DigHsbConnectCalBus(digSlot, digChan, DIGHSB_CALBUS_NONE, false);
	delete [] offsetDacMeas;
	dighsb->Disconnect(digSlot,digChan);
	sba->DisconnectDVM();
  }
  dighsb->BoardInit(digSlot);

}

