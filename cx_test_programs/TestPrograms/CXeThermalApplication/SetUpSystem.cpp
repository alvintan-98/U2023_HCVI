// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "CXeThermalApplication.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

float awgWaveForm[1024];
double awgDblWaveForm[1024];

static void SetupDdp()
{
	// Set up the clocks 
	    ddp->MasterClock(DDP_INTERNAL_CLOCK, 100.0e6); // Master clock 100MHz
		ddp->C0Clock (TSET1, 10);
		ddp->T0Clock (TSET1, 2);

		ddp->C0Clock (TSET2, 10);
		ddp->T0Clock (TSET2, 4);

		//ddp->ClockSelect(SENDPINS,DDP_T0);
		//ddp->ClockSelect(RECEIVEPINS,DDP_T0);
		ddp->ClockSelect (ALLPINS, DDP_T0); // Set allpins at T0 rate

		//ddp->Format (SENDPINS, DDP_RZ);
		//ddp->Format (RECEIVEPINS, DDP_RZ);
		ddp->Format (ALLPINS, DDP_RZ);
	// Drive Enable Window
		//ddp->Delays (SENDPINS, TSET1, DDP_HIZ, 5.0e-9, 195.0e-9);
		//ddp->Delays (RECEIVEPINS, TSET1, DDP_HIZ, 5.0e-9, 195.0e-9);
		ddp->Delays (ALLPINS, TSET1, DDP_HIZ, 5.0e-9, 195.0e-9);
	// Drive Data Window
		//ddp->Delays (SENDPINS, TSET1, DDP_DRIVE,  10.0e-9, 190e-9);
		//ddp->Delays (RECEIVEPINS, TSET1, DDP_DRIVE,  10.0e-9, 190e-9);
		ddp->Delays (ALLPINS, TSET1, DDP_DRIVE,  10.0e-9, 190e-9);
	// Compare Window
		//ddp->Delays (SENDPINS, TSET1, DDP_COMPARE, 80.0e-9, 120.0e-9);
		//ddp->Delays (RECEIVEPINS, TSET1, DDP_COMPARE, 80.0e-9, 120.0e-9);
		ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, 80.0e-9, 120.0e-9);

	// Drive Enable Window
		//ddp->Delays (SENDPINS, TSET2, DDP_HIZ, 20.0e-9, 380.0e-9);
		//ddp->Delays (RECEIVEPINS, TSET2, DDP_HIZ, 20.0e-9, 380.0e-9);
		ddp->Delays (ALLPINS, TSET2, DDP_HIZ, 20.0e-9, 380.0e-9);
	// Drive Data Window
		//ddp->Delays (SENDPINS, TSET2, DDP_DRIVE,  40.0e-9, 360e-9);
		//ddp->Delays (RECEIVEPINS, TSET2, DDP_DRIVE,  40.0e-9, 360e-9);
		ddp->Delays (ALLPINS, TSET2, DDP_DRIVE,  40.0e-9, 360e-9);
	// Compare Window
		//ddp->Delays (SENDPINS, TSET2, DDP_COMPARE, 100.0e-9, 300.0e-9);
		//ddp->Delays (RECEIVEPINS, TSET2, DDP_COMPARE, 100.0e-9, 300.0e-9);
		ddp->Delays (ALLPINS, TSET2, DDP_COMPARE, 100.0e-9, 300.0e-9);

    // Set voltage levels
		/*
		ddp->SetRef (SENDPINS, DDP_VIH, 	5.0);
		ddp->SetRef (SENDPINS, DDP_VIL, 	0.0);
		ddp->SetRef (SENDPINS, DDP_VOH, 	3.5);
		ddp->SetRef (SENDPINS, DDP_VOL, 	2.0);
		ddp->SetRef (SENDPINS, DDP_IOH, 	10e-3);
		ddp->SetRef (SENDPINS, DDP_IOL, 	10e-3);
		ddp->SetRef (SENDPINS, DDP_VC, 	3.0);

		ddp->SetRef (RECEIVEPINS, DDP_VIH, 	5.0);
		ddp->SetRef (RECEIVEPINS, DDP_VIL, 	0.0);
		ddp->SetRef (RECEIVEPINS, DDP_VOH, 	3.5);
		ddp->SetRef (RECEIVEPINS, DDP_VOL, 	2.0);
		ddp->SetRef (RECEIVEPINS, DDP_IOH, 	10e-3);
		ddp->SetRef (RECEIVEPINS, DDP_IOL, 	10e-3);
		ddp->SetRef (RECEIVEPINS, DDP_VC, 	3.0);
*/
		ddp->SetRef (ALLPINS, DDP_VIH, 	5.0);
		ddp->SetRef (ALLPINS, DDP_VIL, 	0.0);
		ddp->SetRef (ALLPINS, DDP_VOH, 	3.5);
		ddp->SetRef (ALLPINS, DDP_VOL, 	2.0);
		ddp->SetRef (ALLPINS, DDP_IOH, 	10e-3);
		ddp->SetRef (ALLPINS, DDP_IOL, 	10e-3);
		ddp->SetRef (ALLPINS, DDP_VC, 	3.0);

		//ddp->PinRelayState(SENDPINS, DDP_DUT_DRV_CLOSE);
		//ddp->PinRelayState(RECEIVEPINS, DDP_DUT_DRV_CLOSE);
		ddp->PinRelayState(ALLPINS, DDP_DUT_DRV_CLOSE);
} 

void CreateWaveform(void)
{
	int i;
	for (i=0;i<1024;i++)
	{
		awgDblWaveForm[i] = sin(2.0*3.14159*i/1024);
		awgWaveForm[i] = (float) awgDblWaveForm[i];
	}
}

UINT OVI_SLOTS[/*NUM_OVI*/]   = {2,3,4,34,35,36,66,67,68,98,99,100};
UINT VI16_SLOTS[/*NUM_VI16*/] = {5,6,7,8,37,38,39,40,69,70,71,72,101,102,103,104};
UINT AWG_SLOTS[/*NUM_DIG*/] = {9,11,41,43,73,105,107};
UINT DIG_SLOTS[/*NUM_AWG*/] = {10,12,42,74,76,106,108};
//UINT DPC_SLOTS[NUM_DDP] = {16,18,15,19,14,20,13,21};
UINT DPC_SLOTS[/*NUM_DDP*/] = {21,13,20,14,19,15,18,16};
UINT DIGHR_SLOT = 44;
UINT AWGHR_SLOT = 75;

double   oviCurrent;
double   vi16Current;


extern "C" TESTAPP_API void SetUpSystem() 
{   // 
	UINT     iSlot,
		     iPin;

	oviCurrent	= GetParmFloat("OVICurrent")/1.0e3;
	vi16Current = GetParmFloat("VI16Current")/1.0e3;

	tester->DLog(AUTONUM,"OVI  Current",oviCurrent,U_mA);
	tester->DLog(AUTONUM,"VI16 Current",vi16Current,U_mA);
	// OVIs
	for (iSlot=0;iSlot<NUM_OVI;iSlot++)
	{
		ovi->BoardInit(OVI_SLOTS[iSlot]);
		for (iPin=1;iPin<9;iPin++)
		{
			ovi->Connect(OVI_SLOTS[iSlot],iPin,VI_LOCAL);
			if (iPin%2==0)
				ovi->SetVoltage(OVI_SLOTS[iSlot],iPin,0.0,+oviCurrent,-oviCurrent);
			else
				ovi->SetCurrent(OVI_SLOTS[iSlot],iPin,oviCurrent,+9.0,-9.0);

			ovi->GateOff(OVI_SLOTS[iSlot],iPin);
		}
		ovi->ConnectLocalGroundSense(OVI_SLOTS[iSlot],VI_RELAY_CLOSE);
	}
	// VI16s
	for (iSlot=0;iSlot<NUM_VI16;iSlot++)
	{
		vi->BoardInit(VI16_SLOTS[iSlot]);
		for (iPin=1;iPin<17;iPin++)
		{
			vi->Connect(VI16_SLOTS[iSlot],iPin,VI_LOCAL);
			if (iPin%2==0)
				vi->SetVoltage(VI16_SLOTS[iSlot],iPin,0.0,+vi16Current,-vi16Current);
			else
				vi->SetCurrent(VI16_SLOTS[iSlot],iPin,vi16Current,+9.0,-9.0);

			vi->GateOff(VI16_SLOTS[iSlot],iPin);
		}
		vi->ConnectLocalGroundSense(VI16_SLOTS[iSlot],VI_RELAY_CLOSE);
	}
	// DIGitizers
	for (iSlot=0;iSlot<NUM_DIG;iSlot++)
	{
		dig->BoardInit(DIG_SLOTS[iSlot]);
		dig->SetClock(DIG_SLOTS[iSlot],3,DSP_CLOCK_A,25.0E+006);
		dig->SelectClock(DIG_SLOTS[iSlot],3,DSP_CLOCK_A);
		dig->Connect(DIG_SLOTS[iSlot],3,DIG_DIFFERENTIAL,DIG_FILTER_7MHZ,DIG_RANGE_4V,DIG_DC_COUPLED,DIG_IMPED_HIGH);
	}

	dighr->BoardInit(DIGHR_SLOT); //SLM UPPERCAGE
	dighr->SetClock(DIGHR_SLOT,DSPHR_DDS_A,100.0E+003); //SLM UPPERCAGE
	dighr->SelectClock(DIGHR_SLOT,3,DSPHR_CLOCK_A); //SLM UPPERCAGE
	dighr->Connect(DIGHR_SLOT,3,DIGHR_DIFFERENTIAL); //SLM UPPERCAGE
	
	
	// AWGs
	for (iSlot=0;iSlot<NUM_AWG;iSlot++)
	{
		awg->BoardInit(AWG_SLOTS[iSlot]);
		awg->SetClock(AWG_SLOTS[iSlot],3,DSP_CLOCK_A,25.0E+006);
		awg->SelectClock(AWG_SLOTS[iSlot],3,DSP_CLOCK_A);
		awg->Connect(AWG_SLOTS[iSlot],3,AWG_DIFFERENTIAL,AWG_FILTER_5MHZ);
		awg->SetFS(AWG_SLOTS[iSlot],3,2.0f,2.0f,AWG_50OHM);
		awg->SetOffset(AWG_SLOTS[iSlot],3,2.0f,1.0f,AWG_50OHM);
		awg->LoadWaveform(AWG_SLOTS[iSlot],3,0,1024,awgWaveForm,awgWaveForm);
	}
	
	awghr->BoardInit(AWGHR_SLOT);   //SLM UPPERCAGE
	awghr->SetClock(AWGHR_SLOT,DSPHR_DDS_A,100.0E+003); //SLM UPPERCAGE
	awghr->SelectClock(AWGHR_SLOT,3,DSPHR_CLOCK_A); //SLM UPPERCAGE
	awghr->Connect(AWGHR_SLOT,3,AWGHR_DIFFERENTIAL); //SLM UPPERCAGE
	awghr->SetFilter(AWGHR_SLOT,3,AWGHR_FILTER_NOISE_REDUCTION); //SLM UPPERCAGE
	awghr->SetOffset(AWGHR_SLOT,3,0.0f); //SLM UPPERCAGE
	awghr->LoadWaveform(AWGHR_SLOT,3,"Rubbish",1024,awgDblWaveForm,1.0f); //SLM UPPERCAGE

	// now set up the DDP system
	ddp->Init();
	ddp->UnMap();
	ddp->SelectCage(1);
	ddp->SelectCage(2); //SLM UPPERCAGE
	ddp->SelectCage(3); //SLM UPPERCAGE
	ddp->SelectCage(4); //SLM UPPERCAGE

	ddp->EnableSite(1);
	ddp->EnableSite(2); //SLM UPPERCAGE
	ddp->EnableSite(3); //SLM UPPERCAGE
	ddp->EnableSite(4); //SLM UPPERCAGE
	
	short site;
	short pin = 1;
	short chan;
	short slot;
	int iChan = 1;
	
	for (site = 1; site <= 4; site++, pin = 1) //SLM UPPERCAGE
	//site=1; //SLM UPPERCAGE
	{
		for (int dpcNum = 0; dpcNum < NUM_DDP; dpcNum++)
		{
			slot = DPC_SLOTS[dpcNum];

			for (chan = 1; chan <=16; chan++) 
			{ 
				ddp->MapMultiDUTPin(site, pin, slot + (site - 1) * 32, chan);
				pin++;
			}
		}
	}

	char pattern[128];

	GetFilePath("burn_pattern.do", pattern); // for all cages
	ddp->PatternLoad(pattern);
	ddp->PatternCurrent(pattern);  
    SetupDdp();

}

