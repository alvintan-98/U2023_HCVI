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
#include "DigHsbCalibration.h"
#include "CalibrateMeasurePath.h"
#include "DigHsb/DigHsbIDriver.h"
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

static double CalculateMeasuredVal(UINT slot, UINT pin, UINT connection, UINT range, UINT filter, UINT adcMeasCode)
{
    StiDigHsbBoard* board = (StiDigHsbBoard*) dighsb->GetBoard(slot);
    StiDigHsbCalibration *calibration = board->GetCalibration();
    double measOffset = calibration->GetMeasureOffset(pin, connection, range, filter);
    double measGain   = calibration->GetMeasureGain(pin, connection, range, filter);

    double measVal = measOffset + (measGain * (adcMeasCode ^ 0x8000));

    return measVal;
}

extern "C" TESTAPP_API CCV_STATE CalibrateMeasurePath() 
{   
  BOOL passFlag = TRUE;
  int slot = g_slot;
  int chan;
  StiDigHsbBoard* board = (StiDigHsbBoard*) dighsb->GetBoard(slot);
  StiDigHsbCalibration *calibration = board->GetCalibration();
  
  int digHsbFpgaRev;
  char nothing[64];
  dighsb->FPGARev(slot, 0, nothing, &digHsbFpgaRev);

  DIGHSB_CONN_TYPE connect;
  DIGHSB_RANGE range;
  DIGHSB_FILTER filter;	
  char comment[512];  
  
  double pmuCurrentClampVal = 0.2; //200mA on 500mA range
  double pmuSetVoltage = 4.5;

  //dighsb->BoardInit(slot);

  if ( !g_initPassed) {
	  return CCV_NOT_RUN;
  }

  passFlag &= CheckPmuConnection(slot); // issues its own title

  tester->DLogTestTitle("DIGHSB Calibrate Measure Path");

  g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 0.0001);
  WaitWithSlotWrite(10000, slot);

  //measure path calibration loop
  for (int chanIndex = 0; chanIndex < DIGHSB_CHANS_PER_BOARD; chanIndex++) {
	  chan = chanIndex + 1;
	  
	  //connect offset DAC to GND
	  DigHsbSetOffsetReference(slot,chan, DIGHSB_OFFSET_GND, 0.0);
	  // Must set g_pmu->force condition before connectAna()
	  g_pmu->force(slot, g_pmuChan2, pmuSetVoltage, pmuSetVoltage, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
	  
	  //float measuredValArr[NUM_CALBUS_CONNECT_TYPES][NUM_RANGES][NUM_FILTERS][2][2];
	  for (int connectIndex = 0 ; connectIndex < NUM_CALBUS_CONNECT_TYPES; connectIndex++) {
		  connect = DIGHSB_CALBUS_CONN_TYPE_MAP[connectIndex];
		  
		  unsigned int fsHiAdcCode;
		  unsigned int fsLoAdcCode;
		  if (connect == DIGHSB_CONN_CALBUS_SE_N) 
		  {
		  	if ( digHsbFpgaRev < 23 )
			{
				fsLoAdcCode = 0x1FFF;
				fsHiAdcCode = 0x2000;
			} else
			{
				fsLoAdcCode = 0x7FFC;
				fsHiAdcCode = 0x8000;
			}
			connectAna( slot, false);
		  }
		  else
		  {
			if ( digHsbFpgaRev < 23 )
			{
				fsHiAdcCode = 0x1FFF;
				fsLoAdcCode = 0x2000;
			} else
			{
				fsHiAdcCode = 0x7FFC;
				fsLoAdcCode = 0x8000;
			}
			connectAna( slot, true);
		  }
		  if (g_sysPhx){
		   // Connect the voltage source to remote sense and return.
		   // connecting sense HI and sense Lo to calbus and disconnecting the ground
		   g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x80000 );
		  }

		  for (int rangeIndex = 0; rangeIndex < NUM_RANGES; rangeIndex++) {
			  range = DIGHSB_RANGE_MAP[rangeIndex];

			  for (int filterIndex = 0; filterIndex < NUM_FILTERS; filterIndex++) {       
				  filter = DIGHSB_FILTER_MAP[filterIndex];
                    
				  //connect HsbDig board to cal bus
				  dighsb->Connect(slot,chan, connect, range, filter);
				  DigHsbSetOffsetReference(slot,chan, DIGHSB_OFFSET_GND, 0.0);
				  WaitWithSlotWrite(5000, slot);

				  double hpMeasured[3];		    
				  double fullScaleMeasure[3];
				  int digHsbMeasureSum;
				  unsigned int digHsbMeasureArray[MEASURE_ARRAY_SIZE];
				  unsigned int digHsbBitMask;
				  double digHsbMeasureAvg[3];
				  double floatRange = DIGHSB_FLOAT_RANGE_MAP[rangeIndex];

                    		  if (digHsbFpgaRev < 23)
    					digHsbBitMask = 0x2000;
                    		  else
					digHsbBitMask = 0x8000;
			
				  pmuSetVoltage = floatRange * 0.9;
					
				  //set up Compensation DACs		
				  unsigned int compDacPSetting = calibration -> GetCompDacSetting(chan, connectIndex, rangeIndex, filterIndex, DIGHSB_COMPDAC_P);
				  DigHsbSetCompensationDacBits(slot, chan, DIGHSB_COMPDAC_P, compDacPSetting);
				  unsigned int compDacMsetting = calibration -> GetCompDacSetting(chan, connectIndex, rangeIndex, filterIndex, DIGHSB_COMPDAC_M);		  
				  DigHsbSetCompensationDacBits(slot, chan, DIGHSB_COMPDAC_M, compDacMsetting);
				  WaitWithSlotWrite(5000, slot);

				  //set PMU to FV +90% of range
				  if (connect == DIGHSB_CONN_CALBUS_SE_N) 
				  {
					  g_pmu->force(slot, g_pmuChan2, pmuSetVoltage, pmuSetVoltage, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
					  g_pmu->gate_on(slot, g_pmuChan2);
				  }
				  else
				  {
					  g_pmu->force(slot, g_pmuChan1, pmuSetVoltage, pmuSetVoltage, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
					  g_pmu->gate_on(slot, g_pmuChan1);
				  }	 
				
				  unsigned int digHsbMeasureBits;
				  
				  //measure result with meter
					connectMeter(slot);
					WaitWithSlotWrite(1000, slot);
					g_dcv_meter->make_meter_measurement(hpMeasured[0]);
					g_dcv_meter->DisconnectDVM(slot);
					WaitWithSlotWrite(1000, slot);
					
					
					digHsbMeasureSum = 0;
					for (int measureIndex = 0; measureIndex < MEASURE_ARRAY_SIZE; measureIndex++)
					{
						digHsbMeasureBits = DigHsbReadADCBits(slot,chan);						
						digHsbMeasureArray[measureIndex] = digHsbMeasureBits ^ digHsbBitMask;
						if (measureIndex>=100)
							digHsbMeasureSum += digHsbMeasureArray[measureIndex];
						WaitWithSlotWrite(1, slot);
					}
					digHsbMeasureAvg[0] = digHsbMeasureSum / (MEASURE_ARRAY_SIZE - 100);

			          
					WaitWithSlotWrite(1000, slot);

  					//set PMU to FV -90% of range
					if (connect == DIGHSB_CONN_CALBUS_SE_N) 
					{
					  g_pmu->force(slot, g_pmuChan2, -pmuSetVoltage, pmuSetVoltage, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
					  g_pmu->gate_on(slot, g_pmuChan2);
					}
					else
					{
					  g_pmu->force(slot, g_pmuChan1, -pmuSetVoltage, pmuSetVoltage, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
					  g_pmu->gate_on(slot, g_pmuChan1);
					}
					
					//measure result with meter	
					connectMeter( slot);
					WaitWithSlotWrite(1000, slot);			
					g_dcv_meter->make_meter_measurement(hpMeasured[1]);
					g_dcv_meter->DisconnectDVM(slot);
					WaitWithSlotWrite(1000, slot);
					
					digHsbMeasureSum = 0;
					for (int measureIndex = 0; measureIndex < MEASURE_ARRAY_SIZE; measureIndex++)
					{
						digHsbMeasureBits = DigHsbReadADCBits(slot,chan);
						digHsbMeasureArray[measureIndex] = digHsbMeasureBits ^ digHsbBitMask;
							//digHsbMeasureArray[measureIndex] = DigHsbReadADCBits(slot,chan)^ 0x8000;
							if (measureIndex>=100)
								digHsbMeasureSum += digHsbMeasureArray[measureIndex];
							WaitWithSlotWrite(1, slot);
					}
					digHsbMeasureAvg[1] = digHsbMeasureSum / (MEASURE_ARRAY_SIZE - 100);
					WaitWithSlotWrite(1000, slot);

					double spanVolts = hpMeasured[0] - hpMeasured[1];
					double spanBits = digHsbMeasureAvg[0] - digHsbMeasureAvg[1];
					double measureGainVoltsPerBit = (spanVolts) / (spanBits);
					double measureOffsetVolts = hpMeasured[1] - (digHsbMeasureAvg[1] * measureGainVoltsPerBit);

					calibration -> SetMeasureGain(chan, connectIndex, rangeIndex, filterIndex, measureGainVoltsPerBit);
					calibration -> SetMeasureOffset(chan, connectIndex, rangeIndex, filterIndex, measureOffsetVolts);

                    			if (digHsbFpgaRev < 23)
                    			{
    						fullScaleMeasure[0] = calibration->CalculateMeasuredVal(chan, connectIndex, rangeIndex, filterIndex, fsHiAdcCode);
	    					fullScaleMeasure[1] = calibration->CalculateMeasuredVal(chan, connectIndex, rangeIndex, filterIndex, fsLoAdcCode);
                    			}
                    			else
                    			{
    						fullScaleMeasure[0] = CalculateMeasuredVal(slot, chan, connectIndex, rangeIndex, filterIndex, fsHiAdcCode);
	    					fullScaleMeasure[1] = CalculateMeasuredVal(slot, chan, connectIndex, rangeIndex, filterIndex, fsLoAdcCode);
                    			}

					//Channel X, SE+/SE-/DIFF, range, filter
					sprintf(comment,"Connect Type: %s, Range: %s, Filter: %s", DIGHSB_CONNECT_TYPE_STRING[connectIndex], DIGHSB_RANGE_STRING[rangeIndex], DIGHSB_FILTER_STRING[filterIndex]); // Datalog update for OSI, SPR 117198, Chuck Brooks, 11/07/07

          // changed the limits from 140 to 155 with the agreement from Brian because we need to have a clean run to 
          //generate a cal file and because Verify will also pass when a cal file is generated. 
          //This instrument has a low frequency noise issue and is being investigated by the HW (ERT135423). 
          //Once the HW investigation is done the limits will be restored.
					passFlag &= tester->DLog(DIGHSBCAL_AUTONUM, "Measure path +FS", 100.0*fullScaleMeasure[0]/floatRange, 101.0, 140.0, U_PERCENT, comment, slot, chan); // Datalog update for OSI, SPR 117198, Chuck Brooks, 11/07/07
					passFlag &= tester->DLog(DIGHSBCAL_AUTONUM, "Measure path -FS", 100.0*fullScaleMeasure[1]/floatRange, -140.0, -101.0, U_PERCENT, comment, slot, chan); // Datalog update for OSI, SPR 117198, Chuck Brooks, 11/07/07

					//set PMU to FV 0V
					g_pmu->force(slot, g_pmuChan1, 0.0, 0.0, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
					if (connect == DIGHSB_CONN_CALBUS_SE_N) 
					{
					  g_pmu->force(slot, g_pmuChan2, 0.0, 0.0, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
					  g_pmu->gate_on(slot, g_pmuChan2);
					}
					else
					{
					  g_pmu->force(slot, g_pmuChan1, 0.0, 0.0, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
					  g_pmu->gate_on(slot, g_pmuChan1);
					}
					
					//measure result with meter
					connectMeter( slot);
					WaitWithSlotWrite(1000, slot);
					g_dcv_meter->make_meter_measurement(hpMeasured[2]);
					g_dcv_meter->DisconnectDVM(slot);
					WaitWithSlotWrite(1000, slot);
					
					digHsbMeasureSum = 0;
					for (int measureIndex = 0; measureIndex < MEASURE_ARRAY_SIZE; measureIndex++)
					{
							digHsbMeasureArray[measureIndex] = DigHsbReadADCBits(slot,chan) ^ digHsbBitMask;
							if (measureIndex>=100)
								digHsbMeasureSum += digHsbMeasureArray[measureIndex];
							WaitWithSlotWrite(1, slot);
					}
					digHsbMeasureAvg[2] = digHsbMeasureSum / (MEASURE_ARRAY_SIZE - 100);
					unsigned int digHsbMeasureAvgHex = ( (unsigned int) digHsbMeasureAvg[2]) ^ digHsbBitMask;		  
					if (digHsbFpgaRev < 23)
    						fullScaleMeasure[2] = calibration->CalculateMeasuredVal(chan, connectIndex, rangeIndex, filterIndex, digHsbMeasureAvgHex);	    			
                    			else
    						fullScaleMeasure[2] = CalculateMeasuredVal(slot, chan, connectIndex, rangeIndex, filterIndex, digHsbMeasureAvgHex);
					//fullScaleMeasure[2] = calibration->CalculateMeasuredVal(chan, connectIndex, rangeIndex, filterIndex, digHsbMeasureAvgHex);
					double zeroMeasureError = hpMeasured[2] - fullScaleMeasure[2];

					double errorLimit = (floatRange * DIGHSB_PERCENT_OF_RANGE_LIMIT / 100.0) + (DIGHSB_RANGE_INVARIANT_OFFSET_MILIVOLTS / 1000.0);
					passFlag &= tester->DLog(DIGHSBCAL_AUTONUM, "Measure 0V", zeroMeasureError, -errorLimit, errorLimit, U_mV, comment, slot, chan); // Datalog update for OSI, SPR 117198, Chuck Brooks, 11/07/07
					
					//trap error of >2mV to look at data
					/*if (zeroMeasureError>0.002)
					{
						double zeroMeasure[30];
						unsigned int zeroMeasureHex;
						for (int measureInt = 0 ; measureInt < 30; measureInt++) 
						{
							zeroMeasureHex = DigHsbReadADCBits(slot,chan);
							zeroMeasure[measureInt] = calibration->CalculateMeasuredVal(chan, connectIndex, rangeIndex, filterIndex, zeroMeasureHex);
							WaitWithSlotWrite(10, slot);
  						}
						WaitWithSlotWrite(1, slot);
					}*/

          WaitWithSlotWrite(1, slot);
        }//filterIndex
        WaitWithSlotWrite(1, slot);
      }//rangeIndex
      WaitWithSlotWrite(1, slot);
  	  g_pmu->gate_off(slot, g_pmuChan1);
      g_pmu->disconnect_channel(slot, g_pmuChan1);
  	  g_pmu->gate_off(slot, g_pmuChan2);
      g_pmu->disconnect_channel(slot, g_pmuChan2);
    }//connectIndex	

    //disconnect calibrated digitizer channel
    //dighsb->Connect(slot,chan, DIGHSB_CONN_NONE, range, filter);
    dighsb->Disconnect(slot,chan);

  }//chanIndex

	g_passFlag &= passFlag;

  //clean up
	return passFlag ? CCV_PASSED : CCV_FAILED;

}//CalibrateMeasurePath

BOOL CheckPmuConnection(int slot)
{
//check that pmu:
//	(1) exists // Moved to initialize() as part of OSI work, Datalog update for OSI, SPR 117198, Chuck Brooks, 11/07/07
//	(2) is calibrated // Moved to initialize() as part of OSI work, Datalog update for OSI, SPR 117198, Chuck Brooks, 11/07/07
//	(3) can be measured by the DVM through the analog->cal bus connection on the dig
	tester->DLogTestTitle("DIGHSB Calibrate PMU Connection"); // Datalog update for OSI, SPR 117198, Chuck Brooks, 11/07/07
	BOOL passFlag = TRUE;

	//connect cal bus to DVM on SBA/Thctl board
	g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 0.0001);
	WaitWithSlotWrite(10000, slot);
	g_dcv_meter->ConnectDVMVoltage(slot, false); // using opto Connect of force Hi and Low

  //On the Phx system, the Thctl pmu has a current clamp that is fixed to 25mA.
  //Having the current clamp to 25mA and the voltage to source 1v will work on both x_series and Phx system.
	double pmuCurrentClampVal = 0.025; //25mA 
	double pmuSetVoltage = 1.0;
	double meterMeasuredValue;

	//On xseries DX the loadBoard is present, then we should make sure that the OVI is in local GS.
	SYS_TYPE thisSystem = GetSysType();
	if (thisSystem == SYS_DX){ 
		g_pmu->close_local_ground_sense(slot); 
	}

	// Must set g_pmu->force condition before connectAna()
	g_pmu->force(slot, g_pmuChan1, pmuSetVoltage, pmuSetVoltage, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
	//check to see that PMU connection is made through digitizer board (ch1 for SE+, DIFF)
    connectAna( slot, true);	
    	
	//setup digitizer board
	DigHsbSetOffsetReference(slot, 1 , DIGHSB_OFFSET_GND, 0.0);
	dighsb->Connect(slot, 1, DIGHSB_CONN_CALBUS_SE_P, DIGHSB_RANGE_5V, DIGHSB_FILTER_BYPASS);	
	// +FV/MV
	g_pmu->gate_on(slot, g_pmuChan1);
	WaitWithSlotWrite(5000, slot);
	g_dcv_meter->make_meter_measurement(meterMeasuredValue);
	passFlag &= tester->DLog(DIGHSBCAL_AUTONUM, "PMU FV, Meter MV+, Ch1, SE+", meterMeasuredValue, pmuSetVoltage-0.4, pmuSetVoltage+0.4, U_V, "", slot, 0); // Datalog update for OSI, SPR 117198, Chuck Brooks, 11/07/07
	// -FV/MV
	g_pmu->force(slot, g_pmuChan1, -pmuSetVoltage, -pmuSetVoltage, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
	g_pmu->gate_on(slot, g_pmuChan1); // In Phx driver the gate_on must be called every time the force is changed.
	WaitWithSlotWrite(5000, slot);
	g_dcv_meter->make_meter_measurement(meterMeasuredValue);
	passFlag &= tester->DLog(DIGHSBCAL_AUTONUM, "PMU FV, Meter MV-, Ch1, SE+", meterMeasuredValue, -pmuSetVoltage-0.4, -pmuSetVoltage+0.4, U_V, "", slot, 0); // Datalog update for OSI, SPR 117198, Chuck Brooks, 11/07/07
	//clean up	
	g_pmu->gate_off(slot, g_pmuChan1);
    g_pmu->disconnect_channel(slot, g_pmuChan1);
	dighsb->Disconnect(slot, 1);
 
	//check to see that PMU connection is made through digitizer board (ch1 for SE-)
	//connect PMU to analog bus
	connectAna( slot, false);

	//setup digitizer board
	DigHsbSetOffsetReference(slot, 1 , DIGHSB_OFFSET_GND, 0.0);
	dighsb->Connect(slot, 1, DIGHSB_CONN_CALBUS_SE_N, DIGHSB_RANGE_5V, DIGHSB_FILTER_BYPASS);
	// +FV/MV
	g_pmu->force(slot, g_pmuChan2, pmuSetVoltage, pmuSetVoltage, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
	g_pmu->gate_on(slot, g_pmuChan2);
	WaitWithSlotWrite(5000, slot);
	g_dcv_meter->make_meter_measurement(meterMeasuredValue);
	passFlag &= tester->DLog(DIGHSBCAL_AUTONUM, "PMU FV, Meter MV+, Ch1, SE-", meterMeasuredValue, pmuSetVoltage-0.4, pmuSetVoltage+0.4, U_V, "", slot, 0); // Datalog update for OSI, SPR 117198, Chuck Brooks, 11/07/07
	// -FV/MV
	g_pmu->force(slot, g_pmuChan2, -pmuSetVoltage, -pmuSetVoltage, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
	g_pmu->gate_on(slot, g_pmuChan2); // In Phx driver the gate_on must be called every time the force is changed.
	WaitWithSlotWrite(5000, slot);
	g_dcv_meter->make_meter_measurement(meterMeasuredValue);
	passFlag &= tester->DLog(DIGHSBCAL_AUTONUM, "PMU FV, Meter MV-, Ch1, SE-", meterMeasuredValue, -pmuSetVoltage-0.4, -pmuSetVoltage+0.4, U_V, "", slot, 0); // Datalog update for OSI, SPR 117198, Chuck Brooks, 11/07/07
	//clean up
	g_pmu->gate_off(slot, g_pmuChan2);
    g_pmu->disconnect_channel(slot, g_pmuChan2);
	dighsb->Disconnect(slot, 1);
	
	//check to see that PMU connection is made through digitizer board (ch2 for SE+, DIFF)
	//connect PMU to analog bus       
	//setup digitizer board
	DigHsbSetOffsetReference(slot, 2, DIGHSB_OFFSET_GND, 0.0);
	dighsb->Connect(slot, 2, DIGHSB_CONN_CALBUS_SE_P, DIGHSB_RANGE_5V, DIGHSB_FILTER_BYPASS);	
	// +FV/MV
	g_pmu->force(slot, g_pmuChan1, pmuSetVoltage, pmuSetVoltage, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
	connectAna( slot, true);
	g_pmu->gate_on(slot, g_pmuChan1);
	WaitWithSlotWrite(5000, slot);
	g_dcv_meter->make_meter_measurement(meterMeasuredValue);
	passFlag &= tester->DLog(DIGHSBCAL_AUTONUM, "PMU FV, Meter MV+, Ch2, SE+", meterMeasuredValue, pmuSetVoltage-0.4, pmuSetVoltage+0.4, U_V, "", slot, 0); // Datalog update for OSI, SPR 117198, Chuck Brooks, 11/07/07
	// -FV/MV
	g_pmu->force(slot, g_pmuChan1, -pmuSetVoltage, pmuSetVoltage, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
	g_pmu->gate_on(slot, g_pmuChan1); // In Phx driver the gate_on must be called every time the force is changed.
	WaitWithSlotWrite(5000, slot);
	g_dcv_meter->make_meter_measurement(meterMeasuredValue);
	passFlag &= tester->DLog(DIGHSBCAL_AUTONUM, "PMU FV, Meter MV-, Ch2, SE+", meterMeasuredValue, -pmuSetVoltage-0.4, -pmuSetVoltage+0.4, U_V, "", slot, 0); // Datalog update for OSI, SPR 117198, Chuck Brooks, 11/07/07
	//clean up	
	g_pmu->gate_off(slot, g_pmuChan1);
    g_pmu->disconnect_channel(slot, g_pmuChan1);
	dighsb->Disconnect(slot, 2);
 
	//check to see that PMU connection is made through digitizer board (ch2 for SE-)
	//connect PMU to analog bus
	//setup digitizer board
	DigHsbSetOffsetReference(slot, 2, DIGHSB_OFFSET_GND, 0.0);
	dighsb->Connect(slot, 2, DIGHSB_CONN_CALBUS_SE_N, DIGHSB_RANGE_5V, DIGHSB_FILTER_BYPASS);
	// +FV/MV
	g_pmu->force(slot, g_pmuChan2, pmuSetVoltage, pmuSetVoltage, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
	connectAna( slot, false);
	g_pmu->gate_on(slot, g_pmuChan2);
	WaitWithSlotWrite(5000, slot);
	g_dcv_meter->make_meter_measurement(meterMeasuredValue);
	passFlag &= tester->DLog(DIGHSBCAL_AUTONUM, "PMU FV, Meter MV+, Ch2, SE-", meterMeasuredValue, pmuSetVoltage-0.4, pmuSetVoltage+0.4, U_V, "", slot, 0); // Datalog update for OSI, SPR 117198, Chuck Brooks, 11/07/07
	// -FV/MV
	g_pmu->force(slot, g_pmuChan2, -pmuSetVoltage, pmuSetVoltage, pmuCurrentClampVal, pmuCurrentClampVal, DcvPmu::ForceVoltage);
	g_pmu->gate_on(slot, g_pmuChan2); // In Phx driver the gate_on must be called every time the force is changed.
	WaitWithSlotWrite(5000, slot);
	g_dcv_meter->make_meter_measurement(meterMeasuredValue);
	passFlag &= tester->DLog(DIGHSBCAL_AUTONUM, "PMU FV, Meter MV-, Ch2, SE-", meterMeasuredValue, -pmuSetVoltage-0.4, -pmuSetVoltage+0.4, U_V, "", slot, 0); // Datalog update for OSI, SPR 117198, Chuck Brooks, 11/07/07
	//clean up
	g_pmu->gate_off(slot, g_pmuChan2);
	g_pmu->disconnect_channel(slot, g_pmuChan2);
	dighsb->Disconnect(slot, 2);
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
