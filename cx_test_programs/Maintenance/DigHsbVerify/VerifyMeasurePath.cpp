// -------------------------------------------------------------------------
// TestScape test function file.
//
//   12 May 2011 Armen Kharachtryan
//   Restored resolution parameter to all DVM setups.
//   Moved DVM setups to outside the loops, to avoid hot-switching of ranges.
//   Fixed "missing delay before DVM measurement" bug using 10mS as default
//
//   14 July 2011 asawaya
//   Changed the setup connection for the meter connection of the thctl pmu
//   and meter. for a drawing regarding the connection look in SPR#135715.
// ------------------------------------------------------------------------- 

#include "TestExecApi.h"
#include "DigHsbVerify.h"
#include "VerifyMeasurePath.h"
#include "DigHsb/DigHsbIDriver.h"
#include <math.h>
#include "DcvPmu.h"
#include "DcvMeter.h"
#include "PhxXAdapterUtils.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

void connectAna(UINT slot, bool Chan1Con);
void connectMeter(UINT slot);

extern "C" TESTAPP_API CCV_STATE VerifyMeasurePath() 
{   
  BOOL passFlag = TRUE;
  if ( !g_initPassed) {
	  return CCV_NOT_RUN;
  }
  if (g_sysPhx)
    g_pmuChan2=VI_CHAN1;
  
  int slot = g_slot;
  int chan;
  
  //StiDigHsbBoard* board = (StiDigHsbBoard*) dighsb->GetBoard(slot);
  //StiDigHsbCalibration *calibration = board->GetCalibration();

  DIGHSB_CONN_TYPE connect;
  DIGHSB_RANGE range;
  DIGHSB_FILTER filter;	
  char comment[512];  
  int local_DIGHSBVRF_AUTONUM;
  bool StartingNewChannel;
    
  double pmuCurrentClampVal = 0.2; //200mA on 500mA range

  //dighsb->BoardInit(slot);

  passFlag &= CheckPmuConnection(slot);
 
  g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 0.0001);
  WaitWithSlotWrite(10000, slot);
  //measure path calibration loop
  tester->DLogTestTitle("DIGHSB Verify Measure Path"); // Datalog update for OSI, SPR 116856, Chuck Brooks, 10/25/07
  for (int chanIndex = 0; chanIndex < DIGHSB_CHANS_PER_BOARD; chanIndex++) {
    chan = chanIndex + 1;    

	  for (int connectIndex = 0 ; connectIndex < NUM_CALBUS_CONNECT_TYPES; connectIndex++) {
		connect = DIGHSB_CALBUS_CONN_TYPE_MAP[connectIndex];
		StartingNewChannel = (connectIndex == 0);
		// in Phx this call needs to happen before the connection is done.
		// The connection closes the relays to connect as current source, Voltage source, or none.
		// In this case here set the mode as voltage source.
		// g_pmu->gate is off
		g_pmu->force(slot, g_pmuChan2, 0, 0, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage); 

		if (connect == DIGHSB_CONN_CALBUS_SE_N)
			connectAna( slot, false);
		else
			connectAna( slot, true);

		  if (g_sysPhx){
		   // Connect the voltage source to remote sense and return.
		   // connecting sense HI and sense Lo to calbus and disconnecting the ground
		   g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x80000 );
		  }

		  for (int rangeIndex = 0; rangeIndex < NUM_RANGES; rangeIndex++) 
		  {
			range = DIGHSB_RANGE_MAP[rangeIndex];
			double floatRange = DIGHSB_FLOAT_RANGE_MAP[rangeIndex];

			  for (int filterIndex = 0; filterIndex < NUM_FILTERS; filterIndex++) 
			  {       
				filter = DIGHSB_FILTER_MAP[filterIndex];
          
				//connect HsbDig board to cal bus
				DigHsbSetOffsetReference(slot,chan, DIGHSB_OFFSET_GND, 0.0);
				dighsb->Connect(slot,chan, connect, range, filter);
				
				////set up Compensation DACs
				//unsigned int compDacPSetting = calibration -> GetCompDacSetting(chan, connectIndex, rangeIndex, filterIndex, DIGHSB_COMPDAC_P);
				//DigHsbSetCompensationDacBits(slot, chan, DIGHSB_COMPDAC_P, compDacPSetting);
				//unsigned int compDacMsetting = calibration -> GetCompDacSetting(chan, connectIndex, rangeIndex, filterIndex, DIGHSB_COMPDAC_M);		  
				//DigHsbSetCompensationDacBits(slot, chan, DIGHSB_COMPDAC_M, compDacMsetting);

				WaitWithSlotWrite(10000, slot);
				double meterMeasuredArray[NUM_VERIFY_MEASURE_TEST_POINTS];
				double digHsbMeasuredArray[NUM_VERIFY_MEASURE_TEST_POINTS];
				double measureErrorArray[NUM_VERIFY_MEASURE_TEST_POINTS];
				double rmsNoiseArray[NUM_VERIFY_MEASURE_TEST_POINTS];

				for(int testIndex = 0; testIndex < NUM_VERIFY_MEASURE_TEST_POINTS; testIndex++)
				{
					//generate test points, based on DAC transfer function and number of test points
                    			double testPoint = -floatRange + ( testIndex * floatRange * 2 / (NUM_VERIFY_MEASURE_TEST_POINTS - 1) );
                    
					//force and measure Voltage
					if (connect == DIGHSB_CONN_CALBUS_SE_N) 
					{
					  g_pmu->force(slot, g_pmuChan2, testPoint, testPoint, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
					  g_pmu->gate_on(slot, g_pmuChan2);
					}
					else
					{
					  g_pmu->force(slot, g_pmuChan1, testPoint, testPoint, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
					  g_pmu->gate_on(slot, g_pmuChan1);
					}	
								
					//measure with meter
					connectMeter(slot);

					WaitWithSlotWrite(5000, slot);
					g_dcv_meter->make_meter_measurement(meterMeasuredArray[testIndex]);
					g_dcv_meter->DisconnectDVM(slot);

					WaitWithSlotWrite(1000, slot);
					
					// measure with dighsb
					unsigned int StartAdr = 0x0000;
					//unsigned int N = 128;
					float fArray[NUM_VERIFY_MEASURE_SAMPLES];
					//dighsb->Start(slot, chan, StartAdr, NUM_VERIFY_MEASURE_SAMPLES, DIGHSB_TRIGGER_CPU, FALSE);
					//if(chan == 2)
					//	dighsb->ReadWaveform(slot, chan, StartAdr, NUM_VERIFY_MEASURE_SAMPLES, NULL, fArray);
					//else
                        		//	dighsb->ReadWaveform(slot, chan, StartAdr, NUM_VERIFY_MEASURE_SAMPLES, fArray, NULL);

					dighsb->DefineWaveform(slot,chan,"Wave", StartAdr, NUM_VERIFY_MEASURE_SAMPLES);
					dighsb->Start(slot, chan, "Wave", false);
					WaitWithSlotWrite(1000, slot);
					if(chan == 2)
						dighsb->ReadWaveform(slot, chan, "Wave", NULL, fArray, NUM_VERIFY_MEASURE_SAMPLES, StartAdr);
					else
						dighsb->ReadWaveform(slot, chan, "Wave", fArray, NULL, NUM_VERIFY_MEASURE_SAMPLES, StartAdr);
						
					dighsb->Stop(slot,chan);
					
					//average captured waveform
					double measureSum = 0.0;
					for(int avgIndex = 0; avgIndex < NUM_VERIFY_MEASURE_SAMPLES; avgIndex++)
						measureSum += fArray[avgIndex];					
					digHsbMeasuredArray[testIndex] = measureSum / NUM_VERIFY_MEASURE_SAMPLES;

					//calculate RMS noise
					double noise = 0.0;
					for(int noiseIndex = 0; noiseIndex < NUM_VERIFY_MEASURE_SAMPLES; noiseIndex++)
					{
                        			double delta = fArray[noiseIndex] - digHsbMeasuredArray[testIndex];
						noise += pow(delta,2);
					}
					noise /= NUM_VERIFY_MEASURE_SAMPLES;
					rmsNoiseArray[testIndex] = sqrt(noise);

					if(StartingNewChannel)
					{
						local_DIGHSBVRF_AUTONUM = abs(DIGHSBVRF_AUTONUM); // Causes test ID numbering to restart with the number associated with the last DLogTestTitle call
					}
					else
					{
						local_DIGHSBVRF_AUTONUM = DIGHSBVRF_AUTONUM; // Causes test ID numbers to increment per DIGHSBVRF_AUTONUM
					}

					//calcluate error and dlog
					measureErrorArray[testIndex] = meterMeasuredArray[testIndex] - digHsbMeasuredArray[testIndex];
					//if ( ( measureErrorArray[testIndex] >= 0.009 ) || ( measureErrorArray[testIndex] <= -0.009 ) )//trap failure
					
					sprintf(comment,"Connection: %5s, Range: %6s, Filter: %8s, Test Point: %+1.4fV", DIGHSB_CONNECT_TYPE_STRING[connectIndex], DIGHSB_RANGE_STRING[rangeIndex], DIGHSB_FILTER_STRING[filterIndex], (float)testPoint);
					double errorLimit = (floatRange * PERCENT_OF_RANGE_LIMIT / 100.0) + (fabs(testPoint) * PERCENT_OF_VALUE_LIMIT / 100.0) + (RANGE_INVARIANT_OFFSET_MILIVOLTS / 1000.0);
					passFlag &= tester->DLog (local_DIGHSBVRF_AUTONUM,"  Measure Voltage", measureErrorArray[testIndex], -errorLimit, errorLimit, U_mV, comment, slot, chan); // Datalog update for OSI, SPR 116856, Chuck Brooks, 10/24/07     
					StartingNewChannel = false; // Only restart test ID numbering in the 1st DLog after starting a new channel
					double noiseErrorLimit = RANGE_INVARIANT_NOISE_VOLTS + (floatRange * PERCENT_OF_RANGE_NOISE_LIMIT / 100.0);
					// Datalog update for OSI, SPR 116866, Chuck Brooks, 10/24/07
					// Chuck Brooks, 2/18/08 made lower limit = (- upper limit) instead of 0.0 for more meaningful Cpk's
					passFlag &= tester->DLog (DIGHSBVRF_AUTONUM,"  RMS Noise      ", rmsNoiseArray[testIndex], -noiseErrorLimit, noiseErrorLimit, U_mV, comment, slot, chan); 
				}
          WaitWithSlotWrite(1, slot);
        }//filterIndex
        WaitWithSlotWrite(1, slot);
      }//rangeIndex
		  g_pmu->gate_off(slot, g_pmuChan1);
		  g_pmu->disconnect_channel(slot, g_pmuChan1);
		  g_pmu->gate_off(slot, g_pmuChan2);
		  g_pmu->disconnect_channel(slot, g_pmuChan2);
		  WaitWithSlotWrite(1, slot);
    }//connectIndex	

    //disconnect  digitizer channel
    //dighsb->Connect(slot,chan, DIGHSB_CONN_NONE, range, filter);
    dighsb->Disconnect(slot,chan);

  }//chanIndex

  //clean up
  g_dcv_meter->DisconnectDVM(slot);

  g_passFlag &= passFlag;
  return passFlag ? CCV_PASSED : CCV_FAILED;

}//VerifyMeasurePath

BOOL CheckPmuConnection(int slot) {
//check that pmu:
//	(1) exists
//	(2) is calibrated
//	(3) can be measured by the DVM through the analog->cal bus connection on the dig

	BOOL passFlag = TRUE;
	bool		pmuCalState=false;

	tester->DLogTestTitle("DIGHSB Verify PMU Connection"); // Datalog update for OSI, SPR 116856, Chuck Brooks, 10/25/07
	// check to see if an OVI exists AND is calibrated	
	pmuCalState =  g_pmu->is_pmu_calibrated(slot);
	g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 0.0001);
	WaitWithSlotWrite(10000, slot);
  //The OVI datalog was omitted from this datalog to support thctl/phoenix codes. 
  //The ovi_dcvpmu driver will check the OVI and report failures/ warnings if it does not exists. 
  // For simplicity The test Id was incremeted so it matches the old codes.
	passFlag &= tester->DLog(DIGHSBVRF_AUTONUM + DIGHSBVRF_AUTONUM,"  CPMU Calibrated",pmuCalState,CCV_PASSED,CCV_PASSED,U_INT, "", slot, 0); // Datalog update for OSI, SPR 116856, Chuck Brooks, 10/24/07

	//connect cal bus to DVM on SBA board for X_series system (thctl on the PHX system)
	g_dcv_meter->ConnectDVMVoltage(slot); // using relay Connect of force Hi and Low

 //On the Phx system, the Thctl pmu has a current clamp that is fixed to 25mA.
  //Having the current clamp to 25mA and the voltage to source 1v will work on both x_series and Phx system.
	double pmuCurrentClampVal = 0.025; //25mA 
	double pmuSetVoltage = 1.0;
	double meterMeasuredValue;

	//check to see that OVI connection is made through digitizer board (ch1 for SE+, DIFF)

	//On xseries DX the loadBoard is present, then we should make sure that the OVI is in local GS.
	SYS_TYPE thisSystem = GetSysType();
	if (thisSystem == SYS_DX){ 
		g_pmu->close_local_ground_sense(slot); 
	}

	g_pmu->force(slot, g_pmuChan1, pmuSetVoltage, pmuSetVoltage, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
	connectAna( slot, true);
	//setup digitizer board
	DigHsbSetOffsetReference(slot, 1 , DIGHSB_OFFSET_GND, 0.0);
	dighsb->Connect(slot, 1, DIGHSB_CONN_CALBUS_SE_P, DIGHSB_RANGE_5V, DIGHSB_FILTER_BYPASS);	
	// +FV/MV
	g_pmu->force(slot, g_pmuChan1, pmuSetVoltage, pmuSetVoltage, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
	g_pmu->gate_on(slot, g_pmuChan1);
	WaitWithSlotWrite(5000, slot);
	g_dcv_meter->make_meter_measurement(meterMeasuredValue);
	passFlag &= tester->DLog (DIGHSBVRF_AUTONUM,"  CPMU FV, Meter MV+, SE+", meterMeasuredValue, pmuSetVoltage-0.4, pmuSetVoltage+0.4, U_V, "", slot, 1); // Datalog update for OSI, SPR 116856, Chuck Brooks, 10/25/07
	// -FV/MV
	g_pmu->force(slot, g_pmuChan1, -pmuSetVoltage, pmuSetVoltage, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
	g_pmu->gate_on(slot, g_pmuChan1);// In Phx driver the gate_on must be called every time the force is changed.
	WaitWithSlotWrite(5000, slot);
	g_dcv_meter->make_meter_measurement(meterMeasuredValue);
	passFlag &= tester->DLog (DIGHSBVRF_AUTONUM,"  CPMU FV, Meter MV-, SE+", meterMeasuredValue, -pmuSetVoltage-0.4, -pmuSetVoltage+0.4, U_V, "", slot, 1); // Datalog update for OSI, SPR 116856, Chuck Brooks, 10/24/07
	//clean up	
	g_pmu->gate_off(slot, g_pmuChan1);
    g_pmu->disconnect_channel(slot, g_pmuChan1);
	dighsb->Disconnect(slot, 1);
 
	//check to see that OVI connection is made through digitizer board (ch1 for SE-)
	//connect OVI to analog bus
	connectAna( slot, false);

	//setup digitizer board
	DigHsbSetOffsetReference(slot, 1 , DIGHSB_OFFSET_GND, 0.0);
	dighsb->Connect(slot, 1, DIGHSB_CONN_CALBUS_SE_N, DIGHSB_RANGE_5V, DIGHSB_FILTER_BYPASS);
	// +FV/MV
	g_pmu->force(slot, g_pmuChan2, pmuSetVoltage, pmuSetVoltage, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
	g_pmu->gate_on(slot, g_pmuChan2);
	WaitWithSlotWrite(5000, slot);
	g_dcv_meter->make_meter_measurement(meterMeasuredValue);
	passFlag &= tester->DLog (DIGHSBVRF_AUTONUM,"  CPMU FV, Meter MV+, SE-", meterMeasuredValue, pmuSetVoltage-0.4, pmuSetVoltage+0.4, U_V, "", slot, 1); // Datalog update for OSI, SPR 116856, Chuck Brooks, 10/24/07
	// -FV/MV
	g_pmu->force(slot, g_pmuChan2, -pmuSetVoltage, pmuSetVoltage, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
	g_pmu->gate_on(slot, g_pmuChan2);// In Phx driver the gate_on must be called every time the force is changed.
	WaitWithSlotWrite(5000, slot);
	g_dcv_meter->make_meter_measurement(meterMeasuredValue);
	passFlag &= tester->DLog (DIGHSBVRF_AUTONUM,"  CPMU FV, Meter MV-, SE-", meterMeasuredValue, -pmuSetVoltage-0.4, -pmuSetVoltage+0.4, U_V, "", slot, 1); // Datalog update for OSI, SPR 116856, Chuck Brooks, 10/24/07
	//clean up
	g_pmu->gate_off(slot, g_pmuChan2);
	g_pmu->disconnect_channel(slot, g_pmuChan2);
	dighsb->Disconnect(slot, 1);
	
	//check to see that OVI connection is made through digitizer board (ch2 for SE+, DIFF)
	//connect OVI to analog bus	
	connectAna( slot, true);
	//setup digitizer board
	DigHsbSetOffsetReference(slot, 2, DIGHSB_OFFSET_GND, 0.0);
	dighsb->Connect(slot, 2, DIGHSB_CONN_CALBUS_SE_P, DIGHSB_RANGE_5V, DIGHSB_FILTER_BYPASS);	
	// +FV/MV
	g_pmu->force(slot, g_pmuChan1, pmuSetVoltage, pmuSetVoltage, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
	g_pmu->gate_on(slot, g_pmuChan1);
	WaitWithSlotWrite(5000, slot);
	g_dcv_meter->make_meter_measurement(meterMeasuredValue);
	passFlag &= tester->DLog (DIGHSBVRF_AUTONUM,"  CPMU FV, Meter MV+, SE+", meterMeasuredValue, pmuSetVoltage-0.4, pmuSetVoltage+0.4, U_V, "", slot, 2); // Datalog update for OSI, SPR 116856, Chuck Brooks, 10/24/07
	// -FV/MV
	g_pmu->force(slot, g_pmuChan1, -pmuSetVoltage, pmuSetVoltage, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
	g_pmu->gate_on(slot, g_pmuChan1); // In Phx driver the gate_on must be called every time the force is changed.
	WaitWithSlotWrite(5000, slot);
	g_dcv_meter->make_meter_measurement(meterMeasuredValue);
	passFlag &= tester->DLog (DIGHSBVRF_AUTONUM,"  CPMU FV, Meter MV-, SE+", meterMeasuredValue, -pmuSetVoltage-0.4, -pmuSetVoltage+0.4, U_V, "", slot, 2); // Datalog update for OSI, SPR 116856, Chuck Brooks, 10/24/07
	//clean up	
	g_pmu->gate_off(slot, g_pmuChan1);
	g_pmu->disconnect_channel(slot, g_pmuChan1);
	dighsb->Disconnect(slot, 2);
 
	//check to see that OVI connection is made through digitizer board (ch2 for SE-)
	//connect OVI to analog bus
	connectAna( slot, false);
	//setup digitizer board
	DigHsbSetOffsetReference(slot, 2, DIGHSB_OFFSET_GND, 0.0);
	dighsb->Connect(slot, 2, DIGHSB_CONN_CALBUS_SE_N, DIGHSB_RANGE_5V, DIGHSB_FILTER_BYPASS);
	// +FV/MV
	g_pmu->force(slot, g_pmuChan2, pmuSetVoltage, pmuSetVoltage, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
	g_pmu->gate_on(slot, g_pmuChan2);
	WaitWithSlotWrite(5000, slot);
	g_dcv_meter->make_meter_measurement(meterMeasuredValue);
	passFlag &= tester->DLog (DIGHSBVRF_AUTONUM,"  CPMU FV, Meter MV+, SE-", meterMeasuredValue, pmuSetVoltage-0.4, pmuSetVoltage+0.4, U_V, "", slot, 2); // Datalog update for OSI, SPR 116856, Chuck Brooks, 10/24/07
	// -FV/MV
	g_pmu->force(slot, g_pmuChan2, -pmuSetVoltage, pmuSetVoltage, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
	g_pmu->gate_on(slot, g_pmuChan2); // In Phx driver the gate_on must be called every time the force is changed.
	WaitWithSlotWrite(5000, slot);
	g_dcv_meter->make_meter_measurement(meterMeasuredValue);
	passFlag &= tester->DLog (DIGHSBVRF_AUTONUM,"  CPMU FV, Meter MV-, SE-", meterMeasuredValue, -pmuSetVoltage-0.4, -pmuSetVoltage+0.4, U_V, "", slot, 2); // Datalog update for OSI, SPR 116856, Chuck Brooks, 10/24/07
	//clean up
	g_pmu->gate_off(slot, g_pmuChan2);
	g_pmu->disconnect_channel(slot, g_pmuChan2);
	dighsb->Disconnect(slot, 2);
	
	//sba->DisconnectDVM();
	g_dcv_meter->DisconnectDVM(slot);

	return passFlag;
}

// only one pair of ANALOG will be connected at a time depending if CHAN1 is used or CHAN2 is used.
void connectAna(UINT slot, bool Chan1Con){
	if (Chan1Con){
		g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan2, 3 );  //force
		g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 1 );  //force
	}
	else {
		g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 1 );  //force
		g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan2, 3 );  //force
	}	
}

void connectMeter(UINT slot){
  if (g_sysPhx){ //For thctl the connections needs to be crossed and the meter needs to connect FH to SH on the cal Bus
    g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x100000 );
    // closing the CalSense Hi lo so the kelvin point is in the other side of the analog relays.
    dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_AC_SENSE_RLY, DIGHSB_AC_SENSE_RLY_CAL_SH_FH);    // Close K129
    dighsb->CloseRelay(slot, DIGHSB_CHAN_2, DIGHSB_AC_SENSE_RLY, DIGHSB_AC_SENSE_RLY_CAL_SL_FL);    // Close K52
    PhxXAdapterUtils::controlXAdapterCalRelays( slot,
                                              false, //force_hi
                                              true, //sense_hi
                                              false, //force_low,
                                              true, //sense_low,
                                              false);//guard_hi

  }
  else
    g_dcv_meter->ConnectDVMVoltage(slot, false); // using opto Connect of force Hi and Low
}
