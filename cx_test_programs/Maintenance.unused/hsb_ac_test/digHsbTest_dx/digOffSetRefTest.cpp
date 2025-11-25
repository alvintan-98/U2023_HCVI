
// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 
//9/09/2008 rer Change to add AwgHsb offset FW > 27
#include "StdAfx.h"
#include "TestExecApi.h"
#include "digHsbTest.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define CPLD_ADR_OFFSET(pin) AWGHSB_CPLD_ADR_OFFSET * (pin -1) //awg and dig the same offset in cpld

extern "C" TESTAPP_API void DigOffSetRefTest() 
{   // OffSetDac test channel1	
//{ TestScape Parameters Auto Generated

// Start writing your test function here.
  
  const int NUM_AVGS = 50;
  CString chStr = "Channel 1 ";
  CString str;
  CString message;
  int digSlot  = GetSlotNumber(DIGHSB);
  int awgSlot  = GetSlotNumber(AWGHSB);
  int digChan  = tester->GetParmInt("DIG_CHANNEL");
  int awgChan  = tester->GetParmInt("AWG_CHANNEL");

  float loLimit		= 0.30;
  float hiLimit		= 0.65;
  if (awgChan == 2){ chStr = "Channel 2 ";}
  
  // Check for OVI in slot 2
  int oviSlot = 2;
  int sbaSlot = 1;
  unsigned int	oviScrChan  = OVI_CHAN1;
  unsigned int 	oviMeasChan = OVI_CHAN2;
  char          buff[128];
  STEPREG		sbaRelay2Bits;
  bool testFailed = false;  
  float    oviSet = 0.0;

  if (awgChan == AWG_CHAN2)
  {
 	oviScrChan  = OVI_CHAN2;
	oviMeasChan = OVI_CHAN1;
	sbaRelay2Bits = ~(0x000B);		 // also connect analog 4 to Measure_In to minimize offset
  }

  if (!(ovi->IsOvi(oviSlot))) 
  {
	testFailed = TRUE;
	sprintf (buff,"  ...ERROR: OVI not detected in slot %d", oviSlot);
	ShowTraceMessage(buff, MESSAGE_TYPE_ERROR);
  }
  ovi->BoardInit(oviSlot);
  sba->BoardInit(sbaSlot);
  // Setup OVI & SBA
  // Connect OVI Channels 1 & 2 to analog bus lines 1,2,3 & 4
  // sense lines are disabled and local ground sense employed.
  // channels map correctly only for Analog bus
  ovi->ConnectAnalog(oviSlot,oviScrChan,VI_LOCAL);  //connect Analog1 to ovi chan1(if AwgChan==1)
  ovi->ConnectAnalog(oviSlot,oviMeasChan,VI_LOCAL); //connect Analog3 to ovi chan2(if AwgChan==1)
  ovi->ConnectLocalGroundSense(oviSlot,VI_RELAY_CLOSE);
  tester->WaitmSec(10); //wait 
    
  //Awg and Dig-----------------------------------------------
  AWGHSB_FILTER    awgFilter  = AWGHSB_FILTER_100MHZ;
  double awgRange             = 2.5;	

  DIGHSB_RANGE digRange       = DIGHSB_RANGE_2_5V;   //gain x1
  DIGHSB_FILTER digFilter     = DIGHSB_FILTER_BYPASS; //DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_40MHZ;////DIGHSB_FILTER_22MHZ;// //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,

//Source OVI chan1 to Analog1,
//Analog1  to DutRef_Awg,  
//DutRef_Awg to DutRef_Dig to Analog3 to OVI chan2, measure at OVI chan2
  int dutIndex = 0;
  int index = 0;
  STEPREG rlyControlReg	;
  STEPREG relayBits;
  STEPREG digRlyControlReg;  
  STEPREG digRelayBits;	 
  STEPREG digRlyFirmOffSet = 0x0;     //rer 10/29/07
  STEPREG awgRlyFirmOffSet = 0x0;
  
  if(dighsb->ReadInterfaceFpgaRev(digSlot) >= 40)
  {
	digRlyFirmOffSet = 0x40;
  }

  if(dighsb->ReadInterfaceFpgaRev(awgSlot) >=40) //temporary use for awg may be bug in awg api
  {
	awgRlyFirmOffSet = 0x40; //AWGHSB_CPLD_NEW_FW_OFFSET;
  }		
  for(dutIndex = 0; dutIndex<2; dutIndex++)
  {
	 // Setup OVI to Force Voltage on CH 1  
	oviSet = 0.0;
	ovi->SetVoltage(oviSlot, oviScrChan, oviSet,0.025,-0.025,OVI_RANGE_50MA); //set ovi to zero avoid hot switch

	rlyControlReg = AWGHSB_DUT_RLY + CPLD_ADR_OFFSET(awgChan) +  awgRlyFirmOffSet; 
	relayBits	  = AWGHSB_DUT_RLY_REF_A;
    digRelayBits  = DIGHSB_DUT_RLY_REF_A;
	//digRlyControlReg = DIGHSB_DUT_RLY + CPLD_ADR_OFFSET(digChan); 
	  digRlyControlReg = DIGHSB_DUT_RLY + CPLD_ADR_OFFSET(digChan) + digRlyFirmOffSet; //rer 10/29/07
	if(dutIndex == 1)
	{
		index = 3;
		relayBits	 = AWGHSB_DUT_RLY_REF_B;
		digRelayBits = DIGHSB_DUT_RLY_REF_B;
	}

	awghsb->WriteRegister(awgSlot, rlyControlReg, relayBits);
	//connect to dut_P_B
	//AwgHsbSetOutputConnect (awgSlot, awgChan, AWGHSB_DUT_MAP[index], true);
	//AwgHsbSetOffsetReference(awgSlot, awgChan, AWGHSB_OFFSET_DAC, 0.0);
	//awghsb->Connect(awgSlot,awgChan,AWGHSB_DUT_MAP[index],awgRange,awgFilter, true); //AWGHSB_FILTER_50MHZ //AWGHSB_CONN_DUT_SE_P_A
    //awghsb->SetOffsetReference(awgSlot, awgChan,AWGHSB_OFFSET_DUT,0.0); //close external offset dut path WILL UNCOMMENT WHEN USING NEW DRIVER
 	
	//loop back  a external offset to analog bus
	rlyControlReg	= AWGHSB_SRC_OFFSET_RLY + CPLD_ADR_OFFSET(awgChan) +  awgRlyFirmOffSet;  
	relayBits		= AWGHSB_SRC_OFFSET_RLY_ABUS | AWGHSB_SRC_OFFSET_RLY_DUT_REF; //AWGHSB_OFFSET_ABUS1;
	awghsb->WriteRegister(awgSlot, rlyControlReg, relayBits);

	//AwgHsbCloseRelay(awgSlot, awgChan,rlyControlReg, relayBits); //connect ANALOG1 OR 3 to Ref Offset path
	//DigHsbSetInputConnect (digSlot, digChan, DIGHSB_DUT_MAP[index], true);
	//dighsb->Connect(digSlot,digChan,DIGHSB_DUT_MAP[index],digRange,digFilter, true);
    //dighsb->SetOffsetReference(digSlot, digChan,DIGHSB_OFFSET_DUT,0.0); //close external offset 
	
	dighsb->WriteRegister(digSlot, digRlyControlReg, digRelayBits);
	//loop a external offset to analog bus
	//digRlyControlReg = DIGHSB_MEAS_OFFSET_RLY + CPLD_ADR_OFFSET(digChan); 
	digRlyControlReg = DIGHSB_MEAS_OFFSET_RLY + CPLD_ADR_OFFSET(digChan)+ digRlyFirmOffSet; //rer 10/29/07
	digRelayBits	 = DIGHSB_MEAS_OFFSET_RLY_ABUS | DIGHSB_MEAS_OFFSET_RLY_DUT_REF; //OFFSET_ABUS1;
	dighsb->WriteRegister(digSlot, digRlyControlReg, digRelayBits); 

	//DigHsbCloseRelay(digSlot, digChan,digRlyControlReg, digRelayBits); //connect ANALOG1 to Ref Offset path
	
	//Setup OVI to Force Voltage on CH 1  
	oviSet = 0.5;
	ovi->SetVoltage(oviSlot, oviScrChan, oviSet,0.025,-0.025,OVI_RANGE_50MA);
	ovi->GateOn(oviSlot, oviScrChan);

	//Setup OVI to Measure Voltage on CH2 (Analog 3)
	ovi->SetCurrent(oviSlot, oviMeasChan, 0 uA, 5.0, -5.0);
	ovi->GateOn(oviSlot, oviMeasChan);
	tester->WaitmSec(1);

	// Take Measurement
	float result = ovi->MeasureVoltage(oviSlot, oviMeasChan);
	
	//AwgHsbSetOutputConnect(awgSlot, awgChan, AWGHSB_CONN_DUT_SE_P_A, true);
	//DigHsbDumpAllRelaysInfo(digSlot, digChan);	  
	str.Format("%s%s%s%d%s%d", " Ext OffSet ", DUT_CONNECTION[index], " Awg",awgChan,"_Dig",digChan);
	tester->DLog(AUTONUM,str,result,loLimit,hiLimit,U_V);
	
    
	dighsb->Disconnect(digSlot,digChan);
    awghsb->Disconnect(awgSlot,awgChan);
	//AwgHsbOpenRelay(awgSlot, awgChan, rlyControlReg, relayBits); 
	//DigHsbOpenRelay(digSlot, digChan, digRlyControlReg, digRelayBits);   
    awghsb->SetOffsetReference(awgSlot, awgChan,AWGHSB_OFFSET_DAC,0.0); //reset offset DAC connection
																		//will remove when driver fix
	dighsb->SetOffsetReference(digSlot, digChan,DIGHSB_OFFSET_DAC,0.0); //reset offset DAC connection
																		//will remove when driver fix
    dighsb->BoardInit(digSlot);
    awghsb->BoardInit(awgSlot, true, true);
  }																						
  ovi->GateOff(oviSlot, oviScrChan);
  ovi->GateOff(oviSlot, oviMeasChan);
  ovi->BoardInit(oviSlot);
}

/*
	if (awgChannel == AWG_CHAN2)
	{
		oviPosChannel = OVI_CHAN2;
		oviNegChannel = OVI_CHAN1;
		sbaRelay2Bits = ~(0x000B);		 // also connect analog 4 to Measure_In to minimize offset
	}

    // Print Initial Message
    sprintf (buff,"  AWG CH.%d Rider Relay Test ...",awgChannel);
    ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

    // create dlog test name, comment
    sprintf (test_name_buff, "  AWG CH.%d Rider Relay Test", awgChannel);
    sprintf (slot_num_buff, "AWG in SLOT %d", slot);
    // Initial DLOG Header
    tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

    // Check for OVI in slot 2
    if (!(ovi->IsOvi(g_masterVI))) 
	{
        testFailed = TRUE;
        sprintf (buff,"  ...ERROR: OVI not detected in slot %d", g_masterVI);
        ShowTraceMessage(buff, MESSAGE_TYPE_ERROR);
    }
    else 
	{
		// default is no factory test mode
		error_2vr  = 0.80f;	// 2Volt Range Error:	800mV (40%)
		error_p5vr = 0.20f;	// 0.5Volt Range Error: 200mV (40%)

        // Set Error Based On FACTORY_TEST_MODE and Output Range
        if (tester->GetGParmBool(FACTORY_TEST_MODE)) 
		{
			error_2vr  = 0.40f;	// 2Volt Range Error:   400mV (20%)
			error_p5vr = 0.10f;  // 0.5Volt Range Error: 100mV (20%)
       }

        // Setup OVI & SBA

        // Connect OVI Channels 1 & 2 to analog bus lines 1,2,3 & 4
		// sense lines are disabled and local ground sense employed.
		// channels map correctly only for Analog bus
		ovi->ConnectAnalog(g_masterVI,oviPosChannel,VI_LOCAL);
		ovi->ConnectAnalog(g_masterVI,oviNegChannel,VI_LOCAL);
		ovi->ConnectLocalGroundSense(g_masterVI,VI_RELAY_CLOSE);

		// open all SBA relays
		SetBusRelays(g_sbaSlot, 0xFFFF);
		SetAnalogBusMeasureRelays(g_sbaSlot, 0xFFFF);
*/






