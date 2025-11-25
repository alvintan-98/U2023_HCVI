//---------------------------------------------------------------------------------------------------------------------
// Set tabs stops to 2 when editing this file.
// DigHrCal.cpp
//---------------------------------------------------------------------------------------------------------------------
//
// 2011-06-28 armkhach  SPR135941 - DVM range configured before connecting.
// 2008-08-15 ptk   SPR121989      - convert for offshore
// 2003-12-15 slm   SPR 80492	   - changed to use SBA & OVI in other cages, CXe
// 2003-09-18 jvf   SPR 70935      - changed channels per slot definition
// 2003-02-19 jvf   SPR LTXun25249 - added notch filter offset calibration
// 2003-02-19 jvf   SPR LTXun25723 - fixed generic code
//---------------------------------------------------------------------------------------------------------------------



//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------

#include "StdAfx.h"
#include "genericDlog.h"                // for GenericDlog::


//---------------------------------------------------------------------------------------------------------------------
// DEFINES
//---------------------------------------------------------------------------------------------------------------------
#define APPLICATION         "DigHr Calibration"

#define NUM_RANGES          5
#define NUM_FILTERS         6
#define NUM_CONNECTIONS     3

#define FULL_SCALE          6.0
#define NUM_VOLTAGES        3
#define NUM_MEASURES        (NUM_VOLTAGES*2)
#define VOLTAGE_STEP        (FULL_SCALE / 2.0 / NUM_VOLTAGES)
#define VOLTAGE_MIN         (FULL_SCALE / 2.0 + VOLTAGE_STEP / 2.0)

#define NUM_SAMPLES         2048


static UINT g_wave_delay     =  4;  // in milliseconds
static UINT g_settling_delay = 20;  // in milliseconds
static UINT g_relay_delay    =  2;  // in milliseconds

static UINT PMU_CHAN1 = VI_CHAN1;
static UINT PMU_CHAN2 = VI_CHAN2;

//---------------------------------------------------------------------------------------------------------------------
// GLOBALS
//---------------------------------------------------------------------------------------------------------------------
const DIGHR_RANGETYPE       RANGE_MAP[NUM_RANGES]		     = { DIGHR_RANGE_6V, 
            																			  				 DIGHR_RANGE_3V, 
						            														  			 DIGHR_RANGE_1_5V,
												            									  		 DIGHR_RANGE_0_75V, 
																		            				 		 DIGHR_RANGE_0_375V };

const DIGHR_FILTERTYPE      FILTER_MAP[NUM_FILTERS]		   = { DIGHR_FILTER_LP_BYPASS_BR_BYPASS,
														  									             DIGHR_FILTER_LP_ANTIALIAS_BR_BYPASS,
															  								             DIGHR_FILTER_LP_NOISE_BR_BYPASS,
                                                             DIGHR_FILTER_LP_BYPASS_BR_NOTCH,
														  									             DIGHR_FILTER_LP_ANTIALIAS_BR_NOTCH,
															  								             DIGHR_FILTER_LP_NOISE_BR_NOTCH };
const char*							    FILTER_STR[NUM_FILTERS]		   = { "None", 
																								             "Anti-Alias", 
																								             "Noise Reduction",
                                                             "Notch",
                                                             "Anti-Alias and Notch",
                                                             "Noise Reduction and Notch"};

const char*							    FILTER_ABBREV[NUM_FILTERS]	 = { "NoFilter", 
																								             "AA", 
																								             "NR",
                                                             "Notch",
                                                             "AA and Notch",
                                                             "NR and Notch"};

const DIGHR_CONNECTIONTYPE  CONNECT_MAP[NUM_CONNECTIONS] = { DIGHR_CAL_SINGLE_ENDED_POS,
				    																		             DIGHR_CAL_SINGLE_ENDED_NEG,
                                                             DIGHR_CAL_DIFFERENTIAL };

const char*							    CONNECT_STR[NUM_CONNECTIONS] = { "Single Ended Positive", 
																								             "Single Ended Negative",
                                                             "Differential" };

const char*							 CONNECT_ABBREV[NUM_CONNECTIONS] = { "SE+", 
																								             "SE-",
                                                             "Diff" };




//---------------------------------------------------------------------------------------------------------------------
// DVM CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// DVMConnect
//---------------------------------------------------------------------------------------------------------------------
void DVMConnect(UINT sbaSlot, DIGHR_CONNECTIONTYPE connection)
{
  switch (connection)
  {
    case DIGHR_CAL_SINGLE_ENDED_POS:
    case DIGHR_CAL_SINGLE_ENDED_NEG:  
        g_dcv_meter->ConnectDVMVoltage(sbaSlot);
				// SPR 121356:  try NOT connecting the CAL_BUS_LO line to ground on
				// the SBA, because it's also grounded on the PMU, I think.
				//sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE);//K14
				sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN);
				sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE);
        break; // K0A K3A K4A     K14A
    case DIGHR_CAL_DIFFERENTIAL:      
        g_dcv_meter->ConnectDVMVoltage(sbaSlot);
        sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE);//K8
        break; // K0A K3A K4A K8A  
    default:
      return;
  }
}


//---------------------------------------------------------------------------------------------------------------------
// DVMDisconnect
//---------------------------------------------------------------------------------------------------------------------
void DVMDisconnect(UINT sbaSlot)
{
    sba->DisconnectDVM();
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_GND,  SBA_RELAY_OPEN);
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN);
  WaitmSec(g_relay_delay);
}


//---------------------------------------------------------------------------------------------------------------------
// Set_Meter_Config
//---------------------------------------------------------------------------------------------------------------------
void Set_Meter_Config(double voltage)
{
  double scale;

  voltage *= (voltage < 0.0 ? -1.0 : 1.0);
  DcvMeter::Measure_Range scale_volt;
  
  if (voltage < 0.110)    // DVM 100mV range goes up to 120mV
  {
      scale = 0.1;
      scale_volt = DcvMeter::DCVM_100_MILLI_V;
  }
  else if(voltage < 1.1)  // DVM 1V range goes up to 1.2V
  {
      scale = 1.0;
      scale_volt = DcvMeter::DCVM_1_V;
  }
  else if(voltage < 11.0) // DVM 10V range goes up to 12V
  {
      scale = 10.0;
      scale_volt = DcvMeter::DCVM_10_V;
  }
  else
  {
      scale = 100.0;
      scale_volt = DcvMeter::DCVM_100_V;
  }

  g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, scale_volt, DcvMeter::DCVM_FAST_RATE, 0.00001*scale);

}; // end Set_Meter_Config()


//---------------------------------------------------------------------------------------------------------------------
// PMU CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// PMUConnect
//---------------------------------------------------------------------------------------------------------------------
void PMUConnect(DIGHR_CONNECTIONTYPE connection, UINT slot)
{
  switch (connection)
  {
    case DIGHR_CAL_SINGLE_ENDED_POS:
    case DIGHR_CAL_SINGLE_ENDED_NEG:
      // This closes Force HI Calibration relay of CH1(bit0) 
	  // connect CalBus FORCE LO to GND (bit8).
      g_pmu->close_relay_cal_bus(slot,PMU_CHAN1); 
      g_pmu->close_local_ground_sense(slot); // TODO: no API finction to implement this yet
      break;
    case DIGHR_CAL_DIFFERENTIAL:
      //  closes ABUS1 Force relay (Channel1). (bit0)
      g_pmu->close_relay_analog_bus_hi(slot,PMU_CHAN1, 1); 
	  //Connects CalBus relay CH2(bit1) to ForceH cal connection
   	  g_pmu->close_relay_cal_bus(slot,PMU_CHAN2);
      break;
    default:
      return;
  }
}


//---------------------------------------------------------------------------------------------------------------------
// PMUDisconnect
//---------------------------------------------------------------------------------------------------------------------
void PMUDisconnect(UINT slot)
{
  g_pmu->open_relay_analog_bus_hi(slot,PMU_CHAN1, 1); 
  g_pmu->open_relay_cal_bus(slot,PMU_CHAN1); 
  g_pmu->open_relay_cal_bus(slot,PMU_CHAN2); 
  g_pmu->open_local_ground_sense(slot); 
}


//---------------------------------------------------------------------------------------------------------------------
// PMUForce
// 20120112 - Copied from DigHrVrf.cpp to make sure they are identical.
//---------------------------------------------------------------------------------------------------------------------
void PMUForce(DIGHR_CONNECTIONTYPE connection, double voltage, double vrange, UINT slot)
{
	vrange = fabs(vrange);
	switch (connection)
	{
		case DIGHR_CAL_SINGLE_ENDED_POS:
		case DIGHR_CAL_SINGLE_ENDED_NEG:
			g_pmu->force(slot, PMU_CHAN1, voltage, vrange, 0.049, 0.050, DcvPmu::ForceVoltage);
			g_pmu->gate_on(slot, PMU_CHAN1);
			break;
		case DIGHR_CAL_DIFFERENTIAL:
			g_pmu->force(slot, PMU_CHAN1, -voltage / 2.0, vrange, 0.049, 0.050, DcvPmu::ForceVoltage);
			g_pmu->force(slot, PMU_CHAN2, voltage / 2.0, vrange, 0.049, 0.050, DcvPmu::ForceVoltage);
			g_pmu->gate_on(slot, PMU_CHAN1);
			g_pmu->gate_on(slot, PMU_CHAN2);
			break;
		default:
			break;
	}
}



//---------------------------------------------------------------------------------------------------------------------
// DIGHR CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// DIGHRMeasure
//---------------------------------------------------------------------------------------------------------------------
double DIGHRMeasure(UINT slot, UINT pin)
{
  // local variables
  float dig_wave[NUM_SAMPLES];
  double measure;
  short i;

  // measure with digitizer
  dighr->Start (slot, pin, NUM_SAMPLES, DSPHR_TRIGGER_CPU);
  dighr->WaitmSec(g_wave_delay);
	dighr->ReadWaveform(slot, pin, NUM_SAMPLES, dig_wave, 3.0); // 3.0 sec timeout
  dighr->Stop (slot, pin);

  // calculate average value
  measure = 0.0;
	for (i = 0 ; i < NUM_SAMPLES ; i++)
		measure += dig_wave[i];
	measure /= NUM_SAMPLES;

  return measure;
}

static int CALC_TESTID(int base, int range, int filter, int conn, int measNum, int measCount)
{
	int retval = base + 100000*range + 10000*filter + 1000*conn + 100*measNum + measCount;
	return retval;
}

//---------------------------------------------------------------------------------------------------------------------
// DigHrCal
//---------------------------------------------------------------------------------------------------------------------
CCV_STATE DigHrCal (UINT slot)
{
  // local variables
  StiDigHRBoard   *dighrBoard;
	bool            passFlag = true;
  double          range_factor;
  double          connection_factor;
  double          source[NUM_MEASURES];
  double          dvm_measure[NUM_MEASURES];
  double          dig_measure[NUM_MEASURES];
  double          measure_offset;
  double          measure_gain;
  double          offset_gain;
  short           pin;
  short           range;
  short           filter;
  short           conn;
  short           i;
  char            str[80];
  bool            initPassed = true;
  UINT			  sbaSlot;

  tester->DLogTestTitle("DigHr Cal Init");
	StiFlashHeader  digHeader;
	dighr->ReadEEPromHeader(slot, digHeader);
	LbLogHeader(slot, "DigHr", digHeader);

  sbaSlot = SbaSlotForCageSlot(slot);
	sba->BoardInit(sbaSlot);

    // initialize pmu
    const DcvPmu::PmuInfo *pmu_info;
    if (g_pmu != NULL)
    {
        if (g_pmu->init(slot) == false)
        {
            initPassed = false;
            tester->DLogTestMessage(0,"DigHr Calibration: Failure to Initalize PMU");
            return CCV_ABORTED;
        }
        pmu_info = g_pmu->get_pmu_info();
				PMU_CHAN1 = pmu_info->first_channel_num;
				PMU_CHAN2 = PMU_CHAN1 + 1;
    }
    else
    {
        initPassed = false;
        tester->DLogTestMessage(0,"DigHr Calibration: PMU not Detected");
        return CCV_ABORTED;
    }

  g_pmu->close_local_ground_sense(slot);

  // check for PMU calibration
	if ((!g_pmu->is_pmu_calibrated(slot))&&(!tester->IsEmulating()))
	{
        initPassed = false;
        tester->DLogTestMessage(1,"DigHr Calibration: Invalid Calibration: DCV PMU");
	}

  // initialize dighr
  dighrBoard = (StiDigHRBoard *)dighr->GetBoard(slot);
	if (!dighrBoard || dighr->BoardInit (slot, true) != STISTATUS_OK)
	{
        initPassed = false;
        tester->DLogTestMessage(1,"DigHr Calibration: Driver, Hardware Initialization Failure");
	}

  // initialize meter
  if (g_dcv_meter->meter_reset() == true)
  {
      if (! g_dcv_meter->rear_terminals_connected())
      {
          initPassed = false;
          tester->DLogTestMessage(1,"DVM Front Terminals Connected, should be Rear Terminals");
      }
  }
  else
  {
      initPassed = false;
      tester->DLogTestMessage(1,"DVM Initialization Failed");
  }

  // DLog initialize status, return if init failed.  Move all returns from above to one return right here
	if (!initPassed) {
		tester->DLog(0, "Initialization Failed", initPassed, true, true, U_INT, NULL, slot, 0);
    return CCV_ABORTED;
	}

// If Init did not fail send pass message to avoid 'u' status in the summary, SPR 162565
// bool DLogPassMessage(int slot, int channel, int testId, const char* msg1, const char* msg2);
    DCV::GenericDlog::DLogPassMessage(slot, 0, 0, "Cal Initialize", "");

	tester->DLogTestTitle("DigHr Cal");

  // set digitizer initial calibration state
	dighrBoard->SetCalibrated(CCV_NOT_RUN);
	StiDigHRCalibration *cal = dighrBoard->GetCalibration();


  // ***** CALIBRATE DIGHR *****

  // for every channel
	for (pin = 1 ; pin <= DIGHR_CHANS_PER_SLOT ; pin++)
	{
    // set sample rate
    dighr->SetClock(slot, pin == 1 ? DSPHR_DDS_A : DSPHR_DDS_B, 500000.0);
    dighr->SelectClock(slot, pin, pin == 1 ? DSPHR_CLOCK_A : DSPHR_CLOCK_B);

    // calculate Offset DAC gain cal factor using grounded inputs
    offset_gain = 0.0;
		int testID = 0;
	  for (i = 0 ; i < NUM_MEASURES ; i++)
	  {
      // calculate voltage
      source[i] = (VOLTAGE_MIN + VOLTAGE_STEP * (i / 2)) * (i % 2 ? -1.0 : 1.0);

      // set offset
      dighr->SetOffset(slot, pin, (float)(source[i]));
			dighr->WaitmSec(g_settling_delay);

      // measure with DIGHR (input grounded)
      dig_measure[i] = DIGHRMeasure(slot, pin);

      // calculate gain
			if (i % 2) {
			  offset_gain += ((dig_measure[i-1] - dig_measure[i]) / (source[i-1] - source[i]));
			}

      // log measure
      snprintf(str, sizeof(str), "Offset DAC at % gV", source[i]);
			testID = CALC_TESTID(0, 0, 0, 0, i, 0);
      passFlag &= tester->DLog(testID, "DIGHR ", dig_measure[i], source[i]-0.5, source[i]+0.5, U_V, str, slot, pin);
    }

    // calculate offset DAC gain
    offset_gain /= NUM_VOLTAGES;

    // set offset back to 0V
    dighr->SetOffset(slot, pin, 0.0);

    // for every range
    for (range = 0 ; range < NUM_RANGES ; range++)
	  {
      // calculate range factor
      range_factor = 1.0 / (1 << range);

      // set and log range
			dighr->SetRange (slot, pin, (float)(range_factor * 6.0));
      tester->DLogTestMessage(0, " Range: %gV", range_factor * 6.0);

			// for every filter
			for (filter = 0 ; filter < NUM_FILTERS ; filter++)
      {
        // set and log filter
				dighr->SetFilter (slot, pin, FILTER_MAP[filter]);
        tester->DLogTestMessage(0, "  Filter: %s", FILTER_STR[filter]);
				dighr->WaitmSec(g_settling_delay);

        // calculate Measure ADC offset cal factor using grounded input
        measure_offset = DIGHRMeasure(slot, pin);

        // log measure
        snprintf (str, sizeof(str), "Meas  0.0V");
				testID = CALC_TESTID(1000000, range, filter, 0, 0, 0);
        passFlag &= tester->DLog(testID, "DIGHR ", measure_offset, -0.5, 0.5, U_V, str, slot, pin);

				// for every connection
				for (conn = 0 ; conn < NUM_CONNECTIONS ; conn++)
				{

					if (FILTER_MAP[filter] >= DIGHR_FILTER_LP_BYPASS_BR_NOTCH)
					{
						// Cannot DC cal with notch filter, DC response is screwy.
						// Use the non-Notch cal factors.
						// These values are not datalogged, to avoid confusion.
						measure_gain = cal->GetMeasureGain(pin, range, filter-3, conn);
						measure_offset = cal->GetMeasureOffset(pin, range, filter-3, conn);
						dighr->SetMeasureOffset(slot, pin, range, filter, conn, measure_offset);
						dighr->SetMeasureGain(slot, pin, range, filter, conn, measure_gain);
						continue; // to next connection
					}

					// Set cal factors to nominal before making measurements.
					dighr->SetMeasureOffset(slot, pin, range, filter, conn, 0.0);
					dighr->SetMeasureGain(slot, pin, range, filter, conn, 1.0);

          // calculate connection factor
          connection_factor = (conn == 1 ? -1.0 : 1.0);

          // log connection
          tester->DLogTestMessage(0, "   Connection: %s", CONNECT_STR[conn]);

          // make connections
          PMUConnect(CONNECT_MAP[conn], slot);
          Set_Meter_Config((VOLTAGE_MIN + 2 * VOLTAGE_STEP) * range_factor);
          DVMConnect(sbaSlot, CONNECT_MAP[conn]);
          dighr->Connect (slot, pin, CONNECT_MAP[conn]);
					dighr->WaitmSec(10);       // DVM range change delay (overlaps 4mS relay delay)

          // Measure dighr offset voltage for each connection type.  SPR 121356
          PMUForce(CONNECT_MAP[conn], 0.0, 1.0, slot);
					dighr->WaitmSec(g_settling_delay);

          // measure with DVM, then with dighr
          g_dcv_meter->make_meter_measurement(dvm_measure[0]);
          dig_measure[0] = DIGHRMeasure(slot, pin);

          // calculate Measure ADC offset cal factor using zero'ed input
          measure_offset = connection_factor * ((connection_factor * dig_measure[0]) - dvm_measure[0]);

          // log measure
					snprintf(str, sizeof(str), "Meas  0.0V");
					testID = CALC_TESTID(1000000, range, filter, conn, 0, 10);
          passFlag &= tester->DLog(testID, "DIGHR ", measure_offset, -0.5, 0.5, U_V, str, slot, pin);

          // measure with DVM and DIGHR using PMU as source
					for (i = 0 ; i < NUM_MEASURES ; i++)
					{
            // calculate source voltage
            source[i] = (VOLTAGE_MIN + VOLTAGE_STEP * (i / 2)) * range_factor * (i % 2 ? -1.0 : 1.0);

            // source with PMU
            PMUForce(CONNECT_MAP[conn], source[i], source[i], slot);
						dighr->WaitmSec(g_settling_delay);

            // measure with DVM
            g_dcv_meter->make_meter_measurement(dvm_measure[i]);

            // measure with DIGHR
            dig_measure[i] = DIGHRMeasure(slot, pin) * connection_factor ;

            // log DVM measure and DIGHR measure
						// Intentionally do NOT use the old testID's (old limits will corrupt new Cpk's)
						snprintf (str, sizeof(str), "%gV range, %s, %s, % gV",
							range_factor * 6.0, FILTER_ABBREV[filter], CONNECT_ABBREV[conn], source[i]);

						testID = CALC_TESTID(1000000, range, filter, conn, i+1, 10);
						passFlag &= tester->DLog(testID, "DVM   ", dvm_measure[i], 
							source[i]-0.5, source[i]+0.5, U_V, str, slot, pin);

						testID = CALC_TESTID(1000000, range, filter, conn, i+1, 20);
						passFlag &= tester->DLog(testID, "DIGHR ", dig_measure[i],
							source[i]-0.5, source[i]+0.5, U_V, str, slot, pin);
          } // end for i < NUM_MEASURES

					// Discard the computed offset, use the offset measured at 0.
					ComputeLinearRegression(dvm_measure, dig_measure, NUM_MEASURES, &measure_gain, NULL);

					// disconnect
					DVMDisconnect(sbaSlot);
					PMUDisconnect(slot);
					dighr->Disconnect(slot, pin);
  
          // calculate, log and store Offset DAC gain cal factor
          if ((range == 0) && (filter == 0) && (conn == 0))
          {
            offset_gain /= measure_gain;
						testID = CALC_TESTID(1000000, range, filter, conn, 0, 50);
            passFlag &= tester->DLog(testID, "Offset DAC Gain", offset_gain, 0.85, 1.15, U_NULL, NULL, slot, pin);
            dighr->SetOffsetGain(slot, pin, offset_gain);
          }

					snprintf (str, sizeof(str), " %gV range, %s, %s",
						range_factor * 6.0, FILTER_ABBREV[filter], CONNECT_ABBREV[conn]);

          // log and store Measure ADC offset cal factor
					testID = CALC_TESTID(1000000, range, filter, conn, 0, 60);
					passFlag &= tester->DLog(testID, "Measure ADC Offset", measure_offset,
						-0.1, 0.1, U_V, str, slot, pin);

          // log and store Measure ADC gain cal factor
					testID = CALC_TESTID(1000000, range, filter, conn, 0, 70);
          passFlag &= tester->DLog(testID, "Measure ADC Gain", measure_gain,
						0.85, 1.15, U_NULL, str, slot, pin);
	
					dighr->SetMeasureOffset(slot, pin, range, filter, conn, measure_offset);
					dighr->SetMeasureGain(slot, pin, range, filter, conn, measure_gain);

        }   // for conn
      }   // for filter
	  }   // for range
	}   // for pin

	g_dcv_meter->DisconnectDVM(slot);
	WaitmSec(g_relay_delay);

    return (passFlag) ? CCV_PASSED : CCV_FAILED;
}
