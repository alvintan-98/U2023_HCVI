//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
//
// Date:   Dec 10, 2003
//
// Author: Todd Nguyen
//
// Description: This file is the implementation of the HP34401A meter.         
//
// Revision
//
//-------------------------------------------------------------------

#include "CSCHP34401AMeter.h"

// TesterBus header files
#include "config/rack_hp34401/DMMGlobals.h"
#include "testerbus/manager/InstrumentTable.h"
#include <vector>
#include <string>
// Unison header files
//#include "UnisonDiag.h"
#include "UTLDmmSupport.h"
#include "TesterBusIf.h"
#include "dev/UTLPropertyPM1D.h"

using namespace LTXC;

namespace {
    // Static pointers to manager instances
     static UTL_PROPERTY_MANAGER* dmmPM = NULL;
	 // Use a shorter timeout for setup, which may have frequent timeouts if the
	 // meter is not connected.  Use longer timeouts for making measurements,
	 // which may take several seconds for 6.5 digits 100 PLC.
	 const unsigned int setup_timeout = 400;   // milliseconds
	 const unsigned int operating_timeout = 5000;   // milliseconds

   // Unison DMM pin, initialized in Xtor, and used throughout this module.
   // It is not class member data, because UTL dependencies cannot be added to
   // the header file.
	 UTL::PinM         dmmPin;
	 bool isDmm3458(false); //TODO remove hack
	 bool isDmm34401(false); //TODO remove hack
	 bool isRs232(false);
};


// Here are interface functions for the public 34401A meter class.
// Most of the interface functions are defined as inline functions in the
// header file.  Non-trivial implementations are here in the .cpp file.

// constructor
// The constructor for the interface class gets an instance pointer to the
// internal class, which will be needed by the wrapper functions.  It also
// performs some basic meter initialization.
CSCHP34401AMeter::CSCHP34401AMeter( ePort portNum )
{
    //Initialize static pointer to property manager for DMM instrument
    if(!dmmPM){
        UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
        dmmPM = drvMgr->GetDriver("dmm")->GetPropertyManager();
    }
    m_internal_meter = CSCHP34401AMeter_internal::getInstance();
    bool initStatus = m_internal_meter->dmdInit(false);
    if (! initStatus) {
        std::cout << "*** CSCHP34401AMeter_internal::dmdInit failed. *** " << std::endl;
				return;
    }
}


//
// Member functions for the internal meter object begin here.  Clients (e.g.
// diags) should not call these directly.
//

CSCHP34401AMeter_internal* CSCHP34401AMeter_internal::m_instance = 0;

CSCHP34401AMeter_internal* CSCHP34401AMeter_internal::getInstance()
{
    if (! m_instance) {
        m_instance = new CSCHP34401AMeter_internal();
    }
    return m_instance;
}

// constructor
CSCHP34401AMeter_internal::CSCHP34401AMeter_internal(ePort portNum) :
  m_onOutputWaitForEndOfCmd(true), m_useInputStack(true),
  m_timeOut(5000), m_nSample(1)
{
  Core::Resource systemDmm(SYSTEM_METER_NAME), allDmm3458("DMM3458A"), allDmm34401("DMM34401A");
  if (systemDmm.empty())
    COSMOS_THROW(Cosmos::RuntimeError, "No System meter detected", "Please properly connect the System meter (data bus and calbus connectors)");

	 // Define the Unison PinM object for the system meter.  This pin object
	 // is needed for all calls to the Unison DMM driver.
  utl_PinSRec const &pinsrec(utl_PinSRec::Lookup(systemDmm.getFirstResourceItem()));
  dmmPin = UTL_GetPinMFromPgid(pinsrec.GetPgid());
	 // Determine type of dmm and store in bool isDmm3458
	 isDmm3458 = allDmm3458.any() && allDmm3458.fullyContains(systemDmm);
	 isDmm34401 = allDmm34401.any() && allDmm34401.fullyContains(systemDmm);
//  std::cout<<"CSCHP34401AMeter rsrc "<<SYSTEM_METER_NAME<<"="<<systemDmm.getFirstResourceItem().getName()<<" PinM="<<dmmPin.GetName()<<" isDmm3458="<<isDmm3458<<" isDmm34401="<<isDmm34401<<std::endl;

  Core::TesterBus::InstrumentTable const &itable = Core::TesterBus::InstrumentTable::getInstrumentTable();
  Cosmos::BitMask const &gslots(itable.getLabeledSlots("RS232"));
  // TODO remove hardcoded slot#
  // design: must be passed in resource in context, get its instrument and check if slot is in gslots
  isRs232= gslots[208];

}

// destructor
CSCHP34401AMeter_internal::~CSCHP34401AMeter_internal()
{
}

// Turns the meter front panel display on (false) or off (true), as requested
// by the caller.  If supported by the meter, display a message string while
// the display is "off".
void CSCHP34401AMeter_internal::displayOff(bool off, std::string message)
{

    IDRIVER_TRACE();
    if (Core::TesterBusIf().isSimMode()) {
        return;
    }
    DMM_DISPLAY_CTL_STRUCT dispStruct(off, message);
    dmmPM->WriteProperty(DMM_PR_DISPLAY, PinML(dmmPin), dispStruct);
}

// Return a value indicating whether the meter is configured to measure via
// the rear terminals (true), or not (false).  Note that false could also
// signify a non-responsive meter.
bool CSCHP34401AMeter_internal::usingRearTerminals()
{
    BoolM1D usingRearM1D(1, false);
    BoolM1D simValueM1D(1, true /*sim value*/);
    dmmPM->ReadProperty(DMM_PR_REAR, PinML(dmmPin), usingRearM1D, simValueM1D);
    bool r = static_cast<bool>(usingRearM1D[UTL_SiteInfo::GetFirstActiveSite()][0]);
    return r;
}


// Write command to the instrument
// return >= 0 --> number of characters written
// -1 = write fail...
int CSCHP34401AMeter_internal::writePort( const char *strCmd )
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
int CSCHP34401AMeter_internal::readPort(char *strResponse, int iMax,
			       bool forceHwRead, const char *sim_value )
{
    StringM1D strM1D(1, "");
    StringM1D simValueM1D(1, "");
  
    // 'simValueM1D' is not used by the physical driver, but the ReadProperty syntax
    // requires it.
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


void CSCHP34401AMeter_internal::flushInputStack ( )
{
    m_inputStack.flushInputStack ( );
}

void CSCHP34401AMeter_internal::useInputStack ( bool useInputStack)
{
    m_useInputStack = useInputStack;
}

bool CSCHP34401AMeter_internal::isUingInputStack ( )
{
    return m_useInputStack;
}

bool CSCHP34401AMeter_internal::onOutputWaitForEndOfCmd ( bool waitForEndOfCmd )
{
    bool old_onOutputWaitForEndOfCmd = m_onOutputWaitForEndOfCmd;

    m_onOutputWaitForEndOfCmd = waitForEndOfCmd;

    return old_onOutputWaitForEndOfCmd;
}

bool CSCHP34401AMeter_internal::isOnOutputWaitForEndOfCmdOn ( )
{
    return m_onOutputWaitForEndOfCmd;
}

int CSCHP34401AMeter_internal::setReadTimeOut ( int timeOut )
{
    int oldTimeOut = m_timeOut;

    m_timeOut = timeOut;

    return oldTimeOut;
}

int CSCHP34401AMeter_internal::getReadTimeOut (  )
{
    return m_timeOut;
}

// get meter identification 
//  return 0 if length is less then 32
// return > 0 --> number of characters read
int CSCHP34401AMeter_internal::getMeterID(char *id, int size)
{
	static char const * HP34401A_DEVNAME = "HEWLETT-PACKARD,34401A";
	static char const * HP34461A_DEVNAME = "Keysight Technologies,34461A";
	static char const * HP3458A_DEVNAME  = "HP3458A";

	strncpy(id, (isDmm3458) ? HP3458A_DEVNAME : (isDmm34401) ? HP34401A_DEVNAME : HP34461A_DEVNAME, size-1);
	id[size-1] = '\0';

	return (strlen(id));
}

bool CSCHP34401AMeter_internal::isDMMAvailable()
{
	// This requires that the inventory system can detect the 34401A, which it
	// currently cannot (as of MGPIB baselines 06_09_2013).
	if (dmmPin.Valid()) {
		return true;
	};
	return false;
}

// setup math function for calculating average
// return < 0 --> error occur
// return > 0 --> successful write
int CSCHP34401AMeter_internal::setupMathFunc(int sample)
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

// read data from the meter
// return < 0 --> error occur
// return > 0 --> number of characters read
int CSCHP34401AMeter_internal::readMeter(double &result)
{
   FloatM1D resultM1D(1, 0.0);
   FloatM1D simValueM1D(1, result);

   dmmPM->ReadProperty(DMM_PR_READ_MEASURE,
        static_cast<const PinML>(dmmPin), resultM1D, simValueM1D);
   result = resultM1D[UTL_SiteInfo::GetFirstActiveSite()][0];

   const unsigned BUFSIZE=128;
   char buff[BUFSIZE];
   snprintf(buff, BUFSIZE, "%g", result);
   return (strlen(buff));
}

// get the error code from the meter
//  return 0 if length is less then 32
// return > 0 --> number of characters read
int CSCHP34401AMeter_internal::getErrorCode(char *eCode, int size)
{
   int iRead = 0;

   if (size < 32)
    return 0;   // string length too short

   // There is no DMM generic driver function for this.  Continue to use
   // readPort / writeport.
   writePort((isDmm3458)?"ERRSTR?\n":"SYST:ERR?\n");
   iRead = readPort(eCode,size, false, "");

   return (iRead);
}

// clear all error from the meter
// return >= 0 --> number of characters written
// -1 = write fail...
int CSCHP34401AMeter_internal::clrError()
{  
   int iWrite = 0;
   
   // There is no DMM generic driver function for this.  Continue to use
   // readPort / writeport.
   iWrite = writePort((isDmm3458)?"ERR?\n":"*CLS\n");
	 if (isDmm3458) { // make sure query return is flushed
		 char eCode[256];
		 int iRead = readPort(eCode, sizeof(eCode), false, "");
	 }
   return (iWrite);
}

// set local mode 
// return >= 0 --> number of characters written
// -1 = write fail...
int CSCHP34401AMeter_internal::setLocMode()
{
   int iWrite = 0;
   std::cout << "Warning:  returning DMM to local mode." << std::endl;
   // There is no DMM generic driver function for this.  Continue to use
   // readPort / writeport.
   if (isRs232) // The following instruction is only supported for the Rs232 connection
     iWrite = writePort((isDmm3458)?"LOCK OFF\n":"SYST:LOC\n");
   else 
     iWrite=1;

   return (iWrite);
}

// set remote mode 
// return >= 0 --> number of characters written
// -1 = write fail...
int CSCHP34401AMeter_internal::setRemMode()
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

// reset the meter
// return >= 0 --> number of characters written
// -1 = write fail...
int CSCHP34401AMeter_internal::resetMeter()
{  
   int iWrite = 0;
   
   // There is no DMM generic driver function for this.  Continue to use
   // readPort / writeport.
   iWrite = writePort((isDmm3458)?"RESET\n":"*RST\n");
   
   return (iWrite);

}

int CSCHP34401AMeter_internal::getDoubleValueFromMeter( const char *cmd,
					       double &value)
{
   int iRet = 0;

   writePort( cmd );

   char readBuffer[MaxLen];
   // There is no DMM generic driver function for this.  Continue to use
   // readPort / writeport.
   iRet = readPort( readBuffer, MaxLen, false, "0.0" );
   if ( iRet > 0 ) {
       int ret = sscanf( readBuffer, "%lf", &value);
			 if (ret != 1) {
				 std::cout << "failed to convert string " << readBuffer << " to float." << std::endl;
				 std::string  detail = __FILE__;
				 COSMOS_THROW(Cosmos::RuntimeError, 
							 "sscanf failed in CSCHP34401AMeter_internal::getDoubleValueFromMeter", detail);
			 }
   } else {
       value = DMM_NO_VALUE;
   }

   //std::cout << "readMeter(readBuffer = " << readBuffer << ") " << value << std::endl;

   return (iRet);
}


// read the minimum average value from the meter
// return < 0 --> error occur
// return > 0 --> number of characters read
int CSCHP34401AMeter_internal::getMin(double &Min)
{
   // There is no DMM generic driver function for this.  Continue to use
   // readPort / writeport.
   return getDoubleValueFromMeter((isDmm3458)?"RMATH MIN\n":"CALC:AVER:MIN?\n",
				   Min );
}

// read the maximun average value from meter
// return < 0 --> error occur
// return > 0 --> number of characters read
int CSCHP34401AMeter_internal::getMax(double &Max)
{
   // There is no DMM generic driver function for this.  Continue to use
   // readPort / writeport.
   return getDoubleValueFromMeter((isDmm3458)?"RMATH MAX\n":"CALC:AVER:MAX?\n",
				   Max );
}


// read the average value from meter
// return < 0 --> error occur
// return > 0 --> number of characters read
int CSCHP34401AMeter_internal::getAver(double &Aver)
{
   // There is no DMM generic driver function for this.  Continue to use
   // readPort / writeport.
   return getDoubleValueFromMeter((isDmm3458)?"RMATH MEAN\n":"CALC:AVER:AVER?\n",
				   Aver );
}


// get voltage range
// return < 0 --> error occur
// return > 0 --> number of characters read
int CSCHP34401AMeter_internal::getVoltRng(double &Vrng)
{
   // Do not call the DMM generic driver function for GetMeasureRange.  We
   // want the actual meter hardware value, not the cached value.
   return getDoubleValueFromMeter((isDmm3458)?"DCV; RANGE?\n":"VOLT:DC:RANG?\n",
				   Vrng );
}


// get voltage resolution
// return < 0 --> error occur
// return > 0 --> number of characters read
int CSCHP34401AMeter_internal::getVoltRes(double &Vres)
{
   // Do not call the DMM generic driver function for GetMeasureResolution.  We
   // want the actual meter hardware value, not the cached value.
   return getDoubleValueFromMeter((isDmm3458)?"DCV; RES?\n":"VOLT:DC:RES?\n",
				   Vres );
}

// get resistor range
// return < 0 --> error occur
// return > 0 --> number of characters read
int CSCHP34401AMeter_internal::getResRng(double &Rrng)
{
   // Do not call the DMM generic driver function for GetMeasureRange.  We
   // want the actual meter hardware value, not the cached value.
   return getDoubleValueFromMeter((isDmm3458)?"OHMF; RANGE?\n":"FRES:RANG?\n",
				   Rrng );
}

// get resistor resolution
// return < 0 --> error occur
// return > 0 --> number of characters read
int CSCHP34401AMeter_internal::getResRes(double &Rres)
{
   // Do not call the DMM generic driver function for GetMeasureResolution.  We
   // want the actual meter hardware value, not the cached value.
   return getDoubleValueFromMeter((isDmm3458)?"OHMF; RES?\n":"FRES:RES?\n",
				   Rres );
}


// get current range 
// return < 0 --> error occur
// return > 0 --> number of characters read

// get number power line cycle base on mode input
// return < 0 --> error occur
// return > 0 --> number of characters read
int CSCHP34401AMeter_internal::getNPLC(eMode mode, double &nplc)
{
	// Convert legacy DMD enum to DMM generic driver enum.
	DMM_MEASURE_MODE newMode = DMM_DISCONNECTED;
	switch (mode) {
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
    
    if (Core::TesterBusIf().isSimMode()) 
    {
        nplc = 1.0 /*sim value*/;
    }
    else
    {
        DMM_NPLC_STRUCT nplcStruct(newMode, 0.0);
        dmmPM->ReadProperty(UTL::DMM_PR::DMM_PR_NPLC,
                static_cast<const PinML>(dmmPin), nplcStruct);
        nplc = nplcStruct.Nplc;
    } 

	// Determine the approximate number of characters read from the meter.
	const unsigned BUFSIZE=128;
	char buff[BUFSIZE];
	snprintf(buff, BUFSIZE, "%g", nplc);
	return (strlen(buff));
}


// get trigger delay
// return < 0 --> error occur
// return > 0 --> number of characters read
int CSCHP34401AMeter_internal::getTrigDel(double &delay)
{
  // Do not call the DMM generic driver function for GetMeasureRange.  We
  // want the actual meter hardware value, not the cached value.
  return getDoubleValueFromMeter((isDmm3458)?"DELAY?\n":"TRIG:DEL?\n",
				  delay );
}


// set voltage range
// return < 0 --> error occur
// return > 0 --> number of characters write
int CSCHP34401AMeter_internal::setVoltRng(double Vrng)
{
	// Note the DMM apps API takes PinM as input arg.
	
    DMMMeasureModeM1D mode(1, DMMMeasureModeM(DMM_MODE_MEASURE_V));
    dmmPM->WriteProperty(DMM_PR_MEASURE_MODE, dmmPin, mode);
   
    // A FloatM1D is used here, because the apps driver has previously defined
    // the DMM_PR_MEASURE_RANGE property as UTL_PROPERTY_VALUE_FLOAT_PM1D.
    // Size == 1 (we don't really need an array here), and the value is rng.
    FloatM1D rangeM1D(1, Vrng);
    dmmPM->WriteProperty(DMM_PR_MEASURE_RANGE, PinML(dmmPin), rangeM1D);

	// Determine the approximate number of characters written.
	const unsigned BUFSIZE=128;
	char buff[BUFSIZE];
	snprintf(buff, BUFSIZE, "VOLT:DC:RANG %g\n", Vrng);
	return (strlen(buff));
}

// set voltage resolution
// return < 0 --> error occur
// return > 0 --> number of characters write
int CSCHP34401AMeter_internal::setVoltRes(double Vres)
{
	// Note the DMM apps API requires PinM as input arg.  Use the iterator to
	// convert.
    DMMMeasureModeM1D mode(1, DMMMeasureModeM(DMM_MODE_MEASURE_V));
    dmmPM->WriteProperty(DMM_PR_MEASURE_MODE, dmmPin, mode);

    FloatM1D resM1D(1, Vres);
    dmmPM->WriteProperty(DMM_PR_MEASURE_RESOLUTION, PinML(dmmPin), resM1D);
    

	// Determine the approximate number of characters written.
	const unsigned BUFSIZE=128;
	char buff[BUFSIZE];
	snprintf(buff, BUFSIZE, "VOLT:DC:RES %g\n", Vres);
	return (strlen(buff));
}

// set current resolution
// return < 0 --> error occur
// return > 0 --> number of characters write
int CSCHP34401AMeter_internal::setIRes(double Ires)
{
	// Note the DMM apps API takes PinM as input arg.
    DMMMeasureModeM1D mode(1, DMMMeasureModeM(DMM_MODE_MEASURE_I));
    dmmPM->WriteProperty(DMM_PR_MEASURE_MODE, dmmPin, mode);

    FloatM1D resM1D(1, Ires);
    dmmPM->WriteProperty(DMM_PR_MEASURE_RESOLUTION, PinML(dmmPin), resM1D);

	// Determine the approximate number of characters written.
	const unsigned BUFSIZE=128;
	char buff[BUFSIZE];
	snprintf(buff, BUFSIZE, "CURR:DC:RES %g\n", Ires);
	return (strlen(buff));
}


// set resistor range
// return < 0 --> error occur
// return > 0 --> number of characters write
int CSCHP34401AMeter_internal::setResRng(double Rrng)
{
	// Note the DMM apps API takes PinM as input arg.
    DMMMeasureModeM1D mode(1, DMMMeasureModeM(DMM_MODE_MEASURE_R4W));
    dmmPM->WriteProperty(DMM_PR_MEASURE_MODE, dmmPin, mode);

    FloatM1D rngM1D(1, Rrng);
    dmmPM->WriteProperty(DMM_PR_MEASURE_RANGE, PinML(dmmPin), rngM1D);

	// Determine the approximate number of characters written.
	const unsigned BUFSIZE=128;
	char buff[BUFSIZE];
	snprintf(buff, BUFSIZE, "FRES:RANG %g\n", Rrng);
	return (strlen(buff));
}


// set resistor range
// return < 0 --> error occur
// return > 0 --> number of characters write
int CSCHP34401AMeter_internal::setResRes(double Rres)
{
	// Note the DMM apps API takes PinM as input arg.
    DMMMeasureModeM1D mode(1, DMMMeasureModeM(DMM_MODE_MEASURE_R4W));
    dmmPM->WriteProperty(DMM_PR_MEASURE_MODE, dmmPin, mode);

    FloatM1D resM1D(1, Rres);
    dmmPM->WriteProperty(DMM_PR_MEASURE_RESOLUTION, PinML(dmmPin), resM1D);

	// Determine the approximate number of characters written.
	const unsigned BUFSIZE=128;
	char buff[BUFSIZE];
	snprintf(buff, BUFSIZE, "FRES:RES %g\n", Rres);
	return (strlen(buff));
}

// set input impedance
// return < 0 --> error occurred
// return > 0 --> number of characters written
int CSCHP34401AMeter_internal::setInputImpedance(double res)
{
    FloatM1D impM1D(1, res);
    dmmPM->WriteProperty(DMM_PR_INPUT_IMPEDANCE, PinML(dmmPin), impM1D);
	// Determine the approximate number of characters written.
	return (strlen("INP:IMP:AUTO OFF"));
}


// set number power line cycle base on mode input
// return < 0 --> error occur
// return > 0 --> number of characters read
int CSCHP34401AMeter_internal::setNPLC(eMode mode, double nplc)
{
	// Convert legacy DMD enum to DMM generic driver enum.
	DMM_MEASURE_MODE newMode = DMM_DISCONNECTED;
	switch (mode) {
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
    if (!Core::TesterBusIf().isSimMode()) 
    {
        DMM_NPLC_STRUCT nplcStruct(newMode, nplc);
        dmmPM->WriteProperty(DMM_PR_NPLC, PinML(dmmPin), nplcStruct);
    }

	// Determine the approximate number of characters written.
	return (strlen("VOLT:DC:NPLC 10\n"));
}

// set wire mode (2wire,4wire)
// return >= 0 --> number of characters written
// -1 = write fail...
int  CSCHP34401AMeter_internal::setWireMode(eWire wire)
{
 //enum eWire {two_Wire,four_Wire};
	// Convert legacy DMD enum to DMM generic driver enum.
	DMM_MEASURE_MODE newMode = DMM_DISCONNECTED;
	switch (wire) {
	case two_Wire:
		newMode = DMM_MODE_MEASURE_R2W; break;
	case four_Wire:
		newMode = DMM_MODE_MEASURE_R4W; break;
	default:
		 std::ostringstream  detail;
		 detail << "mode=" << wire << " file " << __FILE__ << ", line " << __LINE__ ;
		 COSMOS_THROW(Cosmos::RuntimeError, 
					 "Illegal 'wire mode' requeseted in CSCHP34401AMeter_internal::setWireMode.",
					 detail.str());
		 break;
	}

	// Note the DMM apps API takes PinM as input arg.
    DMMMeasureModeM1D modeD(1, newMode); 
    dmmPM->WriteProperty(DMM_PR_MEASURE_MODE, dmmPin, modeD);

	// Determine the approximate number of characters written.
	return (strlen("VOLT:DC:NPLC 10\n"));
}


// set Autozero mode
// return >= 0 --> number of characters written
// -1 = write fail...
int CSCHP34401AMeter_internal::setAutoZero(eAutoZero autoZero)
{
	// Convert legacy DMD enum to DMM generic driver enum.
	DMM_AUTO_ZERO newMode = DMM_AUTO_ZERO_OFF;
	switch (autoZero) {
 //enum eAutoZero { AUTO_ZERO_OFF, AUTO_ZERO_ONCE, AUTO_ZERO_ON };
	case AUTO_ZERO_OFF:
		newMode = DMM_AUTO_ZERO_OFF; break;
	case AUTO_ZERO_ONCE:
		newMode = DMM_AUTO_ZERO_ONCE; break;
	case AUTO_ZERO_ON:
		newMode = DMM_AUTO_ZERO_ON; break;
	// Do not include a default case in the switch.  We want the compiler to
	// warn us if there are any missing cases.
	}

    DMMAutoZeroM1D autoZeroM1D(1, DMMAutoZeroM(newMode));
    dmmPM->WriteProperty(DMM_PR_AUTO_ZERO, PinML(dmmPin), autoZeroM1D); 
	// Determine the approximate number of characters written.
	return (strlen("ZERO:AUTO OFF\n"));
}


// set trigger delay (max is 3600 second
// return >= 0 --> number of characters written
// -1 = write fail...
int CSCHP34401AMeter_internal::setTrigDel(double delay)
{
  int iWrite = 0;
  char cmdStr[64];

  if ((delay < 0.0) || (delay > 3600.0))
    delay = 0;

  // There is no DMM generic driver function for this.  Continue to use
  // readPort / writeport.
  sprintf(cmdStr,(isDmm3458)?"DELAY %lg\n":"TRIG:DEL %lf\n",delay);
  iWrite = writePort(cmdStr);

  return (iWrite);
}

// config voltage range
// return >= 0 --> number of characters written
// -1 = write fail...
int CSCHP34401AMeter_internal::confVoltRng(eVrng Vrng,int sample = 1)
{
  if ((sample <= 0) || (sample > MaxSample))
    sample = 1;
  m_nSample = sample;

  double rng;
  switch (Vrng) {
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


// config resistor range
// return >= 0 --> number of characters written
// -1 = write fail...
int CSCHP34401AMeter_internal::confResRng(eRrng Rrng,int sample = 1)
{
  if ((sample <= 0) || (sample > MaxSample))
    sample = 1;
  m_nSample = sample;

  double rng;
  switch (Rrng) {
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
  // TODO for now harcode to 4wires and default resolution
  DMMMeasureModeS mode;
    switch (four_Wire) {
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
    DMM_CONFIG_STRUCT cfg(mode, rng, -1.0);
    dmmPM->WriteProperty(DMM_PR_CONFIG, PinML(dmmPin), cfg);

  if (sample > 1)
    setupMathFunc(sample);
	// Determine the approximate number of characters written.
	return strlen("FUNC OHMF,1E+3,DEF");
}


// config current range
// return >= 0 --> number of characters written
// -1 = write fail...
int CSCHP34401AMeter_internal::confIRng(eIrng Irng,int sample = 1)
{
  if ((sample <= 0) || (sample > MaxSample))
    sample = 1;
  m_nSample = sample;

  double rng;
  switch (Irng) {
  case hundredNanoAmp:  rng = 1E-7; break;
  case oneMicroAmp:     rng = 1E-6; break;
  case tenMicroAmp:     rng = 1E-5; break;
  case hundredMicroAmp: rng = 1E-4; break;
  case oneMiliAmp:     rng = 1E-3; break;
  case tenMiliAmp:     rng = 1E-2; break;
  case hundredMiliAmp: rng = 1E-1; break;
  case oneAmp:         rng = 1E+0; break;
  case threeAmp:       rng = 3E+0; break;
  case defaultAmp:     rng = -1;   break;  // auto-ranging
  default:             rng = 1E-1; break;
  }
  // TODO for now harcode to default resolution
  DMM_CONFIG_STRUCT cfg(DMM_MODE_MEASURE_I, rng, -1.0);
  dmmPM->WriteProperty(DMM_PR_CONFIG, PinML(dmmPin), cfg);
  if (sample > 1)
    setupMathFunc(sample);
	// Determine the approximate number of characters written.
	return strlen("FUNC DCI,1E+3,DEF");
}

// common dmd config
// return >= 0 --> success
// -1 = write fail...
// Note:  It's difficult to determine if initialization was successful,
// especially with the RS232 connection.  For dmdInit(), "success" means that
// the DMM driver Initialize was called, and the 34401A inventory unit is
// present.
bool CSCHP34401AMeter_internal::dmdInit( bool utTest)
{
	// Note the DMM apps API takes PinM as input arg.
    PinML pins(dmmPin);
    dmmPM->WriteProperty(DMM_PR_INITIALIZE, pins, 0);
	// This requires that the inventory system can detect the 34401A, which it
	// currently cannot (as of MGPIB baselines 06_09_2013).
	if (dmmPin.Valid()) {
		return true;
	};
	return false;
}

// dmd Volt config
// return >= 0 --> number of characters written
// -1 = write fail...
int CSCHP34401AMeter_internal::dmdVoltConfig()
{
	// Note the DMM apps API takes PinM as input arg.
    DMM_CONFIG_STRUCT cfg(DMM_MODE_MEASURE_V, 10.0, 0.00001);
    dmmPM->WriteProperty(DMM_PR_CONFIG, PinML(dmmPin), cfg);
	// Determine the approximate number of characters written.
	return strlen("CONF:VOLT:DC 10, 0.00001\n");
}

// dmd FRes config
// return >= 0 --> number of characters written
// -1 = write fail...
int CSCHP34401AMeter_internal::dmdFResConfig()
{
    // SPR 148444: Do not call the DMM generic driver function for
    // dmdFResConfig.  The DMM generic driver does not currently support
    // auto-ranging.
    DMMMeasureModeS mode;
    switch (four_Wire) {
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
    DMM_CONFIG_STRUCT cfg(mode, 1e7, -1.0);
    dmmPM->WriteProperty(DMM_PR_CONFIG, PinML(dmmPin), cfg);
    DMM_CONFIG_STRUCT cfg1(mode, -1, -1.0);
    dmmPM->WriteProperty(DMM_PR_CONFIG, PinML(dmmPin), cfg1); // force range=AUTO

    return strlen("CONF:FRES 10000000, MIN;:FRES:RANG:AUTO ON\n");
}



void CSCHP34401AMeter_internal::InputStack::flushInputStack ( )
{
    m_inputStrings.clear ( );
}

