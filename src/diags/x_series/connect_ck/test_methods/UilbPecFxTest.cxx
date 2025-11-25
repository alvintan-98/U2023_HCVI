//#ifdef    FX1
#include "LbSupport.h"           // For DcvLoadboardInterface::
#include <evIterator.hxx>
#include "FX1/Fx.h"

#include <breakOnFail.hxx>
#include "include/RunTimeData.hxx"
#include <breakInTest.hxx>
#include "Source/IDrivers/InitTester.h"

#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"

#undef  AUTONUM
#define AUTONUM (-10000)

#define IO_BIT_ENABLE     OFF       /* Signals are inverted */
#define IO_BIT_DISABLE    ON

const bool  static_mode = true;     // Always Override Pattern Data
const bool  COMPARE_HI = true;
const bool  COMPARE_LO = false;
const BOOL  CLOSE = 1;
const BOOL  OPEN  = 0;

// Measurement conditions
double      DrvVih  = 3.0;
double      IohIol  = 10e-3;
double      CmpVref = 0.0;

// Search parameters
double LoSearch = 0.0;
double HiSearch = 3.5;

// VOH Binary search to the specified resolution
double vohSearch(EV_Pgid &pin, double HiSearch, double LoSearch, double resolution = 0.001)
{
	LtxFx *fx1 = (LtxFx *)GetIDriverPointer(TH_SLOT_LTXFX);;
	int passMv = (int) ceil (HiSearch/resolution);
	int failMv = (int) floor(LoSearch/resolution);
	double CmpVal = passMv * resolution;
	int prevMv = passMv;
	int curMv;
	while ( (curMv = (passMv + failMv) / 2) != prevMv )
	{
		CmpVal = curMv * resolution;
		fx1->SetLevels(pin, MSD_VOH, CmpVal);
		tester->WaitmSec(1);

		ev_multi_int32 meas_results[16];
		fx1->ReadPinComparators(pin, COMPARE_HI, meas_results);
		int greaterThanVOH = meas_results[0][1];
		// printf("CmpVal=%gV %d\n", CmpVal, greaterThanVOH);
		if (greaterThanVOH)
			failMv = curMv;
		else
			passMv = curMv;
		prevMv = curMv;
	}
	CmpVal = passMv * resolution;
	// printf("CmpVal=%gV result\n\n", CmpVal);
	return CmpVal;
} // end double vohSearch()

// Returns TRUE on pass, FALSE on fail.
BOOL checkDutSenseGroundFX (int InstSlot, EV_Pgid allSelectedPins )
{
	LtxFx *fx1 = (LtxFx *)GetIDriverPointer(TH_SLOT_LTXFX);
	BOOL passFlag = TRUE;
	double  result, resultGS;
	int masterVISlot = OviSlotForCageSlot(InstSlot);
	Chicklet *Chick = NULL;
	int     ILBTMSlot    = instrumentSlotToLbSlot(InstSlot);
	double voltageForce=2.0;
	char msg[256];
	
	// Initialize before using
//	fx1->Init();  //causes exception
		
	Chick = new Chicklet(ILBTMSlot);
	// Clear all the relays
	fx1->DisconnectRelays();
//	ovi->BoardInit (masterVISlot);  //causes exception
	WaitmSec (4);

	evPinIterator mainLoop(allSelectedPins);
	mainLoop.Start();
	EV_Pgid thisPgid =  mainLoop.Next();
	int ppmuChan = thisPgid.GetTCNum();

	StiInstrumentConfig* testerConfig = StiIDriver::GetInstrumentConfig();
	TESTHEAD_SLOT_TYPE instType = tester->GetBoardType(InstSlot);
	const char *typeStr = testerConfig->GetBoardTypeString(instType);

	Chick->WritePort(IO_BIT_0, IO_BIT_ENABLE); // Turn on LED light.
	Chick->WritePort(IO_BIT_1, IO_BIT_DISABLE); // Disable DGS_LIFT

	// setup the connections for OVI and PECFX
	// Set PECFX relay
	fx1->SetPinRelay (thisPgid, FX1_CALBUSHI, CLOSE, -1);
	fx1->SetPinRelay (thisPgid, FX1_PPMU, CLOSE, -1);
	fx1->SetPinRelay (thisPgid, FX1_BUS, CLOSE, -1);

	// for PecHD only, in order to close the BUS relay the Meas relay needs to be closed as well.
	if ( strcmp( typeStr, "PecHd" ) == 0 ) {
		fx1->SetPinRelay (thisPgid, FX1_MEAS, CLOSE, -1);
	}

	// Setup the OVI Channel2 to make the measurement that the PECFX pmu is forcing.
	ovi->SetRelays (masterVISlot, 2, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	ovi->ConnectLocalGroundSense (masterVISlot, VI_RELAY_CLOSE);
	ovi->GateOn(masterVISlot, 2);
	WaitmSec(5);
	 
	// Setup the PecFx channel(PPMU) to force 2.0v. out to the CAL FORCE
	fx1->PPMUSetVMeasureI(thisPgid, FX1_PPMU_I_RANGE_2MA, voltageForce);
	WaitmSec(5);
	// make measurement using the OVI Channel 2
	result = ovi->MeasureVoltage (masterVISlot, 2);
	sprintf(msg, "DGS, Ch %d PPMU Force 2V, measured by OVI ch2 before DGS shift", ppmuChan);
	BOOL passSearch = tester->DLog(30000, msg, result, (voltageForce-1.0), (voltageForce+1.0), U_V,NULL, InstSlot,0);
	passFlag &= passSearch;
	if ( !passSearch) {
		BreakOnFail::create()->now(msg);
	} else {
		BreakInTest::create()->now(msg);
	}

	// Force Current with OVI Channel 1, will cause the force voltage of the PecFX PPMU to shift.
	ovi->Connect(masterVISlot, 1, VI_LOCAL);
	// Activate DGS_LIFT, this will cause ANLG1F to be conncted to DGS_DUTLOAD on the chicklet.912-0292
	Chick->WritePort(IO_BIT_1, IO_BIT_ENABLE); // Enable DGS_LIFT
	tester->WaitmSec(5); // Bounce
	ovi->SetVoltage (masterVISlot, 1, 0.50, 50e-3, -50e-3, OVI_RANGE_50MA);
	ovi->GateOn(masterVISlot, 1);
	tester->WaitmSec(5); // settling time

	// make measurement using the OVI Channel 2
	resultGS = ovi->MeasureVoltage (masterVISlot, 2);
	resultGS=  resultGS - result;

	sprintf(msg, "DGS, Shift measured by OVI Ch2, Force 0.5v from OVI Ch1 to DGS");
	passSearch =tester->DLog(40000, msg, resultGS, 0.23 , 0.43, U_V, NULL, InstSlot, 0);
	passFlag &= passSearch;
	if ( !passSearch) {
		BreakOnFail::create()->now(msg);
	} else {
		BreakInTest::create()->now(msg);
	}

	ovi->GateOff (masterVISlot, 1);
	ovi->GateOff (masterVISlot, 2);
	Chick->WritePort(IO_BIT_1, IO_BIT_DISABLE); // Disable DGS_LIFT
	ovi->Disconnect(masterVISlot, 1);
	ovi->Disconnect(masterVISlot, 2);
//	ovi->BoardInit (masterVISlot);  //causes exception

	return (passFlag);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////
// This Test is only for PECHS with the loadBoard shorting the pins to ground.
// Currently the UILB2 is the only one that have this capability and the one that this test supports.
// This test will check if the relay is stuck open (or stuck close) or the pogo is not connected to the dut.
// This test will not check for the shorted to ground.
// Returns TRUE on pass, FALSE on fail.
BOOL checkPecHSPogosToGround (int InstSlot)
{
	LtxFx *fx1 = (LtxFx *)GetIDriverPointer(TH_SLOT_LTXFX);
	char strgCHAN[128];
	ev_multi_float measured_volts;
	const double forceIWhenClosed = 20e-3, voltageForced=1.0;
	int numFails=0;
	BOOL test_status = TRUE;

//	fx1->Init();  //causes exception
	EV_Pgid allSelectedPins = fx1->GetPinsForSlot(InstSlot);

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Determine DCL relay to DUT gnd Resistance for each channel on pincard X
	// Initialize before using
	fx1->SetPinRelay (allSelectedPins, FX1_PPMU, OPEN, -1);
	fx1->SetPinRelay (allSelectedPins, FX1_BUS, OPEN, -1);
	fx1->SetPinRelay (allSelectedPins, FX1_PE, OPEN, -1);
	fx1->SetPinRelay (allSelectedPins, FX1_MEAS,OPEN , -1);

	// Set levels
	fx1->SetLevels (allSelectedPins, MSD_VIH, 0.0);
	fx1->SetLevels (allSelectedPins, MSD_VIL, 0.0);
	fx1->SetLevels (allSelectedPins, MSD_VOH,  HiSearch);
	fx1->SetLevels (allSelectedPins, MSD_VOL, -0.2);
	fx1->SetLevels (allSelectedPins, MSD_IOH, forceIWhenClosed);
	fx1->SetLevels (allSelectedPins, MSD_IOL, 0);
	fx1->SetLevels (allSelectedPins, MSD_VREF, CmpVref);
	fx1->SetLevels (allSelectedPins, MSD_VT, 1.0);
	fx1->SetLevels (allSelectedPins, MSD_TCH, 6.0);
	fx1->SetLevels (allSelectedPins, MSD_TCL, -1.0);
	// Set the pin drivers to drive 1
//	fx1->SetPinState(allSelectedPins, MSD_ONE, static_mode);

    tester->DLogTestMessage(1, "With PE relay closed and Grounded at the DUT, measure the voltage using the PinComparator to test PE relays and Dut Pogos");
	evPinIterator mainLoop(allSelectedPins);
	for (EV_Pgid thisPgid = mainLoop.Next(); !mainLoop.Done(); thisPgid = mainLoop.Next())
		{
			int recvChan   = thisPgid.GetTCNum();                            // 0..1023
			int pinPerSlot = (recvChan % 16) + (16 * (recvChan >= 512)) + 1; // 1..32
			test_status = TRUE;

			// Close this pin dut relay, which will connect it to ground. Force VIH of 1v.
			fx1->SetPinRelay(thisPgid, FX1_PE, CLOSE, -1);
			fx1->SetPinRelay(thisPgid, FX1_MEAS, CLOSE, -1);
			fx1->SetLevels (thisPgid, MSD_VIH, voltageForced);
			fx1->SetPinState(thisPgid, MSD_ONE, static_mode);
			tester->WaitmSec(10);

			// This will check if the relay is stuck open or the pogo is not connected to the dut.
			// Should measure close to 0v.if no dut resistance. Typically measuring 10mv.
			double CmpVal = vohSearch(thisPgid, HiSearch, LoSearch, 0.0005);
			sprintf (strgCHAN, "Ch %d VOH search VIH=1V, IOH=20mA, VIL=0, Vref=0 Closed ", recvChan);
			test_status = tester->DLog (0, "",
						    CmpVal, -0.1, 0.1 , U_V,  strgCHAN, InstSlot, pinPerSlot);

			if ( !test_status) {
				BreakOnFail::create()->now(strgCHAN);
			} else {
				BreakInTest::create()->now(strgCHAN);
			}

			// Open the Dut relay and remeasure the voltage, should measure 1v.
			// This will check if the relay is stuck close.
			fx1->SetPinRelay(thisPgid, FX1_PE, OPEN, -1);
			fx1->SetPinRelay(thisPgid, FX1_MEAS, OPEN, -1);
			tester->WaitmSec(10);

			CmpVal = vohSearch(thisPgid, HiSearch, LoSearch);
			sprintf (strgCHAN, "Ch %d VOH search VIH=1V, IOH=20mA, VIL=0, Vref=0 Open ", recvChan);
			test_status &= tester->DLog (AUTONUM, "",
										 CmpVal , 0.8, 1.2, U_V,  strgCHAN, InstSlot, pinPerSlot);
		
			if ( !test_status) {
				BreakOnFail::create()->now(strgCHAN);
			} else {
				BreakInTest::create()->now(strgCHAN);
			}

			fx1->SetLevels (thisPgid, MSD_VIH, 0);
			if (test_status == FALSE){
				numFails++;
			}
		}
	
	fx1->SetPinState(allSelectedPins, MSD_HIZ, static_mode);
	fx1->SetPinRelay(allSelectedPins, FX1_PE, OPEN, -1);

	if (numFails>=15) {
		char msgOut[1024];
		sprintf (msgOut, "  Check the POGO on the DUT if it is making contact (Screwed tight) with the LoadBoard on slot %d.", InstSlot);
		tester->DLogTestMessage(1, msgOut);
	}

	return (numFails == 0);
}

//trumped_result UilbPecFxTest(int InstSlot)
void UilbPecFxTest(int InstSlot)
{
	LtxFx *fx1 = (LtxFx *)GetIDriverPointer(TH_SLOT_LTXFX);
	int  passFlag = TRUE;
	char msg[256];
	char titleString[64];
	int ILBTMSlot = instrumentSlotToLbSlot(InstSlot);

	StiInstrumentConfig* testerConfig = StiIDriver::GetInstrumentConfig();
	TESTHEAD_SLOT_TYPE instType = tester->GetBoardType(InstSlot);
	const char *typeStr = testerConfig->GetBoardTypeString(instType);
	snprintf(titleString, sizeof(titleString), "%s DUT IO Test", typeStr);
	tester->DLogTestTitle(titleString);

	LTXC::Core::Resource HprfRsrc("_HPRF_DI");
	  
	if (!HprfRsrc.empty()){ 
	  // loop on all slots and find there is  LTXC_HPRF_DI instrument, then find it's variation. if the variation is <14, skip the DutIO test for FX slots 13, 14, 20 and 21.
	  for (int slotNum =0; slotNum< 256; slotNum++){
	    
	    if (!HprfRsrc.constructMask(false)[slotNum]) continue;
	    
	    LTXC::Core::Instrument *instr = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum);
	    if (instr){ //if it is a valid instrument. At this point we found the HPRF slot
	      std::string InstName = instr->getName();
	      const LTXC::Core::InstrumentId &instrId(instr->getId());
	      std::string VariationStr = instrId.variationId();
	      int variation = stoi(VariationStr);
	      if(( variation < 14) && ((InstSlot==13)||(InstSlot==14)||(InstSlot==20)||(InstSlot==21)) ) { // Check if the varition if below 14, skip the test
		std::string MsgStr = " Detected: "+ InstName + " Var: "+VariationStr;
		tester->DLog(0, MsgStr.c_str(),
			     TR_NO_INT, TR_NO_INT, TR_NO_INT, U_INT, NULL, InstSlot, 0);
		tester->DLogTestMessage(1, "  Skipping DUT IO Test - HPRF_DI variation is below 14");
		return;
	      }
	      else //otherwise continue running the test
		break;
	    }//if (instr)
	  }//for (int slotNum =0;
	}

	LB_TYPE lbType = DcvLoadboardInterface::GetLoadboardType();
	// If the UILBII is installed, PecHS can only test the pogo continuity using the connection of pogo to ground.
	if ((instType == TH_SLOT_PECHS) && (lbType == LB_EX_UILBII)){
		passFlag &= checkPecHSPogosToGround ( InstSlot );
		return;  // passFlag ? Pass_result: Fail_result;
	}
#if 0
	bool lbOK = DcvLoadboardInterface::IsInstrumentCompatible(InstSlot);
	if (!lbOK) {
		tester->DLogTestMessage(1, "  Skipping %s for slot %d",
			titleString, InstSlot);
		return; // Skipped_result;
	}
#endif

	bool chickletOK = DcvLoadboardInterface::IsChickletCompatible(InstSlot);
	if (!chickletOK)
	{
	    return ; //Skipped_result;
	}
	Chicklet *Ilbtm = NULL;
	bool useChicklet = DcvLoadboardInterface::IsChickletStyle();
	if (useChicklet) {
		Ilbtm = new Chicklet(ILBTMSlot);
		Ilbtm->WritePort(IO_BIT_0, OFF); // Logic 0 turns LED on
	}
	// Initialize before using
//	fx1->Init();  //causes exception

	EV_Pgid allSelectedPins = fx1->GetPinsForSlot(InstSlot);

	// Close the DCL relays on all channels
	fx1->SetPinRelay(allSelectedPins, FX1_PE, CLOSE, -1);

	// Set levels
#if 0
	//To pin groups doesn't seem to work in Unison
	fx1->SetLevels (allSelectedPins, MSD_VIH, DrvVih);
	fx1->SetLevels (allSelectedPins, MSD_VIL, 0.0);
	fx1->SetLevels (allSelectedPins, MSD_VOH,  HiSearch);
	fx1->SetLevels (allSelectedPins, MSD_VOL, -0.2);
	fx1->SetLevels (allSelectedPins, MSD_IOH, IohIol);
	fx1->SetLevels (allSelectedPins, MSD_IOL, IohIol);
	fx1->SetLevels (allSelectedPins, MSD_VREF, CmpVref);
	fx1->SetLevels (allSelectedPins, MSD_VT, CmpVref);  //1.0);
	fx1->SetLevels (allSelectedPins, MSD_TCH, 6.0);
	fx1->SetLevels (allSelectedPins, MSD_TCL, -1.0);

	// Set the pin drivers to drive 1
	fx1->SetPinState(allSelectedPins, MSD_ONE, static_mode);
#endif
	evPinIterator mainLoop(allSelectedPins);
	mainLoop.Start();
	int lower16FailClosedCount = 0;
	int upper16FailClosedCount = 0;

	for (EV_Pgid thisPgid = mainLoop.Next(); !mainLoop.Done(); thisPgid = mainLoop.Next())
	{
	    fx1->SetLevels (thisPgid, MSD_VIH, DrvVih);
	    fx1->SetLevels (thisPgid, MSD_VIL, 0.0);
	    fx1->SetLevels (thisPgid, MSD_VOH,  HiSearch);
	    fx1->SetLevels (thisPgid, MSD_VOL, -0.2);
	    fx1->SetLevels (thisPgid, MSD_IOH, IohIol);
	    fx1->SetLevels (thisPgid, MSD_IOL, IohIol);
	    fx1->SetLevels (thisPgid, MSD_VREF, CmpVref);
	    fx1->SetLevels (thisPgid, MSD_VT, CmpVref);  //1.0);
	    fx1->SetLevels (thisPgid, MSD_TCH, 6.0);
	    fx1->SetLevels (thisPgid, MSD_TCL, -1.0);

	    fx1->SetPinRelay(thisPgid, FX1_PE, CLOSE, -1);
	    fx1->SetPinState(thisPgid, MSD_ONE, static_mode);
	}
	mainLoop.Start();

	for (EV_Pgid thisPgid = mainLoop.Next(); !mainLoop.Done(); thisPgid = mainLoop.Next())
	{
		int recvChan   = thisPgid.GetTCNum();                            // 0..1023
		int pinPerSlot = (recvChan % 16) + (16 * (recvChan >= 512)) + 1; // 1..32

		////////////////////////////////////////////////////////
		// SubTitle("Relay Closed Test, other channels driving");
		////////////////////////////////////////////////////////
	
		// This test looks for relays which are stuck open
		// (bad = stuck open)
		// There must be at least 2 closable relays out of 16.
		// (closable = good or stuck closed) to detect good relays.
		//
		// For PECHD, the loadboard has 2 sets of 16.
		// If there is only one good relay out of (each) 16,
		// it will appear to be stuck open,
		// along with the 15 which are truly stuck open.
	
		// Best case, 16 good relays:
		//   15 pins drive 3V into the recvChan's ILOAD with Vref at 0V
		//   Driver has 50 ohm source impedance
		//   Drop across drivers will be:
		//     (R = 50/15 = 3.33) * (iload = 10ma) = 33.33mV
		//   Good relays will measure (3.0 - 33mV) = 2.97V = pass
	
		// Worst case, 2 good relays:
		//   1 (or 2) pins drive 3V into the recvChan's ILOAD with Vref at 0V
		//   Driver has 50 ohm source impedance
		//   Drop across drivers will be:
		//      (R = 50/1 = 50) * (iload = 10ma) = 500mV
		//   or (R = 50/2 = 25) * (iload = 10ma) = 250mV
		//   Good relays will measure either (3.0 - 500mV) = 2.50V = pass
		//                                or (3.0 - 250mV) = 2.75V = pass
		//   Bad  relays will measure Vref                 = 0.0V  = fail

		//double closedExpectV   = 2.97;  // Best case good relay
		double closedLoLim     = 2.00;  // Worse case good relay (2.5) - tolerance (0.5)
                //NOTE: closedHiLim was 3.50 in enVision but this is running WITH cal factors.
                //Unison runs without cal factors and PECHVs have about +300mV of offset on PEDVH
		//and this causes low Cpk values.
		double closedHiLim     = 3.90;  // Best case good relay (2.97) + tolerance (~0.5)

		////////////////////////////////////////////////////
		// Turn on one ILOAD at a time (also turns off the driver)
		fx1->SetLevels  (thisPgid, MSD_VOH, HiSearch);
		fx1->SetPinState(thisPgid, MSD_ILOAD, static_mode);
//		tester->WaitmSec(5);
		tester->WaitmSec(50);

		sprintf(msg, "Ch %d VOH search IOH=%gmA Vref=%g DCL Closed 15 chans Driving VIH=%g",
			recvChan, 1000.0 * IohIol, CmpVref, DrvVih);

		double CmpVal = vohSearch(thisPgid, HiSearch, LoSearch);
		int passSearch = tester->DLog(abs(AUTONUM), "", CmpVal, closedLoLim, closedHiLim, U_V, msg, InstSlot, pinPerSlot);

		passFlag &= passSearch;
		if ( !passSearch) {
			BreakOnFail::create()->now(msg);
			if (recvChan < 512)
				lower16FailClosedCount++;
			else
				upper16FailClosedCount++;
		} else {
			BreakInTest::create()->now(msg);
		}

		////////////////////////////////////////////////////////
		// SubTitle("Open Relay (shorts) Test, DCL Open");
		////////////////////////////////////////////////////////

		// This test looks for relays which are shorted (stuck closed)
		//
		// There must be at least 1 closable relay on the other 15 channels
		// (closable = good or stuck closed) to detect a shorted relay.
		//
		// If exactly one relay is stuck closed, and all other channels
		// are stuck open, this test will give a false pass.
		// Hovever the Closed relay test (above) will fail.

		// Best case, the other 15 relays are closed.
		//   15 pins drive 3V into the recvChan's ILOAD with Vref at 0V
		//   Driver has 50 ohm source impedance
		//   Drop across drivers will be:
		//     (R = 50/15 = 3.33) * (iload = 10ma) = 33.33mV
		// If this one is stuck closed:
		//   shorted relay will measure (3.0 - 33mV) = 2.97V = fail
		// If this one is not stuck closed:
		//   good    relay will measure Vref         = 0.0V  = pass

		// Worst case, 1 (out of 15) of the other relays is closed,
		//   1 pin drives 3V into the recvChan's ILOAD with Vref at 0V
		//   Driver has 50 ohm source impedance
		//   Drop across drivers will be:
		//     (R = 50/1 = 50) * (iload = 10ma) = 500mV
		// If this one is stuck closed:
		//   shorted relay will measure (3.0 - 500mV) = 2.5V = fail
		// If this one is not stuck closed:
		//   good    relay will measure Vref          = 0.0V = pass

		// False pass, None (out of 15) of the other relays are closed,
		// no matter if this relay is stuck or not stuck
		//   this    relay will measure Vref          = 0.0V = pass

		double openExpectV = 0.0;
                //NOTE: tolerance  was 0.50 in enVision but this is running WITH cal factors.
                //Unison runs without cal factors.
		double tolerance = 0.8;     // plus or minus 0.5; more if uncalibrated?
		double openLoLim = openExpectV - tolerance;
		double openHiLim = openExpectV + tolerance;

		////////////////////////////////////////////////////
		// Open the DCL relay on this channel, ioh=10ma to Vref=0
		fx1->SetLevels  (thisPgid, MSD_VOH, HiSearch);
		fx1->SetPinRelay(thisPgid, FX1_PE, OPEN, -1);
		tester->WaitmSec(5);

		sprintf(msg, "Ch %d VOH search IOH=%gmA Vref=%g DCL Open",
			recvChan, 1000.0 * IohIol, CmpVref);

		CmpVal = vohSearch(thisPgid, HiSearch, LoSearch);
		passSearch = tester->DLog(AUTONUM, "", CmpVal, openLoLim, openHiLim, U_V, msg, InstSlot, pinPerSlot);

		passFlag &= passSearch;
		if ( !passSearch) {
			BreakOnFail::create()->now(msg);
		} else {
			BreakInTest::create()->now(msg);
		}

		////////////////////////////////////////////////////
		// Restore pin and relay state for testing the other channels
		fx1->SetPinRelay(thisPgid, FX1_PE, CLOSE, -1);
		fx1->SetPinState(thisPgid, MSD_ONE, static_mode);
		// delay is in next loop or after loop end

	} // end for (thisPgid)

	////////////////////////////////////////////////////////
	// Re-open the relays which were closed at the start of the test

	fx1->SetPinState(allSelectedPins, MSD_HIZ, static_mode);
	fx1->SetPinRelay(allSelectedPins, FX1_PE, OPEN, -1);
	tester->WaitmSec(5);

	if ((upper16FailClosedCount == 16) && (lower16FailClosedCount != 16) && (useChicklet))
	{
		tester->DLogTestMessage(1,
			"  PECHD slot %d channels 17-32 failed: Confirm chicklet slot %d has 956-0292-01 with shorting block",
			InstSlot, ILBTMSlot);
	}

	if (useChicklet) {
		// Test the DGS on the DDP/PECFX/PECFX2 chicklet (956-0292)
		Chicklet ilbtm( ILBTMSlot);
		StiFlashHeader ilbtmEEprom;
		STISTATUS readStatus = ilbtm.ReadId(ilbtmEEprom);

		if (readStatus==STISTATUS_OK){			
			const char *partNum = ilbtmEEprom.GetPartNumber();
			if ( strcmp( partNum, "956-0292" ) == 0 ) {
				passFlag &= checkDutSenseGroundFX(InstSlot, allSelectedPins);
			}				
		}

		Ilbtm->WritePort(0xFF); // Reset chicklet
	}

	return; // passFlag ? Pass_result: Fail_result;

} // end UilbPecFxTest()

//#endif /* FX1 */
