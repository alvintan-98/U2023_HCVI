/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "stdafx.h"
#include "TestExecApi.h"
#include "digHsbTest.h"

#include "digHsb/digHsbIdriver.h"
//#include "digHsb/dighsbboard.h"
#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.
    int slot = tester->GetParmInt("SLOT");
	int chan = tester->GetParmInt("CHANNEL");
	int failCount = 0;

	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel 1 ";
	dStr  = "Single Read";

	STEPREG chanAdrOffset = 0x0;
	UINT addr = 0;

	
	STEPREG readData;
	dighsb->WriteRegister(slot,0x77,0x0);
	dighsb->BoardInit(slot);
	

//===Memory debug section=============================
	
	unsigned int memTestReg = 0x181;
	
	unsigned int memAddrHig = 0x182;
	unsigned int memAddrLow = 0x183;

	unsigned int memDataHig = 0x186;
	unsigned int memDataMid = 0x187;
	unsigned int memDataLow = 0x188;
	
	STEPREG readDataMem;
	STEPREG readDataMemHig;
	STEPREG readDataMemMid;
	STEPREG readDataMemLow;

	dighsb->WriteRegister(slot,memTestReg,0x1234);
    dighsb->ReadRegister(slot,memTestReg,&readDataMem);
	
	dighsb->WriteRegister(slot,memAddrHig,0x11);
	dighsb->WriteRegister(slot,memAddrLow,0x2222);
	dighsb->WriteRegister(slot,memDataHig,0x6);
	dighsb->WriteRegister(slot,memDataMid,0x7777);
	dighsb->WriteRegister(slot,memDataLow,0x8888);
    
	dighsb->ReadRegister(slot,memDataLow,&readDataMemLow);
	dighsb->ReadRegister(slot,memDataMid,&readDataMemMid);
	dighsb->ReadRegister(slot,memDataHig,&readDataMemHig);
//===End of mem debug section======================================

	DigHsbSet10MHzClock(slot,DIGHSB_INT_10MHZ);
	double dds_fr_freq = 100 MHz; //268.435456 MHz
	dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS,(dds_fr_freq));
	dighsb->SelectClock(slot,DIGHSB_CLKSEL_DDS);


//Debug comp DAC=====================================
	float voltP = -2.1;
	float voltM = -2.1;
	float voltOffset = 0.0;
	//DigHsbSetCompensationDac(slot, chan, DIGHSB_COMPDAC_P, voltP);
	//DigHsbSetCompensationDac(slot, chan, DIGHSB_COMPDAC_M, voltM);
	DigHsbSetOffsetDac(slot, chan,  voltOffset);

//===End section====================================

//===Debug analog path===================================
	unsigned short CH_OFFSET = 0x000; //0x010;//channel2
	unsigned int GI_1P  = 0x085;  unsigned int GO_1P  = 0x09; //x1
    unsigned int GI_1N  = 0x0A4;  unsigned int GO_1N  = 0x09; //x1
	unsigned int GI_16P = 0xD00;  unsigned int GO_16P = 0x30; //GI = 0xD00; GO = 0x30;  
	unsigned int GI_16N = 0xE00;  unsigned int GO_16N = 0x30; //GI = 0xE00;GO = 0x30;//channel1
	unsigned int GI_4P  = 0x058;  unsigned int GO_4P  = 0x06; //x4
	unsigned int GI_4N  = 0x04A;  unsigned int GO_4N  = 0x06; //x4

	unsigned int GA = 0x0F;
	
	DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V;   //gain x1
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_DUT_SE_N_A; //DIGHSB_CONN_DUT_DIFF_A DIGHSB_CONN_DUT_SE_P_A
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_BYPASS; //DIGHSB_FILTER_22MHZ DIGHSB_FILTER_28MHZ DIGHSB_FILTER_40MHZ DIGHSB_FILTER_BYPASS;
	
	voltOffset = 0.0;
	DigHsbSetOffsetReference(slot,chan,DIGHSB_OFFSET_DAC,voltOffset); // DIGHSB_OFFSET_DAC DIGHSB_OFFSET_GND

	dighsb->Connect(slot,chan,connect,range,filter);
	
	if(chan == 2)
	{
		dighsb->Connect(slot,chan,connect,range,filter); //chan
		CH_OFFSET = 0x10;
		GI_16P = 0x508; GO_16P = 0x12; //16pos
        GI_16N = 0x40A; GO_16N = 0x12; //16neg
		GI_4P  = 0x850; GO_4P  = 0x24; //4pos
        GI_4N  = 0xA40; GO_4N  = 0x24; //4neg		
	}
	
	dighsb->WriteRegister(slot,0xA4+CH_OFFSET,0x0F);  // Leave all amps on

//x16 SE_P
    dighsb->WriteRegister(slot,0x89+CH_OFFSET,GI_16P);
	dighsb->WriteRegister(slot,0xA1+CH_OFFSET,GO_16P);
	dighsb->WriteRegister(slot,0xA4+CH_OFFSET,GA);  // Leave all amps on

//x16 SE_N	
    dighsb->WriteRegister(slot,0x89+CH_OFFSET,GI_16N);
	dighsb->WriteRegister(slot,0xA1+CH_OFFSET,GO_16N);
	dighsb->WriteRegister(slot,0xA4+CH_OFFSET,GA);  // Leave all amps on

//x4 SE_P
    dighsb->WriteRegister(slot,0x89+CH_OFFSET,GI_4P);
	dighsb->WriteRegister(slot,0xA1+CH_OFFSET,GO_4P);
	dighsb->WriteRegister(slot,0xA4+CH_OFFSET,GA);  // Leave all amps on

//x4 SE_N	
    dighsb->WriteRegister(slot,0x89+CH_OFFSET,GI_4N);
	dighsb->WriteRegister(slot,0xA1+CH_OFFSET,GO_4N);
	dighsb->WriteRegister(slot,0xA4+CH_OFFSET,GA);  // Leave all amps on

//x1 SE_P 
    dighsb->WriteRegister(slot,0x89+CH_OFFSET,GI_1P);
	dighsb->WriteRegister(slot,0xA1+CH_OFFSET,GO_1P);
	dighsb->WriteRegister(slot,0xA4+CH_OFFSET,GA);  // Leave all amps on

//x1 SE_N
    dighsb->WriteRegister(slot,0x89+CH_OFFSET,GI_1N);
	dighsb->WriteRegister(slot,0xA1+CH_OFFSET,GO_1N);
	dighsb->WriteRegister(slot,0xA4+CH_OFFSET,GA);  // Leave all amps on

	dighsb->SetRange(slot,chan,DIGHSB_RANGE_310MV);//gain x4
	dighsb->WriteRegister(slot,0xA4+CH_OFFSET,0x0F);  // Leave all amps on
    
	dighsb->SetRange(slot,chan,DIGHSB_RANGE_75MV); //gain x16
	dighsb->WriteRegister(slot,0xA4+CH_OFFSET,0x0F);  // Leave all amps on
	
	DigHsbSetAttenuation (slot, chan, DIGHSB_ATTEN_3DB);
    DigHsbSetAttenuation (slot, chan, DIGHSB_ATTEN_6DB);
    DigHsbSetAttenuation (slot, chan, DIGHSB_ATTEN_9DB);
	DigHsbSetAttenuation (slot, chan, DIGHSB_ATTEN_12DB);

	unsigned int BYPASS = 0x03;
	unsigned int PAD    = 0x10;
	
    //3DB1 PAD
	dighsb->WriteRegister(slot,0x85,PAD);
	dighsb->WriteRegister(slot,0x86,BYPASS);
	dighsb->WriteRegister(slot,0x87,BYPASS);
	//3DB2 PAD
	dighsb->WriteRegister(slot,0x85,BYPASS);
	dighsb->WriteRegister(slot,0x86,PAD);
	dighsb->WriteRegister(slot,0x87,BYPASS);
    //6DB  PAD 
	dighsb->WriteRegister(slot,0x85,BYPASS);
	dighsb->WriteRegister(slot,0x86,BYPASS);
	dighsb->WriteRegister(slot,0x87,PAD);



	



	WaitmSec(1);
//===End=======================================================

//===Debug filter path through user coax connector==================
	range   = DIGHSB_RANGE_1_25V;   //gain x1
	connect = DIGHSB_CONN_COAX_SYS; //DIGHSB_CONN_COAX_USER;
	filter  = DIGHSB_FILTER_BYPASS; //DIGHSB_FILTER_22MHZ;  DIGHSB_FILTER_40MHZ

	voltOffset = 0.0;
	DigHsbSetOffsetReference(slot,chan,DIGHSB_OFFSET_GND,voltOffset);
	dighsb->Connect(slot,chan,connect,range,filter);
	dighsb->Connect(slot,chan,connect,range,filter); 
	connect = DIGHSB_CONN_COAX_USER;

	filter = DIGHSB_FILTER_22MHZ;
	dighsb->Connect(slot,chan,connect,range,filter);
	dighsb->Connect(slot,chan,connect,range,filter); 

	filter = DIGHSB_FILTER_28MHZ;
	dighsb->Connect(slot,chan,connect,range,filter);
	dighsb->Connect(slot,chan,connect,range,filter); 

	filter = DIGHSB_FILTER_40MHZ;
	dighsb->Connect(slot,chan,connect,range,filter);
	dighsb->Connect(slot,chan,connect,range,filter); 

//===End=======================================================
	//dighsb->SetRange(slot,chan,DIGHSB_RANGE_400MV);
	//dighsb->SetRange(slot,chan,DIGHSB_RANGE_625MV);
	//dighsb->SetRange(slot,chan,DIGHSB_RANGE_875MV);

	//dighsb->SetRange(slot,chan,DIGHSB_RANGE_1_75V);
	//dighsb->SetRange(slot,chan,DIGHSB_RANGE_2_5V);
	//dighsb->SetRange(slot,chan,DIGHSB_RANGE_3_5V);
	//dighsb->SetRange(slot,chan,DIGHSB_RANGE_5V);
	

/*
dighsb->Connect(8,1,connect,DIGHSB_RANGE_310MV,filter);
dighsb->Connect(8,1,connect,DIGHSB_RANGE_75MV,filter);
DigHsbSetInputConnect(8,1,DIGHSB_CONN_DUT_SE_P_A);
DigHsbSetInputConnect(8,1,DIGHSB_CONN_DUT_SE_N_A); // 02  K3               K15
DigHsbSetInputConnect(8,1,DIGHSB_CONN_DUT_DIFF_A); // 03  K1, K3           K13, K15

DigHsbSetInputConnect(8,1,DIGHSB_CONN_COAX_SYS);
DigHsbSetInputConnect(8,1,DIGHSB_CONN_COAX_USER);
DigHsbSetInputConnect(8,1,DIGHSB_CONN_COAX_CAL);

*/
    //DIGHSB_RANGE_NONE =0 ,  // disconnected
    //DIGHSB_RANGE_75MV,      // 0dB atten X16 gain
    //DIGHSB_RANGE_100MV,     // 3dB  X16
    //DIGHSB_RANGE_150MV,     // 6dB  X16
    //DIGHSB_RANGE_200MV,     // 9dB  X16
    //DIGHSB_RANGE_310MV,     // 0dB  X4
    //DIGHSB_RANGE_400MV,     // 3dB  X4
    //DIGHSB_RANGE_625MV,     // 6dB  X4
    //DIGHSB_RANGE_875MV,     // 9dB  X4
    //DIGHSB_RANGE_1_25V,     // 0dB  X1
    //DIGHSB_RANGE_1_75V,     // 3dB  X1
    //DIGHSB_RANGE_2_5V,      // 6dB  X1
    //DIGHSB_RANGE_3_5V,      // 9dB  X1
    //DIGHSB_RANGE_5V,        // 12dB atten X1 Gain
//dighsb->SetRange(8,1,range);

//dighsb->SetFilter(8,1,DIGHSB_FILTER_NONE);
//dighsb->SetFilter(8,1,DIGHSB_FILTER_40MHZ);
//dighsb->SetFilter(8,1,DIGHSB_FILTER_28MHZ);
//dighsb->SetFilter(8,1,DIGHSB_FILTER_22MHZ);
//dighsb->SetFilter(8,1,DIGHSB_FILTER_BYPASS);

//DIGHSB_OFFSET_REF offSetRef =  DIGHSB_OFFSET_REF_GND;
//dighsb->SetOffsetReference(8,1,DIGHSB_OFFSET_GND,0.0);
//(8, 1, DIGHSB_OFFSET_REF_GND, 0.0);
//DigHsbSetOffsetReference(8,1,DIGHSB_OFFSET_GND,0.0);
 
//Debug range path==================================
/*
   dighsb->Connect(slot,chan,connect,DIGHSB_RANGE_75MV,filter);  //0dB atten X16 gain
   dighsb->Connect(slot,chan,connect,DIGHSB_RANGE_110MV,filter);
   dighsb->Connect(slot,chan,connect,DIGHSB_RANGE_150MV,filter);
   dighsb->Connect(slot,chan,connect,DIGHSB_RANGE_200MV,filter);
   dighsb->Connect(slot,chan,connect,DIGHSB_RANGE_310MV,filter);
   dighsb->Connect(slot,chan,connect,DIGHSB_RANGE_400MV,filter);
   dighsb->Connect(slot,chan,connect,DIGHSB_RANGE_625MV,filter);
   dighsb->Connect(slot,chan,connect,DIGHSB_RANGE_875MV,filter);
   dighsb->Connect(slot,chan,connect,DIGHSB_RANGE_1_25MV,filter);
   dighsb->Connect(slot,chan,connect,DIGHSB_RANGE_1_75MV,filter);
   dighsb->Connect(slot,chan,connect,DIGHSB_RANGE_2_5MV,filter);
   dighsb->Connect(slot,chan,connect,DIGHSB_RANGE_3_5MV,filter);
   dighsb->Connect(slot,chan,connect,DIGHSB_RANGE_5V,filter);
*/

//==================================================


//===Debug ADC=======================================
	
float dataArray[1024];
	float adc = DigHsbReadADC(slot,1);
	//DigHsbReadADCFifo( slot,1, dataArray );
//===End ADC========================================	
	
	
     dighsb->ReadRegister(8,DIGHSB_GAIN_IN_RLY,&readData);
	 dighsb->ReadRegister(8,DIGHSB_GAIN_OUT_RLY,&readData);
	 dighsb->ReadRegister(8,DIGHSB_FILTER_IN_RLY,&readData);
	 dighsb->ReadRegister(8,DIGHSB_FILTER_RLY,&readData);
	 dighsb->ReadRegister(8,DIGHSB_GATE_ENABLE,&readData);
	 dighsb->ReadRegister(8,DIGHSB_BYPASS_RLY,&readData);
	 dighsb->ReadRegister(8,DIGHSB_ATTEN_GND_RLY,&readData);
	
	 dighsb->Connect(8,1,DIGHSB_CONN_DUT_SE_P_A,DIGHSB_RANGE_1_25V,DIGHSB_FILTER_22MHZ);//DIGHSB_FILTER_BYPASS);

	dighsb->SetFilter(8,1,DIGHSB_FILTER_NONE);
//===End===========================================================

//===Debug code to sweep Sample Clock Frequency from 200 to 400MHz in 5MHz steps=======

//	DigHsbSet10MHzClock(8,DIGHSB_INT_10MHZ);
//	double dds_fr_freq = pow(2,28); //268.435456 MHz
//	dighsb->SetClock(8,DIGHSB_CLKSEL_DDS,(dds_fr_freq)/4.0);
//	WaitmSec(1);

//	int k;
//	double sampleFreq;
//	for (k=0;k<=40;k++)
//	{
//		sampleFreq = double(k)*5.137397782e6+200e6;
//		dighsb->SetClock(8,DIGHSB_CLKSEL_DDS,sampleFreq/4.0);
//		tester->WaitmSec(1.0);
//	}
//===End of Sample Clock Freq debug section======================================
	
//	long long tw = DigHsbReadDDS(8,DIGHSB_DIV_DDS);
//	tw = DigHsbReadDDS(8,DIGHSB_FREQ_DDS);
//	dighsb->SetClock(8,DIGHSB_CLKSEL_DDS,113.0 MHz);
//	tw = DigHsbReadDDS(8,DIGHSB_FREQ_DDS);
//	dighsb->SetClock(8,DIGHSB_CLKSEL_DDS,181.0 MHz);
//	tw = DigHsbReadDDS(8,DIGHSB_FREQ_DDS);
//  double freq = 28.125e6;
    double clkFreq = 187.5;	 
//  int div = 5;
	dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS,clkFreq MHz);
	//DigHsbDdsSetFrequency(slot,DIGHSB_FREQ_DDS,13.2200e6);	//1480MHz VCO
//  
//    DigHsbSetClkDividers(8, 8, 2);
//	DigHsbDdsSetFrequency(8,DIGHSB_FREQ_DDS,11.7500e6);
//	DigHsbSetClkDividers(8, div, 2);
//	DigHsbDdsSetFrequency(8,DIGHSB_FREQ_DDS,freq);
//   
//
////DigHsbDdsSetFrequency(slot,DIGHSB_FREQ_DDS,ddsFreq);
//	DigHsbSetClkDividers(8, 5, 2);
//for(int i =0; i<50000; i++)
//{
//	DigHsbDdsSetFrequency(8,DIGHSB_FREQ_DDS,18.500e6);   //1480MHz VCO
//	WaitmSec(50);
//	DigHsbDdsSetFrequency(8,DIGHSB_FREQ_DDS,23.1250e6); //1850MHz VCO
//	WaitmSec(50);
//
//}
//	
//	DigHsbSetClkDividers(8, 7, 2);
//for(int i =0; i<50000; i++)
//{
//	DigHsbDdsSetFrequency(8,DIGHSB_FREQ_DDS,13.2200e6);	//1480MHz VCO
//	WaitmSec(50);
//	DigHsbDdsSetFrequency(8,DIGHSB_FREQ_DDS,16.520000e6);  //1850MHz VCO
//	WaitmSec(50);
//}
//
//	DigHsbSetClkDividers(8, 8, 2);
//for(int i =0; i<50000; i++)
//{
//	DigHsbDdsSetFrequency(8,DIGHSB_FREQ_DDS,11.562500e6); //1480MHz VCO
//	WaitmSec(50);
//	DigHsbDdsSetFrequency(8,DIGHSB_FREQ_DDS,14.40000e6);  //1850MHz VCO
//	WaitmSec(50);
//}
//	DigHsbSetClkDividers(8, 4, 2);
//	DigHsbSetClkDividers(8, 5, 2);
//	DigHsbSetClkDividers(8, 6, 2);
//	DigHsbSetClkDividers(8, 7, 2);
//	DigHsbSetClkDividers(8, 8, 2);
//       
//
//DigHsbDdsSetFrequency(8,DIGHSB_FREQ_DDS,23.4375e6);
//
//DigHsbSet10MHzClock(8,DIGHSB_EXT_10MHZ);
//DigHsbSet10MHzClock(8,DIGHSB_INT_10MHZ);

//DigHsbDdsSetFrequency(8,DIGHSB_DIV_DDS, 12 MHz);
//DigHsbSetDDS(8,DIGHSB_DIV_DDS, 0x098968000000);
//DigHsbSetDDS(8,DIGHSB_DIV_DDS, 0x0A0F2094F228);
//DigHsbSetDDS(8,DIGHSB_DIV_DDS,0x09d068000000);
//DigHsbSetDDS(8,DIGHSB_FREQ_DDS,0x0A8968000000); // 11.048... MHZ
//DigHsbSetDDS(8,DIGHSB_FREQ_DDS,0x176C18000000);
//dighsb->WriteRegister(8,0x77,0x0);
//dighsb->WriteRegister(8,0xA5,0x0);
//dighsb->WriteRegister(8,0xA5,0xFFFF);
//dighsb->SetClock(8,DIGHSB_CLKSEL_DDS,113.50 MHz);

}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

