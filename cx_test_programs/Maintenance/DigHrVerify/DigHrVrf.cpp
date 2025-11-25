//---------------------------------------------------------------------------------------------------------------------
// DigHrVrf.cpp
//---------------------------------------------------------------------------------------------------------------------
//
// 2011-06-26 armkhach SPR 135941  DVM range configured before connecting.
// 2008 6 16  wabbott  Revisit numbering, log al averaged measurements
// 2008 1 31  wabbott  Incorporate Jim's suggested limits in place of fixed 20mV previous value.
// 2007-11-29 wabbott SPR 116960 Make predictable test numbers.
// 2003-09-18 jvf   SPR 70935      - changed channels per slot definition
// 2003-02-19 jvf   SPR LTXun25249 - add notch filter offset calibration
// 2003-02-19 jvf   SPR LTXun25723 - fix generic code
//---------------------------------------------------------------------------------------------------------------------



//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------

#include "StdAfx.h"


//---------------------------------------------------------------------------------------------------------------------
// DEFINES
//---------------------------------------------------------------------------------------------------------------------

#define NUM_RANGES          5
#define NUM_FILTERS         6
#define NUM_CONNECTIONS     3

#define FULL_SCALE          6.0
#define NUM_VOLTAGES        3
#define NUM_MEASURES        (NUM_VOLTAGES * 2)
#define VOLTAGE_STEP        (FULL_SCALE / 2.0 / NUM_VOLTAGES)
#define VOLTAGE_MIN         (FULL_SCALE / 2.0 + VOLTAGE_STEP / 2.0)

// 1024 samples was seen to yield better results than 128 samples on MX4 (with
// 3 dighr boards).  
const unsigned int NUM_SAMPLES = 1024;
const double SAMPLE_RATE       = 500000.0;   /* Hertz */

#define PMU_AND_METER_SPEC  (500.0e-3)

//---------------------------------------------------------------------------------------------------------------------
// GLOBALS
//---------------------------------------------------------------------------------------------------------------------
static UINT PMU_CHAN1 ;
static UINT PMU_CHAN2 ;

static double MAX_ERROR  = 0.02;


const DIGHR_RANGETYPE       RANGE_MAP[NUM_RANGES] = { DIGHR_RANGE_6V, 
				  			DIGHR_RANGE_3V, 
							DIGHR_RANGE_1_5V, 
							DIGHR_RANGE_0_75V, 
							DIGHR_RANGE_0_375V };


const DIGHR_FILTERTYPE      FILTER_MAP[NUM_FILTERS] = { DIGHR_FILTER_LP_BYPASS_BR_BYPASS, 
							DIGHR_FILTER_LP_ANTIALIAS_BR_BYPASS, 
							DIGHR_FILTER_LP_NOISE_BR_BYPASS, 
							DIGHR_FILTER_LP_BYPASS_BR_NOTCH, 
							DIGHR_FILTER_LP_ANTIALIAS_BR_NOTCH, 
							DIGHR_FILTER_LP_NOISE_BR_NOTCH };


const char*		    FILTER_STR[NUM_FILTERS] = { "No Fltr", 
							"Anti-Alias", 
							"Noise Reduc.", 
							"Notch", 
							"Notch & Anti-Alias", 
							"Notch & Noise Reduc."};


const DIGHR_CONNECTIONTYPE  CONNECT_MAP[NUM_CONNECTIONS] = { DIGHR_CAL_SINGLE_ENDED_POS, 
								DIGHR_CAL_SINGLE_ENDED_NEG, 
								DIGHR_CAL_DIFFERENTIAL }; 

const char*		    CONNECT_STR[NUM_CONNECTIONS] = { "SE Pos", 
								"SE Neg", // changed 12/3/07
								"Diff" };



static  UINT g_delay_msec     =  4; // mSec
static  UINT g_relay_delay    =  2; // mSec
static  UINT g_settling_delay = 10; // mSec

double toleranceArray[ NUM_CONNECTIONS ][ NUM_RANGES ][ NUM_FILTERS ] = 
{	// From Dick McCarthy Email, dated 2008-08-20 (AMS limits)
	// Notch filter limits are not from Dick, they're based on a what-if
	// analysis for Cpk >= 3.0.
	/*   +/-V Rng;  None,  Anti-Alias,  Noise Reduction, Notch, AA & Notch, NR & Notch */
	{	// single ended positive
	/* 6v     */ {5.039e-3, 5.039e-3, 5.039e-3,  4.71e-3, 4.71e-3, 4.71e-3},
	/* 3v     */ {2.509e-3, 2.509e-3, 2.509e-3,  4.57e-3, 4.57e-3, 4.57e-3},
	/* 1.5v   */ {1.375e-3, 1.375e-3, 1.375e-3,  4.57e-3, 4.57e-3, 4.57e-3},
	/* 0.75v  */ {1.188e-3, 1.188e-3, 1.188e-3,  4.62e-3, 4.62e-3, 4.62e-3},
	/* 0.375v */ {1.094e-3, 1.094e-3, 1.094e-3,  4.60e-3, 4.60e-3, 4.60e-3},
	},
	{	// single ended netavie
	/* 6v     */ {5.039e-3, 5.039e-3, 5.039e-3,  4.71e-3, 4.71e-3, 4.71e-3},
	/* 3v     */ {2.509e-3, 2.509e-3, 2.509e-3,  4.57e-3, 4.57e-3, 4.57e-3},
	/* 1.5v   */ {1.375e-3, 1.375e-3, 1.375e-3,  4.57e-3, 4.57e-3, 4.57e-3},
	/* 0.75v  */ {1.188e-3, 1.188e-3, 1.188e-3,  4.62e-3, 4.62e-3, 4.62e-3},
	/* 0.375v */ {1.094e-3, 1.094e-3, 1.094e-3,  4.60e-3, 4.60e-3, 4.60e-3},
	},
	{	// differential
	/* 6v     */ {5.481e-3, 5.481e-3, 5.481e-3,  4.71e-3, 4.71e-3, 4.71e-3},
	/* 3v     */ {2.712e-3, 2.712e-3, 2.712e-3,  4.57e-3, 4.57e-3, 4.57e-3},
	/* 1.5v   */ {1.375e-3, 1.375e-3, 1.375e-3,  4.57e-3, 4.57e-3, 4.57e-3},
	/* 0.75v  */ {1.188e-3, 1.188e-3, 1.188e-3,  4.62e-3, 4.62e-3, 4.62e-3},
	/* 0.375v */ {1.094e-3, 1.094e-3, 1.094e-3,  4.60e-3, 4.60e-3, 4.60e-3},
	},
}; // end of the toleranceArray.

//---------------------------------------------------------------------------------------------------------------------

double setErrorTerm( int connection, int range, int filter )
{
   char msgTxt[ 256 ] = ""; // far larger than it needs to be.
   if ( ( range >= NUM_RANGES ) || ( range < 0 ) || ( filter >= NUM_FILTERS ) || ( filter < 0 ) )
   {
      snprintf( msgTxt, sizeof(msgTxt), "Unrecognized range %d or filter %d in setErrorTerm", range, filter );
      TraceMessage (msgTxt, MESSAGE_TYPE_ERROR, "DigVerify");
      return( 0.0 );
   }

   return( toleranceArray[ connection ][ range ][ filter  ] ); 

} // end function setErrorTerm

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
		// SPR 121356:  Don't connect the CAL_BUS_LO line to ground on the
		// SBA, because it's also grounded on the OVI, I think.
        //sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE);
				sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN);
				sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE);
        break; // K0A K3A K4A     K14A
    case DIGHR_CAL_DIFFERENTIAL:      
        g_dcv_meter->ConnectDVMVoltage(sbaSlot);
        sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE);
        break; // K0A K3A K4A K8A  
    default:
      break;
  }
  tester->WaitmSec(g_relay_delay);
}


//---------------------------------------------------------------------------------------------------------------------
// DVMDisconnect
//---------------------------------------------------------------------------------------------------------------------
void DVMDisconnect(UINT sbaSlot)
{
    sba->DisconnectDVM();
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_GND,  SBA_RELAY_OPEN);
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN);
  tester->WaitmSec(g_relay_delay);
}


//---------------------------------------------------------------------------------------------------------------------
// Set_Meter_Config
//---------------------------------------------------------------------------------------------------------------------
void Set_Meter_Config(double voltage)
{
  double scale;

  voltage *= (voltage < 0.0 ? -1.0 : 1.0);
  DcvMeter::Measure_Range scale_volt;
  
  if (voltage < 0.110)
  {
      scale = 0.1;
      scale_volt = DcvMeter::DCVM_100_MILLI_V;
  }
  else if(voltage < 1.10)
  {
      scale = 1.0;
      scale_volt = DcvMeter::DCVM_1_V;
  }
  else if(voltage < 11.0)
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
    // 0x004A = PMU Calibration Relay Reg (bit low closes a relay)
    // 0x004C = PMU Analog bus Relay Reg (bit low closes a relay)
    case DIGHR_CAL_SINGLE_ENDED_POS:
    case DIGHR_CAL_SINGLE_ENDED_NEG:
      // connect PMU chan 1 to the PMU Cal Force Hi bus.
      // connect backplane cal bus Low to PMU ground.
 	  g_pmu->close_relay_cal_bus(slot,PMU_CHAN1); 
	  g_pmu->close_local_ground_sense(slot);     break;
    case DIGHR_CAL_DIFFERENTIAL:
      // connect PMU chan 1 force to bkpln Analog bus 1
 	  g_pmu->close_relay_analog_bus_hi(slot, PMU_CHAN1, 1); 
      // connect PMU chan 2 to the PMU Cal Force Hi bus.
   	  g_pmu->close_relay_cal_bus(slot, PMU_CHAN2); 
   break;
    default:
      break;
  }
  tester->WaitmSec(g_relay_delay);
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
  tester->WaitmSec(g_relay_delay);
}


//---------------------------------------------------------------------------------------------------------------------
// PMUForce
//---------------------------------------------------------------------------------------------------------------------
void PMUForce(DIGHR_CONNECTIONTYPE connection, double voltage, double vrange, UINT slot)
{
	vrange = fabs(vrange);
  switch (connection)
  {
    case DIGHR_CAL_SINGLE_ENDED_POS:
    case DIGHR_CAL_SINGLE_ENDED_NEG:
		g_pmu->force(slot, PMU_CHAN1, voltage, vrange, 0.049, 0.050, DcvPmu::ForceVoltage);
//	g_pmu->set_measure_mode_current(slot, PMU_CHAN1, 0.05);
		g_pmu->gate_on(slot, PMU_CHAN1);
      break;
    case DIGHR_CAL_DIFFERENTIAL:
		g_pmu->force(slot, PMU_CHAN1, -voltage / 2.0, vrange, 0.049, 0.050, DcvPmu::ForceVoltage);
//	g_pmu->set_measure_mode_current(slot,PMU_CHAN1,0.05);
		g_pmu->force(slot, PMU_CHAN2, voltage / 2.0, vrange, 0.049, 0.050, DcvPmu::ForceVoltage);
//	g_pmu->set_measure_mode_current(slot,PMU_CHAN2,0.05);
		g_pmu->gate_on(slot, PMU_CHAN1);
		g_pmu->gate_on(slot, PMU_CHAN2);
      break;
    default:
      break;
  }
  tester->WaitmSec(g_settling_delay);
}



//---------------------------------------------------------------------------------------------------------------------
// DIGHR CALLS
//---------------------------------------------------------------------------------------------------------------------

static float dig_wave[NUM_SAMPLES];

//---------------------------------------------------------------------------------------------------------------------
// DIGHRMeasure
//---------------------------------------------------------------------------------------------------------------------
double DIGHRMeasure(UINT slot, UINT pin)
{
  // local variables
  double measure;
  UINT i;


  // measure with digitizer
  dighr->Start (slot, pin, NUM_SAMPLES, DSPHR_TRIGGER_CPU);
  memset(dig_wave, 0, sizeof(dig_wave));
  tester->WaitmSec(g_delay_msec);
	dighr->ReadWaveform(slot, pin, NUM_SAMPLES, dig_wave, 3.0);

  // Do we need dighr->Stop ??
  dighr->Stop (slot, pin);

  // calculate average value
  measure = 0.0;
	for (i = 0 ; i < NUM_SAMPLES ; i++)  {
		measure += dig_wave[i];
	}
	measure /= NUM_SAMPLES;

  return measure;
}




//---------------------------------------------------------------------------------------------------------------------
// CADENCE CALL
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// DigHrvRF
//---------------------------------------------------------------------------------------------------------------------
CCV_STATE DigHrVrf (UINT slot)
{
  // local variables
  StiDigHRBoard   *dighrBoard;
  
  bool            pass = true;
  double          range_factor;
  double          connection_factor;
  double          source[NUM_MEASURES];
  double          dvm_measure[NUM_MEASURES];
  double          dig_measure[NUM_MEASURES];
  short           pin;
  short           range;
  short           filter;
  short           conn;
  UINT            i;
  char            comment[256];
  UINT            sbaSlot;
  UINT            whatToLog;

  tester->DLogTestTitle ("DigHr Verify Init");

  sbaSlot = SbaSlotForCageSlot(slot);
	sba->BoardInit(sbaSlot);

  const DcvPmu::PmuInfo *pmu_info;
  if (g_pmu != NULL)
  {
	if (g_pmu->init(slot) == false)
	{	
		tester->DLogTestMessage(0,"DigHr Checker: Failure to Initalize PMU");
		return CCV_ABORTED;
	}	
	pmu_info = g_pmu->get_pmu_info();
	PMU_CHAN1 = pmu_info->first_channel_num;
	PMU_CHAN2 = PMU_CHAN1 + 1;
  }
  else
  {	
	tester->DLogTestMessage(0,"DigHr Checker: PMU not Detected");
	return CCV_ABORTED;
  }

  g_pmu->close_local_ground_sense(slot);

  bool success = g_pmu->is_pmu_calibrated(slot);
  if ( !success) {
    tester->DLogTestMessage(1, "g_pmu->is_pmu_calibrated(%d) returned %d (should be %d)",
      slot, success, true);
  }

  // initialize dighr
  dighrBoard = (StiDigHRBoard *)dighr->GetBoard(slot);

  dighr->BoardInit(slot);
  whatToLog = dighrBoard->GetCalibrated();
  pass &= tester->DLog(-10000, "Dighr Calibration Check", whatToLog, CCV_PASSED, CCV_PASSED, U_INT, "", slot, 0);

  // initialize meter
  success = g_dcv_meter->meter_reset();
  pass &= tester->DLog(-10000, "DCV meter_reset", success, true, true, U_BOOL, "", slot, 0);

  // check for rear connections:
  success = g_dcv_meter->rear_terminals_connected();
  pass &= tester->DLog(-10000, "Rear Terminals Check", success, true, true, U_BOOL, "", slot, 0);

  //--------------------------------------------------------

  // ***** VERIFY DIGHR *****

  // for every channel
  for (pin = 1 ; pin <= DIGHR_CHANS_PER_SLOT ; pin++)
  {
  	tester->DLogTestTitle ("DigHr Verify Offset DAC");

	// set sample rate
	dighr->SetClock(slot, pin == 1 ? DSPHR_DDS_A : DSPHR_DDS_B, SAMPLE_RATE);
	dighr->SelectClock(slot, pin, pin == 1 ? DSPHR_CLOCK_A : DSPHR_CLOCK_B);

	// check Offset DAC gain using grounded inputs  ??? What's grounded again? We're measuring source[i] +/- MAX_ERROR!

    MAX_ERROR = 0.005; // 5mV for offset dac measure, until we find a better choice... 

	for (i = 0 ; i < NUM_MEASURES ; i++)
	{
		// calculate voltage
		source[i] = (VOLTAGE_MIN + VOLTAGE_STEP * (i / 2)) * (i % 2 ? -1.0 : 1.0);

		// set offset
		dighr->SetOffset(slot, pin, (float)source[i]);

		// measure with DIGHR (input grounded)
		dighr->WaitmSec(g_settling_delay);
		dig_measure[i] = DIGHRMeasure(slot, pin);

		// log measure
		sprintf (comment, "dighr Offset DAC at % gV", source[i]);

		pass &= tester->DLog(-10000, "", dig_measure[i], source[i]-MAX_ERROR, source[i]+MAX_ERROR, U_V, comment, slot, pin);
	} // for i = 0...

	// set offset back to 0V
	dighr->SetOffset(slot, pin, 0.0);


// I've broken out the zero-ed input tests to run before the measured value tests so someone trying to debug a board failure can get
// a rough indication of each range and filter's functionality without having scan through 1000+ data points.

  	tester->DLogTestTitle ("DigHr Verify Filter and V-Range");
	Set_Meter_Config(1.0);
	dighr->WaitmSec(10); // For DVM range change
	for (range = 0 ; range < NUM_RANGES ; range++)
	{
		// calculate range factor
		range_factor = 1.0 / (1 << range);

		// set and log range
		dighr->SetRange (slot, pin, (float)(range_factor * 6.0));

		for (filter = 0 ; filter < NUM_FILTERS ; filter++)
		{
			// set filter
			// Note:  Notch filter has 30dB gain at 0 Hz, so this will
			// amplify any noise or offset.
			dighr->SetFilter (slot, pin, FILTER_MAP[filter]); 
			MAX_ERROR = setErrorTerm( 0, range, filter );

			// SPR 121356:  Measure 0.0V using a known ground reference.
			// We'll arbitrarily choose the single-ended positive connection.
			PMUConnect(CONNECT_MAP[0], slot);
			DVMConnect(sbaSlot, CONNECT_MAP[0]);
			dighr->Connect (slot, pin, CONNECT_MAP[0]);
			dighr->WaitmSec(g_relay_delay);

			PMUForce(CONNECT_MAP[0], 0.0, 1.0, slot);
			dighr->WaitmSec(g_settling_delay);

			// check Measure ADC offset using grounded input
			g_dcv_meter->make_meter_measurement(dvm_measure[0]);
			dig_measure[0] = DIGHRMeasure(slot, pin);

			PMUDisconnect(slot);
			DVMDisconnect(sbaSlot);
			dighr->Disconnect(slot, pin);
			dighr->WaitmSec(g_relay_delay);

			// log measure
			sprintf (comment, "%gV rng %s", range_factor * 6.0, FILTER_STR[filter]);
			pass &= tester->DLog(-10000, "meas 0.0V ", dig_measure[0]-dvm_measure[0], -MAX_ERROR, MAX_ERROR, U_V, comment, slot, pin);
		} // for filter = 0...
	} // for range = 0...

	for (range = 0 ; range < NUM_RANGES ; range++)
	{
		// calculate range factor
		range_factor = 1.0 / (1 << range);

		// set and log range
		dighr->SetRange (slot, pin, (float)(range_factor * 6.0));
		double max_expected = (VOLTAGE_MIN + 2 * VOLTAGE_STEP) * range_factor;
		Set_Meter_Config(max_expected);
		dighr->WaitmSec(10); // For DVM range change

		for (filter = 0 ; filter < NUM_FILTERS ; filter++)
		{
			// set filter
			dighr->SetFilter (slot, pin, FILTER_MAP[filter]);

			// for every connection
			for (conn = 0 ; conn < NUM_CONNECTIONS ; conn++)  // that's 0, 1, 2.
			{
				MAX_ERROR = setErrorTerm( conn, range, filter );
				// calculate connection factor - What does 'connection factor *mean*?
				// A:  For single-ended connections, it means "normalize" the
				// measurement by multiplying by +1 (SE+) or -1 (SE-), so that
				// all measurements group together, statistically.
				connection_factor = (conn == 1 ? -1.0 : 1.0);

				if (FILTER_MAP[filter] < DIGHR_FILTER_LP_BYPASS_BR_NOTCH)
				{
					// make connections
					PMUConnect(CONNECT_MAP[conn], slot);
					DVMConnect(sbaSlot, CONNECT_MAP[conn]);
					dighr->Connect (slot, pin, CONNECT_MAP[conn]);
					dighr->WaitmSec(g_relay_delay);

					// check Measure ADC gain using PMU as source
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

						// Note Voltage range, filter, connect and PMU forced value.
						sprintf (comment, "%gV rng %s %s % gV",
								(range_factor * 6.0), FILTER_STR[filter],  
								CONNECT_STR[conn], source[i] );

						// Step by a million as a starting point when
						// range=filter==conn==i==0, otherwise use the usual
						// -10000.
						pass &= tester->DLog( (range+filter+conn+i==0)?-1000000:-10000, "Vdvm    ", dvm_measure[i],
							source[i]-PMU_AND_METER_SPEC, source[i]+PMU_AND_METER_SPEC, U_V, comment, slot, pin);

						// log DIGHR measure 
						pass &= tester->DLog(-10000, "Vdig    ", dig_measure[i], 
							source[i]-PMU_AND_METER_SPEC, source[i]+PMU_AND_METER_SPEC, U_V, comment, slot, pin);

						// log DIGHR measure DIFFERENCE. (tight limits)
						pass &= tester->DLog(-10000, "dig-dvm ", dig_measure[i] - dvm_measure[i], 
							-MAX_ERROR, MAX_ERROR, U_V, comment, slot, pin);

					} // for i

					// disconnect
					DVMDisconnect(sbaSlot);
					PMUDisconnect(slot);
					dighr->Disconnect(slot, pin);
					dighr->WaitmSec(g_relay_delay);

				} // if FILTER_MAP...
			} // for conn...
		} // for filter...
	} // for range...
  } // for pin...

  g_pmu->close_local_ground_sense(slot);
  g_dcv_meter->DisconnectDVM(slot);
  dighr->WaitmSec(g_relay_delay);

  return pass ? CCV_PASSED : CCV_FAILED;
} // function.
