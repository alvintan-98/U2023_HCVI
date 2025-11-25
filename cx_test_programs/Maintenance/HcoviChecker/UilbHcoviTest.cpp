#include "UilbDutSiteChecker.h" // DutSiteCommon includes

#include "Hcovi/HcoviIDriver.h"  // spr 85332

#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"



// Stop using this: #define CONNCK_AUTONUM -10000
#undef  AUTONUM
#define AUTONUM -10000

                            
// SPR 85332
static double MeasureHcovi_GS( int slot, int pin)
{
	STEPREG int_data, mux_data;
	double unitsPerBit, voltage;

	unitsPerBit = ((10.0 * 2.0) / (double)0xFFFF) * 10357.0 / 10000.0;

	// GND to BUF_GS
	mux_data = (pin - 1) * 64;  //  DGS MUX
	mux_data = 0x1000 + mux_data;
	ovi->WriteRegister (slot, MUX_CONTROL_REGISTER, mux_data);
	WaitmSec ( 5);
	ovi->ReadData (slot, &int_data);
	voltage = ((short) int_data) * unitsPerBit;
	voltage = -1.0 * voltage;
	return voltage;
}

trumped_result UilbHcoviTest(int InstSlot)
{
	char comment[512];
	double measured1;
	double meas_open;
	double meas_force;
	double meas_force_sense;
	double meas_sense;
	double meas_force_gs;
	double meas_sense_gs;
	double meas_cbit_force;

	Chicklet *ilbtm = NULL;
	int m_time = 5;
	int channel;
	int passFlag = 1;	/* 1=pass, 0=fail */

	tester->DLogTestTitle("HcOvi DUT IO Test");
#if 0
	bool lbOK = DcvLoadboardInterface::IsInstrumentCompatible(InstSlot);
	if (!lbOK) {
		tester->DLogTestMessage(1, "  Skipping HcOvi DUT IO Test - Wrong or Missing Loadboard");
		return Skipped_result;
	}
#endif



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
			  std::string dLogString = "     Skipping HCOVI DUT IO Test - HPRF_DI variation is below 14 and OVI Slot number: " + std::to_string(InstSlot);
			  tester->DLogTestMessage(1,  dLogString );
			  return Skipped_result;
		  }
		  else //otherwise continue running the test
			  break;
		}//if (instr)
	  }//for (int slotNum =0;
	} //if (!HprfRsrc.empty()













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
	if (useChicklet)
	{
		int ILBTMSlot = instrumentSlotToLbSlot(InstSlot);
		ilbtm = new Chicklet(ILBTMSlot);
		ilbtm->WritePort(IO_BIT_0, OFF);
	}

	hcovi->BoardInit(InstSlot);
	WaitmSec (10);

	for ( channel = 1 ; channel <= 8 ; channel++)
	{
		hcovi->SetCompensation( InstSlot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

		/* Force +850uA into an open circuit, Force +850uA , CBIT OFF*/
		sprintf(comment,"Open circuit");
		hcovi->Disconnect( InstSlot, channel);

		hcovi->SetCurrent( InstSlot, channel, 0.00085, 8.0, -2.0, HCOVI_RANGE_5MA);
		hcovi->GateOn( InstSlot, channel);  
		WaitmSec (m_time);
		hcovi->MeasureVoltage (InstSlot, channel, &meas_open, HCOVI_RANGE_8V, 1, 10e-6);
		passFlag &= tester->DLog(abs(AUTONUM), "Open circuit FI +850uA MV", meas_open, (8.0 * 0.8), (8.0 * 1.2), U_V, comment, InstSlot, channel);

		hcovi->GateOff( InstSlot, channel);  
		WaitmSec (m_time);

		/* Force +850uA into Force relay only closed, CBIT OFF*/
		sprintf(comment,"Force Relay Closed");
		hcovi->SetRelays( InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CBIT);
		hcovi->SetRelays( InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_FORCE);
		hcovi->SetRelays( InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_SENSE);
		hcovi->ConnectLocalGroundSense( InstSlot, HCOVI_RELAY_OPEN);
		hcovi->SetRelays( InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_DIFF);
		WaitmSec (m_time);

		hcovi->SetCurrent(InstSlot, channel, 0.00085, 8.0, -2.0, HCOVI_RANGE_5MA);
		hcovi->GateOn(InstSlot, channel);  
		WaitmSec (m_time);
		hcovi->MeasureVoltage (InstSlot, channel, &meas_force, HCOVI_RANGE_8V, 1, 10e-6);
		passFlag &= tester->DLog(AUTONUM, "Force FI +850uA MV", meas_force, (6.7713 * 0.9), (6.7713 * 1.1), U_V, comment, InstSlot, channel);

		hcovi->GateOff(InstSlot, channel);  
		WaitmSec (m_time);

		/* Force -180uA into Force relay only closed, CBIT OFF */
		sprintf(comment,"Force Relay Closed");
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CBIT);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_FORCE);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_SENSE);
		hcovi->ConnectLocalGroundSense(InstSlot, HCOVI_RELAY_OPEN);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_DIFF);
		WaitmSec (m_time);

		//hcovi->SetCurrent(InstSlot, channel, -0.00018, 8.0, -2.0, HCOVI_RANGE_500UA);
		hcovi->SetCurrent(InstSlot, channel, -0.00018, 8.0, -2.0, HCOVI_RANGE_500UA);
		hcovi->GateOn(InstSlot, channel);  
		WaitmSec (m_time);
		hcovi->MeasureVoltage (InstSlot, channel, &measured1, HCOVI_RANGE_8V, 1, 10e-6);
		passFlag &= tester->DLog(AUTONUM, "Force  FI -180uA MV", measured1, -0.430, -0.311, U_V, comment, InstSlot, channel);

		hcovi->GateOff(InstSlot, channel);  
		WaitmSec (m_time);
		
		/* Force +850uA into Force relay OPEN, CBIT OFF*/
		sprintf(comment,"Force Relay Open");
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CBIT);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_FORCE);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_SENSE);
		hcovi->ConnectLocalGroundSense(InstSlot, HCOVI_RELAY_OPEN);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_DIFF);
		WaitmSec (m_time);

		hcovi->SetCurrent(InstSlot, channel, 0.00085, 8.0, -2.0, HCOVI_RANGE_5MA);
		hcovi->GateOn(InstSlot, channel);  
		WaitmSec (m_time);
		hcovi->MeasureVoltage (InstSlot, channel, &meas_open, HCOVI_RANGE_8V, 1, 10e-6);
		passFlag &= tester->DLog(AUTONUM, "Force FI +850uA MV", meas_open, (8.0 * 0.8), (8.0 * 1.2), U_V, comment, InstSlot, channel);

		hcovi->GateOff(InstSlot, channel);  
		WaitmSec (m_time);

		/* Force +850uA into Sense relay only, CBIT OFF */
		sprintf(comment,"Sense Relay Closed");
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CBIT);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_FORCE);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_SENSE);
		hcovi->ConnectLocalGroundSense(InstSlot, HCOVI_RELAY_OPEN);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_DIFF);
		WaitmSec (m_time);

		hcovi->SetCurrent(InstSlot, channel, 0.00085, 8.0, -2.0, HCOVI_RANGE_5MA);
		hcovi->GateOn(InstSlot, channel);  
		WaitmSec (m_time);
		hcovi->MeasureVoltage (InstSlot, channel, &meas_sense, HCOVI_RANGE_8V, 1, 10e-6);
		passFlag &= tester->DLog(AUTONUM, "Sense FI +850uA MV", meas_sense, 3.00, 3.55, U_V, comment, InstSlot, channel);

		hcovi->GateOff(InstSlot, channel);  
		WaitmSec (m_time);

		/* Force +850uA into Sense relay only Open, CBIT OFF */
		sprintf(comment,"Sense Relay Open");
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CBIT);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_FORCE);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_SENSE);
		hcovi->ConnectLocalGroundSense(InstSlot, HCOVI_RELAY_OPEN);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_DIFF);
		WaitmSec (m_time);

		hcovi->SetCurrent(InstSlot, channel, 0.00085, 8.0, -2.0, HCOVI_RANGE_5MA);
		hcovi->GateOn(InstSlot, channel);  
		WaitmSec (m_time);
		hcovi->MeasureVoltage (InstSlot, channel, &meas_open, HCOVI_RANGE_8V, 1, 10e-6);
		passFlag &= tester->DLog(AUTONUM, "Sense FI +850uA MV", meas_open, (8.0 * 0.8), (8.0 * 1.2), U_V, comment, InstSlot, channel);

		hcovi->GateOff(InstSlot, channel);  
		WaitmSec (m_time);

		/* Force +850uA into Force & Sense relay only, CBIT OFF*/
		sprintf(comment,"Force & Sense Relay Closed");
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CBIT);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_FORCE);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_SENSE);
		hcovi->ConnectLocalGroundSense(InstSlot, HCOVI_RELAY_OPEN);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_DIFF);
		WaitmSec (m_time);

		hcovi->SetCurrent(InstSlot, channel, 0.00085, 8.0, -2.0, HCOVI_RANGE_5MA);
		hcovi->GateOn(InstSlot, channel);  
		WaitmSec (m_time);
		hcovi->MeasureVoltage (InstSlot, channel, &meas_force_sense, HCOVI_RANGE_8V, 1, 10e-6);
		passFlag &= tester->DLog(AUTONUM, "Force & Sense FI +850uA MV", meas_force_sense, 3.00, 3.62, U_V, comment, InstSlot, channel);

		hcovi->GateOff(InstSlot, channel);  
		WaitmSec (m_time);

		/* Force +850uA into  Force & Sense relay only Open, CBIT OFF */
		sprintf(comment,"Force & Sense Relay Open");
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CBIT);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_FORCE);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_SENSE);
		hcovi->ConnectLocalGroundSense(InstSlot, HCOVI_RELAY_OPEN);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_DIFF);
		WaitmSec (m_time);

		hcovi->SetCurrent(InstSlot, channel, 0.00085, 8.0, -2.0, HCOVI_RANGE_5MA);
		hcovi->GateOn(InstSlot, channel);  
		WaitmSec (m_time);
		hcovi->MeasureVoltage (InstSlot, channel, &meas_open, HCOVI_RANGE_8V, 1, 10e-6);
		passFlag &= tester->DLog(AUTONUM, "Force & Sense FI +850uA MV", meas_open, (8.0 * 0.8), (8.0 * 1.2), U_V, comment, InstSlot, channel);

		hcovi->GateOff(InstSlot, channel);  
		WaitmSec (m_time);

		////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		// CHECK DUT GROUND SENSE WITH RESPECT TO LOCAL GROUND with ConnectLocalGroundSense CLOSE
		/* Force +850uA into Force & GS relay only, CBIT OFF */
		sprintf(comment,"GS Meas. @ Local GND");
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CBIT);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_FORCE);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_SENSE);
		hcovi->ConnectLocalGroundSense(InstSlot, HCOVI_RELAY_CLOSE);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_DIFF);
		WaitmSec (m_time);

		hcovi->SetCurrent(InstSlot, channel, 0.00085, 8.0, -2.0, HCOVI_RANGE_5MA);
		hcovi->GateOn(InstSlot, channel);
		WaitmSec (m_time);
		meas_force_gs = MeasureHcovi_GS( InstSlot, channel);
		passFlag &= tester->DLog(AUTONUM, "HCOVI Force", meas_force_gs, -0.1,  0.1, U_V, comment, InstSlot, channel);

		hcovi->GateOff(InstSlot, channel);
		WaitmSec (m_time);

		// CHECK DUT GROUND SENSE WITH RESPECT TO LOCAL GROUND with ConnectLocalGroundSense OPEN
		/* Force +850uA into Force relay only, CBIT OFF  */
		sprintf(comment,"GS Meas. @ DUT GND");
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CBIT);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_FORCE);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_SENSE);
		hcovi->ConnectLocalGroundSense(InstSlot, HCOVI_RELAY_OPEN);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_DIFF);
		WaitmSec (m_time);

		hcovi->SetCurrent(InstSlot, channel, 0.00085, 8.0, -2.0, HCOVI_RANGE_5MA);
		hcovi->GateOn(InstSlot, channel);
		WaitmSec (m_time);
		meas_force = MeasureHcovi_GS( InstSlot, channel);
		passFlag &= tester->DLog(AUTONUM, "HCOVI Force ", meas_force, 0.30, 0.50, U_V, comment, InstSlot, channel);

		hcovi->GateOff(InstSlot, channel);
		WaitmSec (m_time);

		////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		// CHECK DUT GROUND SENSE WITH RESPECT TO LOCAL GROUND with ConnectLocalGroundSense CLOSE
		/* Force +850uA into Sense & GS relay only, CBIT OFF */
		sprintf(comment,"GS Meas. @ Local GND");
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CBIT);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_FORCE);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_SENSE);
		hcovi->ConnectLocalGroundSense(InstSlot, HCOVI_RELAY_CLOSE);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_DIFF);
		WaitmSec (m_time);

		hcovi->SetCurrent(InstSlot, channel, 0.00085, 8.0, -2.0, HCOVI_RANGE_5MA);
		hcovi->GateOn(InstSlot, channel);
		WaitmSec (m_time);
		meas_sense_gs = MeasureHcovi_GS( InstSlot, channel);
		passFlag &= tester->DLog(AUTONUM, "HCOVI Sense ", meas_sense_gs, -0.1,  0.1, U_V, comment, InstSlot, channel);

		hcovi->GateOff(InstSlot, channel);
		WaitmSec (m_time);

		// CHECK DUT GROUND SENSE WITH RESPECT TO LOCAL GROUND with ConnectLocalGroundSense OPEN
		/* Force +850uA into Sense relay only, CBIT OFF */
		sprintf(comment,"GS Meas. @ DUT GND");
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CBIT);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_FORCE);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_SENSE);
		hcovi->ConnectLocalGroundSense(InstSlot, HCOVI_RELAY_OPEN);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_DIFF);
		WaitmSec (m_time);

		hcovi->SetCurrent(InstSlot, channel, 0.00085, 8.0, -2.0, HCOVI_RANGE_5MA);
		hcovi->GateOn(InstSlot, channel);
		WaitmSec (m_time);
		meas_sense = MeasureHcovi_GS( InstSlot, channel);
		passFlag &= tester->DLog(AUTONUM, "HCOVI Sense ", meas_sense, 0.30, 0.50 , U_V, comment, InstSlot, channel);

		hcovi->GateOff(InstSlot, channel);
		WaitmSec (m_time);

		////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		/* Force +850uA into CBIT & Force relay only closed) */
		sprintf(comment,"CBIT & Force Relay Closed");
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CBIT);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_FORCE);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_SENSE);
		hcovi->ConnectLocalGroundSense(InstSlot, HCOVI_RELAY_OPEN);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_DIFF);
		WaitmSec (m_time);

		hcovi->SetCurrent(InstSlot, channel, 0.00085, 8.0, -2.0, HCOVI_RANGE_5MA);
		hcovi->GateOn(InstSlot, channel);  
		WaitmSec (m_time);
		hcovi->MeasureVoltage (InstSlot, channel, &meas_cbit_force, HCOVI_RANGE_8V, 1, 10e-6);
		passFlag &= tester->DLog(AUTONUM, "CBIT & Force FI +850uA MV", meas_cbit_force, (2.1727 * 0.9), (2.1727 * 1.1), U_V, comment, InstSlot, channel);

		hcovi->GateOff(InstSlot, channel);  
		WaitmSec (m_time);

		/* Force +850uA into CBIT Open & Force relay only closed) */
		sprintf(comment,"CBIT  Open & Force Relay Closed");
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CBIT);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_FORCE);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_SENSE);
		hcovi->ConnectLocalGroundSense(InstSlot, HCOVI_RELAY_OPEN);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_DIFF);
		WaitmSec (m_time);

		hcovi->SetCurrent(InstSlot, channel, 0.00085, 8.0, -2.0, HCOVI_RANGE_5MA);
		hcovi->GateOn(InstSlot, channel);  
		WaitmSec (m_time);
		hcovi->MeasureVoltage (InstSlot, channel, &meas_force, HCOVI_RANGE_8V, 1, 10e-6);
		passFlag &= tester->DLog(AUTONUM, "CBIT & Force FI +850uA MV", meas_force, (6.7713 * 0.9), (6.7713 * 1.1), U_V, comment, InstSlot, channel);

		hcovi->GateOff(InstSlot, channel);  
		WaitmSec (m_time);

		/* Force +850uA into Force relay OPEN, CBIT OFF*/
		sprintf(comment,"Force Relay Open");
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CBIT);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_FORCE);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_SENSE);
		hcovi->ConnectLocalGroundSense(InstSlot, HCOVI_RELAY_OPEN);
		hcovi->SetRelays(InstSlot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_DIFF);
		WaitmSec (m_time);

		hcovi->SetCurrent(InstSlot, channel, 0.00085, 8.0, -2.0, HCOVI_RANGE_5MA);
		hcovi->GateOn(InstSlot, channel);  
		WaitmSec (m_time);
		hcovi->MeasureVoltage (InstSlot, channel, &measured1, HCOVI_RANGE_8V, 1, 10e-6);
		passFlag &= tester->DLog(AUTONUM, "CBIT & Force FI +850uA MV", measured1, (8.0 * 0.8), (8.0 * 1.2), U_V, comment, InstSlot, channel);

		hcovi->GateOff(InstSlot, channel);  
		WaitmSec (m_time);
		hcovi->Disconnect(InstSlot, channel);
		WaitmSec (m_time);
	}

	hcovi->BoardInit(InstSlot);

	if (ilbtm) {
		ilbtm->WritePort(0xFF);
	}

	return passFlag ? Pass_result: Fail_result;
}
