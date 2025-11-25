//
// Copyright (C) LTX Corporation 2008
//               ALL RIGHTS RESERVED
//
// Author: Naomi Nguyen 
// Module: Meter_DC_DUT_Tests.cxx
// Created: May 21, 2008
// Description:
//

#include "Meter_DC_DUT_Tests.hxx"
#include "dctm_lib.hxx"
#include "dctm_char_tests.hxx"
#include "TestExecApi.h"

void DCMeter_DUT_Tests(Opvar_struct opvar, int &noTest, int &noFails)
{
	DiagCriteriaFlt dlogF;
	diagDlogHelper*                     pDlog;
	boolean rtnBool = true;                 // AND the dlogBool result with this for each parameter
	boolean dlgBool = false;                // true=pass from dlogF between function
	boolean passBool = false;               // pass/fail test result
	int parameterRangeNum = 1;
	int parameterRangeMax = 4;
	int switchVal, cage_number, pogo_section;
	HVLB_SWITCHES switch_on[4];  // intialize ???
	char rangeString[512];
	char message[512];
	char filename[512];
	FILE *pFile;
	UINT  OviSlot;
	UINT  SbaSlot;

	double rangeValueArray[] = {0.02,0.10,0.20,11.0};
	double forceV;
	unsigned long long dcRelays;  

	double highMeterArray[1000], lowMeterArray[1000];
	double sourceValRet[1000];       //returns the value of the source during meter read
	double highDutConnec90Percent, lowDutConnec90Percent;
	double highDutDisconnec10Percent, lowDutDisconnec10Percent;
	double timeTarget, meterConnectLowerLimit, meterConnectUpperLimit;

	//Acquire Mode
	//set the sampling parameters 
	char parameterString[512];
	const unsigned long sampleSize = 1000; 
	double beforeDelay =0;     
	int average =65536;
	int noofAverages=1;
	double betweenDelay = (average+beforeDelay)*1.04;
	//sampleSize = noofAverages*average;
	int sampleWait = int(betweenDelay*noofAverages * 1.04);
	beforeDelay = beforeDelay * 1e-6;  
	betweenDelay = betweenDelay * 1e-6;

	//Init the SBA Syncbus
	// Get pointer to instrument drivers  TODO: move into TesterConfigurationChecks
	pSbaDriver = (StiSba *) GetIDriverPointer(TH_SLOT_SBA);
	pOviDriver =  (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
	pMeterManDriver = (StiMeterMan *) GetIDriverPointer(BOX_METERMAN);
	pDctmDriver = (Dctm*) GetIDriverPointer(TH_SLOT_DCTM);
	if( pDctmDriver == NULL )
	{
		dlogF.printf( "Internal Software Error: Could not get pointer to Instrument Driver\n");
		return;
	}

	pDlog = new diagDlogHelper( (char*)"", 4 /*numChans*/, 12 /*column width*/, 6 /*precision*/);
	pDlog->SetSimulationAsPass();
	pDlog->SimulatedDataIsNotAvailable();
	pDlog->Program_SingleStepMode = opvar.SingleStepMode;
	pDlog->Program_BreakInTestNum = opvar.BreakInTestNum;

	const char *dataDirStr = getenv("DATA_DIR");
	
	for (unsigned int connectionMode = dctm_char_tests::SIO_path;  connectionMode < dctm_char_tests::BP_path; connectionMode++) // 0:SpecialtyIO, 1:Backplane(disabled for now)
	{  
		if (connectionMode == dctm_char_tests::SIO_path)
  			dcRelays =  DCTM_CONN_RELAY_DMHP_DMLP   |  // Connect pedestal inputs to GND
    								DCTM_CONN_RELAY_DMLP_GND    |
										0    |
										0	|  // Close Specialty I/O relays
										0;
		else
				dcRelays =  DCTM_CONN_RELAY_DMHP_DMLP   |  // Connect pedestal inputs to GND
    								DCTM_CONN_RELAY_DMLP_GND    |
										DCTM_CONN_RELAY_DSDZ_BDZ    |
										DCTM_CONN_RELAY_BMH_DMHD	|  // Close backplane relays
										DCTM_CONN_RELAY_BML_DMLD;

		for ( int slotNum = 1; slotNum < OEM_TOTAL_SLOTS; slotNum++)
		{
			// Skip Slots not selected
			if (  !IsUserSelectedSlot(opvar.SlotNums, slotNum) ) 
				continue; 
			// Skip Slots without the correct Board Type
			if (StiIDriver::GetBoardType(slotNum) != TH_SLOT_DCTM) 
				continue;

			// Get the ovi slot and intialize for the board being tested
			OviSlot = OviSlotForCageSlot(slotNum);
			pOviDriver->BoardInit(OviSlot);
			StiIDriver::WaitmSec(25);
			forceV = 0.0;
			pOviDriver->SetVoltage(OviSlot, OVI_CHAN7, forceV, 0.05, -0.05); 
			pOviDriver->SetVoltage(OviSlot, OVI_CHAN8, forceV, 0.05, -0.05);
			pOviDriver->ConnectLocalGroundSense(OviSlot, VI_RELAY_CLOSE);
			// VI_LOCAL = force line only, sense relay is open
			pOviDriver->Connect(OviSlot, OVI_CHAN7, VI_LOCAL); // Force only
			pOviDriver->Connect(OviSlot, OVI_CHAN8, VI_LOCAL); // Force only
			pOviDriver->GateOn(OviSlot, OVI_CHAN7);
			pOviDriver->GateOn(OviSlot, OVI_CHAN8);
			StiIDriver::WaitmSec (30);

			// Get the sba slot and intialize for the board being tested
			SbaSlot = SbaSlotForCageSlot(slotNum);
			pSbaDriver->BoardInit(SbaSlot);
			pSbaDriver->SyncBusInit(SbaSlot);
			boolean isOK = !pDctmDriver->BoardInit( slotNum );
			StiIDriver::WaitmSec(25);
			if ( isOK == false )
			{
				dlogF.printf( "Instrument Error: Could not initialize board slot: %d\n", opvar.SlotNums);  
				return;
			}

			if (connectionMode == dctm_char_tests::SIO_path) // SpecialtyIO
			{
				// for Daphne's debug on ca-hydra-lx
				sprintf(message,"\n\nEnter pogo section of SPIO cable for slot %d (1 for J1B or 4 for J4B) \n\n", slotNum);
				string prompt1(message);

				const char* strRes = tester->QuestionBox( prompt1.c_str() );
				pogo_section = atoi( strRes );

				cage_number = (slotNum / OEM_TESTHEAD_SLOTS);
				if (cage_number == 0)
				{
   				//hvlb_switch_on(HVLB_SEL_DZ1); // Select SPIO DZ for quadrant 1
					hvlb_switch_on(HVLB_SEL_DQ1); // Select DC load bus (OVI 8 to Meter Lo, OVI 7 to Meter Hi) for quadrant 1 
				}	
				else if (cage_number == 1)
					hvlb_switch_on(HVLB_SEL_DQ2);
				else if (cage_number == 2)
					hvlb_switch_on(HVLB_SEL_DQ3);
   			else if (cage_number == 3)
					hvlb_switch_on(HVLB_SEL_DQ4);

				for (int dcChan = 0; dcChan < 4; dcChan++)
				{
					sprintf(message,"DC channel for channel %d (Enter 1 for DC12, 3 for DC34, 5 for DC56, 7 for DC78)\n\n ", dcChan+1);
					string prompt2(message);
					strRes = tester->QuestionBox( prompt2.c_str() );
					switchVal = atoi( strRes );

					if (pogo_section == 1)
					{
						switch (switchVal)
						{
							case 1:
								switch_on[dcChan] = HVLB_SEL_12DL1B;
								break;
							case 3:
								switch_on[dcChan] = HVLB_SEL_34DL1B;
								break;	
							case 5:
								switch_on[dcChan] = HVLB_SEL_56DL1B;
								break;
							case 7:
								switch_on[dcChan] = HVLB_SEL_78DL1B;
								break;
						}
					}
					else
					{
						switch (switchVal)
						{
							case 1:
								switch_on[dcChan] = HVLB_SEL_12DL4B;
								break;
							case 3:
								switch_on[dcChan] = HVLB_SEL_34DL4B;
								break;	
							case 5:
								switch_on[dcChan] = HVLB_SEL_56DL4B;
								break;
							case 7:
								switch_on[dcChan] = HVLB_SEL_78DL4B;
								break;
						}
					}
				}
			}  // end of SpecialIO Connection Mode query

			for (int testType = 0; testType < 2; testType++)   // 0 : Connect Test, 1 : Disconnect Test
			{		
				sprintf(message,"Slot%d",slotNum);
				if (dataDirStr)
				{
					sprintf(filename, "%s/%s_%s_%s.xls",dataDirStr,message,connectionMode==dctm_char_tests::SIO_path?"SPIO":"Backplane", testType==0?"DutConnect":"DutDisconnect");
					pFile = fopen (filename,"a");
				}
				
				if (testType == 0) // Dut Connect Test
					pDlog->DefineTest((char*)"dctm_char: DCMeter_DutConnect_Test",  (char*)"912-1123-00F00", slotNum, 1,  (char*)"_CHX", (char*)"_CH"); 
				else  // Dut Disconnect Test
					pDlog->DefineTest((char*)"dctm_char: DCMeter_DutDisconnect_Test",  (char*)"912-1123-00F00", slotNum, 1,  (char*)"_CHX", (char*)"_CH");
				
				for ( int chanNum=1; chanNum<=4; chanNum++)
				{
					pDlog->DataLogTestTitle();

					if (connectionMode == dctm_char_tests::SIO_path) // if SpecialtyIO mode, turn on the hvlb switch
					{
						hvlb_switch_on(switch_on[chanNum-1]);
						StiIDriver::WaitmSec(25);
					}	

					if (testType == 0) // Dut Connect Test
						pDlog->DefineTest((char*)"dctm_char: DCMeter_DutConnect_Test",  (char*)"912-1123-00F00", slotNum, chanNum,  (char*)"_CHX", (char*)"_CH"); 
					else  // Dut Disconnect Test
						pDlog->DefineTest((char*)"dctm_char: DCMeter_DutDisconnect_Test",  (char*)"912-1123-00F00", slotNum, chanNum,  (char*)"_CHX", (char*)"_CH");

					// The OVI voltage sources(OVI7 and OVI8) apply 2V to MH and ML
					forceV = 2.0;
					pOviDriver->SetVoltage(OviSlot, OVI_CHAN7, forceV, 0.05, -0.05); 
					pOviDriver->SetVoltage(OviSlot, OVI_CHAN8, forceV, 0.05, -0.05);
    				pOviDriver->ConnectLocalGroundSense(OviSlot, VI_RELAY_CLOSE);
					// VI_LOCAL = force line only, sense relay is open
    				pOviDriver->Connect(OviSlot, OVI_CHAN7, VI_LOCAL); // Force only
    				pOviDriver->Connect(OviSlot, OVI_CHAN8, VI_LOCAL); // Force only
    				pOviDriver->GateOn(OviSlot, OVI_CHAN7);
  		  			pOviDriver->GateOn(OviSlot, OVI_CHAN8);
    				StiIDriver::WaitmSec (30);

					if (testType == 0) // Connect Test, pre-condition
						pDctmDriver->DisconnectDC( slotNum, chanNum, dcRelays);
					else // Disconnect Test, pre-condition
						pDctmDriver->ConnectDC(slotNum, chanNum, dcRelays);
					StiIDriver::WaitmSec (1);

					pDctmDriver->SetDCMsrRange (slotNum, chanNum, 11.0 /*rangeValueArray[rangeIndex]*/); // set Range to 11V
					pDctmDriver->SetDCMsrFilter(slotNum, chanNum, DCTM_DMSR_FILTER_BYPASS); //no filter
					// set meter to aquire mode
					pDctmDriver->SetDCMsrCapture (slotNum, chanNum, noofAverages, DCTM_DMSR_CAPTURE_MODE_ACQUIRE, sampleSize, beforeDelay);

					if (testType == 0) // Connect Test
						pDctmDriver->ConnectDC(slotNum, chanNum, dcRelays);  // close relay on Meter
					else  // Disconnect Test
						pDctmDriver->DisconnectDC( slotNum, chanNum, dcRelays);

					// start sample
					pDctmDriver->StartDCMsr(slotNum, chanNum, SYNCBUS_LINE_DISABLED, noofAverages, betweenDelay);//noofaverages here is no of triggers       
					pDctmDriver->GenerateDCSelfTestTriggers(slotNum,chanNum);
					pDctmDriver->ReadDCMsrCapture(slotNum, chanNum,&highMeterArray[0],&lowMeterArray[0],&sourceValRet[0],0.1);

					//pDctmDriver->StopDCMsr(slotNum, chanNum);

#if 0
					printf("High Meter Read Back\n");
					for (int index = 0; index < sampleSize; index++)
					{
						printf("highMeterArray[%d] = %f \n", index, highMeterArray[index]);
					}
					printf("Low Meter Read Back \n");
					for (int index = 0; index < sampleSize; index++)
					{
						printf("lowMeterArray[%d] = %f \n", index, lowMeterArray[index]);
					}
#endif				
					//data logging for excel     

					if (pFile)
					{
						sprintf(message,"\n\nHigh Meter\tLow Meter\t Slot %d \t Channel %d\n\n",slotNum, chanNum);
						fprintf (pFile, message);
						for (int index = 0; index < sampleSize; index++)
						{
 							fprintf (pFile, "%f\t%f\n",highMeterArray[index],lowMeterArray[index]);
						}
					}

					timeTarget = 100e-6;
					meterConnectLowerLimit = 0.0;
					meterConnectUpperLimit = 200e-6;

					if (testType == 0) // Connect Test
					{
						if (connectionMode == dctm_char_tests::SIO_path)
							sprintf(parameterString,"SPIO,DutConnect,High,DC,Meter"); 
						else
							sprintf(parameterString,"Backplane,DutConnect,High,DC,Meter"); 
					
						pDlog->DefineParameter( (char*)"DM_ConnectHigh", 4 /*parameterRangeNum 11V*/, timeTarget, (char*)"S", between, meterConnectLowerLimit, meterConnectUpperLimit,parameterString, (char*)"DiagSignalName1");
						highDutConnec90Percent = ArrayConnect90Percent(&highMeterArray[0],sampleSize, forceV);
						// Dlog Parameter
						dlgBool = pDlog->DataLogParameterAndBreakOnFail( highDutConnec90Percent, FloatFormat); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat

						if (connectionMode == dctm_char_tests::SIO_path)
							sprintf(parameterString,"SPIO,DutConnect,Low,DC,Meter");
						else
							sprintf(parameterString,"Backplane,DutConnect,Low,DC,Meter");

						pDlog->DefineParameter( (char*)"DM_ConnectLow", 4 /*parameterRangeNum 11V*/, timeTarget, (char*)"S", between, meterConnectLowerLimit, meterConnectUpperLimit,parameterString, (char*)"DiagSignalName1");
						lowDutConnec90Percent  = ArrayConnect90Percent(&lowMeterArray[0],sampleSize, forceV);
						// Dlog Parameter
						dlgBool = pDlog->DataLogParameterAndBreakOnFail( lowDutConnec90Percent, FloatFormat); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
					}
					else // Disconnect Test
					{
						if (connectionMode == dctm_char_tests::SIO_path)
							sprintf(parameterString,"SPIO,DutDisconnect,High,DC,Meter"); 
						else
							sprintf(parameterString,"Backplane,DutDisconnect,High,DC,Meter");

						pDlog->DefineParameter( (char*)"DM_DisconnectHigh", 4 /*parameterRangeNum 11V*/, timeTarget, (char*)"S", between, meterConnectLowerLimit, meterConnectUpperLimit,parameterString, (char*)"DiagSignalName1");
						highDutDisconnec10Percent = ArrayDisconnect10Percent(&highMeterArray[0],sampleSize, forceV);
						// Dlog Parameter
						dlgBool = pDlog->DataLogParameterAndBreakOnFail( highDutDisconnec10Percent, FloatFormat); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat

						if (connectionMode == dctm_char_tests::SIO_path)
							sprintf(parameterString,"SPIO,DutDisconnect,Low,DC,Meter");
						else
							sprintf(parameterString,"Backplane,DutDisconnect,Low,DC,Meter");

						pDlog->DefineParameter( (char*)"DM_DisconnectLow", 4 /*parameterRangeNum 11V*/, timeTarget, (char*)"S", between, meterConnectLowerLimit, meterConnectUpperLimit,parameterString, (char*)"DiagSignalName1");
						lowDutDisconnec10Percent  = ArrayDisconnect10Percent(&lowMeterArray[0],sampleSize, forceV);
						// Dlog Parameter
						dlgBool = pDlog->DataLogParameterAndBreakOnFail( lowDutDisconnec10Percent, FloatFormat); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
					}
				}
				if (pFile)
					fclose (pFile);
			}	
			pOviDriver->GateOff(OviSlot,OVI_CHAN7);
			pOviDriver->GateOff(OviSlot,OVI_CHAN8);
			pOviDriver->Disconnect(OviSlot, OVI_CHAN7);
			pOviDriver->Disconnect(OviSlot, OVI_CHAN8);
			pOviDriver->ConnectLocalGroundSense(OviSlot, VI_RELAY_OPEN);	
			// Return the Board to the Init Condition
			pDctmDriver->BoardInit( slotNum );
			pOviDriver->BoardInit(OviSlot);
			pSbaDriver->BoardInit(SbaSlot);
			StiIDriver::WaitmSec (30); 			
  	}	
	}  // ConnectionMode, 0 : SpecialtyIO, 1 : Backplane 
} // DCMeter_DUT_Test() 

