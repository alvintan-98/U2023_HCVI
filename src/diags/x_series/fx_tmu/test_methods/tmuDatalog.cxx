////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006-2007 by LTX,            //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module:  tmuDatalog.cxx
//
// Purpose: Library functions for Tmu checker
//
// Functions in this file can be called from all other .cxx files
// which are in the same ".evso" (i.e. listed in the same .tmk file).
//
// This avoids duplicate copies of the functions in every .cxx file.
// This is intended to reduce maintenance and avoid errors, caused by
// changing one copy of the function and forgetting another.
//
// History:
//
////////////////////////////////////////////////////////////////////////////////////

#include "tmuDatalog.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "tmuDatalog.mid"

#include <sstream>
#include "tmuDatalog.h"
#include "Ovi/OviIDriver.h"
#include <stdio.h>
#include "EVm_Iterator.h"     // MSDGetSiteInfo 
#include "TMU_CalValues.hxx"  // FXTMU_TOTAL_INPUTS_PER_TESTER
#include "InitTester.h"       // GetIDriverPointer();

#include "UnisonDiag.h"
#include "core/testerbus/manager/TesterBusIf.h"

using namespace DCV;

//---------------------------------------------------------------------
// GLOBAL ARRAYS AND VARIABLES
//---------------------------------------------------------------------

const char *tmuck_Arm_name[]    = { // enum MSD_TMU_ARM
  "Arm On:CPU"                 ,    //   MSD_TMU_ARM_IMMEDIATELY,
  "Arm On:Start"               ,    //   MSD_TMU_ARM_ON_START,
  "Arm On:Stop"                ,    //   MSD_TMU_ARM_ON_STOP,
  "Arm On:Trigger"             ,    //   MSD_TMU_ARM_ON_DIRECT_TRIGGER,
  "Arm On:Digital Chan"        ,    //   MSD_TMU_ARM_ON_DIGITAL_CHANNEL,
  "Arm On:Pattern"             ,    //   MSD_TMU_ARM_ON_PATTERN_TRIGGER,
  "Arm On:Backplane"           ,    //   MSD_TMU_ARM_ON_BACKPLANE_TRIGGER,
  "Arm On:Refclk0"            };    //   MSD_TMU_ARM_ON_REFCLK0

const char *Tmbd_edge_name[]    = { // enum MSD_TMU_EDGE
  "Rising"                     ,    //   MSD_TMU_RISING_EDGE
  "Falling"                    };   //   MSD_TMU_FALLING_EDGE

const char *Tmbd_filter_names[] = { // enum MSD_TMU_FILTER
  "NoFilter"                   ,    //   MSD_TMU_FILTER_NONE = 0,
  "100KHz"                     ,    //   MSD_TMU_FILTER_100KHZ,
  "1MHz"                       ,    //   MSD_TMU_FILTER_1MHZ,
  "10MHz"                      ,    //   MSD_TMU_FILTER_10MHZ,
  "NotSpecified"              };    //   MSD_TMU_FILTER_NOT_SPECIFIED

const char *tmuck_path_name[]   = { // enum MSD_TMU_PATH
  "Direct"                     ,    //   MSD_TMU_DIRECT_PATH = 0,
  "Indirect"                   ,    //   MSD_TMU_INDIRECT_PATH,
  "25V"                        ,    //   MSD_TMU_BUFFERED_PATH_25V,
  "100V"                       ,    //   MSD_TMU_BUFFERED_PATH_100V,
  "Time Bus"                   ,    //   MSD_TMU_TIME_BUS_PATH,
  "Buffered Path"              ,    //   MSD_TMU_BUFFERED_PATH,
  "Disconnected"              };    //   MSD_TMU_DISCONNECTED_PATH

namespace XS_DIAGS {

const int TMU_FACTORY_TEST_SLOT = 17;
const int START_INPUT = 1;
const int STOP_INPUT  = START_INPUT + 1;
const int TRIG_INPUT  = START_INPUT + 2;

// These functions replace obsolete Envision macros.

// Return crate for a given pin.  0 <= crate <= 3
int GETTMUCRATE(EV_Pgid const pgid)
{
	// diags are single-site
	utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, SITE_1);
	int const slot = srec.GetBoardSlot();
	LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
	int const crate = slot / translator.getMaxLogicalSlotsPerCage();  // 32 for X-series
	return crate;
}

// Return tester slot for a given pin.  0 <= slot <= 128
int GETTMUSLOT(EV_Pgid const pgid)
{
	// diags are single-site
	utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, SITE_1);
	int const slot = srec.GetBoardSlot();
	return slot;
}

// Returns 1-based channel number (1 = A = Start, 2 = B = Stop, 3 = TRIG = Trigger)
int getTmuChannel(EV_Pgid const pgid)
{
	// diags are single-site
	utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, SITE_1);
	int const chan =  1 + (srec.GetBoardChannel() - 1) % 3;
	return chan;
}

// Returns true if the given pin is a start pin (e.g. FXTMU1_A, FXTMU2_A, etc.)
bool isStart(EV_Pgid const pgid)
{
	// diags are single-site
	utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, SITE_1);
	int const chan = getTmuChannel(pgid);
	return ( START_INPUT == chan );
}

// Returns true if the given pin is a stop pin (e.g. FXTMU1_B, FXTMU2_B, etc.)
bool isStop(EV_Pgid const pgid)
{
	// diags are single-site
	utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, SITE_1);
	int const chan = getTmuChannel(pgid);
	return ( STOP_INPUT == chan );
}

// Returns true if the given pin is a trigger pin (e.g. FXTMU1_TRIG,
// FXTMU2_TRIG, etc.)
bool IS_TRIGGER(EV_Pgid const pgid)
{
	// diags are single-site
	utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, SITE_1);
	int const chan = getTmuChannel(pgid);
	return ( TRIG_INPUT == chan );
}

// Looks up the equivalent TMU "A" pin to match the passed-in TMU trigger pin.
// E.g. pass in Pgid of FXTMU1_TRIG, get back FXTMU1_A
EV_Pgid tmuckGetTmuSignalPin(const EV_Pgid& inputpin)
{
	int tc = inputpin.GetTCResource();
	EV_Pgid outputpin = inputpin;

	if ( IS_TRIGGER(inputpin) )	// Input is a Trigger pin ... get the corresponding A pin
	{
		tc -= ( TRIG_INPUT - START_INPUT );
		outputpin.TCToPgid(tc);
	}

	return outputpin;
}

// Looks up the equivalent TMU "TRIG" pin to match the passed-in TMU start/stop pin.
// E.g. pass in Pgid of FXTMU1_A, get back FXTMU1_TRIG, or pass FXTMU2_B, get back FXTMU2_TRIG
EV_Pgid getTmuArmPin(const EV_Pgid& inputpin)
{
	int tc = inputpin.GetTCResource();
	EV_Pgid outputpin = inputpin;

	if ( isStart(inputpin) )
	{
		tc += ( TRIG_INPUT - START_INPUT );
		outputpin.TCToPgid(tc);
	}
	else
	if ( isStop(inputpin) )
	{
		tc += ( TRIG_INPUT - STOP_INPUT );
		outputpin.TCToPgid(tc);
	}

	return outputpin;
}

// Returns first instance of FTMU board, FXTMU1_A
int firstFxtmuInstance()
{
	UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
	int ResTypeTMU = mgr->GetResourceType("FXTMU");
	int first_fxtmu_resource = mgr->GetFirstResource(ResTypeTMU);
	return mgr->GetAdapterInstance(first_fxtmu_resource);
}


// Returns true if the given input is a trigger (e.g. FXTMU1_TRIG, FXTMU2_TRIG, etc.)
bool isFxtmuTriggerInput(const int input)
{
	return ( TRIG_INPUT == ((input - firstFxtmuInstance()) % 3 + 1) );
}

// Used to add a warning message in datalog of Factory tests if there is a selected TMU in slot other than 17
void validateTmuSlot(evc_Pgid evc_pins)
{
	char* name  = (char *)evc_pins.GetName();
	char* slot_name;
	char* slot_end;
	char slot_no[4];
	char slot_str[] = "Slot";
	int slot[4] = {0};
	int count = 0;
	char msg[16] = {0};
	char slots_msg[64] = {0};
	int other_tmu_found = 0;
	int t_slot;
	bool new_slot;

	slot_name = strtok(name, slot_str);
	while (slot_name != NULL)
	{
		slot_end = strstr(slot_name, "_");
		strncpy(slot_no, slot_name, slot_end - slot_name);
		t_slot = atoi(slot_no);
		new_slot = true;
		for (int i = 0; i < count; i++)
			if (slot[i] == t_slot)
				new_slot = false;
		if (new_slot)
			slot[count++] = t_slot;
		slot_name = strtok(NULL, slot_str);
	}

	for (int i = 0; i < count; i++)
	{
		if (*msg)
			sprintf(msg, ", %d", slot[i]);
		else
			sprintf(msg, "%d", slot[i]);

		if (TMU_FACTORY_TEST_SLOT != slot[i])
			other_tmu_found = 1;

		strcat(slots_msg, msg);
	}

	if (other_tmu_found)
	{
		DCV::GenericDlog::dlog_printf("    Warning:  selected slot(s) = %s, only slot %d is supported.\n", slots_msg, TMU_FACTORY_TEST_SLOT);
	}
}

}

using namespace XS_DIAGS;

//---------------------------------------------------------------------
// getTmuErrorString()
//---------------------------------------------------------------------
//   Returns a string describing an MSD_STATUS (from a driver call)
//---------------------------------------------------------------------
char *getTmuErrorString(int status)
{
  MSD_STATUS msdStatus = (MSD_STATUS) status;
  static char errStr[128];
  const char *msgPtr = "Unknown error code";
  switch (msdStatus)
  {
    case MSD_OK:                msgPtr = "MSD_OK";               break;
    case MSD_ERROR:             msgPtr = "MSD_ERROR";            break;
    case MSD_UNKNOWN_TIMESET:   msgPtr = "Unknown Timeset";      break;
    case MSD_BAD_TIMESET:       msgPtr = "Bad Timeset";          break;
    case MSD_BAD_ARRAY_SIZE:    msgPtr = "Bad Array size";       break;
    case MSD_BAD_PARAM:         msgPtr = "Bad Parameter";        break;
    case MSD_UNKNOWN_WAVEFORM:  msgPtr = "Unknown Waveform";     break;
    case MSD_INVALID_LABEL:     msgPtr = "Invalid label";        break;
    case MSD_ALREADY_DEFINED:   msgPtr = "Already defined";      break;
    case MSD_NOT_READY:         msgPtr = "Not Ready";            break;
    case MSD_ALLOCATION_FAILED: msgPtr = "Allocation failed";    break;
    case MSD_UNSUPPORTED_HW:    msgPtr = "Unsupported Hardware"; break;
    case MSD_TIMEOUT:           msgPtr = "Timeout";              break;
    case MSD_SITE_CONFLICT:     msgPtr = "Site conflict";        break;
  }
  sprintf(errStr, "%s (Error code %d)", msgPtr, msdStatus);
  return errStr;
} // end getTmuErrorString()

//---------------------------------------------------------------------
// DATALOG FUNCTIONS
//---------------------------------------------------------------------

////////////////////////////////////////////////////////////
// DataLog for Frequency
////////////////////////////////////////////////////////////

bool EVc_DataLog_Freq (float Actual_Freq, float Freq_standar)
{
            boolean testStatus = TRUE;
            float Freq_guard = 0.02;  //2%
            float min_freq_value, max_freq_value;
            int32 slot = 17;
            max_freq_value = Freq_standar + (Freq_standar * Freq_guard);
            min_freq_value = Freq_standar -(Freq_standar * Freq_guard);
            char dmsg[512];
            DiagCriteriaFlt Logger;
            Logger.setDisplayType(SlotChanDisplay);
            Logger.setChansPerSlot(TMUCK_DLOG_CHANS_PER_SLOT);
            Logger.setErrorPresent();
            Logger.set(EngNotFormat);
            Logger.setAttributeColumnWidth(0);
            Logger.setUnit('H');
            Logger.setLower(min_freq_value);
            Logger.setUpper(max_freq_value);

            snprintf(dmsg, sizeof(dmsg), "%s", "Frequency");
            testStatus &= Logger.between(DCV::SlotChannel{slot, 0}, Actual_Freq, dmsg);
            return (testStatus);
}

// Created for use with the ref clk frequency test.
bool EVc_DataLog_Freq2 (float Actual_Freq,
      float Freq_standard,
	  const unsigned int num_events,
      const char *comment)
{
            boolean testStatus = TRUE;

			// Guard band:  +/- 100% tolerace when num_events == 1 (i.e. # of
			// pulses sampled).  This ends up giving us 1 ppm tolerance as
			// num_events increases.
            float Freq_guard = 1.00;
            float min_freq_value, max_freq_value;
            int32 slot = 17;
            max_freq_value = Freq_standard + (Freq_standard * (Freq_guard/num_events));
            min_freq_value = Freq_standard - (Freq_standard * (Freq_guard/num_events));
            char dmsg[512];
            DiagCriteriaFlt Logger;
            Logger.setDisplayType(SlotChanDisplay);
            Logger.setChansPerSlot(TMUCK_DLOG_CHANS_PER_SLOT);
            Logger.setErrorPresent();
            Logger.set(EngNotFormat);
            Logger.setAttributeColumnWidth(0);
            Logger.setUnit('H');
            Logger.setLower(min_freq_value);
            Logger.setUpper(max_freq_value);
			   Logger.setTarget(Freq_standard);

            snprintf(dmsg, sizeof(dmsg), "%s", comment);
            testStatus &= Logger.between(DCV::SlotChannel{slot, 0}, Actual_Freq, dmsg);

    BreakOnFail::create()->now("Clock test");

            return (testStatus);
}

////////////////////////////////////////////////////////////
//DataLog for Period
////////////////////////////////////////////////////////////

         bool EVc_DataLog_Period (float Actual_Period, float Period_standar)
        {
            boolean testStatus = TRUE;
            float Period_guard = 0.02;
            float min_period_value, max_period_value;
            int32 slot = 17;
            max_period_value = Period_standar + (Period_standar * Period_guard);
            min_period_value = Period_standar - (Period_standar * Period_guard);
            char dmsg [512];
            DiagCriteriaFlt Logger;
            Logger.setDisplayType(SlotChanDisplay);
            Logger.setChansPerSlot(TMUCK_DLOG_CHANS_PER_SLOT);
            Logger.setErrorPresent();
            Logger.set(EngNotFormat);
            Logger.setAttributeColumnWidth(0);
            Logger.setUnit('S');
            Logger.setLower(min_period_value);
            Logger.setUpper(max_period_value);

            sprintf(dmsg, "%s", "Period");
            testStatus &= Logger.between(DCV::SlotChannel{slot, 0}, Actual_Period, dmsg);

            return (testStatus);
            }

////////////////////////////////////////////////////////////
// DataLog for Pulse
////////////////////////////////////////////////////////////

         bool EVc_DataLog_Pulse (float Actual_Pulse, float Pulse_standar)
        {
            boolean testStatus = TRUE;
            float Pulse_guard = 0.05;
            float min_pulse_value, max_pulse_value;
            max_pulse_value = Pulse_standar + (Pulse_standar * Pulse_guard);
            min_pulse_value = Pulse_standar - (Pulse_standar * Pulse_guard);
            int32 slot = 16;
            char dmsg [512];
            DiagCriteriaFlt Logger;
            Logger.setDisplayType(SlotChanDisplay);
            Logger.setChansPerSlot(TMUCK_DLOG_CHANS_PER_SLOT);
            Logger.setErrorPresent();
            Logger.set(EngNotFormat);
            Logger.setAttributeColumnWidth(0);
            Logger.setUnit('S');
            Logger.setLower(min_pulse_value);
            Logger.setUpper(max_pulse_value);

            sprintf(dmsg, "%s", "Pulse Width");
            testStatus &= Logger.between(DCV::SlotChannel{slot, 0}, Actual_Pulse, dmsg);
            return (testStatus);
            }

////////////////////////////////////////////////////////////
// DataLog for RiseTime
////////////////////////////////////////////////////////////

         bool EVc_DataLog_RiseTime (float Actual_RiseTime, float RiseTime_standar)
        {
            boolean testStatus = TRUE;
            float RiseTime_guard = 0.8;  //10%
            float min_risetime_value, max_risetime_value;
            max_risetime_value = RiseTime_standar + (RiseTime_standar * RiseTime_guard);
            min_risetime_value = RiseTime_standar - (RiseTime_standar * RiseTime_guard);
            int32 slot = 16;
            char dmsg [512];
            DiagCriteriaFlt Logger;
            Logger.setDisplayType(SlotChanDisplay);
            Logger.setChansPerSlot(TMUCK_DLOG_CHANS_PER_SLOT);
            Logger.setErrorPresent();
            Logger.set(EngNotFormat);
            Logger.setAttributeColumnWidth(0);
            Logger.setUnit('S');
            Logger.setLower(min_risetime_value);
            Logger.setUpper(max_risetime_value);

            sprintf(dmsg, "%s", "Rise Time");
            testStatus &= Logger.between(DCV::SlotChannel{slot, 0}, Actual_RiseTime, dmsg);
            return (testStatus);
            }

////////////////////////////////////////////////////////////
// DataLog for FallTime
////////////////////////////////////////////////////////////

         bool EVc_DataLog_FallTime (float Actual_FallTime, float FallTime_standar)
        {
            boolean testStatus = TRUE;
            float FallTime_guard = 0.8;
            float min_falltime_value, max_falltime_value;
            max_falltime_value = FallTime_standar + (FallTime_standar * FallTime_guard);
            min_falltime_value = FallTime_standar - (FallTime_standar * FallTime_guard);
            int32 slot = 16;
            char dmsg [512];
            DiagCriteriaFlt Logger;
            Logger.setDisplayType(SlotChanDisplay);
            Logger.setChansPerSlot(TMUCK_DLOG_CHANS_PER_SLOT);
            Logger.setErrorPresent();
            Logger.set(EngNotFormat);
            Logger.setAttributeColumnWidth(0);
            Logger.setUnit('S');
            Logger.setLower(min_falltime_value);
            Logger.setUpper(max_falltime_value);

            sprintf(dmsg, "%s", "Fall Time");
            testStatus &= Logger.between(DCV::SlotChannel{slot, 0}, Actual_FallTime, dmsg);
            return (testStatus);
            }


///////////////////////////////////////////////////////////
// tmuckConnectPath
////////////////////////////////////////////////////////////

// This is a generic connection function
// which connects one or more pins
// to any of the four inputs and filters
//
// The caller must call EVt_delay() afterwards,
// to allow the relays to close.
//
MSD_STATUS tmuckConnectPath(
  const EV_Pgid& pinList,
  MSD_TMU_PATH tmuPath,
  MSD_TMU_FILTER tmuFilter
)
{
  MSD_STATUS retval;

  switch (tmuPath) {

    case MSD_TMU_DIRECT_PATH:
      retval = EVm_ConnectTMUDirectPath(pinList,
        MSD_TMU_FILTER_NONE,
        TMP_MIN_DIRECT_PATH_VOLTAGE,
        TMP_MAX_DIRECT_PATH_VOLTAGE);
      break;

    case MSD_TMU_INDIRECT_PATH:
      retval = EVm_ConnectTMUDirectPath(pinList,
        tmuFilter,
        TMP_MIN_DIRECT_PATH_VOLTAGE,
        TMP_MAX_DIRECT_PATH_VOLTAGE);
      break;

    case MSD_TMU_BUFFERED_PATH_25V:
      retval = EVm_ConnectTMUBufferedPath(pinList,
        tmuFilter,
        TMP_MIN_BUFFERED_PATH_25V_VOLTAGE,
        TMP_MAX_BUFFERED_PATH_25V_VOLTAGE);
      break;

    case MSD_TMU_BUFFERED_PATH_100V:
      retval = EVm_ConnectTMUBufferedPath(pinList,
        tmuFilter,
        TMP_MIN_BUFFERED_PATH_100V_VOLTAGE,
        TMP_MAX_BUFFERED_PATH_100V_VOLTAGE);
      break;

    default:
      return MSD_BAD_PARAM;
  }
  EVt_delay(TMUCK_TMU_RELAY_DELAY,"",__FILE__,__LINE__);

  return retval;
} // end tmuckConnectPath()


////////////////////////////////////////////////////////////
// tmuckSetCalpot
////////////////////////////////////////////////////////////

// This function sets the calpot for the selected path.
// With the default parameter value (-1),
// sets the calpot to its respective default value
// (i.e. TMP_BUFFERED_PATH_25V_NOM_TRIM or TMP_BUFFERED_PATH_100V_NOM_TRIM)
//
MSD_STATUS tmuckSetCalpot(
  const EV_Pgid& pin,
  MSD_TMU_PATH   tmuPath,
  int            calpotValue
)
{
  MSD_STATUS retval = MSD_OK;
  switch (tmuPath) {

    case MSD_TMU_DIRECT_PATH:
    case MSD_TMU_INDIRECT_PATH:
      return retval; // No calpot to set; return with no EVt_delay()

    case MSD_TMU_BUFFERED_PATH_25V:
      if (calpotValue == -1)
        calpotValue = TMP_BUFFERED_PATH_25V_NOM_TRIM;
      retval = EVm_SetTMUCalpot(pin, MSD_TMU_WIPER_A, calpotValue);
      break;

    case MSD_TMU_BUFFERED_PATH_100V:
      if (calpotValue == -1)
        calpotValue = TMP_BUFFERED_PATH_100V_NOM_TRIM;
      retval = EVm_SetTMUCalpot(pin, MSD_TMU_WIPER_B, calpotValue);
      break;

    default:
      return MSD_BAD_PARAM;

  }
  EVt_delay(TMUCK_TMU_CALPOT_DELAY,"",__FILE__,__LINE__);

  return retval;

} // end tmuckSetCalpot()


// 
// The following functions (connect OVI, level search, OVI Sequence, etc.) are
// (or will in the future be) shared by tmu cal/verify and the tmu checker's
// hysteresis test.
//

void connectOviToTmu(const EV_Pgid& pin)
{
  MSD_STATUS      status;
  const int oviSlot = GETOVISLOT(pin);
  StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);

  // Connect tmu to OVI channel via backplane cal bus
  ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
  ovi->SetRelays(oviSlot, TMUCK_OVI_CHAN,
     OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
  ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
  EVt_delay(TMUCK_OVI_RELAY_DELAY,"",__FILE__,__LINE__);

  // Set the OVI to 0 before switching relays.
  ovi->SetVoltage(oviSlot, TMUCK_OVI_CHAN,
     0.0,
     50.0e-3,
    -50.0e-3,
     VI_RANGE_1A, VI_RANGE_16V);
  ovi->GateOn(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_RELAY_DELAY,"",__FILE__,__LINE__);

  // Disconnect Backplane Analog3/4 from Dut_Analog3/4
  unsigned int sbaSlot = SbaSlotForCageSlot(oviSlot);
  StiSba* pSba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
  pSba->SetAnalogBusRelay(sbaSlot, SBA_RELAY_DUT_ANALOGOUT3, SBA_RELAY_OPEN);
  pSba->SetAnalogBusRelay(sbaSlot, SBA_RELAY_DUT_ANALOGOUT4, SBA_RELAY_OPEN);

  status = EVm_ConnectTMUCalbusToBackplane(pin);
  EVt_delay(TMUCK_TMU_RELAY_DELAY,"",__FILE__,__LINE__);
  if (status != MSD_OK) {
     printf("EVm_ConnectTMUCalbusToBackplane returned %d\n", status);
  }


}

void disconnectOviFromTmu(const EV_Pgid& pin)
{
  MSD_STATUS      status;

  const int oviSlot = GETOVISLOT(pin);
  StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);

  // Disconnect the OVI
  ovi->SetVoltage(oviSlot, TMUCK_OVI_CHAN,
    0.0, 0.050, -0.050,
    VI_RANGE_1A, VI_RANGE_16V);

  ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
  ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
  ovi->SetRelays(oviSlot, TMUCK_OVI_CHAN,
    OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
  ovi->Disconnect(oviSlot, TMUCK_OVI_CHAN);

  status = EVm_DisconnectTMUCalbusFromBackplane(pin);
  EVt_delay(TMUCK_TMU_RELAY_DELAY,
     "TMU Relay Dly", __FILE__, __LINE__);
  if (status != MSD_OK) {
     printf("EVm_DisconnectTMUCalbusFromBackplane returned %d\n", status);
  }

}

// Print failure codes coming from the driver. These should only happen on
// coding errors, so hopefully a user will never see it.
static void printDriverFail (const char *functionName)
{
   // According to K. Graham,there's no stored failure code in the EVm_*
   // drivers, so I can't display it here.  You have to check the MSD_STATUS
   // value after each driver call.
   //                                      -- BJW, 2007-03-20
   printf ("%s: driver call failed. \n", functionName ); 
}

static bool signalMapInitializied = false;
EV_Pgid pgidSignalMap[FXTMU_TOTAL_INPUTS_PER_TESTER];
EV_Pgid pgidTriggerMap[FXTMU_TOTAL_INPUTS_PER_TESTER];

// Initialize the dynamic signal map and trigger map.  They have the same
// mappings as the static maps (e.g. see signalMap[]), but since they are of
// type EV_Pgid, they must be initialized at run time.
void initSignalMap(void)
{
   // A and B pins are signal inputs.  T pins are trigger inputs.
   // Configured pins refer to pins installed in the testhead (or sim).
   // Otherwise, without "configured," it refers to all possible pins (a
   // maximum configuration).
   EV_Pgid         AllConfiguredPins(EV_Pgid::NameToPin("TmuAllPins"));
   EV_Pgid         AllPins(EV_Pgid::NameToPin("zzzTmuAllPins"));
   EV_Pgid         APins(EV_Pgid::NameToPin("zzzTmuAPins"));
   EV_Pgid         TriggerPins(EV_Pgid::NameToPin("zzzTmuTPins"));
   EV_Pgid         ConfiguredAPins(EV_Pgid::NameToPin("TmuAPins"));
   EV_Pgid         ConfiguredTriggerPins(EV_Pgid::NameToPin("TmuTPins"));

   evPinIterator   pinLoop(AllPins);
   evPinIterator   ALoop(APins);
   evPinIterator   TLoop(TriggerPins);
   EV_Pgid         pin;
   EV_Pgid         previous_A_pin;
   unsigned int    i;


   // Initialize the "previous" pin cache. 
   ALoop.Start();
   previous_A_pin = pinLoop.Next();

   // Fill the signal map
   pinLoop.Start();
   for (i = 0, pin = pinLoop.Next(); pinLoop.Done() == false;
        pin = pinLoop.Next(), i++) {
      if (pin.HasIntersection(APins)) {
         previous_A_pin = pin;
      }
      MYASSERT( i < FXTMU_TOTAL_INPUTS_PER_TESTER );
      if (pin.HasIntersection(TriggerPins)) {
         pgidSignalMap[i] = previous_A_pin;
      }
      else {
         pgidSignalMap[i] = pin;
      }
   }

   // Fill the trigger input map
   TLoop.Start();
   for (i = 0, pin = TLoop.Next(); TLoop.Done() == false;
        pin = TLoop.Next(), i += 3) {
      MYASSERT( (i+2) < FXTMU_TOTAL_INPUTS_PER_TESTER );
      pgidTriggerMap[i]   = pin;
      pgidTriggerMap[i+1] = pin;
      pgidTriggerMap[i+2] = pin;
   }

   // Print out the maps for debugging purposes.
#if 0
   if (1) {
      printf("Signal Map:  ");
      for (i=0; i<FXTMU_TOTAL_INPUTS_PER_TESTER; i++) {
         printf("%s  ", EV_Pgid::PgidToName(pgidSignalMap[i]) );
      }
      printf("\n");
      printf("Trigger Map:  ");
      for (i=0; i<FXTMU_TOTAL_INPUTS_PER_TESTER; i++) {
         printf("%s  ", EV_Pgid::PgidToName(pgidTriggerMap[i]) );
      }
      printf("\n");
   }
#endif

   signalMapInitializied = true;
}

void initSignalMap(EV_Pgid AllPins, EV_Pgid APins, EV_Pgid TriggerPins)
{
   evPinIterator   pinLoop(AllPins);
   evPinIterator   ALoop(APins);
   evPinIterator   TLoop(TriggerPins);
   EV_Pgid         pin;
   EV_Pgid         previous_A_pin;
   unsigned int    i;


   // Initialize the "previous" pin cache.
   ALoop.Start();
   previous_A_pin = pinLoop.Next();

   // Fill the signal map
   pinLoop.Start();
   for (i = 0, pin = pinLoop.Next(); pinLoop.Done() == false;
        pin = pinLoop.Next(), i++) {
      if (pin.HasIntersection(APins)) {
         previous_A_pin = pin;
      }
      MYASSERT( i < FXTMU_TOTAL_INPUTS_PER_TESTER );
      if (pin.HasIntersection(TriggerPins)) {
         pgidSignalMap[i] = previous_A_pin;
      }
      else {
         pgidSignalMap[i] = pin;
      }
   }

   // Fill the trigger input map
   TLoop.Start();
   for (i = 0, pin = TLoop.Next(); TLoop.Done() == false;
        pin = TLoop.Next(), i += 3) {
      MYASSERT( (i+2) < FXTMU_TOTAL_INPUTS_PER_TESTER );
      pgidTriggerMap[i]   = pin;
      pgidTriggerMap[i+1] = pin;
      pgidTriggerMap[i+2] = pin;
   }

   // Print out the maps for debugging purposes.
#if 0
   if (1) {
      printf("Signal Map:  ");
      for (i=0; i<FXTMU_TOTAL_INPUTS_PER_TESTER; i++) {
         printf("%s  ", EV_Pgid::PgidToName(pgidSignalMap[i]) );
      }
      printf("\n");
      printf("Trigger Map:  ");
      for (i=0; i<FXTMU_TOTAL_INPUTS_PER_TESTER; i++) {
         printf("%s  ", EV_Pgid::PgidToName(pgidTriggerMap[i]) );
      }
      printf("\n");
   }
#endif

   signalMapInitializied = true;
}

// Level search convergence limits appropriate for each voltage range.
static const double convergeLimits[Range_Count] = {
     342E-6,  // direct   (+/- 2.8V)    1/4 LSB
     342E-6,  // indirect  (+/- 2.8V)   1/4 LSB
    1.83E-3,  //  -5 ...  +25V   1/4 LSB
    7.00E-3,  // -15 ... +100V   1/4 LSB

};

// Abbreviated channel names, without "ch X", for use in the comment string.
// The datalogger prints the channel number automatically.
const char *tmu_input_names[] = { "Invalid chan",
                               "start", 
                               "stop ",
                               "trig " };

const char *tmu_comparator_names[] = { "VOL", "VOH" };
static const int OVI_CHAN = 2;
static bool         g_debug_enable_levelSearchDump  = false;
static const unsigned int STD_DELAY = 3;   // milliseconds



// A file global array used to record & dump level search results upon request.
// 64 is many more entries than needed for a binary search.
struct search_record_t {
   static const unsigned int max_recs = 64;
   unsigned int vote_record[max_recs];
   double       value_record[max_recs];
   unsigned int search_length;
};

// The "first" search is for the older data; second is for the newer data.
static search_record_t  first_search;
static search_record_t  second_search;

static void dumpLevelSearch(void)
{
   printf("First level search record:  \n");
   MYASSERT(first_search.search_length <= first_search.max_recs);
   for (unsigned int j=0; j<first_search.search_length; j++) {
      printf("%8d ", first_search.vote_record[j]);
   }
   printf("\n");
   for (unsigned int j=0; j<first_search.search_length; j++) {
      printf("%8g ", first_search.value_record[j]);
   }
   printf("\n");

   printf("Second level search record:  \n");
   MYASSERT(second_search.search_length <= second_search.max_recs);
   for (unsigned int j=0; j<second_search.search_length; j++) {
      printf("%8d ", second_search.vote_record[j]);
   }
   printf("\n");
   for (unsigned int j=0; j<second_search.search_length; j++) {
      printf("%8g ", second_search.value_record[j]);
   }
   printf("\n");

}

// Program a "step" function from the OVI, using the SBI sequencer.  Set the
// OVI to Max (or Min for a falling edge), then set the OVI to the reference
// level.  We do this to be sure to reset the hysteresis level.  This function
// only programs the pulse; call StiIDriver::StartSequence() to run it. 
void 
setupOVISequence(int tmuSlot, const char *name, int range, double level, int
   rising, int pulse_count)
{
   double max_ovi[Range_Count] = {3.1, 3.1, 16,  16}; // Range of the OVI is +/-16V, but we don't want to send
   double min_ovi[Range_Count] = {-.3, -.3, -6, -16}; // 16V into the direct path.
   int oviSlot = OviSlotForCageSlot(tmuSlot);            // Find the OVI in the same cage as the QTMU
   // Increase wait time, because slower rise times were observed (deduced) on FXTMP, as
   // compared to QTMU.
   const int wait = 200;
   double reset_level = (!rising) ? max_ovi[range] : min_ovi[range];

#if PARALLEL_CAL
   // 150 mA -- because there are 2 termination resistors in the circuit
   double Ilimit = 150.0e-3;
#else
   double Ilimit = 100.0e-3;   // 100 mA
#endif

   // Select the lowest Voltage range which can handle
   // both voltages without range switching
   // (as opposed to 2 separate autorange decisions).
   double maxVoltage = fabs(level);
   if (fabs(reset_level) > maxVoltage)
     maxVoltage = fabs(reset_level);
   VI_RANGES vRange = ViFindVRangeEnum(oviSlot, maxVoltage);
   // double vRangeValue = ViGetRangeValue(vRange);
   // printf("Selected vRange = %gV for %gV to %gV swing\n", 
   //   vRangeValue, reset_level, level);

   //
   // Record OVI sequenceXS
   StiIDriver::ClearSequencer();
   StiIDriver::StartSequenceRecording(name);
   for (int counter = 0; counter < pulse_count; counter++)
   {
       // Increase Ilimit, because current limiting was observed on FXTMP in
       // the 25V and 100V ranges.   BJW, 2007-06-11.
      ViSetVoltage(oviSlot, OVI_CHAN, reset_level,
        Ilimit, -1*Ilimit, VI_RANGE_16V, VI_RANGE_AUTO, VI_BAND_DEFAULT);
      StiIDriver::WaituSec(wait);
      ViSetVoltage(oviSlot, OVI_CHAN, level,
        Ilimit, -1*Ilimit, VI_RANGE_16V, VI_RANGE_AUTO, VI_BAND_DEFAULT);
      StiIDriver::WaituSec(wait);
   }

#if 0
   g_ovi_level = level;
#endif

   StiIDriver::EndSequenceRecording();
}

// Start a measurement and test to see if it completed
static int getTMUMeasured(unsigned int input, int wait_count)
{
   ev_multi_int32 done = 0;
   int iDone = 0;
   int counter = 0;
   bool rval = 0;
   ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES) );
   ev_SiteIterator sIter (sites );

   // convert to zero-based input ID.
   unsigned int zbInput = input - firstFxtmuInstance();
   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE; // detect reset

   // Do the TMU measurement. We don't care about the results, only if a
   // measurement was successfully taken. A successful measurement
   // indicates the comparator was in the passing range.  The
   // success/failure of the measurement is the basis of binary search.
   // And, since no levels / muxes have changed, no post-start delay is
   // necessary.  The only purpose here is to clear the "done" flag for
   // multiple votes.
   rval |= ((EVm_TMUStart()) != MSD_OK);
   //StiIDriver::WaitmSec(STD_DELAY);
   BreakInTest::create()->now("Break before getting TMU Measurement");

   // Read TMU Result
   while (!iDone && counter++ < wait_count)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return false;
      if (EVt_CONNECTED_TO_TESTER) {
          if (isFxtmuTriggerInput(input)) {
            // functions EVm_ConnectTMUBufferedPath and
            // EVm_TMUMeasurementStatus are not available yet, AND also not in
            // Son Tran's initial spec document.
            rval |= (EVm_TMUTriggerStatus (pgidSignalMap[zbInput], done) != MSD_OK);
            // always single-site for diags
            int site = sIter.Start();
            {
               iDone = done.GetValue(site);   // site number
            }

         }
         else {   // is not a trigger input
            float timeout = 0.00001;   // seconds??
            MSD_STATUS sts = EVm_TMUWait(timeout);
            switch (sts) {
            case MSD_OK:
               iDone = 1;
    break;           
            case MSD_TIMEOUT:
    break;
    default:
               rval |= sts;
               break;
  }
         }
      }
      else {
         // simulation
         iDone = 1;
      }
      StiIDriver::WaituSec(1);
   }
   if (rval)
      printDriverFail ("getTMUMeasured");

   return ((iDone) ? 1 : 0); // return pass / failed result
}

// Get the current state of the comparators. Note that which comparator you
// are actually looking at will be determined by the input mux. Take care how
// it is set up.
static bool getComparatorStatus (int input, int comparator)
{

   ev_multi_int32 state;
   int iState;
   bool rval = 0;
   ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES) );
   ev_SiteIterator sIter (sites );

   // convert to zero-based input ID.
   unsigned int zbInput = input - firstFxtmuInstance();
   // The input arg should be simply pgid, not a re-mapped pgid.  However, it
   // doesn't really matter, because EVm_ReadTMUComparatorState() returns the
   // state of all three comparators for the selected TMU.
   rval |= (EVm_ReadTMUComparatorState(pgidSignalMap[zbInput], state) != MSD_OK);
   // always single-site for diags
   int site = sIter.Start();
   {
      iState = state.GetValue(site);   // site number
      iState = iState >> 4;
#if 0
      if (getenv("ev_TMUinvertComp") != 0) {
         iState = ~iState;   // Temporary -- due to missing ECO rework
      }
#endif

   }

   if (rval)
      printDriverFail ("getComparatorStatus");

   if (isFxtmuTriggerInput(input)) {
      return (iState & 0x1);
   }
   if (comparator == Comp_Start) {
      return (iState & 0x2);
   }
   if (comparator == Comp_Stop) {
      return (iState & 0x4);
   }
	 return 0;   // should not reach this line.
}

// Run an OVI sequence to trip the compare hysteresis from the right
// direction, then read the comparator output.
static int getCompStatus(int input, int comparator, const char *seqName)
{

   // SPR 132308:  Force all bus writes to flush before starting the SBI
   // sequencer.  This ensures that the TMU measurement starts before the OVI
   // sequence starts, and also avoids bus access violations.
   int error_code;
   int *errptr = &error_code;
   int dummy_rd = tr_read_int(TPA_0, TSTCA, ~0, errptr);

   StiIDriver::StartSequence(seqName);
   StiIDriver::WaitForSequencer();
   StiIDriver::AbortSequence();
#if 0
   double Vmeas = OviMeasureVoltage((g_crate*32 + 2));
   if ((fabs(Vmeas) > fabs(g_ovi_level*1.02)) ||
       (fabs(Vmeas) < fabs(g_ovi_level*0.98)))
   {
      printf("Warning:  OVI Voltage out of range!  Is %g, expect = %g\n",
            Vmeas, g_ovi_level);
   }
#endif

   return (getComparatorStatus (input, comparator) ? 1 : 0);
}

// Binary search a comparator to find the transition between successful
// measurements and failed measurements.  This will be the level to which we
// have programmed out OVI pulse, so the comparator level ends up the 
// same as the OVI reference level.
// TODO:  enhance this to work in simulation.
bool
level_search(const EV_Pgid& pgid, int comparator,
    int range, int invert, double ref_level, bool useSelfTest, double
    high_limit, double low_limit, double &midpoint, const char *seqName,
    unsigned int averaging, int wait_count)
{
   const double ConvergeLimit = convergeLimits[range];
   double high = high_limit, low = low_limit;
   int rval = 0;
   int counter ;
   const bool DebugOutput = false;

   if (signalMapInitializied == false) {
      initSignalMap();
   }

   unsigned int input = pgid.GetTCNum();
   //TODO:  make this assert work with both hi & lo level search in AC compensation cal.
   //assert (low_limit < high_limit);

   // Copy the more recent search record into the first_search (older) record.
   memcpy(&first_search, &second_search, sizeof (first_search));

   second_search.search_length = 0;   // search loop iteration count

   while (fabs (high - low) > ConvergeLimit)  
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE; // detect reset

      midpoint = (high + low) / 2.0;                                // test level for this iteration of search
      //TODO: make these asserts work with both hi & lo level search in AC compensation cal.
      //MYASSERT (midpoint < high_limit);
      //MYASSERT (midpoint > low_limit);

      //
      // program test level into comparator
      if (isFxtmuTriggerInput(input)) {
         EVm_SetTMUVtrig (pgid, midpoint);
         EVm_ApplyTMUTriggerLevels(pgid);
      }
      else
      {
         EVm_SetTMUVoh (pgid, midpoint);
         EVm_SetTMUVol (pgid, midpoint);
         EVm_ApplyTMUSignalLevels(pgid); 
      }
      StiIDriver::WaitmSec(STD_DELAY);

      // Do the TMU measurement. We don't care about the results, only if a
      // measurement was successfully taken. A successful measurement
      // indicates the comparator was in the passing range.  The
      // success/failure of the measurement is the basis of binary search.
      rval |= ((EVm_TMUStart()) != MSD_OK); // Asserts Voh/Vol levels
      //StiIDriver::WaitmSec(STD_DELAY);

      counter = 0;
      //const int averaging = 5; // This is now assigned in ::Execute
      for (int averaging_idx = 0; averaging_idx < averaging; averaging_idx++)
      {
         if (useSelfTest) {
            counter += getTMUMeasured(input, wait_count);
         }
         else {
            counter += getCompStatus(input, comparator, seqName);
         }
      }
      bool failed_measurement = (counter > averaging/2);
      if (!EVt_CONNECTED_TO_TESTER)                                         // Simulation mode results
         failed_measurement = ((midpoint < (high_limit + low_limit)/2) ^ (comparator == Comp_Start));

      if (failed_measurement)
         low = midpoint;
      else
         high = midpoint;

      MYASSERT(second_search.search_length <= second_search.max_recs);
      second_search.vote_record[second_search.search_length]    = counter;
      second_search.value_record[second_search.search_length++] = midpoint;
   } // while binary search

   bool passed = fabs (midpoint - low_limit) > 2*ConvergeLimit && fabs (midpoint - high_limit) > 2*ConvergeLimit;
   if (rval)
      printDriverFail ("level_search");

   if ((passed == false) && (DebugOutput)) {
      printf("level_search failed:  result, high, low = %g %g %g\n", 
         midpoint, high_limit, low_limit);
   }
   if ((passed == false)) {
      if (g_debug_enable_levelSearchDump) {
         dumpLevelSearch();
      }
   }

   if (DebugOutput) {
      printf ("level_search result = %g, comp %d rng %d inv %d ref %g counter %d\n", 
              midpoint, comparator, range, invert, ref_level, counter);
   }

   return (passed && !rval);
}




////////////////////////////////////////////////////////////
// Default implementation.
// Sets the calpot (to the value specified in the constructor)
// Connects the pin to the internal CalBus

bool TmbdPinIteratorTest::ConnectPin(const EV_Pgid& pin)
{
  int status = 0;
  status |= tmuckSetCalpot(pin, m_path, m_calpot);
  status |= tmuckConnectPath(pin, m_path, m_filter);
  status |= EVm_ConnectTMUCalBusPath(pin);
  EVt_delay(TMUCK_TMU_RELAY_DELAY,"",__FILE__,__LINE__);
  return (status != 0);

}; // end TmbdPinIteratorTest::ConnectPin()

////////////////////////////////////////////////////////////
// Default implementation.
// Sets the calpot back to the default value,
// Disconnects the TMU pin from the internal cal bus
bool TmbdPinIteratorTest::DisconnectPin(const EV_Pgid& pin)
{
  int status = 0;
  status |= EVm_DisconnectTMUPath (pin);
  EVt_delay(TMUCK_TMU_RELAY_DELAY,"",__FILE__,__LINE__);
  status |= tmuckSetCalpot(pin, m_path, -1);

  return (status != 0);

} // end TmbdPinIteratorTest::DisconnectPin()


///////////////////////////////////////////////////////////
// TmbdOviTest::DisconnectPin()
// Restore force-voltage mode to avoid I v.s. V messages
bool TmbdOviTest::DisconnectPin(const EV_Pgid& pin)
{
  int status = 0;
  const int oviSlot = GETOVISLOT(pin);
  StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  ovi->SetVoltage(oviSlot, TMUCK_OVI_CHAN,
     0.0,
     50e-3,
    -50e-3);
  ovi->GateOn(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_SETTLING_DELAY,"",__FILE__,__LINE__);

  ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_GATE_DELAY,"",__FILE__,__LINE__);
  status |= TmbdPinIteratorTest::DisconnectPin(pin);

  return (status != 0);

} // end TmbdOviTest::DisconnectPin()


////////////////////////////////////////////////////////////
// Default implementation.
// Connects the board's internal Calbus to the backplane,
// and connects the OVI to the backplane

bool TmbdPinIteratorTest::ConnectBoard(const EV_Pgid& pinList)
{
  int status = 0;
  StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);

  int prevSlot = -1;
  evPinIterator   pinLoop(pinList);
  pinLoop.Start();
  EV_Pgid         pin = pinLoop.Next();

  for (; !pinLoop.Done(); pin = pinLoop.Next())
  {
    const int loopSlot = GETTMUSLOT(pin);
    if (prevSlot != loopSlot)
    {
      status |= EVm_ConnectTMUCalbusToBackplane(pin);
      const int oviSlot = GETOVISLOT(pin);
      ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
      ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
      ovi->ConnectAnalog(oviSlot, TMUCK_OVI_CHAN, VI_REMOTE);
      ovi->SetRelays(oviSlot, TMUCK_OVI_CHAN, VI_RELAY_CLOSE, VI_RELAY_CALIBRATION);
      prevSlot = loopSlot;

    } // end if (prevSlot)
  } // end for (pinLoop)

  // Set Prescale to "pass through" (bypass the divider)
  EVm_SetTMUClkDiv(1);

  double delay = TMUCK_OVI_RELAY_DELAY;
  if (delay < TMUCK_TMU_RELAY_DELAY)
    delay = TMUCK_TMU_RELAY_DELAY;;
  EVt_delay(delay,"",__FILE__,__LINE__);
  return (status != 0);

} // end TmbdPinIteratorTest::ConnectBoard(pinList)

bool TmbdPinIteratorTest::DisconnectBoard(const EV_Pgid& pinList)
{
  int status = 0;
  StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  StiSba *sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);

  int prevSlot = -1;
  evPinIterator   pinLoop(pinList);
  pinLoop.Start();
  EV_Pgid         pin = pinLoop.Next();

  for (; !pinLoop.Done(); pin = pinLoop.Next())
  {
    const int loopSlot = GETTMUSLOT(pin);
      if (prevSlot != loopSlot)
      {
        const int oviSlot = GETOVISLOT(pin);
        ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
        ovi->SetRelays(oviSlot, TMUCK_OVI_CHAN, VI_RELAY_OPEN, VI_RELAY_CALIBRATION);
        ovi->Disconnect(oviSlot, TMUCK_OVI_CHAN);
        sba->SetAnalogBusRelay(loopSlot, SBA_RELAY_DUT_ANALOGOUT3, SBA_RELAY_OPEN);
        sba->SetAnalogBusRelay(loopSlot, SBA_RELAY_DUT_ANALOGOUT4, SBA_RELAY_OPEN);

        status |= EVm_DisconnectTMUCalbusFromBackplane(pin);

        prevSlot = loopSlot;

      } // end if (prevSlot)
  } // end for (pinLoop)

  // Restore Prescale back to "pass through" (bypass the divider)
  EVm_SetTMUClkDiv(1);

  double delay = TMUCK_OVI_RELAY_DELAY;
  if (delay < TMUCK_TMU_RELAY_DELAY)
    delay = TMUCK_TMU_RELAY_DELAY;;
  EVt_delay(delay,"",__FILE__,__LINE__);
  return (status != 0);

} // end TmbdPinIteratorTest::DisconnectBoard(pinList)


///////////////////////////////////////////////////////////
// This is the generic Pin loop that is common
// to all tests the TmbdPinIteratorTest class.
//
bool TmbdPinIteratorTest::TestPinGroup(const EV_Pgid& pinGroup)
{
  EVm_InitTMU();
  DisconnectBoard(pinGroup);

  evPinIterator   pinLoop(pinGroup);
  pinLoop.Start();
  boolean testStatus = TRUE;

  int prevSlot = -1;
  m_pin = pinLoop.Next();
  while (!pinLoop.Done())
  {
    if (tr_sp->reset_flag != EVs_RUN_MODE) break;

    m_pinPassed = true;
    m_chan = getTmuChannel(m_pin);
    m_slot = GETTMUSLOT(m_pin);
    if (m_slot != prevSlot)
    {
      ConnectBoard(m_pin);
    }

    SetTestID(0);
    ConnectPin(m_pin);

    testStatus &= TestPin();

    DisconnectPin(m_pin);
    prevSlot = m_slot;
    EV_Pgid prevPin = m_pin;
    m_pin = pinLoop.Next();
    m_slot = GETTMUSLOT(m_pin);
    if (m_slot != prevSlot)
    {
      DisconnectBoard(prevPin);
    }

  } // end while (!pinLoop.Done())

  DisconnectBoard(pinGroup);
  return testStatus;

} // end TmbdPinIteratorTest::TestPinGroup()


///////////////////////////////////////////////////////////

void TmbdPinIteratorTest::LogResult(int status, double measVal)
{
  SetPinDescription();
  double tgtVal = (m_minLimit+m_maxLimit)/2.0;
  if ( !EVt_CONNECTED_TO_TESTER) {
    measVal = tgtVal;
  }
  if (status)
  {
    m_Logger.setUnit(' ');
    m_Logger.setLower (0.0);
    m_Logger.setTarget(0.0);
    m_Logger.setUpper (0.0);
    SetTestID(999);
    // Report timeout failure (SPR 116205)
    char *errorString = getTmuErrorString(status);
    m_pinPassed &= m_Logger.between(DCV::SlotChannel{m_slot, m_chan}, (double) status, errorString);
    // Datalog measurement after timeout as 0.0 (SPR 116205)
    measVal = 0.0;
  }
  
  m_Logger.setUnit(m_units);
  m_Logger.setLower(m_minLimit);
  m_Logger.setTarget(tgtVal);
  m_Logger.setUpper(m_maxLimit);
  SetTestID(0);

  m_pinPassed &= m_Logger.between(DCV::SlotChannel{m_slot, m_chan}, measVal, m_pinDesc);

} // end TmbdPinIteratorTest::LogResult()


// Intended for logging statistical variance (standard deviation, actually,
// but we call it variance in the log text).
void TmbdPinIteratorTest::LogVariance(double v, double min, double max)
{
  SetPinDescription();
  double tgtVal = (min+max)/2.0;
  if ( !EVt_CONNECTED_TO_TESTER) {
    v = tgtVal;
  }
  
  m_Logger.setUnit('S');
  m_Logger.setLower(min);
  m_Logger.setTarget(tgtVal);
  m_Logger.setUpper(max);
  SetTestID(20000);

  std::ostringstream buff;
  buff << "Variance " <<  m_pinDesc;
  m_pinPassed &= m_Logger.between(DCV::SlotChannel{m_slot, m_chan}, v, buff.str().c_str());

} // end TmbdPinIteratorTest::LogResult()

// This version of LogResult takes a testIDoffset as input argument, so it can log
// two types of data with different limits.
// testIDoffset:  0 == normal measurement, 1 == expecting timeout
void TmbdPinIteratorTest::LogDualResult(unsigned int testIDoffset, int status, double measVal)
{
  SetPinDescription();
  double tgtVal = (m_minLimit+m_maxLimit)/2.0;
  if ( !EVt_CONNECTED_TO_TESTER) {
    measVal = tgtVal;
  }
  if (status)
  {
    m_Logger.setUnit(' ');
    m_Logger.setLower (0.0);
    m_Logger.setTarget(0.0);
    m_Logger.setUpper (0.0);
    SetTestID(999);
    // Report timeout failure (SPR 116205)
    char *errorString = getTmuErrorString(status);
    m_pinPassed &= m_Logger.between(DCV::SlotChannel{m_slot, m_chan}, (double) status, errorString);
    // Datalog measurement after timeout as 0.0 (SPR 116205)
    measVal = 0.0;
  }
  
  m_Logger.setUnit(m_units);
  m_Logger.setLower(m_minLimit);
  m_Logger.setTarget(tgtVal);
  m_Logger.setUpper(m_maxLimit);
  // shift testIDoffset left to allow room for unique channel / slot info in the
  // datalogger.
  SetTestID(testIDoffset * 10000);

  m_pinPassed &= m_Logger.between(DCV::SlotChannel{m_slot, m_chan}, measVal, m_pinDesc);

} // end TmbdPinIteratorTest::LogDualResult()

///////////////////////////////////////////////////////////
// This is a generic Test method which uses the Ovi
// to force current and measure voltage.
// Class definition is in tmuDatalog.h
//

bool TmbdOviForceIMeasureV::TestPin()
{
  const int oviSlot = GETOVISLOT(m_pin);

  StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  ovi->SetCurrent(oviSlot, TMUCK_OVI_CHAN,
     m_oviForce,
     m_oviClamp,
    -m_oviClamp);
  ovi->GateOn(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_SETTLING_DELAY,"",__FILE__,__LINE__);

  double measVal = 0.0;
  ovi->MeasureVoltage(oviSlot, TMUCK_OVI_CHAN, &measVal);
  measVal -= m_measOffset;

  LogResult(0, measVal);

  if (!m_pinPassed) {
    // BreakOnFail::create()->now(m_pinDesc);
  }
  else {
    BreakInTest::create()->now(m_pinDesc);
  }

  return (!m_pinPassed);

} // end TmbdOviForceIMeasureV::TestPin()


///////////////////////////////////////////////////////////
// Constructor for the TmbdOviFVMI class.
// Class definition is in tmuDatalog.h

TmbdOviFVMI::TmbdOviFVMI(
  const char*    desc,
  MSD_TMU_PATH   tmuPath,
  MSD_TMU_FILTER tmuFilter,
  int            tmuCalpot,
  double         minLimit,
  double         maxLimit,
  double         force,
  double         clamp
) : TmbdOviTest(
 /* char*          desc,             */ desc,
 /* char           units,            */ 'A',
 /* MSD_TMU_PATH   tmuPath,          */ tmuPath,
 /* MSD_TMU_FILTER tmuFilter,        */ tmuFilter,
 /* int            tmuCalpot,        */ tmuCalpot,
 /* double         minLimit,         */ minLimit,
 /* double         maxLimit,         */ maxLimit,
 /* double         force,            */ force,
 /* double         clamp,            */ clamp,
 /* double         measurementOffset */ 0.0)
{
};


///////////////////////////////////////////////////////////
// This is a generic Test method which uses the Ovi
// to force voltage and measure current.
// Class definition is in tmuDatalog.h

bool TmbdOviFVMI::TestPin()
{
  const int oviSlot = GETOVISLOT(m_pin);

  StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  ovi->SetVoltage(oviSlot, TMUCK_OVI_CHAN,
     m_oviForce,
     m_oviClamp,
    -m_oviClamp);
  ovi->GateOn(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_SETTLING_DELAY,"",__FILE__,__LINE__);

  double measVal = ovi->MeasureAverageCurrent(oviSlot, TMUCK_OVI_CHAN, 30);
  measVal -= m_measOffset;

  LogResult(0, measVal);

  if (!m_pinPassed) {
    BreakOnFail::create()->now(m_pinDesc);
  }
  else {
    BreakInTest::create()->now(m_pinDesc);
  }

  return (!m_pinPassed);

} // end TmbdOviFVMI::TestPin()


///////////////////////////////////////////////////////////
// TestID    Calpot setting
// ------    --------------
//    1               0
//  10001       nominal
//  20001           255
void TmbdOviFVMI::SetTestID(int offset)
{
  // TestID's are incremented by 1, to separate them from historical STDF files
  // which used TmbdOviForceIMeasureV for the same test.
  offset++;
  if (m_calpot == 255)
    offset += 20000;
  else if (m_calpot > 0)
    offset += 10000;
  TmbdPinIteratorTest::SetTestID(offset);

}; // end TmbdOviFVMI::SetTestID()


///////////////////////////////////////////////////////////
// TmbdFunctionTest::TestPin()
//   Performs a Frequency test to check the path

bool TmbdFunctionTest::TestPin()
{
  EV_Pgid signal_pin = tmuckGetTmuSignalPin(m_pin);
  EV_Pgid arm_pin = getTmuArmPin(m_pin);

  int status = 0;
  status |= EVm_SetTMUFrequencyMeasure(signal_pin, m_startEdge, m_CAPTURED_EVENTS);
  status |= EVm_SetTMUClkDiv(1 << m_prescaler);
  if (IS_TRIGGER(m_pin))
    status |= EVm_SetTMUArm(m_ArmType, FALSE, m_startEdge, m_pin);
  else
  {
    status |= EVm_SetTMUArm(m_ArmType, FALSE, m_startEdge, arm_pin );
  }

  status |= EVm_StartTMUSelfTestWaveform(signal_pin,
    m_selfTestRange, m_selfTestPeriod, m_selfTestPulse, 0);
  EVt_delay(TMUCK_TMU_START_SELFTEST_DELAY,"",__FILE__,__LINE__);

  status |= EVm_TMUStart();
  EVt_delay(TMUCK_TMU_START_SELFTEST_DELAY,"",__FILE__,__LINE__); // Adding more delays to settle.
  EVt_delay(m_testDelay,"",__FILE__,__LINE__);

  // Allow additional time for the TMU to process the data
  status |= EVm_TMUWait(TMUCK_TMU_DELAY);
  ev_multi_float results[1];
  if (EVt_CONNECTED_TO_TESTER) {
    status |= EVm_GetTMUMeasurements(signal_pin, results);
  }

  LogResult(status, results[0]);

  if (!m_pinPassed) {
    BreakOnFail::create()->now(m_pinDesc);
  }
  else {
    BreakInTest::create()->now(m_pinDesc);
  }

  return (!m_pinPassed);

} // end TmbdFunctionTest::TestPin()


///////////////////////////////////////////////////////////
// This is the Pin loop that is common
// to all TmbdFunction tests using the selftest generator
// Used in:
//   Connectivity tests (Direct, Indirect, 25V, and 100V)
//
bool TmbdFunctionTest::TestPinGroup(const EV_Pgid& pinGroup)
{
  EVm_InitTMU();

  bool testStatus = TRUE;

  // SPR 123976:  apply nominal TMU cal factors before running any tests that
  // are sensitive to variations in comparator levels, such as the pulse width
  // test.
  MSD_STATUS  msd_status = EVm_SetTMUNominalCalFactors();
  if (msd_status != MSD_OK) {
	 printf("EVm_SetTMUNominalCalFactors returned %d\n", msd_status);
	 testStatus = FALSE;
  }

  DisconnectBoard(pinGroup);

  int firstFilter = MSD_TMU_FILTER_100KHZ;
  int lastFilter  = MSD_TMU_FILTER_10MHZ;
  if (m_numParams == 1)
    lastFilter = firstFilter;
  if (m_path == MSD_TMU_DIRECT_PATH)
    firstFilter = lastFilter = MSD_TMU_FILTER_NONE;
  for (int filter = firstFilter; filter <= lastFilter; filter++)
  {
    m_filter         = (MSD_TMU_FILTER) filter;
    m_selfTestPeriod = m_testParams[m_filter].selfTestPeriod;
    m_selfTestPulse  = m_testParams[m_filter].selfTestPulse;
    m_minLimit       = m_testParams[m_filter].minLimit;
    m_maxLimit       = m_testParams[m_filter].maxLimit;

    // Allow 110% of the waveform acquire time
    // Acquire time includes 2 extra events, one for Arm, one for stop
    m_testDelay = 1.1 * (30e-9 * (m_selfTestPeriod+1) * (m_CAPTURED_EVENTS + 2));

    evPinIterator   pinLoop(pinGroup);
    pinLoop.Start();

    int prevSlot = -1;
    m_pin = pinLoop.Next();
    while (!pinLoop.Done())
    {
      if (tr_sp->reset_flag != EVs_RUN_MODE) break;

      m_pinPassed = true;
      m_chan = getTmuChannel(m_pin);
      m_slot = GETTMUSLOT(m_pin);
      if (m_slot != prevSlot)
      {
        ConnectBoard(m_pin);
      }

      SetTestID(0);
      ConnectPin(m_pin);
      
	  // TODO:  make this ConnectPin() conditional:  it should occur only for
	  // tests which actually need a trigger pin.
       EV_Pgid arm_pin = getTmuArmPin(m_pin);
      ConnectPin(arm_pin);
 
      EVm_SetTMUMuxMode(m_muxMode);
      EVm_SelectTMUInput(MSD_TMU_PIN_INPUT);

      testStatus &= TestPin();

      DisconnectPin(m_pin);
	  // TODO:  also make conditional; see above.
      DisconnectPin(arm_pin);      
      
      prevSlot = m_slot;
      EV_Pgid prevPin = m_pin;
      m_pin = pinLoop.Next();
      m_slot = GETTMUSLOT(m_pin);
      if (pinLoop.Done() || (m_slot != prevSlot))
      {
        DisconnectBoard(prevPin);
      }

    } // end while (!pinLoop.Done())
  } // end for (filter)

  DisconnectBoard(pinGroup);
  return testStatus;

} // end TmbdFunctionTest::TestPinGroup()


bool TmbdFunctionTest::ConnectPin(const EV_Pgid& pin)
{
  int status = 0;
  status |= EVm_StopTMUSelfTestWaveform(pin);
  EVt_delay(TMUCK_TMU_START_SELFTEST_DELAY,"",__FILE__,__LINE__);
  status |= tmuckSetCalpot(pin, m_path, m_calpot);
  status |= tmuckConnectPath(pin, m_path, m_filter);
  status |= EVm_ConnectTMUCalBusPath(pin);
  EVt_delay(TMUCK_TMU_RELAY_DELAY,"",__FILE__,__LINE__);

  if (isStart(pin) || isStop(pin))
  {
    status |= EVm_SetTMUVol            (pin, m_Vol);
    status |= EVm_SetTMUVolHyst        (pin, m_VolHyst);
    status |= EVm_SetTMUVoh            (pin, m_Voh);
    status |= EVm_SetTMUVohHyst        (pin, m_VohHyst);
    status |= EVm_ApplyTMUSignalLevels (pin);
  }
  else
  {
    status |= EVm_SetTMUVtrig          (pin, m_Vtrig);
    status |= EVm_SetTMUVtrigHyst      (pin, m_VtrigHyst);
    status |= EVm_ApplyTMUTriggerLevels(pin);
  }
  return (status != 0);

} // end TmbdFunctionTest::ConnectPin(pin)


bool TmbdFunctionTest::DisconnectPin(const EV_Pgid& pin)
{
  int status = 0;
  status |= tmuckSetCalpot(pin, m_path, TMUCK_CALPOT_USE_DEFAULT);
  status |= EVm_StopTMUSelfTestWaveform(pin);
  EVt_delay(TMUCK_TMU_START_SELFTEST_DELAY,"",__FILE__,__LINE__);
  status |= EVm_SetTMUClkDiv(1);
  status |= EVm_DisconnectTMUPath (pin);
  EVt_delay(TMUCK_TMU_RELAY_DELAY,"",__FILE__,__LINE__);
  return (status != 0);

} // end TmbdFunctionTest::DisconnectPin(pin)


////////////////////////////////////////////////////////////

bool TmbdTrigFunctionTest::ConnectPin(const EV_Pgid& trigpin)
{
  int status = 0;
  status |= TmbdFunctionTest::ConnectPin(trigpin);
  EV_Pgid a_pin = tmuckGetTmuSignalPin(trigpin);
  status |= TmbdFunctionTest::ConnectPin(a_pin);
  return (status != 0);
}


////////////////////////////////////////////////////////////

bool TmbdTrigFunctionTest::DisconnectPin(const EV_Pgid& trigpin)
{
  int status = 0;
  status |= TmbdFunctionTest::DisconnectPin(trigpin);
  EV_Pgid a_pin = tmuckGetTmuSignalPin(trigpin);
  status |= TmbdFunctionTest::DisconnectPin(a_pin);
  return (status != 0);
}


///////////////////////////////////////////////////////////

void TmbdPinIteratorTest::SetTestID(int offset)
{
  offset += 100000 * m_path;      // 7 possible path values
  // Note:  If m_path == 5, that could cause an overlapping test ID with
  // m_muxMode in TmbdFunctionTest::SetTestID; however, m_path == 5 is 
  // MSD_TMU_BUFFERED_PATH which is currently not used in the tmu checker.

  offset +=   2000 * m_filter;    // 5 possible filter values
  
  // SPR 123976:  For certain tests (e.g. Rise/Fall time), add an offset for
  // TMU input number (start, stop, or trig).  Empirical data have shown that
  // different channels do group differently in the histograms.
  if (m_testIDbyChannel && isStop(m_pin)) {
     offset += 50000;
  }
  else if (m_testIDbyChannel && IS_TRIGGER(m_pin)) {
     offset += 60000;
  }

  SetPinDescription();
  m_Logger.setTestID(offset);
};

///////////////////////////////////////////////////////////
// TestID    Calpot setting
// ------    --------------
//    0               0
//  10000       nominal
//  20000           255
void TmbdOviForceIMeasureV::SetTestID(int offset)
{
  if (m_calpot == 255)
    offset += 20000;
  else if (m_calpot > 0)
    offset += 10000;
  TmbdPinIteratorTest::SetTestID(offset);

}; // end TmbdOviForceIMeasureV::SetTestID()


void TmbdFunctionTest::SetTestID(int offset)
{
  offset += 500000 * m_muxMode;      // 2 possible mux mode values (on/off)
  offset +=  10000 * m_prescaler;    // 5 possible pre-scaler values
  offset +=   1000 * m_startEdge;    // 2 possible start edge values (rise/fall)

  TmbdPinIteratorTest::SetTestID(offset);
};


///////////////////////////////////////////////////////////

void TmbdPinIteratorTest::SetPinDescription(char *)
{
  strcpy(m_pinDesc, m_testDesc);
}

void TmbdFunctionTest::SetPinDescription(char *modifier)
{
  // Example:
  // Indirect Filter:100KHz ArmOn:CPU RisingEdge 8.33MHz Frequency

  strcpy(m_pinDesc, tmuck_path_name[m_path]);
  strcat(m_pinDesc, " ");

  if (m_path != MSD_TMU_DIRECT_PATH)
  {
    char filtStr[64];
    sprintf(filtStr, "%-6s ", Tmbd_filter_names[m_filter]);
    strcat(m_pinDesc, filtStr);
  }

  if (m_ArmType != MSD_TMU_ARM_IMMEDIATELY)
  {
    strcat(m_pinDesc, tmuck_Arm_name[m_ArmType]);
    strcat(m_pinDesc, " ");
  }

  strcat(m_pinDesc, Tmbd_edge_name[m_startEdge]);
  strcat(m_pinDesc, "Edge ");

  if (m_muxMode)
  {
    strcat(m_pinDesc, "Muxmode ");
  }

  if (modifier && *modifier)
  {
    strcat(m_pinDesc, modifier);
    strcat(m_pinDesc, " ");
  }

  if (m_CAPTURED_EVENTS > 1)
  {
    char sample_string[32];
    sprintf(sample_string, "#Samples:%d ", m_CAPTURED_EVENTS);
    strcat(m_pinDesc, sample_string);
  }

  if (m_skipEvents > 0)
  {
    char sample_string[32];
    sprintf(sample_string, "#Skip:%d ", m_skipEvents);
    strcat(m_pinDesc, sample_string);
  }

  if (m_prescaler != 0)
  {
    char prescaler_string[32];
    sprintf(prescaler_string, "prescaler:%d ", 1 << m_prescaler);
    strcat(m_pinDesc, prescaler_string);
  }

  //strcat(m_pinDesc, m_testDesc);
  strcpy(&m_pinDesc[strlen(m_pinDesc)], m_testDesc);

} // end TmbdFunctionTest::SetPinDescription()


////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
// This copies the result from cadence part of the checker
// (i.e. the TMUTests module in tmu_ck.tp)
// to the summary produced by the Dcv Datalogger.
// This is done by passing the result to the DiagCriteria class.
tm_rslt tmuDatalog::Execute( void )
{
  DiagCriteriaInt Logger;
  Logger.displayTestTitle("tmu_ck: Result of TMU Digital Tests");

  Logger.setDisplayType(SlotChanDisplay);
  Logger.setChansPerSlot(TMUCK_DLOG_CHANS_PER_SLOT);
  Logger.setTestIDIncrement(0);
  Logger.setErrorPresent();
  Logger.set(DecimalFormat);
  Logger.setAttributeColumnWidth(0);

  Logger.setTarget(PASS);
  Logger.setLower(PASS);
  Logger.setUpper(PASS);
  Logger.setUnit('\0');

  Logger.equal(0, 0, result_from_cadence, "Result of TMU Digital Tests");

  return Logger.getTestResult();

} // tmuDatalog::Execute */

//------------------------------------------------------------------------------
void tmuDatalog::MakeReady( EVt_MethodStages  )
{
} // tmuDatalog::MakeReady */

//------------------------------------------------------------------------------
void tmuDatalog::StartUp( void )
{
} // tmuDatalog::StartUp */

//------------------------------------------------------------------------------
boolean tmuDatalog::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // tmuDatalog::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue tmuDatalog::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // tmuDatalog::RTParamCheck */

//------------------------------------------------------------------------------
void tmuDatalog::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // tmuDatalog::Reset */

//------------------------------------------------------------------------------
void tmuDatalog::Release( void )
{
} // tmuDatalog::Release */

//------------------------------------------------------------------------------
void tmuDatalog::Help( void )
{
} // tmuDatalog::Help */

//------------------------------------------------------------------------------
void tmuDatalog::ProgramLoad( void )
{
} // tmuDatalog::ProgramLoad */

//------------------------------------------------------------------------------
void tmuDatalog::ProgramUnLoad( void )
{
} // tmuDatalog::ProgramUnLoad */

//------------------------------------------------------------------------------
void tmuDatalog::ProcessStart( void )
{
} // tmuDatalog::ProcessStart */

//------------------------------------------------------------------------------
void tmuDatalog::ProcessEnd( void )
{
} // tmuDatalog::ProcessEnd */

//------------------------------------------------------------------------------
void tmuDatalog::ResetRecover( void )
{
} // tmuDatalog::ResetRecover */

//------------------------------------------------------------------------------
const char* tmuDatalog::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // tmuDatalog::CompileDate */

