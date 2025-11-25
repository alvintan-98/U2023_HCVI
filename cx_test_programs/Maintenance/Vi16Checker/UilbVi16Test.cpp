#include "UilbDutSiteChecker.h" // DutSiteCommon includes

#include "Ovi/OviIDriver.h"  // spr 85332
#include "Multipliers.h" // Should be the last #include

#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"

#undef  AUTONUM
#define AUTONUM -10000

// SPR 85332
static double MeasureVi16_GS(int slot)
{
	STEPREG int_data;
	double unitsPerBit, voltage;

	unitsPerBit = ((10.0 * 2.0) / (double)0xFFFF) * 10357.0 / 10000.0;

	// GND to BUF_GS
	ovi->WriteRegister (slot, MUX_CONTROL_REGISTER, 0x0800);
	WaitmSec (5);
	ovi->ReadData (slot, &int_data);
	voltage = ((short) int_data) * unitsPerBit;
	voltage = -1.0 * voltage;
	return voltage;
}


trumped_result UilbVi16Test (int InstSlot)
{
	int     masterVISlot = OviSlotForCageSlot(InstSlot);
	char    tname[80];
	char    comment[40];
	int     testPin;
	double  iTest;
	double  vClamp;
	double  result[24];
	double  resultM[24];
	double  voltageF;
	double  voltDiff[24];
	int     passFlag = 1; /* 1=pass, 0=fail */

	tester->DLogTestTitle("Vi16 DUT IO Test");

	LTXC::Core::Resource HprfRsrc("_HPRF_DI");
	  
	if (!HprfRsrc.empty()){ 
	  // loop on all slots and find if there is LTXC_HPRF_DI instrument, then find it's variation. If the variation is <14, skip the Vi16 DutIO test
	  for (int slotNum =0; slotNum< 256; slotNum++){
	    
	    if (!HprfRsrc.constructMask(false)[slotNum]) continue;
	    
	    LTXC::Core::Instrument *instr = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum);
	    if (instr){ //if it is a valid instrument. At this point we found the HPRF slot
	      std::string InstName = instr->getName();
	      const LTXC::Core::InstrumentId &instrId(instr->getId());
	      std::string VariationStr = instrId.variationId();
	      int variation = stoi(VariationStr);
	      if( variation < 14){ // Check if the varition if below 14, if it is, skip the test
		std::string MsgStr = " Detected: "+ InstName + " Var: "+VariationStr;
		tester->DLog(0, MsgStr.c_str(),
			     TR_NO_INT, TR_NO_INT, TR_NO_INT, U_INT, NULL, InstSlot, 0);
		tester->DLogTestMessage(1, "  Skipping Vi16 DUT IO Test - HPRF_DI variation is below 14");
		return Skipped_result;
	      }
	      else //otherwise continue running the test
		break;
	    }//if (instr)
	  }//for (int slotNum =0;
	} //if (!HprfRsrc.empty()

	bool lbOK = DcvLoadboardInterface::IsInstrumentCompatible(InstSlot);
	if (!lbOK) {

		// SPR 127096 - Upgrade the test result from "Not Run" to "Untested" for this slot,
		// This tells the summary code which instrument type should have "u" for this test.
		LB_TYPE lbType = DcvLoadboardInterface::GetLoadboardType();
		string desc    = DcvLoadboardFeatures::getDescription(lbType);
		tester->DLog(0, desc.c_str(),
				TR_NO_INT, TR_NO_INT, TR_NO_INT, U_INT, NULL, InstSlot, 0);

		tester->DLogTestMessage(1, "  Skipping Vi16 DUT IO Test - Wrong or Missing Loadboard");
		return Skipped_result;
	}
	bool chickletOK = DcvLoadboardInterface::IsChickletCompatible(InstSlot);
	if (!chickletOK) {
		tester->DLogFailMessage(InstSlot,0,0, "Chicklet Compatibility", "Failed");
		return Fail_result;
	}
	else
	{
		tester->DLogPassMessage(InstSlot,0,0, "Chicklet Compatibility", "Passed"); // SPR_164040
	}

	bool useChicklet = DcvLoadboardInterface::IsChickletStyle();
	Chicklet *ilbtm = NULL;
	if (useChicklet)
	{
		int ILBTMSlot = instrumentSlotToLbSlot(InstSlot);
		ilbtm = new Chicklet(ILBTMSlot);
		ilbtm->WritePort(IO_BIT_0, OFF); // LED on
	}

	ovi->BoardInit(InstSlot);
	ovi->GateOff  (InstSlot);
	
	ovi->BoardInit(masterVISlot);		// open all output relays
	ovi->GateOff  (masterVISlot);		// clear all 8 channels
	ovi->GateOn   (masterVISlot, 1);


	// SETUP TO MEASURE VOLTAGE WITH MASTER VI ON THE CALIBRATION BUS AND
	// USE OVI_2 CH1 ON FORCEH_CAL LINE TO MEASURE VOLTAGE WITH TEST CHANNEL GATED OFF
	ovi->SetRelays(masterVISlot, 1,	OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);	

	/* SET MASTER VI TO FORCE 1uA MEASURE VOLTAGE ON FORCEH_CAL BUS */
	ovi->SetCurrent(masterVISlot, 1, -1 uA, 10.0, -10.0, OVI_RANGE_5MA);

	for (testPin = 1; testPin <= 16; testPin++)
	{
		iTest = -1.0 mA;	vClamp = 10.0 V;


		/* Channel OPEN */

		// USE VI GROUND (local) SENSE FOR ALL 8 CHANNELS
		ovi->ConnectLocalGroundSense(InstSlot, VI_RELAY_CLOSE); 

		// SPR 85332  Sept 21   for modified Ovi driver code
		if (1) //  need to detect 974-0122-01 ( OVi with 16K/10K divider to DGS_CH? )
		{
			ovi->ConnectLocalGroundSense( masterVISlot, VI_RELAY_CLOSE); 
		}

		ovi->GateOn    (InstSlot, testPin);
		ovi->SetRelays (InstSlot, testPin, VI_RELAY_CLOSE, VI_RELAY_CALIBRATION);	/* Force line to FORCEH_CAL */
		ovi->SetCurrent(InstSlot, testPin, iTest, vClamp, -vClamp, VI_RANGE_5MA);	/* -1mA */
		WaitmSec(4);
		resultM[testPin] = ovi->MeasureVoltage(masterVISlot, 1);   /* Force */
		result [testPin] = ovi->MeasureVoltage(InstSlot, testPin); /* Sense */

		sprintf(tname,"OVI 2, Ch1 Measure");
		sprintf(comment,"OUTPUT RELAYs OPEN");
		passFlag &= tester->DLog(abs(AUTONUM), tname, resultM[testPin], -10.3, -9.2, U_V, comment, InstSlot, testPin);
		sprintf(tname,"VI16");
		sprintf(comment,"OUTPUT SWITCHs OPEN");
		passFlag &= tester->DLog(AUTONUM, tname, result[testPin],  -10.3, -9.2, U_V, comment, InstSlot, testPin);
		
		/* force -1 mA */
		ovi->Connect   (InstSlot, testPin, VI_REMOTE);						/* close F & S output relays */
		ovi->SetCurrent(InstSlot, testPin, iTest, vClamp, -vClamp, VI_RANGE_5MA);	/* -1mA */
		WaitmSec(4);
		resultM[testPin] = ovi->MeasureVoltage(masterVISlot, 1);
		result [testPin] = ovi->MeasureVoltage(InstSlot, testPin);
		voltDiff[testPin] =  result[testPin] - resultM[testPin];

		
		sprintf(tname,"VI16 Force %5.1f mA", iTest*1e3);
		sprintf(comment,"OVI Meas. V");

		if (testPin < 9)	// measure I across 8.2K
		{
			passFlag &= tester->DLog(abs(AUTONUM)*3, tname, resultM[testPin], -8.97, -7.97, U_V, comment, InstSlot, testPin);

			sprintf(comment,"VI Meas. V");
			passFlag &= tester->DLog(AUTONUM, tname, result[testPin],  -8.5, -7.5, U_V, comment, InstSlot, testPin);

			//Check difference between both measures
			sprintf(comment,"VI minus OVI Diff");
			passFlag &= tester->DLog(AUTONUM, tname, voltDiff[testPin],  -0.55, 0.55, U_V, comment, InstSlot, testPin);

		}
		else	// measure I across 470 ohm 
		{
			passFlag &= tester->DLog(abs(AUTONUM)*6, tname, resultM[testPin], -0.55, -0.44, U_V, comment, InstSlot, testPin);

			sprintf(comment,"VI Meas. V");
			passFlag &= tester->DLog(AUTONUM, tname, result[testPin],  -0.50, -0.42, U_V, comment, InstSlot, testPin);

			//Check difference between both measures
			sprintf(comment,"VI minus OVI Diff");
			passFlag &= tester->DLog(AUTONUM, tname, voltDiff[testPin],  -0.2, 0.2, U_V, comment, InstSlot, testPin);

		}

		// -----------------------------------  SPR 85332
		// CHECK VI VOLTAGE WITH RESPECT TO GROUND SENSE AT A DUT RESISTOR

		voltageF = 2.0 V;
		ovi->SetVoltage(InstSlot, testPin, voltageF, +5.0 mA, -5.0 mA);
		ovi->ConnectLocalGroundSense(InstSlot, VI_RELAY_OPEN); 
		WaitmSec(4);
		result [testPin] = MeasureVi16_GS(InstSlot);
		sprintf(tname,"VI16 Force 2.0V");
		sprintf(comment,"VI GS Meas. @ DUT GND");
		passFlag &= tester->DLog(abs(AUTONUM)*30, tname, result[testPin], 0.1, 0.3, U_V, comment, InstSlot, testPin);

		// CHECK VI VOLTAGE WITH GROUND SENSE AT VI LOCAL
		ovi->ConnectLocalGroundSense(InstSlot, VI_RELAY_CLOSE);
		WaitmSec(4);
		result [testPin] = MeasureVi16_GS(InstSlot);
		sprintf(comment,"VI GS Meas. @ Local GND");
		passFlag &= tester->DLog(AUTONUM, tname, result[testPin], -0.1, 0.1, U_V, comment, InstSlot, testPin);

		ovi->ConnectLocalGroundSense(InstSlot, VI_RELAY_OPEN);
		ovi->SetRelays (InstSlot, testPin, VI_RELAY_OPEN, VI_RELAY_CALIBRATION); // Force line to FORCEH_CAL
		ovi->Disconnect(InstSlot, testPin);  // open F & S and Analog relays
	}

	// CHECK TO MAKE SURE THAT THE SENSE MUX IS REALLY TURNED ON CHANNELS 9 - 16.
	// FORCE A VOLTAGE ON CHANNELS 1 - 8, MEASURE THAT VOLTAGE ON 9 - 16.
	//sprintf(tname,  "-- VI16 Slot %d Ck Sense Switch 9 - 16: Force -1.0, Meas -0.5 V", InstSlot);
	//tester->DLogTestMessage(0,tname);

	// open CAL relays on Master
	ovi->SetRelays (masterVISlot, 1, VI_RELAY_OPEN, VI_RELAY_CALIBRATION);			
	ovi->BoardInit(InstSlot);		// open all VI output relays and initialize channels
	ovi->GateOff(InstSlot);

	// use VI Local Gnd for test for all 8 channels
	ovi->ConnectLocalGroundSense(InstSlot, VI_RELAY_CLOSE);	

	for (testPin = 1; testPin <= 8; testPin++) 
	{
		ovi->SetVoltage (InstSlot, (testPin), -1.0 V, 5.0 mA, -5.0 mA);
		ovi->GateOn(InstSlot, testPin);
		ovi->SetRelays  (InstSlot, (testPin), VI_RELAY_CLOSE, VI_RELAY_OUTPUT);	// close both F & S relays
		ovi->SetCurrent (InstSlot, testPin + 8, 1 uA, 4.0 V, -4.0 V);
		ovi->GateOn(InstSlot, testPin + 8);
		ovi->SetRelays  (InstSlot, testPin + 8, VI_RELAY_CLOSE, VI_RELAY_SENSE);	// close Sense relays
		WaitmSec(4);
		result [testPin] = ovi->MeasureVoltage(InstSlot, testPin + 8);

		sprintf(tname,  "VI Ch %d Meas. Sense MOS Switch", testPin + 8);
		sprintf(comment,"Forcing Volt Ch %d", testPin);
		passFlag &= tester->DLog(abs(AUTONUM)*10,tname, result[testPin], -0.55, -0.45, U_V,comment, InstSlot, testPin + 8);

		ovi->Disconnect(InstSlot, testPin);
		ovi->Disconnect(InstSlot, testPin + 8);
	}

	// CHECK TO MAKE SURE THAT THE SENSE MUX IS REALLY TURNED ON CHANNELS 1 - 8.
	// FORCE A VOLTAGE ON CHANNELS 9 - 16, MEASURE THAT VOLTAGE ON 1 - 8.

	// sprintf(tname,  "-- VI16 Slot %d Ck Sense Switch 1 - 8: Force -1.0, Meas -1.0 V", InstSlot);
	// tester->DLogTestMessage(0,tname);

	for (testPin = 9; testPin <= 16; testPin++) 
	{
		ovi->SetVoltage(InstSlot, (testPin), -1.0 V, 5.0 mA, -5.0 mA);
		ovi->GateOn(InstSlot, testPin);
		ovi->SetRelays (InstSlot, (testPin), VI_RELAY_CLOSE, VI_RELAY_OUTPUT);	// close both relays
		ovi->SetCurrent(InstSlot, testPin - 8, 1 uA, 4.0 V, -4.0 V);
		ovi->GateOn(InstSlot, testPin - 8);
		ovi->SetRelays (InstSlot, testPin - 8, VI_RELAY_CLOSE, VI_RELAY_SENSE);	// close Sense relays
		WaitmSec(4);
		result [testPin] = ovi->MeasureVoltage(InstSlot, testPin - 8);

		sprintf(tname,  "VI Ch %d Meas. Sense MOS Switch", testPin - 8);
		sprintf(comment, "Forcing Volt Ch %d", testPin);
		passFlag &= tester->DLog(abs(AUTONUM)*11,tname, result[testPin], -1.1, -0.9, U_V,comment, InstSlot, testPin - 8);

		ovi->Disconnect(InstSlot, testPin);
		ovi->Disconnect(InstSlot, testPin - 8);
	}
	
	ovi->BoardInit(masterVISlot);		// open all output relays
	ovi->BoardInit(InstSlot);               //SPR 165661 - Add init.

	if (ilbtm) {
		ilbtm->WritePort(0xFF);
	}

	return passFlag ? Pass_result: Fail_result;
} // end UilbVi16Test()

