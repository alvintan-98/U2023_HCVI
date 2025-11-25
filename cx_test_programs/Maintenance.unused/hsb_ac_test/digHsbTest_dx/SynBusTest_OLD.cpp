// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "digHsbTest.h"
#include "DspHsbCommon.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
//========================================================
//This use synBus Trigger peek poke instead using drive 
//THESE REGISTERS NEED TO BE ADD TO DRIVER 
#define   DIGHSB_SYN_INT_RCV  0x1a  // internal sync bus receive enable reg
#define   DIGHSB_SYN_INT_DRV  0x1b  // internal sync bus drive enable reg
#define   DIGHSB_SYN_EXT_RCV  0x1c  // external sync bus receive enable reg
#define   DIGHSB_SYN_EXT_DRV  0x1d  // external sync bus drive enable reg

#define   DIGHSB_MEM_LOOP  0x194  
    
#define DIGHSB_DSP_START_MUX  0x10c
#define DIGHSB_DSP_STOP_MUX   0x10d
#define DIGHSB_DSP_START_SYNL 0x110
#define DIGHSB_DSP_STOP_SYNL  0x111
//=========================================================
UINT  sbaSlot, oviSlot;
bool DigHsbTriggerLocal (UINT slot,UINT pin, int digLoop, int synLine);
//==========================================================
extern "C" TESTAPP_API void SynBusTest() 
{  
	int SN = tester->GetModeVarInt("SERIAL_NUMBER");
  CString strNote = tester->GetModeVarString("NOTE");
	CString strName = tester->GetParmString("TESTNAME");
	int slot = GetSlotNumber(DIGHSB);//tester->GetModeVarInt("SLOT");//get slot from Mode Variable measure SLOT
	CString strType = tester->GetModeVarString("SOURCE_TYPE");
	int chan = tester->GetParmInt("CHANNEL");	
	CString chStr = "Channel 1 ";

	STEPREG chanAdrOffset = 0x0;	
	STEPREG readDataMemHig = 0x0;
	STEPREG readDataMemMid = 0x0;
	STEPREG readDataMemLow = 0x0;
	STEPREG readDataDummy;
	STEPREG readData = 0x0;
	STEPREG writeData = 0x0000;
	STEPREG lengthHi = 0x0000;
	STEPREG lengthLo = 0x0000;
	STEPREG startAdrHi = 0x0000;
	STEPREG startAdrLo = 0x0000;

	unsigned int length = 1 * 1024;
	unsigned int N      = length;  // alias
    unsigned int startAdr = 0;
	

	startAdrHi = ((STEPREG) ((startAdr & 0x7f0000) >> 16));
    startAdrLo = ((STEPREG) ((startAdr & 0x00ffff)      ));

	lengthHi = ((STEPREG) ((length & 0x7f0000) >> 16));
	lengthLo = ((STEPREG) ((length & 0x00ffff)      ));


  bool  pass = true;
  UINT  sbaSlot, 
        oviSlot;
  char  slotStr[64];
  double sampleFreq = 0.0 ;
  
 
  if (chan == 2)
  {
	chanAdrOffset = DIGHSB_MEM_ADR_OFFSET;
	chStr = "Channel 2 ";
  }
  // get SBA and OVI slots
  sbaSlot = SbaSlotForCageSlot(slot);
  oviSlot = OviSlotForCageSlot(slot);

 	//==Select sampling clock for DIGHSB
	sampleFreq = 65.536e6; //
	dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
   // DigHsbSet10MHzClock(slot,DIGHSB_EXT_10MHZ);

    
	
	//==Connect Digitizer Channel to Dut Bus to get sinewave
    DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V;   //gain x1
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_COAX_USER; //DIGHSB_CONN_DUT_SE_P_A; //DIGHSB_CONN_COAX_USER;
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_BYPASS;//DIGHSB_FILTER_40MHZ;//DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,
	dighsb->Connect(slot,chan,connect,range,filter);
	tester->WaitmSec(20);

	//initial setup for generator 
    int gpibGen1 = 1; //gpibAddr = 15
	float level1 = 10 dBm;
	double inFreq   = 10 MHz; 
	SmeSetOutput (gpibGen1, inFreq, level1); //turn on generator for stablize
	SmeGateOn  (gpibGen1);
	tester->WaitmSec(10);  
    int i = 0;
	
      // check syncbus
	 int kLoop = 1;
	 int trigger = 2; 
	 int dig_loop  = 1;
	 int syn_trig = 1;  //start capture using syn pulse using peek and poke
	 for (i = 0; i < 8; i++)
	 {
		
      memset(fArray,  0, sizeof(float)*N*dig_loop);
	  memset(fArray2, 0, sizeof(float)*N);
	  dighsb->LoadWaveform(slot, chan, startAdr, N*dig_loop, fArray);

    int synLine = i;
		//setup freq for generator
		inFreq = inFreqArray[i];
		SmeSetOutput (gpibGen1, inFreq, level1); //turn on generator for stablize
		// setup sba
		sba->SyncBusMasterEnable(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1+i));
		sba->WaitmSec(10);    
	
//====Add peek and poke code from Tom to arm FPGA wait for synTrigger
//====Start ADD Tom code for start capture with synBus
		if(trigger == 1)
		{
			//==setup sync bus interface for DIGHSB:	
			dighsb->WriteRegister(slot,DIGHSB_SYN_EXT_DRV, 0x0000);  // disable all ext drivers just for Test trigger line
			dighsb->WriteRegister(slot,DIGHSB_SYN_INT_DRV, 0x0000);  // disable all int drivers just for Test trigger line
			dighsb->WriteRegister(slot,DIGHSB_SYN_EXT_RCV, 0x00ff);  // enable all ext receivers just for Test trigger line
			dighsb->WriteRegister(slot,DIGHSB_SYN_INT_RCV, 0x00ff);  // enable all int receivers

			dighsb->WriteRegister(slot,(DIGHSB_MEM_FLOW  + chanAdrOffset), 1);  // DSP <-> MEM

			// Set starting address:
			dighsb->WriteRegister (slot, DIGHSB_MEM_ADDR_H + chanAdrOffset, startAdrHi);
			dighsb->WriteRegister (slot, DIGHSB_MEM_ADDR_L + chanAdrOffset, startAdrLo);
		 
			// Set loop count:
			dighsb->WriteRegister(slot, (DIGHSB_MEM_LOOP + chanAdrOffset), dig_loop);
			//Read_register  (dig_slot, dig_chan, (DIGHSB_MEM_LOOP + dig_mem_offset), read_data)

			// Set length:
			dighsb->WriteRegister(slot, (DIGHSB_MEM_ADDR_H + chanAdrOffset), lengthHi);
			dighsb->WriteRegister(slot, (DIGHSB_MEM_ADDR_L + chanAdrOffset), lengthLo);

			// Check status:
			dighsb->ReadRegister(slot, (DIGHSB_MEM_STATUS + chanAdrOffset), &readData);
		        
			// Arm the digitizer: DIGHSB_MEM_ARM 
   			dighsb->WriteRegister(slot, (DIGHSB_MEM_ARM + chanAdrOffset), 0);
		        
			do {
				dighsb->ReadRegister(slot, (DIGHSB_MEM_STATUS + chanAdrOffset), &readData);
				} while ((readData & 0x00ff) != 0x53);
		    
			// Start the acquisition on trigger pulse:
		        
			// select sync trigger mode: 0 = CPU; 1 = DUAL; 2 = SYN
			int triggerMode = 2;
			dighsb->WriteRegister(slot, (DIGHSB_DSP_START_MUX + chanAdrOffset), triggerMode);
			
			// select sync line (i+1): mean trigger line3 when i = 2
			int synLine = i;
			dighsb->WriteRegister(slot, (DIGHSB_DSP_START_SYNL + chanAdrOffset), synLine);
				
			// Send trigger measure from SSBA
		  //Loop = 1 means send only one pusle to DIG to get one capture
			
			for(kLoop = 1; kLoop <= dig_loop; kLoop++)
			{
				sba->SyncBusCPUTrigger(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1+ synLine));
				tester->WaitmSec(100);
			}	
			//wait (1s)  -- wait past acqusition time

			// Check status:
			dighsb->ReadRegister(slot, (DIGHSB_MEM_STATUS + chanAdrOffset), &readData);

			// Stop the acquisition:   DIGHSB_DSP_STOP_MUX DIGHSB_DSP_STOP 
			dighsb->WriteRegister(slot, (DIGHSB_DSP_STOP_MUX + chanAdrOffset), 0);// cpu imm
			dighsb->WriteRegister(slot, (DIGHSB_DSP_STOP + chanAdrOffset), 0);
	        
			// Check status:
			dighsb->ReadRegister(slot, (DIGHSB_MEM_STATUS + chanAdrOffset), &readData);
	  
			}
//====End Tom code ==========================================================================
		else if(trigger == 2)  //user driver for syn DIGHSB_TRIGGER_SYNC_1
		{
			dighsb->Start(slot, chan, startAdr, N, (DIGHSB_TRIGGER)(i+1), FALSE,dig_loop); 
			//generate SSBA trigger
			for(kLoop = 1; kLoop <= dig_loop; kLoop++)
			{
				sba->SyncBusCPUTrigger(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1+ synLine));
				tester->WaitmSec(100);
			}	
		}
		else if(trigger == 3) //use Software trigger drive
		{
			dighsb->Start(slot, chan, startAdr, N, DIGHSB_TRIGGER_SW, FALSE, dig_loop); 
			for(kLoop = 1; kLoop <= dig_loop; kLoop++)
			{
				dighsb->Trigger(slot, chan);
				tester->WaitmSec(100);
			}		
		}
		
		else //use CPU trigger drive
		{
			dighsb->Start(slot, chan, startAdr, N, DIGHSB_TRIGGER_CPU, FALSE); 

		}
    if(chan == 2)
    {
	    dighsb->ReadWaveform(slot, chan, startAdr, ((int) N*dig_loop), NULL, fArray); //will store data to fArray 
    }
    else
    {
      dighsb->ReadWaveform(slot, chan, startAdr, ((int) N*dig_loop), fArray, NULL); //will store data to fArray 
    }
   float *timeArray = new float[N];
   int startDex = 0;
	 int stopDex  = N - 1; 
	 int stepDex  = 1;
	 float *MagTemp  = new float[N/2];
	 LogdBm(N,50, fArray ,MagTemp);
	 //first slice
	 ArrayGetVals((N*dig_loop), startDex, stopDex, stepDex, fArray ,timeArray);
	 LogdBm(N,50, timeArray ,MagTemp);

	 //second slice
	 startDex = stopDex;
	 stopDex  = stopDex*2;
	 ArrayGetVals((N*dig_loop), startDex, stopDex, stepDex, fArray ,timeArray);
	 LogdBm(N,50, timeArray ,MagTemp);
	 
	 //combine
	 LogdBm(N,50, fArray ,MagTemp);
	 
	 tester->WaitmSec(10);
	 delete [] MagTemp;
	}
	 // init ovi
      //ovi->BoardInit(oviSlot);  //initial OVI befor each loop run
    
  // reset DIGHSB board
  dighsb->BoardInit(slot,false);

}
  
//-----------------------------------------------------------------
// Add Loop trigger function to test new firmware on 03_03_06
//-----------------------------------------------------------------
// Trigger an acquisition on a pin
bool DigHsbTriggerLocal (UINT slot,UINT pin, int digLoop, int synLine)

{
    STEPREG readData = 0x0;
	STISTATUS   status = STISTATUS_ERROR;
    //STEPREG     bits, mask;
	STEPREG chanAdrOffset = 0x00;
	if (pin == 2){chanAdrOffset = 0x40;}
	if(synLine != NULL)
	{
		int kLoop = 1;  //Loop = 1 means send only one pusle to DIG to get one capture
		for(kLoop = 1; kLoop <= digLoop; kLoop++)
		{
			sba->SyncBusCPUTrigger(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1+ (synLine -1)));
			tester->WaitmSec(100);
		}	
	}
	else
	{
		int kLoop = 1;  //Loop = 1 means send only one pusle to DIG to get one capture
		for(kLoop = 1; kLoop <= digLoop; kLoop++)
		{
            tester->WaitmSec(100);
            dighsb->ReadRegister(slot, (DIGHSB_MEM_STATUS + chanAdrOffset), &readData);
			dighsb->WriteRegister(slot, (DIGHSB_DSP_START  + chanAdrOffset), 0);
		}

	}
    status = STISTATUS_OK;
    return status;
}


//----------End trigger Function-----------------------------------
//---------------------------------------------------------------------------------------------------------------------
// DigHrSyncBusTest
//---------------------------------------------------------------------------------------------------------------------
/*
#define POINTS          2
#define VOLTAGE         1.0
#define VOLTAGE_ERROR   0.1
#define MIN_LIMIT       (VOLTAGE-VOLTAGE_ERROR)
#define MAX_LIMIT       (VOLTAGE+VOLTAGE_ERROR)
  // local variables
  short pin, mode, i;
  float data[POINTS];
*/

  /*// log result
  if (!pass)
  {
    tester->SetFailed();
    ShowTraceMessage("...%s Test FAILED", tests[5].title);
  }
  
  return pass;*/
       /*  This code left from dighr may be need later    
		// check measure
        if ((data[POINTS-1] < MIN_LIMIT) || (data[POINTS-1] > MAX_LIMIT))
        {
          pass = false;
          tester->SetFailed();
          ShowTraceMessage("   SyncBus Line %d %s channel %d (measure=%.3f correct=%.1f)", i+1, 
                           mode == 1 ? "Sync" : "Async", pin, data[POINTS-1], VOLTAGE);
        }
		*/      
	 
   // setup ovi  may need later for checker
    //ovi->SetVoltage(oviSlot, pin, VOLTAGE, 0.01, -0.01);
    //ovi->ConnectAnalog(oviSlot, pin, OVI_LOCAL);
    //ovi->GateOn(oviSlot);
