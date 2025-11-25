//
// Copyright (C) LTX Corporation 2008
//               ALL RIGHTS RESERVED
//
// Author: Naomi Nguyen 
// Module: Meter_DC_Tests.cxx
// Created: May 21, 2008
// Description:
//
#include "Meter_DC_MeasurePath_Tests.hxx"
#include "dctm_lib.hxx"
#include "dctm_char_tests.hxx"
#include "TestExecApi.h"

// Local file variables

static const int METER_BOX_GPIB_ADDR = 24;

// Macro Definition ************************************************************
#define DCTM_INFO_STRING_LEN 1024

/*************************************************************************************************/

void DCMeter_InputResistance_Test(Opvar_struct opvar, int &noTest, int &noFails)
{
#if 0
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

	// Init the Meter here (looke at TesterConfig in dctm_cal_tests.cxx
	pDlog = new diagDlogHelper( (char*)"", 4 /*numChans*/, 12 /*column width*/, 6 /*precision*/);
	pDlog->SetSimulationAsPass();
	pDlog->SimulatedDataIsNotAvailable();
	pDlog->Program_SingleStepMode = opvar.SingleStepMode;
	pDlog->Program_BreakInTestNum = opvar.BreakInTestNum;

	const char *dataDirStr = getenv("DATA_DIR");
	
	for (int connectionMode = 0;  connectionMode < 1; connectionMode++) // 0:SpecialtyIO, 1:Backplane(disabled for now)
	{  
  		dcMeterHiRelays =  0	|  // Close Specialty I/O relays (Meter Hi/Lo)
						//DCTM_CONN_RELAY_CML_DMLD	|
						DCTM_CONN_RELAY_DSHS_DMHP	|  // Connect SS to meter pedestal inputs
						DCTM_CONN_RELAY_DSLS_DMLP ;
		
  		dcMeterLoRelays =  //DCTM_CONN_RELAY_CMH_DMHD	|  // Close Specialty I/O relays (Meter Hi/Lo)
						0	|
						DCTM_CONN_RELAY_DSHS_DMHP	|  // Connect SS to meter pedestal inputs
						DCTM_CONN_RELAY_DSLS_DMLP ;
						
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

			pDlog->DefineTest((char*)"dctm_char: DCMeter_InputResistance_Test",  (char*)"912-1123-00F00", slotNum, 1,  (char*)"_CHX", (char*)"_CH");
			pDlog->DataLogTestTitle();
				
			for ( int chanNum=1; chanNum<=4; chanNum++)
			{
				for (int meterInput=0; meterInput<2; meterInput++) // 0 is Meter Hi, 1 is Meter Lo
				{
					if (meterInput==0)
						forceV = 11.0;
					else
						forceV = -11.0;
						
				// The OVI voltage sources(OVI7 and OVI8) apply 2V to MH and ML
				pOviDriver->SetVoltage(OviSlot, OVI_CHAN7, forceV, 0.05, -0.05); 
				//pOviDriver->SetVoltage(OviSlot, OVI_CHAN8, forceV, 0.05, -0.05);
    			pOviDriver->ConnectLocalGroundSense(OviSlot, VI_RELAY_CLOSE);
				// VI_LOCAL = force line only, sense relay is open
    			pOviDriver->Connect(OviSlot, OVI_CHAN7, VI_LOCAL); // Force only
    			//pOviDriver->Connect(OviSlot, OVI_CHAN8, VI_LOCAL); // Force only
    			pOviDriver->GateOn(OviSlot, OVI_CHAN7);
  		  		//pOviDriver->GateOn(OviSlot, OVI_CHAN8);
    			StiIDriver::WaitmSec (30);

    			// Set HP3458A to 10V range and Connect to the DC Source Differential Outputs
    			//pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,12.0, false, nplc_1, 8 );  // 10V range, don't reset, 8 digits, 10 NPLC, 10V range
				pMeterManDriver->Configure3458ACurrentDC(METER_BOX_GPIB_ADDR, double rngI, false /*doReset*/, nplc_1, 8)
    			pDctmDriver->WaitmSec(10);

				pDctmDriver->ConnectDC(slotNum, chanNum, dcRelays);
				StiIDriver::WaitmSec (1);

				

				pDctmDriver->SetDCMsrRange (slotNum, chanNum, 11.0 /*rangeValueArray[rangeIndex]*/); // set Range to 11V
				//pDctmDriver->SetDCMsrFilter(slotNum, chanNum, DCTM_DMSR_FILTER_BYPASS); //no filter
				// set meter to aquire mode
				//pDctmDriver->SetDCMsrCapture (slotNum, chanNum, noofAverages, DCTM_DMSR_CAPTURE_MODE_ACQUIRE, sampleSize, beforeDelay);

				// start sample
				//pDctmDriver->StartDCMsr(slotNum, chanNum, SYNCBUS_LINE_DISABLED, noofAverages, betweenDelay);//noofaverages here is no of triggers       
				//pDctmDriver->GenerateDCSelfTestTriggers(slotNum,chanNum);
				//pDctmDriver->ReadDCMsrCapture(slotNum, chanNum,&highMeterArray[0],&lowMeterArray[0],&sourceValRet[0],0.1);

			    // Set DC source to coarse DAC and Full Differential Mode
        		pDctmDriver->SetDCSrcCoarseDAC(slotNum, chanNum, DCTM_DSRC_COARSE_DAC_DAC1);
        		pDctmDriver->SetDCSrcDiffMode(slotNum, chanNum, DCTM_DSRC_DIFF_MODE_FULL);
        		pDctmDriver->SetDCSrcOffsetToGround (slotNum, chanNum);

        		// select coarse/fine DAC data from fpga register B0 or B1
        		pDctmDriver->WriteRegister(slotNum, chanNum, (unsigned short)0xAB, (unsigned short)0x8000);

        		// Sets the stable source output to 0.0 volts
        		pDctmDriver->SetDCSrcDAC (slotNum, chanNum, DCTM_DSRC_DAC_COARSE, 0x8000);
        		pDctmDriver->SetDCSrcDAC (slotNum, chanNum, DCTM_DSRC_DAC_FINE, 0x8000);
        		StiIDriver::WaitmSec (1);

        		// set dc source common mode offset
        		pDctmDriver->SetDCSrcOffset (slotNum, chanNum, 0.0);

				m1 = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);

				timeTarget = 120e-6;
				meterConnectLowerLimit = 1e-9;
				meterConnectUpperLimit = 900e-6;

				sprintf(parameterString,"SPIO,DutConnect,High,DC,Meter"); 
				
				pDlog->DefineParameter( (char*)"DM_ConnectHigh", 4 /*parameterRangeNum 11V*/, timeTarget, (char*)"S", between, meterConnectLowerLimit, meterConnectUpperLimit,parameterString, (char*)"DiagSignalName1");
				highDutConnec90Percent = ArrayConnect90Percent(&highMeterArray[0],sampleSize, forceV);
				// Dlog Parameter
				dlgBool = pDlog->DataLogParameterAndBreakOnFail( highDutConnec90Percent, FloatFormat); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat

				sprintf(parameterString,"SPIO,DutConnect,Low,DC,Meter");

				lowDutConnec90Percent  = ArrayConnect90Percent(&lowMeterArray[0],sampleSize, forceV);
				// Dlog Parameter
				dlgBool = pDlog->DataLogParameterAndBreakOnFail( lowDutConnec90Percent, FloatFormat); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
				}
			}
			if (pFile)
				fclose (pFile);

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
#endif	
} // DCMeter_InputResistance_Test() 

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
