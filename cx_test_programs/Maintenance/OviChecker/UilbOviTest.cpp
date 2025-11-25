// tests the OVI interconnects any InstSlot
// InstSlot 2 is special test case

#include "UilbDutSiteChecker.h" // DutSiteCommon includes

#include "Ovi/OviIDriver.h"
#include "Multipliers.h" // Should be the last #include
#include "UDSDiagSupport.h"

#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"


#undef  AUTONUM
#define AUTONUM -10000
                             
// SPR 85332
static double MesureOvi_GS( int slot, int pin)
{
	STEPREG int_data, mux_data;
	double unitsPerBit, voltage;

	unitsPerBit = ((10.0 * 2.0) / (double)0xFFFF) * 10357.0 / 10000.0;

	// GND to BUF_GS
	mux_data = (pin - 1) * 64;  //  DGS MUX
	mux_data = 0x0800 + mux_data;
	ovi->WriteRegister (slot, MUX_CONTROL_REGISTER, mux_data);
	WaitmSec ( 5);
	ovi->ReadData (slot, &int_data);
	voltage = ((short) int_data) * unitsPerBit;
	voltage = -1.0 * voltage;
	return voltage;
}

trumped_result UilbOviTest (int InstSlot)
{
    char	tname[40], comment[40];
	int		testPin;
	int     testID;
	double	iTest;
	double	vClamp;
    int		passFlag=1;		/* 1=pass, 0=fail */
	
	STEPREG			dataR;

    tester->DLogTestTitle("Ovi DUT IO Test");
    tester->DLogSetChansPerSlot(OVI_PINS+1);


	//SPR 193857
	LTXC::Core::Resource HprfRsrc("_HPRF_DI");
	if (!HprfRsrc.empty()){ 
	  // loop on all slots and find if there is LTXC_HPRF_DI instrument, then find it's variation. If the variation is <14 and the slot number is 6,7,8 or 21 skip the Vi DutIO test
	  for (int slotNum =0; slotNum< 256; slotNum++)
	  {
		if (!HprfRsrc.constructMask(false)[slotNum]) continue;
		LTXC::Core::Instrument *instr = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum);
		if (instr) //if it is a valid instrument.
		{ 
		  std::string InstName = instr->getName();
		  const LTXC::Core::InstrumentId &instrId(instr->getId());
		  std::string VariationStr = instrId.variationId();
		  int variation = stoi(VariationStr);
		  std::cout<<"Found Thor. Variation: "<<  variation << "\tSlot: "<<  InstSlot  <<std::endl;
		  if(( variation < 14) && ((InstSlot == 6) || (InstSlot == 7) || (InstSlot == 8) || (InstSlot == 21)))
		  { // Check if the varition if below 14, if it is, skip the test
			  std::string MsgStr = " Detected: "+ InstName + " Var: "+VariationStr;
			  tester->DLog(0, MsgStr.c_str(), TR_NO_INT, TR_NO_INT, TR_NO_INT, U_INT, NULL, InstSlot, 0);
			  std::string dLogString = "     Skipping OVI DUT IO Test - HPRF_DI variation is below 14 and OVI Slot number: " + std::to_string(InstSlot);
			  tester->DLogTestMessage(1,  dLogString );
			  return Skipped_result;
		  }
		  else //otherwise continue running the test
			  break;
		}//if (instr)
	  }//for (int slotNum =0;
	} //if (!HprfRsrc.empty()









#if 0
	bool lbOK = DcvLoadboardInterface::IsInstrumentCompatible(InstSlot);
	if (!lbOK) {
		tester->DLogTestMessage(1, "  Skipping Ovi DUT IO Test - Wrong or Missing Loadboard");
		return Skipped_result;
	}
#endif
	bool chickletOK = DcvLoadboardInterface::IsChickletCompatible(InstSlot);
	if (!chickletOK) {
		tester->DLogFailMessage(InstSlot,0,0, "Chicklet Compatibility", "Failed");
		return Fail_result;
	}
	else
	{
		tester->DLogPassMessage(InstSlot,0,0, "Chicklet Compatibility", "Passed"); // SPR_164040
	}

	Chicklet *ilbtm = NULL;
	bool useChicklet = DcvLoadboardInterface::IsChickletStyle();
	if (useChicklet)
	{
		int ILBTMSlot = instrumentSlotToLbSlot(InstSlot);
		ilbtm = new Chicklet(ILBTMSlot);
		ilbtm->WritePort(IO_BIT_0, OFF); // Chicklet LED On
	}

   	ovi->BoardInit( InstSlot);
	ovi->GateOff  ( InstSlot);
	int masterVISlot = OviSlotForCageSlot(InstSlot);
	ovi->BoardInit(masterVISlot);
	ovi->GateOff  (masterVISlot);

	//////////////////////////////////////////////////////////////////
	// This code is specific for the LB_CX_ILB, 974-0223,
	// see schematic 912-0209, page 15, section A4 (lower left).
	// The schematic shows 5 (out of 8) Ovi Cbits from Slot 2
	// connected to a CPLD.
	//
    // That CPLD provides read-access to the C-bits, because the normal
	// access to the Ovi Cbits, through the resistor stack,
	// is missing on those 5 Cbits, but only for slot 2 (see page 13).
	//
	// This code tests those 5 Ovi Cbits, (i.e. Ovi slot 2 Cbits 1-5)
	// by reading a register in the CPLD via the DutBus.
	// It assumes the Dut Bus is working, likewise the loadboard CPLD.
	// A DutBus test is, or should be, in the SSBA checker
	//
	//////////////////////////////////////////////////////////////////

	LB_TYPE lbType = DcvLoadboardInterface::GetLoadboardType();
	if ((lbType == LB_CX_ILB) && (InstSlot == 2))
	{
		UINT	cBitRegSize;
		UINT    mask;
		UINT    lbRev  = DcvLoadboardInterface::GetRevision();

		if (lbRev < LB_SUPPORT_HS_REV) {
			cBitRegSize = 6;    // 6 cbits on old rev LB_CX_ILB
			mask        = 0x3f;
		}
		else {
			cBitRegSize = 5;    // 5 cbits on REV 3+ board
			mask        = 0x1f;
		}

		iTest = 2 mA;

		// These are the "other" channels on Ovi slot 2
		// (the ones that have normal resistor stacks)

		for (int oviChan = cBitRegSize + 1; oviChan <= OVI_PINS; oviChan++)
		{
			ovi->GateOn    (2, oviChan);
			ovi->Connect   (2, oviChan, OVI_REMOTE);
			ovi->SetCurrent(2, oviChan, iTest, 6.0 V, -6.0 V, OVI_RANGE_5MA);
		}

		//////////////////////////////////////////////////////////////
		// Write all 1's to the Cbits under test
		for (UINT myChan = 1; myChan <= OVI_PINS; myChan++) {
			ovi->SetCBits(2, myChan, OVI_RELAY_OPEN);
		}

		// expect all 1's
		UINT expectVal = 0xFF;
		sba->ReadDutBusRegister (0x0, &dataR);
		dataR     &= mask;
		expectVal &= mask;
		passFlag &= tester->DLog(0, "OVI 2 All CBITS Inactive", dataR, expectVal, expectVal, U_HEX16, "CPLD", InstSlot, 0);

		//////////////////////////////////////////////////////////////
		// Write 0's to the odd Cbits
		//   bit1 = 0x01
		//   bit3 = 0x04
		//   bit5 = 0x10
		//   bit7 = 0x40

		expectVal = 0xAA;
		for (UINT myChan = 1; myChan <= cBitRegSize; myChan = myChan+2) {
			ovi->SetCBits(2, myChan, OVI_RELAY_CLOSE);
		}

		sba->ReadDutBusRegister (0x0, &dataR);
		dataR     &= mask;
		expectVal &= mask;
		passFlag &= tester->DLog(AUTONUM, "OVI 2 Odd CBITS Active", dataR, expectVal, expectVal, U_HEX16, "CPLD", InstSlot, 0);


		//////////////////////////////////////////////////////////////
		// Write 1's to the odd Cbits
		// Write 0's to the even Cbits

		expectVal = 0x55;
		for (UINT myChan = 1; myChan <= cBitRegSize; myChan = myChan+2) {
			ovi->SetCBits(2, myChan, OVI_RELAY_OPEN);
		}
		for (UINT myChan = 2; myChan <= cBitRegSize; myChan = myChan+2) {
			ovi->SetCBits(2, myChan, OVI_RELAY_CLOSE);
		}

		sba->ReadDutBusRegister (0x0, &dataR);
		dataR     &= mask;
		expectVal &= mask;
		passFlag &= tester->DLog(AUTONUM, "OVI 2 Even CBITS Active", dataR, expectVal, expectVal, U_HEX16, "CPLD", InstSlot, 0);

		ovi->BoardInit(InstSlot);

	} // end if ((lbType == LB_CX_ILB) && (InstSlot == 2))

	//////////////////////////////////////////////////////////////////
	// This loop is generic for multiple loadboard types.
	// It tests the Ovi Force, Sense, and Cbit lines, using
	// a "resistor stack" (3.9k, 3.9k, 3.9k, 470), which is identical
	// on the chicklet and on both LB_AMX_DC_ILB and LB_CX_ILB.
	//
	// Note from Lew: the 912-0209 schematic is wrong, the resistors
	// on the 974-0223 loadboard are the same as on the chicklet.
	//
	// Note that the LB_CX_ILB does not have a resistor stack
	// for Ovi 2 channels 1-5, so those bits are skipped here.
	// Ovi 2 Cbits 1-5 were already tested in the section above.
	//////////////////////////////////////////////////////////////////

	// Default is 8 resistor stacks (1-8), for Chicklet loadboards,
	// LB_AMX_DC_ILB, and all LB_CX_ILB loadboard slots except slot 2.

	int firstResistorStack = 1;
	if ((lbType == LB_CX_ILB) && (InstSlot == 2))
	{
		UINT lbRev = DcvLoadboardInterface::GetRevision();
		if (lbRev < LB_SUPPORT_HS_REV) {
			firstResistorStack = 7; // Stacks 7 and 8
		} else {
			firstResistorStack = 6; // Stacks 6, 7 and 8
		}
	}

	// Start with all Cbits on, which creates two current paths,
	// (1) From "force" via (3.9k || internal 1K) + 3.9k + 470 to ground.
	//     Note the Ovi has an internal 1K resistor between Force and Sense,
	//     in parallel with the second 3.9k resistor (second from top).
	// (2) From "force" via 3.9k to Cbit.

	for (int cbitPin = 1; cbitPin <= OVI_PINS; cbitPin++) {
		ovi->SetCBits(InstSlot, cbitPin, OVI_RELAY_OPEN);
	}

	for (testPin = 1; testPin <= OVI_PINS; testPin++)
	{
		iTest = -1.0 mA;
		vClamp = 10.0 V;

		// The channel under test can't be it's own master channel
		int	masterChan = 1; // Slot 2/34/66/98, Channel 1
		if ((InstSlot == masterVISlot) && (testPin == 1)) {
			masterChan = 2;
		}

		// The masterChannel line measures the testPin's Force line,
		// master and testPin Force pins are both connected to FORCEH_CAL.
		// The pin under test measures its own Sense line.

		// Put the master channel on FORCEH_CAL and get ready to measure voltage
		ovi->GateOn   (masterVISlot, masterChan);
		ovi->SetRelays(masterVISlot, masterChan,	OVI_RELAY_OPEN, OVI_RELAY_FORCE);
		ovi->SetRelays(masterVISlot, masterChan,	OVI_RELAY_OPEN, OVI_RELAY_SENSE);
		ovi->SetRelays(masterVISlot, masterChan,	OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);	/* FORCEH_CAL & FORCEL_CAL */
		// Force a small current to reduce noise and detect opens
		ovi->SetCurrent(masterVISlot, masterChan, -1 uA, 10.0, -10.0, OVI_RANGE_5MA);
		ovi->MeasureSetup(masterVISlot, masterChan, OVI_MODE_VOLTAGE, OVI_INTERNAL, 1, SAMPLE_PERIOD_MINIMUM, SYNCBUS_LINE_1);

		// SPR 103780
		ovi->ConnectLocalGroundSense( masterVISlot, VI_RELAY_CLOSE);
		ovi->ConnectLocalGroundSense( InstSlot,     VI_RELAY_CLOSE);

		//////////////////////////////////////////////////////////////
		// Connect the testPin to the calbus, but not to the loadboard

		ovi->GateOn    (InstSlot, testPin);
		ovi->SetRelays (InstSlot, testPin, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION); /* Force line to FORCEH_CAL */
		ovi->SetCurrent(InstSlot, testPin, iTest, vClamp, -vClamp, OVI_RANGE_5MA);  /* -1mA */
		WaitmSec(4);
		double measForce = ovi->MeasureVoltage(masterVISlot, masterChan);
		double measSense = ovi->MeasureVoltage(InstSlot, testPin);

		sprintf(tname,"Channel Open");
		sprintf(comment,"Force");
		testID = abs(AUTONUM)*0;
		passFlag &= tester->DLog(testID,  tname, measForce, -10.7, -9.3, U_V, comment, InstSlot, testPin);
		sprintf(comment,"Sense");
		passFlag &= tester->DLog(AUTONUM, tname, measSense, -10.7, -9.3, U_V, comment, InstSlot, testPin);

		ovi->SetCurrent(InstSlot, testPin, 0.0, vClamp, -vClamp, OVI_RANGE_5MA);
		WaitmSec(1);
		ovi->Connect(InstSlot, testPin, OVI_REMOTE); // close output relays
		if (useChicklet && (InstSlot == masterVISlot) && (testPin <= 2))
		{
			// Loadboard connect for slot 2, channels 1+2 only
			DcvLoadboardInterface::ConnectOviChicklet(InstSlot);
		}

		if (testPin >= firstResistorStack)
		{
			LB_TYPE lbType = DcvLoadboardInterface::GetLoadboardType();

			//////////////////////////////////////////////////////////////
			// Force -1 mA into the resistor stack, Cbit off.

			iTest  = -1.0 mA;
			vClamp = 10.0 V;
			ovi->SetCurrent(InstSlot, testPin, iTest, vClamp, -vClamp, OVI_RANGE_5MA);	/* -1mA */
			USHORT id = 0;
			//syncronizing read
			ovi->ReadRegister(InstSlot, BOARD_ID, &id);
			WaitmSec(4);
			measForce = ovi->MeasureVoltage(masterVISlot, masterChan);
			measSense = ovi->MeasureVoltage(InstSlot, testPin);

			sprintf(comment,"Force");
			testID = abs(AUTONUM)*10;
			if(lbType == LB_UILB_DI && InstSlot == 2){
				sprintf(tname,"Relays Closed, -1mA");
				passFlag &= tester->DLog(testID+1,  tname, measForce, -5.42461, -4.58677, U_V, comment, InstSlot, testPin);
			}else{
				sprintf(tname,"Relays Closed, Cbit off, -1mA");
				passFlag &= tester->DLog(testID,  tname, measForce, -2.7, -2.2, U_V, comment, InstSlot, testPin);
			}
			sprintf(comment,"Sense");
			if(lbType == LB_UILB_DI && InstSlot == 2){
                //AUTONUM is based on the previous test number and is a negitive number,
                //therefore by adding 1 to AUTONUM cancels out the +1 from the force test Id
				passFlag &= tester->DLog(AUTONUM, tname, measSense, -4.58369, -3.87818, U_V, comment, InstSlot, testPin);
			}else{
				passFlag &= tester->DLog(AUTONUM, tname, measSense, -2.4, -1.8, U_V, comment, InstSlot, testPin);
			}

			//////////////////////////////////////////////////////////////
			// Force +1 mA into the resistor stack, Cbit on.

			ovi->SetCBits(InstSlot, testPin, OVI_RELAY_CLOSE);

			iTest  = 1.0 mA;
			vClamp = 10.0 V;
			ovi->SetCurrent(InstSlot, testPin, iTest, vClamp, -vClamp, OVI_RANGE_5MA);
			//syncronizing read
			ovi->ReadRegister(InstSlot, BOARD_ID, &id);
			WaitmSec(4);
			measForce = ovi->MeasureVoltage(masterVISlot, masterChan);
			measSense = ovi->MeasureVoltage(InstSlot, testPin);
			
			sprintf(comment,"Force");
			testID = abs(AUTONUM)*20;
			if(lbType == LB_UILB_DI && InstSlot == 2){
				sprintf(tname,"Relays Closed,  +1mA");
				passFlag &= tester->DLog(testID+1,  tname, measForce, 4.57415, 5.33419, U_V, comment, InstSlot, testPin);
			}else{
				sprintf(tname,"Relays Closed, Cbit on,  +1mA");
				passFlag &= tester->DLog(testID,  tname, measForce, 2.2, 2.7, U_V, comment, InstSlot, testPin);
			}
			sprintf(comment,"Sense");
			if(lbType == LB_UILB_DI && InstSlot == 2){
                //AUTONUM is based on the previous test number and is a negitive number,
                //therefore by adding 1 to AUTONUM cancels out the +1 from the force test Id
				passFlag &= tester->DLog(AUTONUM, tname, measSense, 3.86921, 54.50753, U_V, comment, InstSlot, testPin);
			}else{
				passFlag &= tester->DLog(AUTONUM, tname, measSense, 1.8, 2.4, U_V, comment, InstSlot, testPin);
			}

			//////////////////////////////////////////////////////////////
			// Turn off this channel's Cbit (= transistor, no delay needed)
			// This changes the second current path mentioned above,
			// which becomes:
			// (2) From "force" via the top 3.9k resistor into the Cbit circuit,
			//     which connects through a diode to the CBIT CLAMP line (Dut33),
			//     where there is a 4.02K resistor to ground (one per slot).
			//     On the CX_ILB (974-0223,912-0209) this is R22 for slot 2,
			//     On the chicklet (956-0284/912-0284) this is R3.
			//
			// The other-channel's Cbits are closed to prevent current flow
			// from their 33K pullups and diodes into the CBIT CLAMP (R22/R3).

			for (int cbitPin = 1; cbitPin <= OVI_PINS; cbitPin++) {
				if (cbitPin == testPin)
					ovi->SetCBits(InstSlot, cbitPin, OVI_RELAY_OPEN);
				else
					ovi->SetCBits(InstSlot, cbitPin, OVI_RELAY_CLOSE);
			}
			
			if(lbType == LB_UILB_DI && InstSlot == 2){
				;//Do not run CBit clamp diode test
			}else{
				//syncronizing read
				ovi->ReadRegister(InstSlot, BOARD_ID, &id);
				WaitmSec(4);

				measForce = ovi->MeasureVoltage(masterVISlot, masterChan);

				sprintf(tname,"CBit clamp diode test +1mA");
				sprintf(comment,"Force");
				testID = abs(AUTONUM)*30;
				passFlag &= tester->DLog(testID,  tname, measForce, 3.0, 3.8, U_V, comment, InstSlot, testPin);
			}

			for (int cbitPin = 1; cbitPin <= OVI_PINS; cbitPin++) {
				ovi->SetCBits(InstSlot, cbitPin, OVI_RELAY_OPEN);
			}

		} // end if (testPin >= firstResistorStack)

		//////////////////////////////////////////////////////////////////
		// All Ovi loadboards and chicklets have a ground sense circuit,
		// however channels 1 to 5 on the LB_CX_ILB have 90.9K pullups to +5V,
		// while all other loadboards and channels have resistor stacks
		//
		// 90.9K does not move the GS line high enough to get out of the noise.
		// The value is datalogged with loose limits, and a different test ID.
		//////////////////////////////////////////////////////////////////

		double voltageF = 2.0 V;
		double maxGS    = 320 mV; // 235mV + 85mV
		double minGS    = 150 mV; // 235mV - 85mV
		testID          = abs(AUTONUM)*40;

		if (testPin  < firstResistorStack) {
			minGS  = -50 mV;
			testID = abs(AUTONUM)*50;
		}

		//////////////////////////////////////////////////////////////
		// Check Ground Sense
		// SPR 85332

		ovi->SetVoltage( InstSlot, testPin, voltageF, +5.0 mA, -5.0 mA);
		STEPREG data_tmp;
		ovi->ReadRegister( InstSlot, MUX_CONTROL_REGISTER, &data_tmp);

		// CHECK DUT GROUND SENSE WITH RESPECT TO LOCAL GROUND with ConnectLocalGroundSense OPEN

		ovi->ConnectLocalGroundSense( InstSlot, VI_RELAY_OPEN);
		double measGS = MesureOvi_GS( InstSlot, testPin);
		sprintf(tname,"Ground Sense");
		sprintf(comment,"Meas @ DUT GND");
		passFlag &= tester->DLog(testID,  tname, measGS, minGS, maxGS, U_V, comment, InstSlot, testPin);

		// CHECK DUT GROUND SENSE WITH RESPECT TO LOCAL GROUND with ConnectLocalGroundSense CLOSED

		ovi->ConnectLocalGroundSense( InstSlot, VI_RELAY_CLOSE);
		measGS = MesureOvi_GS( InstSlot, testPin);
		sprintf(comment,"Meas @ Local GND");
		passFlag &= tester->DLog(AUTONUM, tname, measGS, -0.1, 0.1, U_V, comment, InstSlot, testPin);

		ovi->ConnectLocalGroundSense( InstSlot, VI_RELAY_OPEN);
		ovi->WriteRegister( InstSlot, MUX_CONTROL_REGISTER, data_tmp);

		// end SPR 85332
		//////////////////////////////////////////////////////////////

		ovi->SetRelays (InstSlot, testPin, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);	/* Force line to FORCEH_CAL */
		ovi->Disconnect(InstSlot, testPin);											/* output relays */
		ovi->GateOff   (InstSlot, testPin);
		if (useChicklet && (InstSlot == masterVISlot) && (testPin <= 2)) {
			// Loadboard disconnect for slot 2, channels 1+2 only
			DcvLoadboardInterface::DisconnectOviChicklet();
		}
	}
	ovi->BoardInit(masterVISlot);
	ovi->BoardInit(InstSlot);




    if(!DiagSupportLib::GetFactoryMode()) {
        if (ilbtm) {
            ilbtm->WritePort(0xFF); // Turn off LED
            delete ilbtm;
            ilbtm = 0;
        }
    
        return passFlag ? Pass_result: Fail_result;
    }else{
        LB_TYPE lbType = DcvLoadboardInterface::GetLoadboardType();
        if(lbType == LB_UILB_DI){
            if (ilbtm) {
            ilbtm->WritePort(0xFF); // Turn off LED
            delete ilbtm;
            ilbtm = 0;
            }
    
            return passFlag ? Pass_result: Fail_result;
        }
    }



    
    tester->DLogTestSubtitle("Ovi DUT IO Extended Test");
    
    
    int firstChan = 1;
    
    for (testPin = firstChan; testPin <= OVI_PINS; testPin++)
    {
        sprintf(tname,"");
        int testIDOffset = 500000;
        
        if (useChicklet && (InstSlot == masterVISlot) && (testPin <= 2))
        {
            // Loadboard connect for slot 2, channels 1+2 only
            DcvLoadboardInterface::ConnectOviChicklet(InstSlot);
        }
        
        if (testPin >= firstResistorStack)
        {
            //Test A1
            //1. Open all 8 cbits
            for (int cbitPin = firstChan; cbitPin <= OVI_PINS; cbitPin++) {
                ovi->SetCBits(InstSlot, cbitPin, OVI_RELAY_OPEN);
            }
            
            //2. Connect the OVI test channel in local sense mode to DUT site (do it for all channels)
            for (int chanIdx = firstChan; chanIdx <= OVI_PINS; chanIdx++) {
                ovi->Connect(InstSlot, chanIdx, OVI_LOCAL);
            }
            
            //3. Connect LS to local ground
            ovi->ConnectLocalGroundSense(InstSlot, VI_RELAY_CLOSE);
            
            //4. Force 0V
            ovi->SetVoltage(InstSlot, testPin, 0.0, +0.5 mA, -0.5 mA);
            
            //5. Gate On
            ovi->GateOn(InstSlot, testPin);
            
            //6. Wait 4ms
            LTXC::DCVAPI::DiagSupportAPI::milliSecDly(InstSlot, 4);
            
            //7. Measure current on the 500uA range
            double cbitResistorMI = ovi->MeasureCurrent(InstSlot, testPin);
            
            //8. Test measurement
            
            sprintf(comment,"Cbit Pullup Resistor Current");
            int cbitTestID = 1*1000 + testIDOffset;
            double cbitPctLim = 0.15;
            double cbitExpect = -135.0e-6;
            double cbitHiLim = cbitExpect * (1.0 - cbitPctLim);
            double cbitLoLim = cbitExpect * (1.0 + cbitPctLim);
            passFlag &= tester->DLog(cbitTestID, tname, cbitResistorMI, cbitLoLim, cbitHiLim, U_mA, comment, InstSlot, testPin);
            
            
            ovi->GateOff(InstSlot, testPin);
            
            
            
            
            //Test A2
            //1. Open all 8 cbits (already done in A1.1)
            //2. Connect all OVI channels in local sense mode to DUT site (already done in A1.2)
            //3. Connect LS to local ground (already done in A1.3)
            
            //4. Force 5V
            ovi->SetVoltage(InstSlot, testPin, 5.0, +5.0 mA, -5.0 mA);
            
            //5. Force 10V on all other channels
            for (int chanIdx = firstChan; chanIdx <= OVI_PINS; chanIdx++) {
                if (chanIdx == testPin)
                    continue;
                ovi->SetVoltage(InstSlot, chanIdx, 10.0, +5.0 mA, -5.0 mA);
            }
            
            //6. Gate On all channels
            ovi->GateOn(InstSlot);
            
            //7. Wait 4ms
            LTXC::DCVAPI::DiagSupportAPI::milliSecDly(InstSlot, 4);
            
            //8. Measure the test cahnnel's current on the 5mA range
            double cbitOffMI = ovi->MeasureCurrent(InstSlot, testPin);
            
            
            //9. Test measurement
            sprintf(comment,"Cbit Off Current");
            cbitTestID = 2*1000 + testIDOffset;
            cbitPctLim = 0.15;
            cbitExpect = 604.0e-6;
            cbitHiLim = cbitExpect * (1.0 + cbitPctLim);
            cbitLoLim = cbitExpect * (1.0 - cbitPctLim);
            passFlag &= tester->DLog(cbitTestID, tname, cbitOffMI, cbitLoLim, cbitHiLim, U_A, comment, InstSlot, testPin);
            
            //10. Close the test channel's cbit and wait 4ms
            ovi->SetCBits(InstSlot, testPin, OVI_RELAY_CLOSE);
            LTXC::DCVAPI::DiagSupportAPI::milliSecDly(InstSlot, 4);
            
            //11. Measure the test cahnnel's current on the 5mA range
            double cbitOnMI = ovi->MeasureCurrent(InstSlot, testPin);
            
            //12. Test measurement
            sprintf(comment,"Cbit On Current");
            cbitTestID = 3*1000 + testIDOffset;
            cbitPctLim = 0.15;
            cbitExpect = 1.73e-3;
            cbitHiLim = cbitExpect * (1.0 + cbitPctLim);
            cbitLoLim = cbitExpect * (1.0 - cbitPctLim);
            passFlag &= tester->DLog(cbitTestID, tname, cbitOnMI, cbitLoLim, cbitHiLim, U_A, comment, InstSlot, testPin);
            
            //13. Calculate and test cbit on voltage
            double cbitOnVoltage = 5.0 - 3900 * (cbitOnMI - cbitOffMI);
            
            sprintf(comment,"Cbit On Voltage");
            cbitTestID = 4*1000 + testIDOffset;
            cbitPctLim = 0.25;
            cbitExpect = 0.8;
            cbitHiLim = cbitExpect * (1.0 + cbitPctLim);
            cbitLoLim = cbitExpect * (1.0 - cbitPctLim);
            passFlag &= tester->DLog(cbitTestID, tname, cbitOnVoltage, cbitLoLim, cbitHiLim, U_V, comment, InstSlot, testPin);
            
            
            ovi->GateOff(InstSlot);
            
            
            
            //Test A3
            //1. Open all 8 cbits (already done in A1.1 and A2 only closes 1 cbit at a time)
            ovi->SetCBits(InstSlot, testPin, OVI_RELAY_OPEN);
            
            //2. Connect all OVI channels in local sense mode to DUT site (already done in A1.2)
            //3. Connect LS to local ground (already done in A1.3)
            
            //4. Force 5V
            ovi->SetVoltage(InstSlot, testPin, 5.0, +5.0 mA, -5.0 mA);
            
            //5. Force 0V on all other channels
            for (int chanIdx = firstChan; chanIdx <= OVI_PINS; chanIdx++) {
                if (chanIdx == testPin)
                    continue;
                ovi->SetVoltage(InstSlot, chanIdx, 0.0, +5.0 mA, -5.0 mA);
            }
            
            //6. Gate On all channels
            ovi->GateOn(InstSlot);
            
            //7. Wait 4ms
            LTXC::DCVAPI::DiagSupportAPI::milliSecDly(InstSlot, 4);
            
            //8. Measure the test cahnnel's current on the 5mA range
            double cbitClampMI = ovi->MeasureCurrent(InstSlot, testPin);
            
            
            //9. Test measurement
            sprintf(comment,"Cbit Clamp Current");
            cbitTestID = 5*1000 + testIDOffset;
            cbitPctLim = 0.15;
            cbitExpect = 1.12e-3;
            cbitHiLim = cbitExpect * (1.0 + cbitPctLim);
            cbitLoLim = cbitExpect * (1.0 - cbitPctLim);
            passFlag &= tester->DLog(cbitTestID, tname, cbitClampMI, cbitLoLim, cbitHiLim, U_A, comment, InstSlot, testPin);
            
            
            //13. Calculate and test cbit on voltage
            double cbitClampVoltage = 5.0 - 3900 * (cbitClampMI - cbitOffMI);
            
            sprintf(comment,"Cbit Clamp Voltage");
            cbitTestID = 6*1000 + testIDOffset;
            cbitPctLim = 0.2;
            cbitExpect = 2.98;
            cbitHiLim = cbitExpect * (1.0 + cbitPctLim);
            cbitLoLim = cbitExpect * (1.0 - cbitPctLim);
            passFlag &= tester->DLog(cbitTestID, tname, cbitClampVoltage, cbitLoLim, cbitHiLim, U_V, comment, InstSlot, testPin);
            
            
            ovi->GateOff(InstSlot);
            
            
            
            //Test A4
            //1. Open all 8 cbits (already done in A3.1)
            //2. Connect all OVI channels in local sense mode to DUT site (already done in A1.2)
            //3. Connect LS to local ground (already done in A1.3)
            
            //4. Force 604 uA
            ovi->SetCurrent(InstSlot, testPin, 604.0e-6, 10.0, -10.0, OVI_RANGE_5MA);
            
            //5. Force 10V on all other channels
            for (int chanIdx = firstChan; chanIdx <= OVI_PINS; chanIdx++) {
                if (chanIdx == testPin)
                    continue;
                ovi->SetVoltage(InstSlot, chanIdx, 10.0, +5.0 mA, -5.0 mA);
            }
            
            //6. Gate On all channels
            ovi->GateOn(InstSlot);
            
            //7. Wait 4ms
            LTXC::DCVAPI::DiagSupportAPI::milliSecDly(InstSlot, 4);
            
            //8. Measure the test cahnnel's voltage
            double cbitHFMV = ovi->MeasureVoltage(InstSlot, testPin);
            
            
            //9. Test measurement
            sprintf(comment,"HF Voltage");
            cbitTestID = 7*1000 + testIDOffset;
            cbitPctLim = 0.15;
            cbitExpect = 5.0;
            cbitHiLim = cbitExpect * (1.0 + cbitPctLim);
            cbitLoLim = cbitExpect * (1.0 - cbitPctLim);
            passFlag &= tester->DLog(cbitTestID, tname, cbitHFMV, cbitLoLim, cbitHiLim, U_V, comment, InstSlot, testPin);
            
            //10. Gate off
            ovi->GateOff(InstSlot);
            
            
            //11. Connect the OVI test channel in remote sense mode to DUT site
            ovi->Connect(InstSlot, testPin, OVI_REMOTE);
            
            //12. Open the Dmode switch which connects the force to sense via 1k resistor (likely done by step A4.11)
            
            //13. Gate on and wait
            ovi->GateOn(InstSlot);
            LTXC::DCVAPI::DiagSupportAPI::milliSecDly(InstSlot, 4);
            
            //14. Measure the test channel's voltage
            double cbitHSMV = ovi->MeasureVoltage(InstSlot, testPin);
            
            
            //15. Test measurement
            sprintf(comment,"HS Voltage");
            cbitTestID = 8*1000 + testIDOffset;
            cbitPctLim = 0.15;
            cbitExpect = 2.64;
            cbitHiLim = cbitExpect * (1.0 + cbitPctLim);
            cbitLoLim = cbitExpect * (1.0 - cbitPctLim);
            passFlag &= tester->DLog(cbitTestID, tname, cbitHSMV, cbitLoLim, cbitHiLim, U_V, comment, InstSlot, testPin);
            
            
            ovi->GateOff(InstSlot);
        }
        
        
        
        //Test A5 same as old test
        double voltageF = 2.0 V;
        double maxGS    = 320 mV; // 235mV + 85mV
        double minGS    = 150 mV; // 235mV - 85mV
        testID          = 9*1000 + testIDOffset;
        
        if (testPin  < firstResistorStack) {
            minGS  = -50 mV;
            testID = 10*1000 + testIDOffset;
        }
        
        //////////////////////////////////////////////////////////////
        // Check Ground Sense
        
        ovi->SetVoltage( InstSlot, testPin, voltageF, +5.0 mA, -5.0 mA);
        ovi->GateOn(InstSlot, testPin);
        LTXC::DCVAPI::DiagSupportAPI::milliSecDly(InstSlot, 4);
        
        STEPREG data_tmp;
        ovi->ReadRegister( InstSlot, MUX_CONTROL_REGISTER, &data_tmp);
        
        // CHECK DUT GROUND SENSE WITH RESPECT TO LOCAL GROUND with ConnectLocalGroundSense OPEN
        
        ovi->ConnectLocalGroundSense( InstSlot, VI_RELAY_OPEN);
        double measGS = MesureOvi_GS( InstSlot, testPin);
        sprintf(tname,"Ground Sense");
        sprintf(comment,"DUT GND");
        passFlag &= tester->DLog(testID,  tname, measGS, minGS, maxGS, U_V, comment, InstSlot, testPin);
        
        // CHECK DUT GROUND SENSE WITH RESPECT TO LOCAL GROUND with ConnectLocalGroundSense CLOSED
        
        ovi->ConnectLocalGroundSense( InstSlot, VI_RELAY_CLOSE);
        measGS = MesureOvi_GS( InstSlot, testPin);
        testID += 100; 
        sprintf(comment,"Local GND");
        passFlag &= tester->DLog(testID, tname, measGS, -0.1, 0.1, U_V, comment, InstSlot, testPin);
        
        ovi->ConnectLocalGroundSense( InstSlot, VI_RELAY_OPEN);
        ovi->WriteRegister( InstSlot, MUX_CONTROL_REGISTER, data_tmp);
        
        //////////////////////////////////////////////////////////////
        
        ovi->SetRelays (InstSlot, testPin, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION); /* Force line to FORCEH_CAL */
        ovi->Disconnect(InstSlot, testPin);           /* output relays */
        ovi->GateOff   (InstSlot, testPin);
        
        
        if (useChicklet && (InstSlot == masterVISlot) && (testPin <= 2)) {
            // Loadboard disconnect for slot 2, channels 1+2 only
            DcvLoadboardInterface::DisconnectOviChicklet();
        }
        
    }
    
    ovi->BoardInit(InstSlot);
    
    
    
    
    if (ilbtm) {
        ilbtm->WritePort(0xFF); // Turn off LED
        delete ilbtm;
        ilbtm = 0;
    }

	return passFlag ? Pass_result: Fail_result;

} // end UilbOviTest()
