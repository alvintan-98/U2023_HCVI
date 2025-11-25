////////////////////////////////////////////////////////////////////////////////
// File:        DcvMeter.cpp
//
// Generic PMU base class.  Most of the base class functions are empty; the
// intent is that clients will instantiate one of the tester-specific derived
// classes.
// Brief comments are provided for most class member functions.  For detailed
// information and concepts, see the "DCV Generic Meter API Specification,"
// located at
// http://pdeng.ltx.com/projects/Phoenix/Phase_3_-_Design./Engineering/DCV/DCV_Generic_Meter_API_Specification.doc
//
////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <string.h>
#include <fstream>
using namespace std;

#include "support_lib/dmm_support/DMMDiagEnum.h"
#include "config/rack_hp34401/DMMGlobals.h"
//#include "DcvMeter.h"
//#include "UnisonDiag.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
// Unison header files
#include "utl_PinML.h"
#include <math.h>

#include "UTLDmmSupport.h"
#include "dev/UTLPropertyPM1D.h"

using namespace LTXC;
using namespace DMM_Enum;
using UTL::SYSTEMDIAG;
using Core::ResourceItem;
#include "DcvMeter.h"
namespace {
     // Static pointers to manager instances
     static UTL_PROPERTY_MANAGER* dmmPM = NULL;
	 // Use a shorter timeout for setup, which may have frequent timeouts if the
	 // meter is not connected.  Use longer timeouts for making measurements,
	 // which may take several seconds for 6.5 digits 100 PLC.
	 const unsigned int setup_timeout = 400;   // milliseconds
	 const unsigned int operating_timeout = 5000;   // milliseconds

 	 // 0.02 400us  1 -  16.7ms
	 // 0.2  3ms    10 - 167 ms
	 // 10   167ms  100 - 2s
	 //   index 0:   for 4.5 digit resolution    100 times worse, than range_res
	 //   index 1:   for 5.5 digit resolution  - 10 times worse, than range_res
	 //   index 2 :  for 6.5 digit resolution -  equal to value of "range_res"
	 static double rate_nplc[][3] = {{0.02,0.2,10.0},{1.0,10.0,100.0}};
	 bool isDmm3458(false);
	 bool isRs232(false);
};

// **********************************************************************
// Global meter used for Calibration and Verify
// Pointer to meter object
DcvMeter			*g_dcv_meter;		// pointer to meter object

// ************************************************************************
DcvMeter::DcvMeter()
{

	Core::Resource systemDmm(SYSTEM_METER_NAME), allDmm3458("DMM3458A");
	if(!dmmPM){
		UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
		dmmPM = drvMgr->GetDriver("dmm")->GetPropertyManager();
	}

	if (!systemDmm.empty()){// When the meter is not connected just initialize the variables and continue
  
	// Define the Unison PinM object for the system meter.  This pin object
	// is needed for all calls to the Unison DMM driver.
	utl_PinSRec const &pinsrec(utl_PinSRec::Lookup(systemDmm.getFirstResourceItem()));
	dmmPin = UTL_GetPinMFromPgid(pinsrec.GetPgid());
	// Determine type of dmm and store in bool isDmm3458
	isDmm3458 = allDmm3458.any() && allDmm3458.fullyContains(systemDmm);   
	Core::TesterBus::InstrumentTable const &itable = Core::TesterBus::InstrumentTable::getInstrumentTable();
	Cosmos::BitMask const &gslots(itable.getLabeledSlots("RS232"));
	// TODO remove hardcoded slot#
	// design: must be passed in resource in context, get its instrument and check if slot is in gslots
	isRs232= gslots[208];
	PinML pins(dmmPin);
	dmmPM->WriteProperty(DMM_PR_INITIALIZE, pins, 0);
	}
	else {
		std::string sysType(LTXC::Core::TesterBusIf().getSystemTypeName());
		if (sysType.compare("VTAP") == 0) {
			// Do not warn about missing DMM on VTAP, since DMM is optional.
			dmmPin=UTL_VOID;
		}
		else {
			// For DMDx, Xseries, and DMD, display an ErrorTool warning about
			// missing DMM, and wait for "Acknowledge."
			ostringstream buff;
			buff << "Warning:  System DMM not found." << endl <<
				"Some tasks cannot be run without DMM.";
			UTL_ReportError(UTL_ERR_GENERIC_OK_DIALOG ,
				buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
		}
	}

  
	measure_range          = DCVM_NULL_RANGE;
	measure_type           = DCVM_NULL_MEASURE;
	previous_measure_range = DCVM_NULL_RANGE;
	previous_measure_type  = DCVM_NULL_MEASURE;
	previous_input_resistance = 0.0;
	input_resistance          = 10.0E-06;
  
}
// ************************************************************************

DcvMeter::~DcvMeter()
{
	// There's nothing to do here either.
}

// ************************************************************************

bool DcvMeter::set_meter_config(Measure_Type type, Measure_Range range, Measure_Rate rate, double resolution)
{
		int vrange;
	    int irange;
	    int rrange;
	    int mode;
	    int wire;

	    double nplc;
	    double range_res;
	    int dmd_status = 0;

	    previous_measure_range = measure_range;
		previous_measure_type  = measure_type;
		measure_type = type;
		measure_range = range;
		measure_rate = rate;
	    measure_resolution = resolution;
#if 0
		if (SYSTEMDIAG.TesterSimulated()) 
			return true;
#endif
		switch (measure_type)
		{
			case DCVM_VOLTS_DC:
				mode = Volt;
				switch(measure_range)
				{
					// Map range enum from the Generic DCV meter enum to the legacy DMD
					// enum.
					// for given measure_range is set a maximum available resolution (for 6.5 digit) in the variable "range_res".
					case DCVM_100_MILLI_V: vrange = hundredMiliVolt; range_res = 0.0000001; break;
					case DCVM_1_V:         vrange = oneVolt;      range_res = 0.000001; break;
					case DCVM_10_V:        vrange = tenVolt;      range_res = 0.00001;  break;
					case DCVM_100_V:       vrange = hundredVolt;  range_res = 0.0001; break;
					case DCVM_1000_V:      vrange = thousandVolt; range_res = 0.001; break;
					default:               vrange = hundredVolt;  range_res = 0.0001; break;
				}
				if ( !getNPLC(range_res, nplc) )
					return false;

				// Only change configuration & range if they differ from the previous
				// value.  Otherwise, this can cause side effects, such as a change in
				// input impedance.

				// SPR 133569:  Disable caching, because the Diamond meter driver can
				// change hardware without updating the cache.  This does have risks:
				// it's slower, and can cause "glitching".

				// if ((measure_type != previous_measure_type) )
				if (1)
				{

					dmd_status = dmdVoltConfig();
					if (dmd_status < 0)
						return false;
				}
				if (1)
					//if ((measure_range != previous_measure_range) )
				{

					dmd_status = confVoltRng(vrange, 1 /* # samples */);
					if (dmd_status < 0)
						return false;
					setVoltRes(resolution);
					if (dmd_status < 0)
						return false;
					setNPLC((eMode)mode,nplc);
					if (dmd_status < 0)
						return false;
				}
				break;
			case DCVM_CURRENT_DC:
				// The 34401A meter supports four current meas ranges:
				// 10mA, 100mA, 1A, 3A
				// The CSCHP34401A software implementation from DMD that we are relying
				// on now supports all four of those ranges.  This function maps all
				// other generic current ranges onto the nearest legal 34401A range that
				// is larger than the requested range.  For requested current ranges
				// larger than 1A, 3A will be selected -- that's the highest range
				// supported by the 34401A.
				mode = Curr;
				switch(measure_range)
				{
					case DCVM_100_NANO_I:  irange = hundredNanoAmp;  range_res = 0.000000000001; break;
					case DCVM_1_MICRO_I:   irange = oneMicroAmp;     range_res = 0.000000000001; break;
					case DCVM_10_MICRO_I:  irange = tenMicroAmp;     range_res = 0.000000000001; break;
					case DCVM_100_MICRO_I: irange = hundredMicroAmp; range_res = 0.00000000001; break;
					case DCVM_1_MILLI_I:   irange = oneMiliAmp;      range_res = 0.0000000001; break;
					case DCVM_10_MILLI_I:  irange = tenMiliAmp;     range_res =  0.0000001; break;
					case DCVM_100_MILLI_I: irange = hundredMiliAmp; range_res = 0.0000001; break;
					case DCVM_1_I:         irange = oneAmp;         range_res = 0.000001; break;
					//case DCVM_3_I: // the enum same as DCVM_10_I
					case DCVM_10_I:        irange = threeAmp;       range_res = 0.00001; break;
					default:               irange = threeAmp;       range_res = 0.00001; break;
				}
				if ( !getNPLC(range_res, nplc) )
					return false;
				// Delete this TODO:  Need to apply conditional config & range changes.  See
				// examples above for Vmeas.
				dmd_status = confIRng(irange, 1 ); // # samples
				if (dmd_status < 0) {
					return false;
				}
				setIRes(resolution);
				if (dmd_status < 0)
					return false;
				setNPLC(mode,nplc);
				if (dmd_status < 0)
					return false;
				break;
			case DCVM_RESISTANCE:
			case DCVM_FOUR_RES:
				mode = FRes;
				switch(measure_range)
				{
					case DCVM_10_OHM:	rrange = tenOhm;      range_res = 0.00001;  break;
					case DCVM_100_OHM:	rrange = hundredOhm;  range_res = 0.0001;   break;
					case DCVM_1K_OHM:	rrange = oneKOhm;     range_res = 0.001;    break;
					case DCVM_10K_OHM:	rrange = tenKOhm;     range_res = 0.01;     break;
					case DCVM_100K_OHM:	rrange = hundredKOhm; range_res = 0.1;      break;
					case DCVM_1M_OHM:	rrange = oneMOhm;     range_res = 1.0;        break;
					case DCVM_10M_OHM:	rrange = tenMOhm;     range_res = 10.0;       break;
					case DCVM_100M_OHM:	rrange = hundredMOhm; range_res = 100.0;  break;
				case DCVM_1G_OHM:
					default:            rrange = defaultOhm;  range_res = 1000.0; break;
				}
				if ( !getNPLC(range_res, nplc) )
			return false;
				// Map generic meter measure type to Diamond meter wire type.
				switch (measure_type)
				{
					case DCVM_RESISTANCE:
						wire = two_Wire;
						mode = Res;
						break;
					case DCVM_FOUR_RES:    wire = four_Wire; break;
				};
				dmd_status = setWireMode(wire);
				if (dmd_status < 0)
						return false;
				dmd_status = confResRng(rrange, 1, wire ); // # samples
				if (dmd_status < 0)
					return false;
				setResRes(resolution);
				if (dmd_status < 0)
					return false;
				setNPLC(mode,nplc);
				if (dmd_status < 0)
					return false;
				// Map generic meter measure type to Diamond meter wire type.
				break;
			default: return false;
		}
	return(true);
}

// ************************************************************************

bool DcvMeter::meter_reset(void)
{
	  if (SYSTEMDIAG.TesterSimulated()) {
	      return true;
	   }

	  bool status = true;
	   //bool status = m_dmd_meter->dmdInit(false /*unit test*/);
        PinML pins(dmmPin);
        dmmPM->WriteProperty(DMM_PR_INITIALIZE, pins, 0);
		// This requires that the inventory system can detect the 34401A, which it
		// currently cannot (as of MGPIB baselines 06_09_2013).
		if (!dmmPin.Valid()) {
			status = false;
		};
		previous_measure_range = DCVM_NULL_RANGE;
	   previous_measure_type  = DCVM_NULL_MEASURE;
	   previous_input_resistance = 0.0;
	   input_resistance          = 10.0E-06;

		return(status);
}

// ************************************************************************

bool DcvMeter::set_remote(void)
{
	// This command sets up the meter to be used remotely.
	// This feature is not available on GPIB
   if (SYSTEMDIAG.TesterSimulated()) 
      return true;

   bool status = setRemMode();

	return(status);
}

// ************************************************************************

bool DcvMeter::set_local(void)
{
	// This command sets up the meter to be used locally (from panel active).
	// This feature is not available on GPIB

   if (SYSTEMDIAG.TesterSimulated()) {
      return true;
   }

   bool status = setLocMode();

	return(status);
}

// ************************************************************************

bool DcvMeter::send_meter_command(const char *command)
{
	   int iWrite = 0;
	   iWrite = writePort(command);
	   if(iWrite >= 0)
		   return (true);
	   else
		   return (false);
}

// ************************************************************************

bool DcvMeter::read_meter_command(char *string, int max_len)
{
	 int iRet = readPort( string, max_len, false, " " );
	if(iRet <0)
		return(false);
	else
		return (true);
}

bool DcvMeter::make_meter_measurement(double &value, double sim_value)
{
	bool status = true;
   int dmd_status = 0;
	double range;
	char inStr[128];
	char *range_str;
   double vMeas;
   double iMeas;
   double rMeas;
   if (SYSTEMDIAG.TesterSimulated()) {
      value = sim_value;
      return true;
   }
	switch (measure_type)
	{
	case DCVM_VOLTS_DC:
#if 0
	  if ((input_resistance != previous_input_resistance) ||
		  (measure_range != previous_measure_range)       ||
		  (measure_type  != previous_measure_type) )
#endif
	  if (1)
	  {
		  dmd_status = SetInputResistance_to_hardware();
		  if (dmd_status == false) {
			  return (dmd_status);
		  }
	  }

	  dmd_status = readMeter(vMeas);
	  if (dmd_status < 0) {
		 return false;
	  }
	  value = vMeas;
	  break;
	case DCVM_CURRENT_DC:
	  dmd_status = readMeter(iMeas);
	  if (dmd_status < 0) {
		 return false;
	  }

	  value = iMeas;
		break;
	case DCVM_RESISTANCE:
	case DCVM_FOUR_RES:
	 dmd_status = readMeter(rMeas);
	  if (dmd_status < 0) {
		 return false;
	  }
		value = rMeas;
		break;
	case DCVM_VOLTS_AC:
	case DCVM_CURRENT_AC:
	case DCVM_FREQUENCY:
	case DCVM_DIODE:
	case DCVM_NULL_MEASURE:
	default: status = false; break;
	}
	return(status);
}


// ************************************************************************

// value:       final meter measurement
// accuracy:    what accuracy is considered a "stable" reading
// abs_or_rel:  DCVM_RELATIVE or DCVM_ABSOLUTE
// sim_value:   value to be returned in simulation mode
// ************************************************************************
bool DcvMeter::stable_meter_reading(double &value, double accuracy, Reading_Mode abs_or_rel, double sim_value)
{
	// For now, this merely calls the single meter measure method.
	// TODO:  implement a loop to get actual stable meter readings.
	return( make_meter_measurement(value, sim_value) );
}

// ************************************************************************

bool DcvMeter::rear_terminals_connected(void)
{
    BoolM1D usingRearM1D(1, false);
    BoolM1D simValueM1D(1, true /*sim value*/);
    dmmPM->ReadProperty(DMM_PR_REAR, PinML(dmmPin), usingRearM1D, simValueM1D);
    return static_cast<bool>(usingRearM1D[UTL_SiteInfo::GetFirstActiveSite()][0]);
}

bool DcvMeter::ConnectDVMCurrent(int slot)
{
	cout << "Error:  DcvMeter::ConnectDVMCurrent not implemented." << endl;
	return(false);
}

bool DcvMeter::ConnectDVMVoltage(int slot)
{
	cout << "Error:  DcvMeter::ConnectDVMVoltage not implemented." << endl;
	return(false);
}

bool DcvMeter::ConnectDVMVoltage(int slot, bool viaRelay)
{
	cout << "Error:  DcvMeter::ConnectDVMVoltage not implemented." << endl;
	return(false);
}

bool DcvMeter::ConnectDVMResistance(int slot, bool fourWire)
{
	cout << "Error:  DcvMeter::ConnectDVMResistance not implemented." << endl;
	return(false);
}

bool DcvMeter::DisconnectDVM(int slot)
{
	cout << "Error:  DcvMeter::DisconnectDVM not implemented." << endl;
	return(false);
}
/* This function tells the caller if the external meter is present and
 * connected properly.  The behavior rules and return values are based partly
 * on what legacy X series diags expect.  Here is the summary:
 *
 * DVM     DVM      Rear        Return  Dlog   Caller (diag)
 * Present Required Terminals   Value   Limits required action
 * ------- -------- ---------   ------  ------ ---------------
 *   Y       Y         Y           1     1,1
 *   Y       X         N          -1     0,1   prompt user and retry
 *   Y       N         Y           1     0,1   run the optional DVM-related code
 *   N       Y         X           0     1,1
 *   N       N         X           0     0,1   skip the optional DVM-related code
 *
 * In all cases, the caller (the diag code) should datalog the value returned
 * from this function, using the limits specified in the above table.  This
 * will ensure a failure gets datalogged when the meter is required, and there
 * is a non-correctable condition.
 */
int  DcvMeter::DVMPresent(int slot, bool DVMrequired, int sim_value)
{
   if (SYSTEMDIAG.TesterSimulated()) {
      return(sim_value);
   }

   // If the underlying Diamond meter object does not exist,
   // Return the code for meter not  present.
   if (!isDMMAvailable()) {
     return(0);
   }
   else
   {
      // Meter is present.  Are the rear terminals connected?
      if (rear_terminals_connected() == true) {
         // Meter present and configured correctly.
         return(1);
      }
      else {
         // Meter present, but not configured for rear terminals.  The caller
         // must take corrective action.
         return(-1);
      }
   }

   // Every condition above must have a return value.  Do not put one here;
   // let the compiler warn us if the logic above is incorrect.
}

const double RANGE_10M_OHM = 10.0E+06;
const double RANGE_10G_OHM = 10.0E+09;

bool DcvMeter::SetInputResistance(double res)
{
   // Set the "pending" input resistance.  Don't write to hardware now,
   // because set_meter_config does not write to hardware immediately.  The
   // order of writes to hdw is important, and they all occur inside
   // make_meter_measurement().

   // The 34401A offers two options for input resistance:  10M ohms (default)
   // or 10 Gohms.  Evaluate the requested resistance, and choose the closest
   // available value that is greater than or equal to the requested value.
   // The 10G ohm setting is available only for the 100mV, 1V, and 10V input
   // ranges.

   if ((res < 0.0) || (res > RANGE_10G_OHM)) {
      cout << "SetInputResistance:  requested input resistance not available." << endl;
   }

   if (SYSTEMDIAG.TesterSimulated()) {
      return(true);
   }

   if (res > RANGE_10M_OHM) {
      res = RANGE_10G_OHM;
   }
   else {
      res = RANGE_10M_OHM;
   }

   input_resistance = res;

   return(true);
}


double  DcvMeter::GetInputResistance(double sim_value)
{
	  if (SYSTEMDIAG.TesterSimulated()) {
	      return(sim_value);
}

	   double res = -1.0;
	   int dmd_status = getInputImpedance(res);

	   if (dmd_status < 0) {
	      return(-1.0);
	   }

	   // The meter interface returns "1" if using the 10Gohm input impedance, or
	   // "0" if using the 10Mohm input impedance.  We want to return the
	   // (approximate) resistance to the caller as a floating point number.
	   if (res == 1.0) {
	      return(RANGE_10G_OHM);
	   }
	   else {
	      return(RANGE_10M_OHM);
	   }

	   return(res);
}

///////////////////////////////////////////////////////////////////////////////////////////////
// Write command to the instrument
// return >= 0 --> number of characters written
// -1 = write fail...
int DcvMeter::writePort( const char *strCmd )
{
    StringM1D strM1D(1, strCmd);
    dmmPM->WriteProperty(DMM_PR_STRING, PinML(dmmPin), strM1D);
	// Driver does not return # chars written, but it does handle error
	// conditions.  If we got here, assume write was successful.
	return(strlen(strCmd));
}

// read string from the serial port
// return >= 0 --> number of characters read
// return <  0 --> read failed
int DcvMeter::readPort(char *strResponse, int iMax,
			       bool forceHwRead, const char *sim_value )
{
	std::string sv(sim_value);
    StringM1D strM1D(1, "");
    StringM1D simValueM1D(1, "");
     dmmPM->ReadProperty(DMM_PR_STRING,
        static_cast<const PinML>(dmmPin), strM1D, simValueM1D);
    std::string s = static_cast<std::string>(strM1D[UTL_SiteInfo::GetFirstActiveSite()][0]);

  strncpy(strResponse, s.c_str(), iMax);
  if (iMax <= s.length()) {
    // If strResponse is not big enough, add a null terminator.  The value
    // returned by string::length does not include the null terminator needed
    // for a C string.
    strResponse[iMax-1] = '\0';
  }
	// Driver does not return # chars read, but it does handle error
	// conditions.  If we got here, assume read was successful.
	return(s.length());
}
int DcvMeter::confVoltRng(int Vrng,int sample = 1)
{
  if ((sample <= 0) || (sample > MaxSample))
    sample = 1;
  m_nSample = sample;

  double rng;
  switch ((eVrng)Vrng) {
  case hundredMiliVolt: rng = 1E-1; break;
  case oneVolt:         rng = 1E+0; break;
  case tenVolt:         rng = 1E+1; break;
  case hundredVolt:     rng = 1E+2; break;
  case thousandVolt:    rng = 1E+3; break;
  case defaultVolt:     rng = -1;   break;  // auto-ranging
  default:              rng = 1E+1; break;
  }
  // TODO for now harcode to default resolution
  DMM_CONFIG_STRUCT cfg(DMM_MODE_MEASURE_V, rng, -1.0);
  dmmPM->WriteProperty(DMM_PR_CONFIG, PinML(dmmPin), cfg);  

  if (sample > 1)
    setupMathFunc(sample);
	// Determine the approximate number of characters written.
	return strlen("FUNC DCV,1E+3,DEF");
}

// setup math function for calculating average
// return < 0 --> error occur
// return > 0 --> successful write
int DcvMeter::setupMathFunc(int sample)
{
   char cmdStr[64];
   int iRead = 0;

   // There is no DMM generic driver function for this.  Continue to use
   // readPort / writeport.
   m_nSample = sample;
   sprintf(cmdStr,(isDmm3458)?"NRDGS %d\n":"SAMP:COUN %d\n",sample);
   writePort(cmdStr);		           // setup sample count
   iRead = writePort((isDmm3458)?"MATH STAT\n":"CALC:FUNC AVER\n");  // setup average function

   return (iRead);

}
// dmd Volt config
// return >= 0 --> number of characters written
// -1 = write fail...
int DcvMeter::dmdVoltConfig()
{
	// Note the DMM apps API takes PinM as input arg.
    DMM_CONFIG_STRUCT cfg(DMM_MODE_MEASURE_V, 10.0, 0.00001);
    dmmPM->WriteProperty(DMM_PR_CONFIG, PinML(dmmPin), cfg);
	// Determine the approximate number of characters written.
	return strlen("CONF:VOLT:DC 10, 0.00001\n");
}
bool DcvMeter::getNPLC(double range_res, double& nplc)
{
    double temp_res;
    int ind;

    if (SYSTEMDIAG.TesterSimulated()) 
        return true;

    if (measure_resolution < range_res)
    {
        cout << "DcvMeter::getNPLC: resolution is too small for the range. Requested:"
					<< measure_resolution << ", minimum res = " << range_res << endl;
        return false;
    }
    temp_res = range_res;

    //for required resolution (measure_resolution) is searched
    //an index of second dimension of the array "rate_nplc"
    for ( ind = 2; (ind >= 0) && (measure_resolution > temp_res); ind--)
        temp_res *= 10.0;
    if (ind < 0)
        ind = 0;
    if (measure_rate == DCVM_SLOW_RATE)
        nplc = rate_nplc[1][ind];
    else
        nplc = rate_nplc[0][ind];

    return true;
}
// set voltage resolution
// return < 0 --> error occur
// return > 0 --> number of characters write
int DcvMeter::setVoltRes(double Vres)
{
	// Note the DMM apps API requires PinM as input arg.  Use the iterator to
	// convert.
	DMMMeasureModeM1D mode(1,  DMM_MODE_MEASURE_V); 
    dmmPM->WriteProperty(DMM_PR_MEASURE_MODE, dmmPin, mode); //FIXME

    FloatM1D resM1D(1, Vres);
    dmmPM->WriteProperty(DMM_PR_MEASURE_RESOLUTION, PinML(dmmPin), resM1D);

	// Determine the approximate number of characters written.
	const unsigned BUFSIZE=128;
	char buff[BUFSIZE];
	snprintf(buff, BUFSIZE, "VOLT:DC:RES %g\n", Vres);
	return (strlen(buff));
}
// set number power line cycle base on mode input
// return < 0 --> error occur
// return > 0 --> number of characters read
int DcvMeter::setNPLC(int mode, double nplc)
{
	// Convert legacy DMD enum to DMM generic driver enum.
	DMM_MEASURE_MODE newMode = DMM_DISCONNECTED;
	switch ((eMode)mode) {
	case Volt:
		newMode = DMM_MODE_MEASURE_V; break;
	case Curr:
		newMode = DMM_MODE_MEASURE_I; break;
	case Res:
		newMode = DMM_MODE_MEASURE_R2W; break;
	case FRes:
		newMode = DMM_MODE_MEASURE_R4W; break;
	// Do not include a default case in the switch.  We want the compiler to
	// warn us if there are any missing cases.
	}
    if (!Core::TesterBusIf().isSimMode()) {
        DMM_NPLC_STRUCT nplcStruct(newMode, nplc);
        dmmPM->WriteProperty(DMM_PR_NPLC, PinML(dmmPin), nplcStruct);
    }

	// Determine the approximate number of characters written.
	return (strlen("VOLT:DC:NPLC 10\n"));
}
// config current range
// return >= 0 --> number of characters written
// -1 = write fail...
int DcvMeter::confIRng(int Irng,int sample = 1)
{
  if ((sample <= 0) || (sample > MaxSample))
    sample = 1;
  m_nSample = sample;

  double rng;
  switch ((eIrng)Irng) {
    case hundredNanoAmp:  rng = 1E-7; break;
    case oneMicroAmp:     rng = 1E-6; break;
    case tenMicroAmp:     rng = 1E-5; break;
    case hundredMicroAmp: rng = 1E-4; break;
    case oneMiliAmp:      rng = 1E-3; break;
    case tenMiliAmp:      rng = 1E-2; break;
    case hundredMiliAmp:  rng = 1E-1; break;
    case oneAmp:          rng = 1E+0; break;
    case threeAmp:        rng = 3E+0; break;
    case defaultAmp:      rng = -1;   break;  // auto-ranging
    default:              rng = 1E-1; break;
  }
  // TODO for now harcode to default resolution
  DMM_CONFIG_STRUCT cfg(DMM_MODE_MEASURE_I, rng, -1.0);
  dmmPM->WriteProperty(DMM_PR_CONFIG, PinML(dmmPin), cfg);
  if (sample > 1)
    setupMathFunc(sample);
	// Determine the approximate number of characters written.
	return strlen("FUNC DCI,1E+3,DEF");
}

// set current resolution
// return < 0 --> error occur
// return > 0 --> number of characters write
int DcvMeter::setIRes(double Ires)
{
	// Note the DMM apps API takes PinM as input arg.
    DMMMeasureModeM1D mode(1, DMM_MODE_MEASURE_I);
    dmmPM->WriteProperty(DMM_PR_MEASURE_MODE, dmmPin, mode);

    FloatM1D resM1D(1, Ires);
    dmmPM->WriteProperty(DMM_PR_MEASURE_RESOLUTION, PinML(dmmPin), resM1D);
	// Determine the approximate number of characters written.
	const unsigned BUFSIZE=128;
	char buff[BUFSIZE];
	snprintf(buff, BUFSIZE, "CURR:DC:RES %g\n", Ires);
	return (strlen(buff));
}

// set wire mode (2wire,4wire)
// return >= 0 --> number of characters written
// -1 = write fail...
int  DcvMeter::setWireMode(int wire)
{
 //enum eWire {two_Wire,four_Wire};
	// Convert legacy DMD enum to DMM generic driver enum.
	DMM_MEASURE_MODE newMode = DMM_DISCONNECTED;
	switch ((eWire)wire) {
	case two_Wire:
		newMode = DMM_MODE_MEASURE_R2W; break;
	case four_Wire:
		newMode = DMM_MODE_MEASURE_R4W; break;
	default:
		 std::ostringstream  detail;
		 detail << "mode=" << wire << " file " << __FILE__ << ", line " << __LINE__ ;
		 COSMOS_THROW(Cosmos::RuntimeError,
					 "Illegal 'wire mode' requeseted in DcvMeter::setWireMode.",
					 detail.str());
		 break;
	}

	// Note the DMM apps API takes PinM as input arg.
    DMMMeasureModeM1D mode(1, newMode);
    dmmPM->WriteProperty(DMM_PR_MEASURE_MODE, dmmPin, mode);

	// Determine the approximate number of characters written.
	return (strlen("VOLT:DC:NPLC 10\n"));
}
// config resistor range
// return >= 0 --> number of characters written
// -1 = write fail...
// wire:  indicates 2-wire (0) or 4-wire (1) resistance measurement.
int DcvMeter::confResRng(int Rrng,int sample, int wire)         // config resistor range
{
  if ((sample <= 0) || (sample > MaxSample))
    sample = 1;
  m_nSample = sample;

  double rng;
  switch ((eRrng)Rrng) {
  case tenOhm:      rng = 1E+1; break;
  case fiftyOhm:    rng = 5E+1; break;
  case hundredOhm:  rng = 1E+2; break;
  case oneKOhm:     rng = 1E+3; break;
  case tenKOhm:     rng = 1E+4; break;
  case hundredKOhm: rng = 1E+5; break;
  case oneMOhm:     rng = 1E+6; break;
  case tenMOhm:     rng = 1E+7; break;
  case hundredMOhm: rng = 1E+8; break;
  case defaultOhm:  rng = -1;   break;  // auto-ranging
  default:          rng = 1E+4; break;
  }
  // TODO for now harcode to default resolution
  
  DMMMeasureModeS mode;
    switch (static_cast<eWire>(wire)) {
    case DMM_Enum::two_Wire:
        mode = DMM_MODE_MEASURE_R2W;
        break;
    case DMM_Enum::four_Wire:
        mode = DMM_MODE_MEASURE_R4W;
        break;
    default:
        mode = DMM_DISCONNECTED;
        break;
    }
    DMM_CONFIG_STRUCT cfg(mode, rng, -1.0 /*default resolution*/);
    dmmPM->WriteProperty(DMM_PR_CONFIG, PinML(dmmPin), cfg);

  if (sample > 1)
    setupMathFunc(sample);
	// Determine the approximate number of characters written.
	return strlen("FUNC OHMF,1E+3,DEF");
}

// set resistor resolution
// return < 0 --> error occur
// return > 0 --> number of characters write
int DcvMeter::setResRes(double Rres)
{
	// Note the DMM apps API takes PinM as input arg.
    DMMMeasureModeM1D mode(1, DMM_MODE_MEASURE_R4W);
    dmmPM->WriteProperty(DMM_PR_MEASURE_MODE, dmmPin, mode);

    FloatM1D resM1D(1, Rres);
    dmmPM->WriteProperty(DMM_PR_MEASURE_RESOLUTION, PinML(dmmPin), resM1D);
	// Determine the approximate number of characters written.
	const unsigned BUFSIZE=128;
	char buff[BUFSIZE];
	snprintf(buff, BUFSIZE, "FRES:RES %g\n", Rres);
	return (strlen(buff));
}
// set remote mode
// return >= 0 --> number of characters written
// -1 = write fail...
int DcvMeter::setRemMode()
{
   int iWrite = 0;
   // There is no DMM generic driver function for this.  Continue to use
   // readPort / writeport.
   // RWL is like REMote, but it also locks the front panel keys.
   if (isRs232) // The following instruction is only supported for the Rs232 connection
     iWrite = writePort((isDmm3458)?"LOCK ON\n":"SYST:RWL\n");
   else 
     iWrite=1;

   return (iWrite);
}
// set local mode
// return >= 0 --> number of characters written
// -1 = write fail...
int DcvMeter::setLocMode()
{
   int iWrite = 0;
   std::cout << "Warning:  returning DMM to local mode." << std::endl;
   // There is no DMM generic driver function for this.  Continue to use
   // readPort / writeport.
   iWrite = writePort((isDmm3458)?"LOCK OFF\n":"SYST:LOC\n");
   return (iWrite);
}
bool DcvMeter::SetInputResistance_to_hardware()
{
   // SetInputResistance() evaluates the requested resistance, and chooses the
   // appropriate value for the meter.  This function applies that value to
   // hardware, when the caller decides it is appropriate to do so.

   if (SYSTEMDIAG.TesterSimulated()) {
      return(true);
   }

   int dmd_status = setInputImpedance(input_resistance);
   previous_input_resistance = input_resistance;

   if (dmd_status < 0) {
	  cout << "Error in call to m_dmd_meter->setInputImpedance() " << endl;
      return(false);
   }

   return(true);
}
// read data from the meter
// return < 0 --> error occur
// return > 0 --> number of characters read
int DcvMeter::readMeter(double &result)
{
   FloatM1D resultM1D(1, 0.0);
   FloatM1D simValueM1D(1, result);

    dmmPM->ReadProperty(DMM_PR_READ_MEASURE,
        static_cast<const PinML>(dmmPin), resultM1D, simValueM1D);
    result = resultM1D[UTL_SiteInfo::GetFirstActiveSite()][0];

   // Determine the approximate number of characters read from the meter.
   const unsigned BUFSIZE=128;
   char buff[BUFSIZE];
   snprintf(buff, BUFSIZE, "%g", result);
   return (strlen(buff));
}
// set input impedance
// return < 0 --> error occurred
// return > 0 --> number of characters written
int DcvMeter::setInputImpedance(double res)
{
    FloatM1D impM1D(1, res);
    dmmPM->WriteProperty(DMM_PR_INPUT_IMPEDANCE, PinML(dmmPin), impM1D);
	// Determine the approximate number of characters written.
	return (strlen("INP:IMP:AUTO OFF"));
}
bool DcvMeter::isDMMAvailable()
{
	// This requires that the inventory system can detect the 34401A, which it
	// currently cannot (as of MGPIB baselines 06_09_2013).
	if (dmmPin.Valid()) {
		return true;
	};
	return false;
}
// get input impedance
// return < 0 --> error occured
// return > 0 --> number of characters read
int DcvMeter::getInputImpedance(double &res)
{
    FloatM1D impM1D(1, 0.0);
    FloatM1D simValueM1D(1, 10.0E+6 /*sim value*/);
    // 'simValueM1D' is not used by the physical driver, but the ReadProperty syntax
    // requires it.
    dmmPM->ReadProperty(DMM_PR_INPUT_IMPEDANCE,
    static_cast<const PinML>(dmmPin), impM1D, simValueM1D);
    res = static_cast<double>(impM1D[UTL_SiteInfo::GetFirstActiveSite()][0]);

   // Determine the approximate number of characters read from the meter.
   const unsigned BUFSIZE=128;
   char buff[BUFSIZE];
   snprintf(buff, BUFSIZE, "%g", res);
   return (strlen(buff));
}

typedef struct {        // range accuracy of DVM 34401A
    double range;
    double Acc_reading;     // % of reading
    double Acc_range;       // % of range
} DVM_Acc;

static DVM_Acc rng_acc[] = {{1000.0, 0.0045, 0.0010},   // ranges and their accuracy values
{0100.0, 0.0045, 0.0006},       // taken from Agilent 34401A spec.
{0010.0, 0.0035, 0.0005},       // (http://cp.literature.agilent.com/litweb/pdf/5968-0162EN.pdf)
{0001.0, 0.0040, 0.0007},
{0000.1, 0.0050, 0.0035} };
static const unsigned int num_ranges = sizeof( rng_acc ) / sizeof( rng_acc[0] );
static const double base_resolution_34401A = 0.00001;

static bool CorrectMeasurementRange( double U, unsigned int &rng ) {
    // get upper boundary of measured voltage
    // according to 34401A spec. voltage being measured doesn't exceed this value:
    U = fabs(U) * (1.0 + 0.01*(rng_acc[rng].Acc_reading + rng_acc[rng].Acc_range));

    // find appropriate range to measure this voltage more precisely
    unsigned int i = num_ranges - 1;

    for ( ;  i > rng  &&  U > rng_acc[i].range;  i-- );

    if ( i > rng ) {
        rng = i;
        return true;    // new range set, repeat measurement
    } else
        return false;   // can't measure this voltage more precisely
}

static void MakeMeasureCommand34401A(char* command, const char* prefix, double range, double resolution) {
    char rangeString[64];
    sprintf(rangeString, "%.3lf", range);
    char resString[64];
    sprintf(resString, "%.9lf", resolution);
    strcpy(command, prefix);
    strcat(command, rangeString);
    strcat(command, ", ");
    strcat(command, resString);
}

double  DcvMeter::MeasureAverageVoltageDCSafe(unsigned int n, double expected_val)
{
	  if (SYSTEMDIAG.TesterSimulated()) {
	      return(expected_val);
	   }
	    double U = 0.0;

	    if(n)
	    {
	        char cmd[128], res[128];
	        unsigned int rng = num_ranges - 1;

	        // find range to start from
	        expected_val = fabs( expected_val );
	        for ( ;  rng > 0  &&  rng_acc[rng].range < expected_val;  rng-- );

	        // let DVM to find best fit range for actual voltage being measured
	        do {
	            MakeMeasureCommand34401A( cmd, "MEASure:VOLTage:DC? ", rng_acc[rng].range, rng_acc[rng].range*base_resolution_34401A );
	            send_meter_command(cmd);
	            read_meter_command(res, 78);
	            sscanf( res, "%lf", &U );
	        } while ( CorrectMeasurementRange(U, rng) );

	        // measure voltage n-1 more times using best fit range to get average
	        for ( unsigned int i = n-1;  i > 0;  i-- ) {
	            double U1;
	            send_meter_command(cmd);
	            read_meter_command(res, 78);
	            sscanf( res, "%lf", &U1 );
	            U += U1;
	        }

	        U /= n;
	    }
	    return U;
}

double DcvMeter::MeasureCurrentDC34401A(double range, double resolution)
{
	double value = 0.0;
	char meterString[128];
	char command[128];
	MakeMeasureCommand34401A(command, "MEASure:CURRent:DC? ", range, resolution);
	send_meter_command(command);
	read_meter_command(meterString, 78);
	sscanf(meterString, "%lf", &value);
	return value;
}

double DcvMeter::MeasureVoltageDC34401A(double range, double resolution)
{
    double value = 0.0;
	char meterString[128];
	char command[128];
	MakeMeasureCommand34401A(command, "MEASure:VOLTage:DC? ", range, resolution);
	send_meter_command(command);
	read_meter_command(meterString, 78);
	sscanf(meterString, "%lf", &value);
    return value;
}

void DcvMeter::setNPLC(double nplc)
{
	eMode mode = Volt;
	if (measure_type == DCVM_VOLTS_DC)
		setNPLC(Volt,nplc);
	else if (measure_type == DCVM_CURRENT_DC)
		setNPLC(Curr,nplc);
}

void DcvMeter::displayOff(bool b, std::string msg)
{
    if (!Core::TesterBusIf().isSimMode()) {
        // b==false - turn display on
        // b==true - turn display off
        DMM_DISPLAY_CTL_STRUCT dispStruct(b, msg);
        dmmPM->WriteProperty(DMM_PR_DISPLAY, PinML(dmmPin), dispStruct);
    }
}
