//---------------------------------------------------------------------------------------------------------------------
// AwgHrCal.cpp
//---------------------------------------------------------------------------------------------------------------------
//
// 2011-05-12 Lew Mullen
//   Deleted obsolete "remove_outliers" code.
//   Don't datalog a fail for DVM setup errors (no reason to replace the board)
// 2004-12-08 DTM   SPR 91854      - Added AWGHR_CAL_SINGLE_ENDED_NEG, improved cal.
// 2004-10-25 jvf   SPR 94011      - fixed offset DAC offset calfactor
// 2003-09-18 jvf   SPR 70935      - changed channels per slot definition
// 2003-02-19 jvf   SPR LTXun25723 - fixed generic code
// 2003-01-20 jvf   SPR LTXun25252 - changed notch filter to bandpass
// 2002-12-13 jvf   SPR LTXun24921 - fixed low sense remote connection
//---------------------------------------------------------------------------------------------------------------------

/*---------------------------------------------------------------------------------------------------------------------
//
//                                                               OFFSET >--2K--+
//                                                                             |
//                                          |\                                 |
//                       +-----------/ -+---|+\                 |\             |
//                       |           K12|   |  +-+--+---/ --+---|+\            | |\       
//             +--22nF-+ |              | +-|-/  |  |   K5  |   |  +-+--+--2K--+-|+\     
//             |       | | +------+     | | |/   | 800      | +-|-/  |  |        |  +--+-10-+--+--/ --o SRC_POS
//             +-5.23K-+ | | BPF  |     | |      |  |       | | |/   |  |      +-|-/   |    |  |  K2
//  +-----\    |       | +-+      +--/ -+ +------+  +---/ --+ |      |  |      | |/    |    |  |
//  |      \   | |\    | | | _/\_ |  K3 |           |   K6  | +------+  |      |       |    |  |
//  | SD    +--+-|+\   | | +------+     |          400      |           |      +--10pF-+    |  |
//  |      /     |  +--+-+              |           |       |           |      |            |  |
//  +-----/    +-|-/     | +------+     |           +---/ --+           |      +-----2K-----+  |
//             | |/      | | LPF1 |     |           |   K7  |           |      |               |
//            _|_        +-+  __  +--/ -+          200      |           |      |               |
//             -         | |    \ |  K4 |           |       |           |     2K               |      
//                       | +------+     |           +---/ --+           |      |  +------+     +--/ --o AUX_POS      
//                       |              |           |   K8  |           |      |  +      +-->     K1  
//                       | +------+     |          100      |           |      +--+  LS  +                
//                       | | LPF2 |     |           |       |           |         +      +-->    
//                       +-+  __  |--/ -+           +---/ --+           |         +------+     +--/ --o AUX_NEG
//                         |    \ |  K13            |   K9              |                      |  K10   
//                         +------+                100                  |                      |     
//                                                 _|_                  |                      |
//                                                  -                   +--2K--+-----2K-----+  |
//                                                                              |           |  |
//                                                                              +-10pF-+    |  |
//                                                                              |      |    |  |
//                                                                              | |\   |    |  |                      
//                                                                              +-|+\  |    |  |                      
//   +-----\                                                                      |  +-+-10-+--+--/ --o SRC_NEG
//   |      \     |\                                              OFFSET >--2K--+-|+/             K11
//   | OD    +----|+ \ 2.5V           |\                                        | |/ 
//   |      /     |   +-+--10K--+-----|+ \ 6.3V                                 |  
//   +---+-/  \---|- /  |       |     |   +--+-                                2K
//       |        |/    |       |   +-|- /   |                                  |
//       +--------------+      1nF  | |/     |                                 _|_
//                              |   |        |                                  -
//                             _|_  +--   ---+            
//                              -   |        |            
//                                  |        |            
//                                  +--1.5K--+----> OFFSET
//                                  |                     
//                                  |                     
//                                 1.0K                   
//                                  |                     
//                                 _|_                    
//                                  -                     
//                                                         
//---------------------------------------------------------------------------------------------------------------------
*/



//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------
#include <math.h>

#include "LbSupport.h"
#include "genericDlog.h"                // for GenericDlog::

#include "DcvMeter.h"

#include "AwgHrCal.h"


//---------------------------------------------------------------------------------------------------------------------
// DEFINES
//---------------------------------------------------------------------------------------------------------------------
#define METER_BOX           22

#define APPLICATION         "AwgHr Calibration"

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

const double                CONNECT_FACTOR[NUMBER_CONNECTIONS] = {2.0, 1.0, 1.0, 1.0};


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
//---------------------------------------------------------------------------------------------------------------------
// DataLog
//---------------------------------------------------------------------------------------------------------------------
bool DataLog(UINT ID, double value, double min, double max, STI_UNITS unit, UINT slot, UINT channel, const char *format, ...)
{
  // local variables
  va_list args;
  char    str[1000];

  va_start(args, format);
  vsprintf(str, format, args);
  va_end(args);

	bool passed = tester->DLog(ID, str, value, min, max, unit, NULL, slot, channel);
	return passed;
}

//---------------------------------------------------------------------------------------------------------------------
// CADENCE CALL
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// AwgHrCal
//---------------------------------------------------------------------------------------------------------------------
CCV_STATE AwgHrCal (UINT slot)
{
  StiFlashHeader  awgHeader;
  StiAwgHRBoard   *awghrBoard;
  bool            testPassed = true;
  double          source_offset;
  double          source_gain;
  double          offset_offset[NUMBER_CONNECTIONS];
  double          offset_gain[NUMBER_CONNECTIONS];
  double          source[NUMBER_MEASURES+1];
  double          dvm_measure[NUMBER_MEASURES+1];
  double          src_data;
  double          tolerance;
  double          range_factor;
  double          range_volts;
  short           pin, range, filter, conn, i;
  UINT testID = abs(AWGHRCAL_AUTONUM);
  BOOL channelLoopStart = false;
  tester->DLogTestTitle("AwgHr Calibration");
  // This will clear out database fail status against channel 0.
  DCV::GenericDlog::DLogPassMessage(slot, 0, 0, "", "");

  //initalize offset_gain
  for(int i = 0 ; i < NUMBER_CONNECTIONS ; ++i)
	  offset_gain[i] = 0.0;
  
  //initalzie offset_offset
  for(int i = 0 ; i < NUMBER_CONNECTIONS ; ++i)
	  offset_offset[i] = 0.0; 
  
  // initialize awghr
  awghrBoard = (StiAwgHRBoard*) awghr->GetBoard(slot);
  if (!awghrBoard || awghr->BoardInit (slot, true) != STISTATUS_OK)
  {
    tester->DLogTestMessage(1, "%s: AwgHr Driver, Hardware Initialization Failure", APPLICATION);
    return CCV_ABORTED;
  }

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

  // If cal fails, we must restore the old state and return fail.
  // Save the old calibration state now.
  CCV_STATE prevCalState = awghrBoard->GetCalibrated();
  awghrBoard->SetCalibrated(CCV_NOT_RUN);
 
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
            StiIDriver::WaitmSec(1000);
            for (double  n = 5.8; n>-5.8; n-=1.1 )
            {
                float maxvolt=6.0;
                awghr->LoadWaveform(slot, pin, "source", 1, &n, maxvolt);
                awghr->Start(slot, pin, "source");
                dvm_measure[0] = DVMMeasure();
                // log Source DAC value
				testPassed&= DataLog(testID, dvm_measure[0], dvm_measure[0]-0.1, dvm_measure[0]+0.1, U_V,slot, pin,"       Source DAC Lin test % gV", n);
				testID += abs(AWGHRCAL_AUTONUM);
            }//end of test loltage loop
         DVMDisconnect(slot);
        awghr->Disconnect(slot, pin); 
        }//end of channel loop
        DVMDisconnect(slot);
        awghr->Disconnect(slot, pin); 
    }//end of do lin





if (dolin ==false)
{

  // for every channel
  for (pin = 1 ; pin <= AWGHR_CHANS_PER_SLOT ; pin++)
  {
	// Seting channelLoopStart = true, to reset DLog's id = testID, for the first range
	channelLoopStart = true;
    // log channel
    tester->DLogTestMessage(0, "Channel %d", pin);

    // set sample rate
    awghr->SetClock(slot, pin == 1 ? DSPHR_DDS_A : DSPHR_DDS_B, 768000.0);
    awghr->SelectClock(slot, pin, pin == 1 ? DSPHR_CLOCK_A : DSPHR_CLOCK_B);

    // for every range
    for (range = 0 ; range < NUMBER_RANGES ; range++)
    {
      // calculate range factor
      range_factor = 1.0 / (1 << range);

      // set range
      range_volts = (6.0 * range_factor);

      // log range
      tester->DLogTestMessage(0, " Range:%gV", range_volts);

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
          tolerance = 0.10 * range_volts * CONNECT_FACTOR[conn];

          // ***** calculate Source DAC gain and offset *****
          // force voltage with AWG HR and measure with DVM
          source_gain = 0.0;
          for (i = 0 ; i < (NUMBER_MEASURES+1) ; i++)
          {
            // calculate input voltage
            if (i == 0) {
              source[i] = 0.0;
			} else {
              source[i] = (VOLTAGE_MIN + VOLTAGE_INCREMENT * (int)((i-1)/2)) * range_factor * CONNECT_FACTOR[conn] * (i%2 ? 1.0 : -1.0);
			}

            // force voltage
            src_data = source[i] / CONNECT_FACTOR[conn];
      //      tester->DLogTestMessage(0, "*************    Source Valus:   %lf", src_data);
            awghr->LoadWaveform(slot, pin, "source", 1, &src_data, static_cast<float>(range_volts));
            awghr->Start(slot, pin, "source");

            // measure with DVM
            awghr->WaitmSec(20);
            g_dcv_meter->make_meter_measurement(dvm_measure[i]);

            // invert if SE-
            if (CONNECT_MAP[conn] == AWGHR_CAL_SINGLE_ENDED_NEG)
            {
                dvm_measure[i] = -dvm_measure[i];
            }

            // Sum up the measurement ratios between this voltage and the prior voltage:
            if ((i != 0) && (i % 2 == 0))
              source_gain += ((dvm_measure[i-1] - dvm_measure[i]) / (source[i-1] - source[i]));

            // log measure
            testPassed &= DataLog((channelLoopStart ? testID : AWGHRCAL_AUTONUM),
              dvm_measure[i], source[i]-tolerance, source[i]+tolerance, U_V, slot, pin,
              "Source DAC Rng:%gV Flt:%s In:%s % gV", range_volts, FILTER_STR[filter], CONNECT_STR[conn], source[i] );
            channelLoopStart = false;
          }

          // calculate the average Source DAC gain
          source_gain /= NUMBER_VOLTAGES;

          // calculate Source DAC offset based on differential only
          //if removed by mcollins 06/12/08
//          if(CONNECT_MAP[conn] == AWGHR_CAL_DIFFERENTIAL)
            source_offset = dvm_measure[0] / CONNECT_FACTOR[conn] / range_factor;

          // log Source DAC gain and offset
          testPassed &= DataLog(AWGHRCAL_AUTONUM, source_offset, -0.10, 0.10, U_V, slot, pin,
            "Source DAC Offset: Rng:%gV Flt:%s In:%s", range_volts, FILTER_STR[filter], CONNECT_STR[conn]);

          testPassed &= DataLog(AWGHRCAL_AUTONUM, source_gain, 0.90, 1.10, U_NULL, slot, pin,
            "Source DAC Gain: Rng:%gV Flt:%s In:%s", range_volts, FILTER_STR[filter], CONNECT_STR[conn]);

          // store Source DAC cal factors
          awghr->SetSourceOffset(slot, pin, range, filter, conn, source_offset);
          awghr->SetSourceGain(slot, pin, range, filter, conn, source_gain);

          // ***** calculate Offset DAC offset and gain *****
          if ((range == AWGHR_RANGE_6V) && (FILTER_MAP[filter] == AWGHR_FILTER_BYPASS) && 
              (CONNECT_MAP[conn] == AWGHR_CAL_SINGLE_ENDED_POS_LOC))
          {
            // force source DAC to 0V
            src_data = 0.0;
            awghr->LoadWaveform(slot, pin, "source", 1, &src_data, static_cast<float>(range_volts));
            awghr->Start(slot, pin, "source");

            // for every voltage
            offset_gain[conn] = 0.0;
            offset_offset[conn] = 0;
            for (i = 0 ; i < (NUMBER_MEASURES+1) ; i++)
            {
              // calculate input voltage
              if (i == 0) {
                source[i] = 0.0;
              } else {
                source[i] = (VOLTAGE_MIN + VOLTAGE_INCREMENT * (int)((i-1)/2)) * range_factor * CONNECT_FACTOR[conn] * (i%2 ? 1.0 : -1.0);
              }

              // set offset
              awghr->SetOffset(slot, pin, static_cast<float>(source[i]));

              // measure with DVM
              awghr->WaitmSec(20);
              g_dcv_meter->make_meter_measurement(dvm_measure[i]);

              // calculate gain
              if (i == 0) {
                offset_offset[conn] = (dvm_measure[i] - source_offset);
              } else if ((i % 2) == 0) {
                offset_gain[conn] += ((dvm_measure[i-1] - dvm_measure[i]) / (source[i-1] - source[i]));
                offset_offset[conn] += (dvm_measure[i-1] - source[i-1] - source_offset) / offset_gain[conn];
                offset_offset[conn] += (dvm_measure[ i ] - source[ i ] - source_offset) / offset_gain[conn];
              }

              // log measure
              testPassed &= DataLog(AWGHRCAL_AUTONUM, dvm_measure[i], source[i]-tolerance, source[i]+tolerance, U_V, slot, pin,
                "Offset DAC % gV", source[i]);
            }

            // divide gain by number of +- voltages
            offset_gain[conn] = offset_gain[conn] / NUMBER_VOLTAGES;
            // divide offset by number of measurements (including zero)
            offset_offset[conn] = offset_offset[conn] / (NUMBER_MEASURES+1) / offset_gain[conn];

            // log Offset DAC offset and gain
            testPassed &= tester->DLog(AWGHRCAL_AUTONUM, "", offset_offset[conn], -0.10, 0.10, U_V, "Offset DAC offset", slot, pin);
            testPassed &= tester->DLog(AWGHRCAL_AUTONUM, "", offset_gain[conn], 0.90, 1.10, U_NULL, "Offset DAC gain", slot, pin);

            // set offset DAC back to 0V
            awghr->SetOffset(slot, pin, 0.0);
          }

          // replicate for other connections
          if ((range == AWGHR_RANGE_6V) && (FILTER_MAP[filter] == AWGHR_FILTER_BYPASS) && 
              (CONNECT_MAP[conn] >= AWGHR_CAL_SINGLE_ENDED_POS_LOC))
          {
            // store Offset DAC offset cal factor
            awghr->SetOffsetOffset(slot, pin, conn, offset_offset[1]);
            awghr->SetOffsetGain(slot, pin, conn, offset_gain[1]);
          }

          // disconnect DVM and AWGHR
          DVMDisconnect(slot);
          awghr->Disconnect(slot, pin);
        }
      }
    }
  }
}//end of do lin = false

  g_dcv_meter->DisconnectDVM(slot);

  if (!testPassed) {
	 // The requirement is to preserve the old cal files on failure.
     // Accomplished by restoring the old cal status and returning fail.
     // The calling function must not erase the old cal files.
     awghrBoard->SetCalibrated(prevCalState);
  }

  return testPassed ? CCV_PASSED : CCV_FAILED;
}
