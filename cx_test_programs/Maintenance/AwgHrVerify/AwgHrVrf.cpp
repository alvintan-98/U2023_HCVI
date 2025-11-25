//---------------------------------------------------------------------------------------------------------------------
// AwgHrVrf.cpp
//---------------------------------------------------------------------------------------------------------------------
//
// 2011-05-12 Lew Mullen
//   Deleted obsolete "remove_outliers" code.
// 2004-12-09 DTM   SPR 91854      - Added AWGHR_CAL_SINGLE_ENDED_NEG.
// 2004-10-25 jvf   SPR 94011      - fixed offset DAC offset calfactor
// 2003-09-18 jvf   SPR 70935      - changed channels per slot definition
// 2003-02-19 jvf   SPR LTXun25723 - fixed generic code
// 2003-01-20 jvf   SPR LTXun25252 - changed notch filter to bandpass
// 2002-12-13 jvf   SPR LTXun24921 - fixed low sense remote connection
//---------------------------------------------------------------------------------------------------------------------



//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------
#include <math.h>

#include "LbSupport.h"

#include "DcvMeter.h"

#include "AwgHrVrf.h"


//---------------------------------------------------------------------------------------------------------------------
// DEFINES
//---------------------------------------------------------------------------------------------------------------------

#define APPLICATION         "AwgHr Verify"

#define NUMBER_RANGES       5
#define NUMBER_FILTERS      3
#define NUMBER_CONNECTIONS  4

#define NUMBER_VOLTAGES     3
#define NUMBER_MEASURES     (NUMBER_VOLTAGES * 2)
#define VOLTAGE_INCREMENT   (3.0 / NUMBER_VOLTAGES)
#define VOLTAGE_MIN         (3.0 + VOLTAGE_INCREMENT / 2.0)


//---------------------------------------------------------------------------------------------------------------------
// GLOBALS
//---------------------------------------------------------------------------------------------------------------------
const AWGHR_FILTERTYPE      FILTER_MAP[NUMBER_FILTERS]      = { AWGHR_FILTER_BYPASS,
                                                                AWGHR_FILTER_RECONSTRUCTION,
                                                                AWGHR_FILTER_NOISE_REDUCTION};
const char*                 FILTER_STR[NUMBER_FILTERS]      = { "Bypass", 
                                                                "Reconstruction", 
                                                                "Noise Reduction"};

const AWGHR_CONNECTIONTYPE  CONNECT_MAP[NUMBER_CONNECTIONS] = { AWGHR_CAL_DIFFERENTIAL,
                                                                AWGHR_CAL_SINGLE_ENDED_POS_LOC,
                                                                AWGHR_CAL_SINGLE_ENDED_POS_REM,
                                                                AWGHR_CAL_SINGLE_ENDED_NEG};

const char*                 CONNECT_STR[NUMBER_CONNECTIONS] = { "Differential",
                                                                "SE Pos Low Sense Local", 
                                                                "SE Pos Low Sense Remote",
                                                                "SE Neg"};

const short                 CONNECT_FACTOR[NUMBER_CONNECTIONS] = {2, 1, 1, 1};

const double                CONNECT_TOLERANCE[5][2]         = {	{14.050e-3, 27.900e-3},
                                                                { 7.100e-3, 13.930e-3},
                                                                { 3.530e-3,  6.980e-3},
                                                                { 1.787e-3,  3.470e-3},
                                                                { 1.094e-3,  2.188e-3}	};


//---------------------------------------------------------------------------------------------------------------------
// DVM CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// DVMConnect
//---------------------------------------------------------------------------------------------------------------------
static void DVMConnect(UINT awgHrSlot, AWGHR_CONNECTIONTYPE connection)
{
  switch (connection)
  {
    case AWGHR_CAL_DIFFERENTIAL:
      g_dcv_meter->ConnectDVMVoltage(awgHrSlot);
      break;
    case AWGHR_CAL_SINGLE_ENDED_POS_LOC:
      g_dcv_meter->ConnectDVMVoltage(awgHrSlot);
      sba->SetCalBusRelay(awgHrSlot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN);
      sba->SetCalBusRelay(awgHrSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE);
      break;
    case AWGHR_CAL_SINGLE_ENDED_POS_REM:  
      g_dcv_meter->ConnectDVMVoltage(awgHrSlot);
      sba->SetCalBusRelay(awgHrSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE);
      break;
    case AWGHR_CAL_SINGLE_ENDED_NEG:  
      g_dcv_meter->ConnectDVMVoltage(awgHrSlot);
      sba->SetCalBusRelay(awgHrSlot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN);    // Open  SBA K3
      sba->SetCalBusRelay(awgHrSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE);   // Close SBA K14
      break;

	// The rest of the enum values do nothing:
	// (default case prevents compiler messages)
    default:
      break;
  }
}


//---------------------------------------------------------------------------------------------------------------------
// DVMDisconnect
//---------------------------------------------------------------------------------------------------------------------
void DVMDisconnect(UINT awgHrSlot)
{
  sba->DisconnectDVM();
  sba->SetCalBusRelay(awgHrSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN);
}


//---------------------------------------------------------------------------------------------------------------------
// DVMMeasure()
// Waits 100mS (hard-coded), and then returns the average of 2 DVM readings
//---------------------------------------------------------------------------------------------------------------------
static double DVMMeasure(void)
{
    double measure=0.0;
    short i;

    // Delay added to improve cpk
    StiIDriver::WaitmSec(100);

    int numToAverages = 2;
    measure =0 ;

    for (i = 0 ; i<numToAverages ; i++)
    {
        //lock resoloution and range
            double tempmeasure ;
            g_dcv_meter->make_meter_measurement(tempmeasure);
            measure += tempmeasure;
    }

        //get the average
    measure /=numToAverages;

    return measure;
}



//---------------------------------------------------------------------------------------------------------------------
// LOG CALLS
//---------------------------------------------------------------------------------------------------------------------

// Setting channelLoopStart = true, to reset DLog's id = testID, for the first range
static bool channelLoopStart = true;

//---------------------------------------------------------------------------------------------------------------------
// DataLog
//---------------------------------------------------------------------------------------------------------------------
bool DataLog(int slot, int channel, double value, double min, double max, STI_UNITS unit, const char *format, ...)
{
  // local variables
  va_list args;
  char    str[1000];

  va_start(args, format);
  vsprintf(str, format, args);
  va_end(args);

  bool passed = tester->DLog(channelLoopStart ? abs(AWGHR_VER_AUTONUM) : AWGHR_VER_AUTONUM,
    "", value, min, max, unit, str, slot, channel);
  channelLoopStart = false;
  return passed;
}

//---------------------------------------------------------------------------------------------------------------------
// CADENCE CALL
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// AwgHrVrf
//---------------------------------------------------------------------------------------------------------------------
CCV_STATE AwgHrVrf (UINT slot)
{
  StiFlashHeader  awgHeader;
  StiAwgHRBoard   *awghrBoard;
  bool            testPassed = true;
  double          source[NUMBER_MEASURES+1];
  double          dvm_measure[NUMBER_MEASURES+1];
  double          src_data;
  double          tolerance;
  double          range_factor;
  double          range_volts;
  short           pin, range, filter, conn, i;
  double          temperature;
  UINT            whatToLog;
  bool            pass = true;

  tester->DLogTestTitle("AwgHR Verify");

  // initialize awghr
  awghrBoard = (StiAwgHRBoard*) awghr->GetBoard(slot);
  if (!awghrBoard || awghr->BoardInit (slot, true) != STISTATUS_OK)
  {
    tester->DLogTestMessage(1, "%s: AwgHr Driver, Hardware Initialization Failure", APPLICATION);
    return CCV_ABORTED;
  }

  // check calibration status
  whatToLog = awghrBoard->GetCalibrated();
  pass &= tester->DLog(-10000, "Awghr Calibration Check", whatToLog, CCV_PASSED, CCV_PASSED, U_INT, "", slot, 0);
  if (!pass) return CCV_ABORTED;

  // initialize meter
  if (g_dcv_meter->meter_reset() == true)
  {
    if (! g_dcv_meter->rear_terminals_connected())
    {
      tester->DLogTestMessage(1, "%s: AwgHr Calibration", "DVM Front Terminals Connected", APPLICATION);
      return CCV_ABORTED;
    }
  }
  else
  {
    tester->DLogTestMessage(1, "%s: DVM Initialization Failed", APPLICATION);
    return CCV_ABORTED;
  }
  g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 0.000100);

  // Board info
  awghr->ReadEEPromHeader(slot, awgHeader);
  LbLogHeader(slot, "AwgHr", awgHeader);

  // read temperature
  temperature = awghr->ReadTemperature(slot);
  tester->DLogTestMessage(0, "Temperature (Start):  %.1fC", temperature );

//below added mike collins 2008/06/06
//generate a lineraty curve for source DAC
    bool dolin = false;
    if (dolin == true)
    {
        // for every channel
        for (pin = 1 ; pin <=AWGHR_CHANS_PER_SLOT ; pin++)
        {   
            // set offset
            awghr->SetOffset(slot, pin, 0);
            // set sample rate
            awghr->SetClock(slot, pin == 1 ? DSPHR_DDS_A : DSPHR_DDS_B, 768000.0);
            awghr->SelectClock(slot, pin, pin == 1 ? DSPHR_CLOCK_A : DSPHR_CLOCK_B);
            // set filter
            awghr->SetFilter(slot, pin, FILTER_MAP[0]);
            // make connections
            awghr->Connect(slot, pin, CONNECT_MAP[2]);                                               
            tester->DLogTestMessage(0, "Channel %d",pin );

            DVMConnect(slot,CONNECT_MAP[2]);
            //test over voltages
            double testarray [4096];
            StiIDriver::WaitmSec(1000);
            for (double  n = 6; n>=-6; n-=0.2 )
            {
                testarray[0]= n;
                float maxvolt=6.0;
                awghr->LoadWaveform(slot, pin, "source", 1, &n, maxvolt);
                awghr->Start(slot, pin, "source");
                dvm_measure[0] = DVMMeasure();
                // log Source DAC value
                testPassed &= DataLog(slot, pin, dvm_measure[0], dvm_measure[0]-0.1, dvm_measure[0]+0.1, U_V,"       Source DAC Lin test voltage %.5lfV", n);

            }//end of test loltage loop
    
            testarray[0]= 6;
            float maxvolt=6.0;
            awghr->LoadWaveform(slot, pin, "source", 1, &testarray[0], maxvolt);
            awghr->Start(slot, pin, "source");
            DVMDisconnect(slot);
            awghr->Disconnect(slot, pin); 
        }//end of channel loop
    }//end of do lin





if (dolin ==false)
{

  // for every channel
  for (pin = 1 ; pin <= AWGHR_CHANS_PER_SLOT ; pin++)
  {
    // Setting channelLoopStart = true, to reset DLog's id = testID, for the first range
    channelLoopStart = true;
    // log channel
    tester->DLogTestMessage(0, "Channel %d", pin);

    // set sample rate
    awghr->SetClock(slot, pin == 1 ? DSPHR_DDS_A : DSPHR_DDS_B, 768000.0);
    awghr->SelectClock(slot, pin, pin == 1 ? DSPHR_CLOCK_A : DSPHR_CLOCK_B);

    // for every range
    for (range = 0 ; range < AWGHR_CAL_RANGES ; range++)
    {
      // calculate range factor
      range_factor = 1.0 / (1 << range);

      // set range
      range_volts = (6.0 * range_factor);

      // log range
      tester->DLogTestMessage(0, " Range: %5.3f V", range_volts);

      // for every filter
      for (filter = 0 ; filter < NUMBER_FILTERS ; filter++)
      {
        // set filter
        awghr->SetFilter(slot, pin, FILTER_MAP[filter]);

        // log filter 
        tester->DLogTestMessage(0, "  Filter: %s",FILTER_STR[filter]);

        // for every connection
        for (conn = 0 ; conn < NUMBER_CONNECTIONS ; conn++)
        {
          // log connection
          tester->DLogTestMessage(0, "   Input: %s", CONNECT_STR[conn]);

          // Use the DVM 1V range, if the entire AwgHR range fits within it.
          double max_dvm_measurement = range_volts * CONNECT_FACTOR[conn];
          if (max_dvm_measurement < 1.1) {
            g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_1_V,  DcvMeter::DCVM_FAST_RATE, 0.000010);
          }
          else {
            // Use 6.5 digits for high Cpk
            g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 0.000010);
          }

          // make connections
          awghr->Connect(slot, pin, CONNECT_MAP[conn]);
          DVMConnect(slot,CONNECT_MAP[conn]);

          // calculate tolerance
          //tolerance = ( 0.001 + ( 0.0015 * range_factor ) ) * CONNECT_FACTOR[conn];
          tolerance = CONNECT_TOLERANCE[range][CONNECT_FACTOR[conn]-1];

          // ***** check Offset DAC *****
          if ((range == AWGHR_RANGE_6V) && (filter == AWGHR_FILTER_BYPASS) && (conn != AWGHR_DIFFERENTIAL))
          {
            // force voltage
            src_data = 0.0;
            awghr->LoadWaveform(slot, pin, "source", 1, &src_data, static_cast<float>(range_volts));
            awghr->Start(slot, pin,"source");

            // for every voltage
            for (i = 0 ; i < (NUMBER_MEASURES+1) ; i++)
            {
              // calculate input voltage
              if (i == 0)
                source[i] = 0.0;
              else
                source[i] = (VOLTAGE_MIN + VOLTAGE_INCREMENT * ((i-1)/2)) * range_factor * CONNECT_FACTOR[conn] * (i%2 ? 1.0 : -1.0);

              // set offset
              awghr->SetOffset(slot, pin, static_cast<float>(source[i]));

              // measure with DVM
              awghr->WaitmSec(20);
              g_dcv_meter->make_meter_measurement(dvm_measure[i]);

              // log measure
              testPassed &= DataLog(slot, pin, dvm_measure[i], source[i]-tolerance, source[i]+tolerance, U_V,
                "Offset DAC - Rng:%gV Flt:%s In:%s %gV", range_volts, FILTER_STR[filter], CONNECT_STR[conn], source[i] );
            }

            // set offset DAC back to 0V
            awghr->SetOffset(slot, pin, 0.0);
          }

          // ***** check Source DAC *****
          // for every voltage
          for (i = 0 ; i < (NUMBER_MEASURES+1) ; i++)
          {
            // calculate input voltage
            if (i == 0)
              source[i] = 0.0;
            else
              source[i] = (VOLTAGE_MIN + VOLTAGE_INCREMENT * ((i-1)/2)) * range_factor * CONNECT_FACTOR[conn] * (i%2 ? 1.0 : -1.0);

            // force voltage
            src_data = source[i] / CONNECT_FACTOR[conn];
            awghr->LoadWaveform(slot, pin, "source", 1, &src_data, static_cast<float>(range_volts));
            awghr->Start(slot, pin, "source");

            // measure with DVM
            awghr->WaitmSec(20);
            g_dcv_meter->make_meter_measurement(dvm_measure[i]);

            // If we're using single-ended negative, since we have no way to connect the measurement signal to the 
            // positive DVM input, we need to use the negative input, so we have a sign reversal that we need to 
            // compensate for:
            if (CONNECT_MAP[conn] == AWGHR_CAL_SINGLE_ENDED_NEG)
            {
                dvm_measure[i] = -dvm_measure[i];
            }

            // log measure
            testPassed &= DataLog( slot, pin, dvm_measure[i], source[i]-tolerance, source[i]+tolerance, U_V, 
              "Source DAC - Rng:%5.3fV Flt:%s In:%s %gV", range_volts, FILTER_STR[filter], CONNECT_STR[conn], source[i] );

          }

          // disconnect DVM and AWGHR
          DVMDisconnect(slot);
          awghr->Disconnect(slot, pin);
        }
      }
    }
  }
}//end of do lin = false

  // read temperature
  temperature = awghr->ReadTemperature(slot);
  tester->DLogTestMessage(0, "Temperature (End):  %.1fC", temperature );
  testPassed &= DataLog(slot, 0, temperature, 10.0, 50.0, U_V , "Awghr Board Temperature");


  g_dcv_meter->DisconnectDVM(slot);


  return testPassed ? CCV_PASSED : CCV_FAILED;
}
