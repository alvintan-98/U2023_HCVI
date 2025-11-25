#include "UnisonDriver.h"
#include "propertiesScpi.h"
#include "config/infrastructures/RackInfrastruc/BusSM.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include <errno.h>
#include <iostream>
#include <stdio.h>
#include <sys/poll.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <math.h>
#include "externalbus/DataAccess.h"
#include "externalbus/drivers/ni_gpib/GPIBBusAccess.h"
#include "externalbus/drivers/usbGpib/PrologixBusAccess.h"
#include <vector>
#include <algorithm>
#include <thread>

using namespace LTXC;

namespace {
//#define DMMSCPI_DEBUG
#ifdef DMMSCPI_DEBUG
	int showDebugSCPI(1);
#else
	int showDebugSCPI(0);
#endif
  
  std::map<std::thread::id, bool> _foundDevice;

	class timerTS {
  public:
		timerTS(bool debug, const char* header) : m_debug(debug)
				                              			, m_header(header) {
			if (debug) gettimeofday(&m_starttv, NULL);
		}

		~timerTS() {
			if (m_debug) {
        struct timeval endTime;
        gettimeofday(&endTime, NULL);

        if (m_starttv.tv_usec > endTime.tv_usec) {
		      endTime.tv_usec += 1000000;  // add 1,000,000 usec
		      endTime.tv_sec -= 1;  // subtract 1sec
        }
        std::string fileName("/tmp/");
        fileName += m_header;
        fileName += ".txt";
        std::fstream local_stream(fileName.c_str(), std::fstream::out | std::fstream::app);
        char buffer[1024];
        snprintf(buffer, 1024, "%ld.%06lds\n", (endTime.tv_sec - m_starttv.tv_sec)
                                             , (endTime.tv_usec - m_starttv.tv_usec));
        local_stream<<buffer<<std::endl;
        local_stream.close();
			}
		}
	private:
		timerTS();

		struct timeval m_starttv;
		bool m_debug;
		std::string m_header;
	};
	bool _debug(false);


}//namespace


DMM_PR_STRING_DMMSCPI::DMM_PR_STRING_DMMSCPI(DMM_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels):
			UTL_PROPERTY_STRING_PM1D(propertyId, usageFlags, maxChannels, ""),
			m_timeOut(500), m_gpibTimeOut(11), m_useInputStack(true), m_onOutputWaitForEndOfCmd(true)
{
}


DMM_PR_INITIALIZE_DMMSCPI::~DMM_PR_INITIALIZE_DMMSCPI()
{
}

// Attempt to open the requested serial port.
// Args:
//    portNumber (typically 0)
// Return:
///   Linux file descriptor, if successful, else -1.
void DMM_PR_INITIALIZE_DMMSCPI::configBus(ExtItf::BusAccess &busAccess)
{
    // In order to make the 'is meter present?' test quick and quiet, set the
    // timeout interval to a small amount, and suppress the timeout messages.
    bool m_suppressTimeOutMsg = true;

    if (! LTXC::Core::TesterBusIf().isSimMode())
    {
        ExtItf::BusConfigList busConfigList = busAccess.getBusConfigList();
        for (auto it = busConfigList.begin(); it != busConfigList.end(); ++it) {
            if ((*it).setting.compare("HUPCL") == 0) {
                std::stringstream ss;
                ss << HUPCL;
                (*it).value = ss.str();
            }
            if ((*it).setting.compare("Stop Bits") == 0) {
                std::stringstream ss;
                ss << CSTOPB;
                (*it).value = ss.str();
            }
        }
        try {
            busAccess.setBusConfig(busConfigList);
        } catch (Cosmos::OutOfBounds &e) {
            std::cout << "Error at: " << e.what() << ":" << e.where() << std::endl;
        };
    }  // if (! isSimMode())
    return;
}

//-----------------------------------------------------------------------------
// UTL_DMM::Initialize
//-----------------------------------------------------------------------------
void DMM_PR_INITIALIZE_DMMSCPI::Write(utl_IPinML const &pins, int const &)
{
	// In order to make the meter init quick and quiet, set the timeout
	// interval to a small amount, and suppress the timeout messages.
	int previous_timeOut = dmmString->m_timeOut;

	// Use a shorter timeout for setup, which may have frequent timeouts if the
	// meter is not connected.  Use longer timeouts for making measurements,
	// which may take several seconds for 6.5 digits 100 PLC.
	const unsigned int setup_timeout = 400;   // milliseconds
	dmmString->m_timeOut = setup_timeout;
	m_suppressTimeOutMsg = false;
  if (_foundDevice.count(std::this_thread::get_id()) == 0) {
    try {
			// Do not open the serial port if it's already been opened during the
			// current session.

      Core::Resource rsrc(pins.GetFilteredTesterBusResource());
      for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        ExtRack::BusSM &bus = dynamic_cast<ExtRack::BusSM &>((*sItr).getInstrument().getBus());
        ExtItf::BusAccess& busAccess = bus.getBusAccess();
        if (!Core::TesterBusIf().isSimMode()) {
          if (busAccess.getType().compare("GPIB") == 0){
            configGpibBus(dmmString->m_gpibTimeOut=13, busAccess); // 13 = 10s timeout
            _foundDevice[std::this_thread::get_id()] = true;
            dynamic_cast<ExtItf::GPIBBusAccess &>(busAccess).interfaceClear();
          }
          else if (busAccess.getType().compare("RS232") == 0) {
            configBus(busAccess);
            _foundDevice[std::this_thread::get_id()] = true;
          }
          else if (busAccess.getType().compare("USB-GPIB") == 0) {
            _foundDevice[std::this_thread::get_id()] = true;
            dynamic_cast<ExtItf::PrologixBusAccess &>(busAccess).interfaceClear();
          }
          else if (busAccess.getType().compare("USB-TMC") == 0) {
            _foundDevice[std::this_thread::get_id()] = true;
          }
          else {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Failed to find valid meter type",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
          }
        }

        // Disable software handshaking and buffered input during meter init.
        dmmString->useInputStack(false); 
        double readRes(0.0);
        if (!Core::TesterBusIf().isSimMode())
          dmmString->getDoubleValueFromMeter(pins, "SYST:BEEP:STAT?\n", readRes);
        if (readRes) // turn off beeper so that there is no beeping while performing math averaging
          dmmString->Write(pins, StringM1D(1, "SYST:BEEP:STAT OFF\n"));
        // command SYST:REM only for RS323
        if(busAccess.getType().compare("GPIB") == 0)
          dmmString->Write(pins, StringM1D(1,  "*CLS;*RST;\n"));
        else if(busAccess.getType().compare("USBGPIB") == 0)
          dmmString->Write(pins, StringM1D(1,  "*RST;\n"));
        else 
          dmmString->Write(pins, StringM1D(1, "SYST:REM;*CLS;*RST;\n"));
      }
    } catch (...) {
      // Restore previous timeout and message settings before returning.

      // The catch and re-throw technique allows the code to catch any
      // exception, perform necessary cleanup, and re-throw the exception
      // without losing any strack trace information.  See sec 14.3.2 of
      // Stroustrup C++ (special edition).
      dmmString->m_timeOut = 5000;
      m_suppressTimeOutMsg = false;
      throw;
    }
  }

	// Restore previous timeout and message settings before returning.
  dmmString->m_timeOut = 5000;
	m_suppressTimeOutMsg = false;
	// Enable software handshaking after successful meter init.
	dmmString->useInputStack(true);
	dmmString->m_inputStack.flushInputStack();

	// Set initial meter configuration.
	dmmString->Write(pins, StringM1D(1,(char *) "ZERO:AUTO ONCE\n"));

	dmmString->Write(pins, StringM1D(1, "*CLS;\n")); // Clear Error
	dmmNplc->Write(pins, DMM_NPLC_STRUCT(FRes, 10)); // 10 PLC
	dmmNplc->Write(pins, DMM_NPLC_STRUCT(Volt, 10)); // 10 PLC
	utl_IPinMLIter pinItr;
	for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
		dmmMeasureSamples->SetCache((*pinItr).GetInstance(), 1);// # samples = 1
	}
	dmmString->setupMathFunc(pins , 1); // # samples = 1
}

void DMM_PR_INITIALIZE_DMMSCPI::configGpibBus(int tmo, ExtItf::BusAccess &busAccess) 
{
    ExtItf::BusConfigList busConfigList = busAccess.getBusConfigList();
    for (auto it = busConfigList.begin(); it != busConfigList.end(); ++it) {
      if ((*it).setting.compare("IbcEOT") == 0) {
        (*it).value = "1";
      }
      if ((*it).setting.compare("IbcTMO") == 0) {
        std::string tmoStr(std::to_string(tmo));
        (*it).value = tmoStr;
      }
      if ((*it).setting.compare("IbcEOSchar") == 0) {
        std::stringstream ss;
        ss << "10";
        (*it).value = ss.str();
      }
    }
    try {
        busAccess.setBusConfig(busConfigList);
    } catch (Cosmos::OutOfBounds &e) {
        std::cout << "Error at: " << e.what() << ":" << e.where() << std::endl;
    };
}

// The constraint values for DMM measure range depend on measure mode
// (voltage, current, or resistance).
void DMM_PR_MEASURE_RANGE_DMMSCPI::getConstraintPerMode(DMM_MEASURE_MODE mode,
	double& min, double& max) const
{
	const double minVolt    = -1000.0;
	const double maxVolt    =  1000.0;
	const double minOhms    =  0.0;
	const double maxOhms    =  1.0E+15;
	const double minCurrent = -10.0;
	const double maxCurrent =  10.0;

	// Initialize to zero.
	min = 0.0;
	max = 0.0;
	switch (mode) {
		case DMM_MODE_MEASURE_V:
			min = minVolt;
			max = maxVolt;
			break;
		case DMM_MODE_MEASURE_I:
			min = minCurrent;
			max = maxCurrent;
			break;
		case DMM_MODE_MEASURE_R2W:
		case DMM_MODE_MEASURE_R4W:
			min = minOhms;
			max = maxOhms;
			break;
		case DMM_DISCONNECTED:
			break;
		default:
			UTL_ErrorValueList errors;
			errors.push_back(UTL_ErrorValueInfo("Measure mode", static_cast<DMMMeasureModeM1D>(mode)));
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid measure mode.", NO_SITES, errors, __FILE__, __LINE__);
			return;
	}
}

void DMM_PR_MEASURE_RANGE_DMMSCPI::GetConstraints(utl_IPinML const &pins,
		FloatM1D &mini, FloatM1D &maxi) const
{
	// Default contraints values are +/- max double.
	DMMMeasureModeM1D modeM1D(pins.GetNumPins());
	// GetProperty will read the measure mode from the cache.
	propMgr->GetProperty(DMM_PR_MEASURE_MODE, pins, modeM1D);

	if (dmmMeasureMode->GetScalar(pins, modeM1D)) {
		DMM_MEASURE_MODE mode = modeM1D.GetScalarValue();
		double min=0.0, max=0.0;
		getConstraintPerMode(mode, min, max);
		mini = min;
		maxi = max;

	}
	else {
		utl_IPinMLIter pinItr;
		utl_IREnumM1DIter modeItr(modeM1D, pinItr);
		utl_IRWDataM1DIter<ITER_SVTYPE> minItr(mini, pinItr);
		utl_IRWDataM1DIter<ITER_SVTYPE> maxItr(maxi, pinItr);
		for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
			double min=0.0, max=0.0;
			getConstraintPerMode(static_cast<DMM_MEASURE_MODE>(*modeItr), min, max);
			*minItr = min;
			*maxItr = max;
		}  // for pinItr
	}
}

void DMM_PR_MEASURE_RANGE_DMMSCPI::Read(utl_IPinML const &pins, FloatM1D &value)
	{
		DMMMeasureModeM1D modeM1D(pins.GetNumPins());
		// GetProperty will read the measure mode from the cache.
		propMgr->GetProperty(DMM_PR_MEASURE_MODE, pins, modeM1D);
		utl_IPinMLIter pinItr;
		utl_IREnumM1DIter modeItr(modeM1D, pinItr);
		utl_IRWFloatM1DIter dataItr(value, pinItr);
		for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
			DMM_MEASURE_MODE mode = static_cast<DMM_MEASURE_MODE>(*modeItr);
			if (mode == DMM_DISCONNECTED) {
				*dataItr = 0.0;
				continue;  // continue to next pin 
			}
			std::ostringstream buff;
			switch (mode) {
				case DMM_MODE_MEASURE_V:
					buff << "VOLT:DC:RANG? " << " \n";
					break;
				case DMM_MODE_MEASURE_I:
					buff << "CURR:DC:RANG? " << " \n";
					break;
				case DMM_MODE_MEASURE_R2W:
					buff << "RES:RANG? " << " \n";
				case DMM_MODE_MEASURE_R4W:
					buff << "FRES:RANG?" << " \n";
					break;
				case DMM_DISCONNECTED:
					// This case handled prior to switch stmt.
					break;
				default:
					UTL_ErrorValueList errors;
					errors.push_back(UTL_ErrorValueInfo("Measure mode", static_cast<DMMMeasureModeM1D>(mode)));
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid measure range.", NO_SITES, errors, __FILE__, __LINE__);
					return;
			}
			double result;
    dmmString->getDoubleValueFromMeter(pins, buff.str().c_str(), result);
			*dataItr = result;
		}  // for pinItr
	}

void DMM_PR_MEASURE_RANGE_DMMSCPI::Write(utl_IPinML const &pins, FloatM1D const &value)
{
	{
		DMMMeasureModeM1D modeM1D(pins.GetNumPins());
		// GetProperty will read the measure mode from the cache.
		propMgr->GetProperty(DMM_PR_MEASURE_MODE, pins, modeM1D);
		utl_IPinMLIter pinItr;
		utl_IRFloatM1DIter dataItr(value, pinItr);
		for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
			int instance = (*pinItr).GetInstance();
			DMM_MEASURE_MODE mode = dmmMeasureMode->GetCache(instance);
			std::ostringstream buff;
			// Get numeric value and discard units string before sending cmd
			// to the DMM.
			FloatM const f = *dataItr;
			double const data = f.GetScalarValue();
			switch (mode) {
				case DMM_MODE_MEASURE_V:
					buff << "VOLT:DC:RANG " << data << " \n";
					break;
				case DMM_MODE_MEASURE_I:
					buff << "CURR:DC:RANG " << data << " \n";
					break;
				case DMM_MODE_MEASURE_R2W:
					buff << "RES:RANG " << data << " \n";
				case DMM_MODE_MEASURE_R4W:
					buff << "FRES:RANG " << data << " \n";
					break;
				case DMM_DISCONNECTED:
					continue;  // continue to next pin 
				default:
					UTL_ErrorValueList errors;
					errors.push_back(UTL_ErrorValueInfo("Measure mode", static_cast<DMMMeasureModeM1D>(mode)));
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid measure range.", NO_SITES, errors, __FILE__, __LINE__);
					return;
			}
			dmmString->Write(pins, StringM1D(1, buff.str().c_str()));
			SetCache((*pinItr).GetInstance(), *dataItr);
		}  // for pinItr
	}
}

//-----------------------------------------------------------------------------
// UTL_DMM::Measure
//-----------------------------------------------------------------------------

bool DMM_PR_MEASURE_SETUP_DMMSCPI::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
	DMM_MEASURE_SETUP_STRUCT const &val(static_cast<DMM_MEASURE_SETUP_STRUCT const &>(value));
	switch (val.Task) {
		case DMM_MEASURE_TASK:
			// atomic validation
			if (!propMgr->ValidateProperty(DMM_PR_MEASURE_RANGE, pins, FloatM1D(pins.GetNumPins(), val.Range.GetScalarValue())) ||
					!propMgr->ValidateProperty(DMM_PR_MEASURE_RESOLUTION, pins, FloatM1D(pins.GetNumPins(), val.Resolution.GetScalarValue())))
				return false;

			// TODO: maybe something else
			break;

		default:
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
					"Unsupported API (DMMSCPI/DMM_MEASURE)", UTL_VOID, NO_SITES,
					"Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
			return false;
	}
	return true;
}

bool DMM_PR_MEASURE_SETUP_DMMSCPI::Validate(int hwType, int pinIndex, UTL_GENERIC_STRUCT const &value) const
{
	DMM_MEASURE_SETUP_STRUCT const &val(static_cast<DMM_MEASURE_SETUP_STRUCT const &>(value));
	return true;
}


void DMM_PR_MEASURE_SETUP_DMMSCPI::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
	DMM_MEASURE_SETUP_STRUCT const &val(static_cast<DMM_MEASURE_SETUP_STRUCT const &>(value));
	if (val.Task == DMM_MEASURE_TASK) {

		DMMMeasureModeM1D mode(pins.GetNumPins());
		propMgr->GetProperty(DMM_PR_MEASURE_MODE, pins, mode);
		FloatM1D data(pins.GetNumPins());
		data = (val.Range).GetScalarValue();
		dmmMeasureRange->Write(pins, data);
		double const resolution(val.Resolution.GetScalarValue());
		UnsignedM1D samples(pins.GetNumPins());
		propMgr->GetProperty(DMM_PR_MEASURE_SAMPLES, pins, samples);
		if (samples == 0) {
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Number of samples not set.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
			samples = 1;
		}

			// UTL_DMDSites sites;
		char cmdStrRang[100];
		char cmdStrRes[100];
		utl_IPinMLIter pinItr;
		utl_IREnumM1DIter modeItr(mode, pinItr);
		//utl_IRUnsignedM1DIter sampleItr(samples, pinItr);
		//for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
		for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
			SITE site = (*pinItr).GetSite();
			unsigned int firstSample = samples[site][0];
			switch (*modeItr) {
				case DMM_MODE_MEASURE_I:
					confIRng(pins, defaultAmp, firstSample);
					sprintf(cmdStrRang,"CURR:DC:RANG %lf\n",val.Range.GetScalarValue());//HPSCPIMeter->setIRng(val.Range);
					sprintf(cmdStrRes,"CURR:DC:RES %lf\n",val.Resolution.GetScalarValue());//HPSCPIMeter->setIRes(val.Resolution);
					break;
				case DMM_MODE_MEASURE_V:
					confVoltRng(pins ,defaultVolt, firstSample);
					sprintf(cmdStrRang,"VOLT:DC:RANG %lf\n",val.Range.GetScalarValue());//HPSCPIMeter->setVoltRng(val.Range);
					sprintf(cmdStrRes,"VOLT:DC:RES %lf\n",val.Resolution.GetScalarValue());//HPSCPIMeter->setVoltRes(val.Resolution);
					break;
				case DMM_MODE_MEASURE_R2W:
					confResRng(pins, defaultOhm, firstSample);
					setWireMode(pins, two_Wire);
					sprintf(cmdStrRang,"FRES:RANG %lf\n",val.Range.GetScalarValue());//HPSCPIMeter->setResRng(val.Range);
					sprintf(cmdStrRes,"FRES:RES %lf\n",val.Resolution.GetScalarValue());//HPSCPIMeter->setResRes(val.Resolution);
					break;
				case DMM_MODE_MEASURE_R4W:
					confResRng(pins, defaultOhm, firstSample);
					setWireMode(pins, four_Wire);
					sprintf(cmdStrRang,"FRES:RANG %lf\n",val.Range.GetScalarValue());//HPSCPIMeter->setResRng(val.Range);
					sprintf(cmdStrRes,"FRES:RES %lf\n",val.Resolution.GetScalarValue());//HPSCPIMeter->setResRes(val.Resolution);
					break;
				case DMM_DISCONNECTED:
					continue;  // continue to next pin 
					break;
				default:
					UTL_ErrorValueList errors;
					errors.push_back(UTL_ErrorValueInfo("Measure mode", mode));
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid measure mode.", NO_SITES, errors, __FILE__, __LINE__);
					return;
			}
			dmmString->Write(pins, StringM1D(1,cmdStrRang));
			dmmString->Write(pins, StringM1D(1,cmdStrRes));
			dmmMeasureResolution->SetCache((*pinItr).GetInstance(), resolution);
		}  // for pinItr
		//}
	}
	//else // should never reach here thanks to validate
}
void  DMM_PR_MEASURE_SETUP_DMMSCPI::confIRng(utl_IPinML const &pins, eIrng Irng, int sample/* = 1*/)
{
	char cmdStr[64];

	if ((sample <= 0) || (sample > MaxSample))
		sample = 1;

	//dmmInitialize->m_nSample = sample;
	UnsignedM1D samples(1, sample);
	propMgr->WriteProperty(DMM_PR_MEASURE_SAMPLES, pins, samples);
	switch (Irng)
	{
		case tenMiliAmp: 
			sprintf(cmdStr,"CONF:CURR:DC 1E-2\n");
			break;
		case hundredMiliAmp:
			sprintf(cmdStr,"CONF:CURR:DC 1E-1\n");
			break;
		case oneAmp:
			sprintf(cmdStr,"CONF:CURR:DC 1.0\n");
			break;
		case threeAmp:
			// Use of the three amp range requires a separate meter input wire.
			sprintf(cmdStr,"CONF:CURR:DC 3.0\n");
			break;
		case defaultAmp:
			sprintf(cmdStr,"CONF:CURR:DC def\n");
			break;
		default: 
			sprintf(cmdStr,"CONF:CURR:DC 1E-1\n");
	}

	dmmString->Write(pins, StringM1D(1,cmdStr));

	if (sample > 1)
		dmmString->setupMathFunc(pins, sample);
}

void  DMM_PR_MEASURE_SETUP_DMMSCPI::confVoltRng(utl_IPinML const &pins, eVrng Vrng, int sample /*= 1*/)
{
	char cmdStr[64];

	if ((sample <= 0) || (sample > MaxSample))
		sample = 1;

	//dmmInitialize->m_nSample = sample;
	UnsignedM1D samples(1, sample);
	propMgr->WriteProperty(DMM_PR_MEASURE_SAMPLES, pins, samples);
	switch (Vrng)
	{
		case hundredMiliVolt:
			sprintf(cmdStr,"CONF:VOLT:DC 1E-1\n");
			break;
		case oneVolt:
			sprintf(cmdStr,"CONF:VOLT:DC 1E+0\n");
			break;
		case tenVolt:
			sprintf(cmdStr,"CONF:VOLT:DC 1E+1\n");
			break;
		case hundredVolt:
			sprintf(cmdStr,"CONF:VOLT:DC 1E+2\n");
			break;
		case thousandVolt:
			sprintf(cmdStr,"CONF:VOLT:DC 1E+3\n");
			break;
		case defaultVolt:
			sprintf(cmdStr,"CONF:VOLT:DC def\n");
			break;
		default: 
			sprintf(cmdStr,"CONF:VOLT:DC 1E+1\n");
	}

	dmmString->Write(pins, StringM1D(1,cmdStr));

	if (sample > 1)
		dmmString->setupMathFunc(pins, sample);

}

void DMM_PR_MEASURE_SETUP_DMMSCPI::confResRng(utl_IPinML const &pins, eRrng Rrng,int sample /*= 1*/)
{
	char cmdStr[64];

	if ((sample <= 0) || (sample > MaxSample))
		sample = 1;

	//dmmInitialize->m_nSample = sample;
	UnsignedM1D samples(1, sample);
	propMgr->WriteProperty(DMM_PR_MEASURE_SAMPLES, pins, samples);
	switch (Rrng)
	{
		case tenOhm:
			sprintf(cmdStr,"CONF:FRES 1E+1\n");
			break;
		case fiftyOhm:
			sprintf(cmdStr,"CONF:FRES 5E+1\n");
			break;
		case hundredOhm:
			sprintf(cmdStr,"CONF:FRES 1E+2\n");
			break;
		case oneKOhm:
			sprintf(cmdStr,"CONF:FRES 1E+3\n");
			break;
		case tenKOhm:
			sprintf(cmdStr,"CONF:FRES 1E+4\n");
			break;
		case hundredKOhm:
			sprintf(cmdStr,"CONF:FRES 1E+5\n");
			break;
		case oneMOhm:
			sprintf(cmdStr,"CONF:FRES 1E+6\n");
			break;
		case tenMOhm:
			sprintf(cmdStr,"CONF:FRES 1E+7\n");
			break;
		case hundredMOhm:
			sprintf(cmdStr,"CONF:FRES 1E+8\n");
			break;
		case defaultOhm:
			sprintf(cmdStr,"CONF:FRES def\n");  // auto-ranging
			break;
		default: 
			sprintf(cmdStr,"CONF:FRES 1E+4\n");
	}

	dmmString->Write(pins, StringM1D(1,cmdStr));
	if (sample > 1)
		dmmString->setupMathFunc(pins, sample);
}


void DMM_PR_MEASURE_SETUP_DMMSCPI::setWireMode(utl_IPinML const &pins, eWire wire)
{
	char cmdStr[64];

	switch(wire)
	{
		case two_Wire:
			sprintf(cmdStr,"CONF:RES\n");
			break;
		case four_Wire:
			sprintf(cmdStr,"CONF:FRES\n");
			break;
		default:  // invalid selection
			return ;
			break;

	}

	dmmString->Write(pins, StringM1D(1,cmdStr));
}
//-----------------------------------------------------------------------------
// UTL_DMM::Measure
//-----------------------------------------------------------------------------
void DMM_PR_READ_MEASURE_DMMSCPI::Read(utl_IPinML const &pins, FloatM1D &value)
{
	double data(0.0);
	int readRes;
	if (!Core::TesterBusIf().isSimMode())
	{
		UnsignedM1D samples(pins.GetNumPins());
		propMgr->GetProperty(DMM_PR_MEASURE_SAMPLES, pins, samples);
		if ( samples > 1 )
		{
			dmmString->Write(pins, StringM1D(1,"CALC:STAT ON\n"));//writePort("CALC:STAT ON\n")turn on math function
			dmmString->Write(pins, StringM1D(1,"INIT;*WAI\n"));//writePort("INIT\n")start sampling
			readRes = dmmString->getDoubleValueFromMeter(pins, "CALC:AVER:AVER?\n", data);
			dmmString->Write(pins, StringM1D(1,"CALC:STAT OFF\n")); // turn off the selected math func
		} else {
			readRes = dmmString->getDoubleValueFromMeter (pins, "READ?\n",data );
		}
	}

	// This assigns a scalar value to the M1D variable.
	value = data;
}


//-----------------------------------------------------------------------------
// UTL_DMM::SetAutoZero
//-----------------------------------------------------------------------------
void DMM_PR_AUTO_ZERO_DMMSCPI::Write(utl_IPinML const &pins, const DMMAutoZeroM1D &value)
{
	dmmString->Write(pins, StringM1D(1,(char *)(value==DMM_AUTO_ZERO_OFF ? "ZERO:AUTO OFF\n" :
                   (value==DMM_AUTO_ZERO_ON ? "ZERO:AUTO ON\n"  : "ZERO:AUTO ONCE\n"))));
}


//-----------------------------------------------------------------------------
// UTL_DMM::Set/GetInputImpedance
//-----------------------------------------------------------------------------
void DMM_PR_INPUT_IMPEDANCE_DMMSCPI::Write(utl_IPinML const &pins, FloatM1D const &res)
{
	{
		char cmdStr[100];
		const unsigned strsize = sizeof(cmdStr);
		if (res > 10.0E+06) {
			// AUTO ON means use the 10G ohm input when possible
			// (when Vrange <= 10V)
			snprintf(cmdStr, strsize, "INP:IMP:AUTO ON\n");
		}
		else {
			// AUTO OFF means use the 10M ohm input always.
			snprintf(cmdStr, strsize, "INP:IMP:AUTO OFF\n");
		}
		dmmString->Write(pins, StringM1D(1,cmdStr));
	}
}
void DMM_PR_INPUT_IMPEDANCE_DMMSCPI::Read(utl_IPinML const &pins, FloatM1D &res)
{
	double readRes;
	dmmString->getDoubleValueFromMeter(pins, "INP:IMP:AUTO?\n", readRes);
	// This will assign a scalar value to the M1D variable.
	if (readRes == 1.0) {
		res = 10.0E+9;
	}
	else {
		res = 10.0E+6;
	}
}

//-----------------------------------------------------------------------------
// UTL_DMM::UsingRearTerminal
//-----------------------------------------------------------------------------
void DMM_PR_REAR_DMMSCPI::Read(utl_IPinML const &pins, BoolM1D &value)
{
	dmmString->Write(pins, StringM1D(1,"ROUT:TERM?\n"));
	StringM1D readBuffer(1, "");
	dmmString->Read(pins, readBuffer);
	// This assigns a scalar value to the M1D variable.
	value = readBuffer[UTL_SiteInfo::GetFirstActiveSite()][0][0] == 'R'; // REAR
}

//-----------------------------------------------------------------------------
// UTL_DMM::DisplayOff
//-----------------------------------------------------------------------------
void DMM_PR_DISPLAY_DMMSCPI::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
	const DMM_DISPLAY_CTL_STRUCT& st = (const DMM_DISPLAY_CTL_STRUCT&)value;
	char message[1024];  // message string

	if (st.Enable)
	{
		sprintf(message,"DISP:TEXT '%s'", st.Message.c_str());
	}else
	{
		sprintf(message,"DISP:TEXT:CLE\n");
	}

	
	dmmString->Write(pins, StringM1D(1,message));
}


//-----------------------------------------------------------------------------
// UTL_DMM::LockFrontPanel
//-----------------------------------------------------------------------------
void DMM_PR_FRONT_PANEL_DMMSCPI::Write(utl_IPinML const &pins, BoolM1D const &value)
{
	//TODO
}

//-----------------------------------------------------------------------------
// UTL_DMM::Write/ReadString
//-----------------------------------------------------------------------------
// InputStack is a "helper" class for the meter read/write property class.
// It's used to save (and retrieve) meter responses when more than one
// response comes back from the meter from a single Linux read() call.
void DMM_PR_STRING_DMMSCPI::InputStack::push(char *inputString)
{
	char *pChar;
	while ( (pChar = index ( inputString, ';' ) ) != 0 ) {
		std::string tmp ( inputString, pChar );
		m_inputStrings.push_back ( tmp );
		char *dest = inputString;
		++pChar;
		while (*pChar)
		{
			*dest = *pChar;
			dest++;
			++pChar;
		}
		*dest = *pChar;  // copy null char
	}
}

// Allow the stack to be disabled during meter initialization.
void DMM_PR_STRING_DMMSCPI::useInputStack(bool b)
{
	m_useInputStack = b;
	m_onOutputWaitForEndOfCmd = b;
}

int DMM_PR_STRING_DMMSCPI::InputStack::pop(char *dest)
{
	int length = 0;
	dest[ 0 ] = '\0';

	if ( hasData ( ) ) {
		strcpy ( dest, m_inputStrings[ 0 ].c_str ( ) );
		length = m_inputStrings[ 0 ].size ( );
		m_inputStrings.erase ( m_inputStrings.begin ( ) );
	}

	return length;
}

void DMM_PR_STRING_DMMSCPI::Write(utl_IPinML const &pins, const StringM1D &strCmdM1D)
{
	timerTS timer(_debug, "DMM_PR_STRING_DMMSCPI::Write");
	std::string inputStr(static_cast<char const *>(strCmdM1D[UTL_SiteInfo::GetFirstActiveSite()][0]));

	if (Core::TesterBusIf().isSimMode()) {
		return;
	}

	if (inputStr.empty()) {
		UTL_ReportError(UTL_ERR_GENERIC_WARNING,
				"Writing empty string to DMM.",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
	}

	unsigned int const BUFSIZE=255;
	char cmdStr[ BUFSIZE+1 ];
	if ( m_onOutputWaitForEndOfCmd ) {
		appendOPCtoCmd(inputStr.c_str(), cmdStr);
	}
	else {
		strncpy(cmdStr, inputStr.c_str(), BUFSIZE);
	}

	if (showDebugSCPI) {
		size_t const pos(inputStr.rfind('\n'));
		if (pos != std::string::npos)
			inputStr.resize(pos);
	}

	unsigned int iOut(0);

  if (showDebugSCPI)
    std::cout << "\tWrite \"" << inputStr << '\"';

  Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    ExtRack::BusSM &bus = dynamic_cast<ExtRack::BusSM &>((*sItr).getInstrument().getBus());
    ExtItf::DataAccess& dataAccess = bus.getDataAccess();
    ExtItf::BusAccess& busAccess = bus.getBusAccess();

    bool success(dataAccess.write(cmdStr));
    busAccess.drain();
    if (showDebugSCPI) {
      if (!success) {
        iOut = dataAccess.getError();
        if ((busAccess.getType().compare("GPIB") == 0) && (iOut & ~(END | CMPL))) {
          std::cout << "   Write Errstatus: 0x" << std::hex << iOut << std::dec;
          dataAccess.write("SYST:ERR?\n\0");
          char tmp[256];
          std::string res;
          res = dataAccess.read();
          if (res == "") {
            iOut = dataAccess.getError();
            if (iOut & ~(END | CMPL)) {
              std::cout << "   Error Errstatus: 0x" << std::hex << iOut;
              if (iOut & GPIB_ERR)
                std::cout << " Error: 0x" << dataAccess.getError();
              std::cout << std::dec << "  " << res.c_str();
            }
          }
        }
        else if ((busAccess.getType().compare("RS232") == 0) || (busAccess.getType().compare("USB-GPIB") == 0)) {
          std::cout << "\tWrite \"" << cmdStr << '\"';   // debug
          if (m_onOutputWaitForEndOfCmd)
            std::cout << std::endl;
          if (iOut != strlen(cmdStr)) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Failed to write string",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
          }
          busAccess.drain();
        }
      }
      if (m_onOutputWaitForEndOfCmd)
        std::cout << std::endl;
      if (iOut & ~(END | CMPL))
        dataAccess.write(cmdStr);
    }
  }

	if ( m_onOutputWaitForEndOfCmd ) {
		char opcBuf[ BUFSIZE+1 ];
		if ( readPort(pins, opcBuf, BUFSIZE) < 0 ) {
			iOut = -1;
		}
	}
	else {
		// If not using buffered serial port input and software *OPC handshaking,
		// then allow settling time for the meter to process commands.
		Cosmos::MicroSecDelay::wait(500000);
		if (showDebugSCPI) {
			std::cout << "\twithout handshake" << std::endl;   // debug
		}
	}
}

// This is a wrapper for the DMM_PR_STRING_DMMSCPI::Read method, which
// exists for the convenience of the Write method.
// Args:
//     strResponse - read value is returned in this C-style string.
//     iMax        - max # of characters to read
// Return value:
//     >= 0 --> number of characters read
//     <  0 --> read failed
int  DMM_PR_STRING_DMMSCPI::readPort(utl_IPinML const &pins, char *strResponse, int iMax)
{
	StringM1D sM1D(1);
	Read(pins, sM1D);
	std::string s = static_cast<std::string>(sM1D[UTL_SiteInfo::GetFirstActiveSite()][0]);
	strncpy(strResponse, s.c_str(), iMax);
	return s.length();
}

void DMM_PR_STRING_DMMSCPI::Read(utl_IPinML const &pins,  StringM1D &strResponse)
{
	timerTS timer(_debug, "DMM_PR_STRING_DMMSCPI::Read");
	unsigned int const BUFSIZE=200;
	readStatus = 0;
	bool suppressTimeOutMsg = false;

	if ( m_inputStack.hasData() ) {
		char tmpStr[BUFSIZE+1];
		m_inputStack.pop( tmpStr );
		strResponse[UTL_SiteInfo::GetFirstActiveSite()][0] = tmpStr;
		readStatus = strlen  ( tmpStr );
		if (showDebugSCPI) {
			std::string rsp(tmpStr);
			size_t const pos(rsp.rfind('\n'));
			if (pos != std::string::npos)
				rsp.resize(pos);
			std::cout << "\tpop " << rsp << std::endl;
		}
		return;
	}

	readStatus = -1;
	char response[BUFSIZE] = "";
  int cmdStatus = -1;

  Core::Resource const rsrc(pins.GetFilteredTesterBusResource());
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    ExtRack::BusSM &bus = dynamic_cast<ExtRack::BusSM &>((*segItr).getInstrument().getBus());
    ExtItf::DataAccess& dataAccess = bus.getDataAccess();
    ExtItf::BusAccess& busAccess = bus.getBusAccess();

    std::string res = dataAccess.read();
    readStatus = busAccess.threadStatus();
    int readLength(res.length());
    if (readLength > 0) { 
        strncpy(response, res.c_str(), BUFSIZE); // copy res into response
        if (readLength > BUFSIZE) { 
            response[BUFSIZE-1] = '\0';
        } else {
            response[readLength] = '\0';
        }
    }
    if (showDebugSCPI) {
      std::cout << "\tRead = " << res;
      if (res == "") { // If res is blank, the read is either unsuccessful or there is nothing to read
        cmdStatus = dataAccess.getError();
        if ((busAccess.getType().compare("GPIB") == 0) || (cmdStatus & ~(END | CMPL))) {
          std::cout << "   Status: 0x" << std::hex << cmdStatus;
          if (cmdStatus & GPIB_ERR)
            std::cout << " Error: 0x" << cmdStatus;
          std::cout << std::dec;
        }
        else if ((busAccess.getType().compare("RS232") == 0) || (busAccess.getType().compare("USB-GPIB") == 0)) {
          char szError[1024];
          std::ostringstream msg;
          msg << " DMM Meter read failure. The read status = " << strerror_r(readStatus, szError, 1024) << std::endl;
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(),
                         NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        std::cout << std::endl;
      }
    }
  }

  utl_IPinML segPins(pins);
  segPins.FilterToTesterBusRsrc(pins.GetFilteredTesterBusResource());
  for (utl_IPinMLIter pinItr = segPins.Begin(); !pinItr.End(); ++pinItr) {
    strResponse[(*pinItr).GetSite()][0] = response;
  }

	// If there is more than one response in the read back string, save all the
	// strings except the last one in the input stack.
	if ( m_useInputStack && index ( response, ';' ) != NULL ) {
		m_inputStack.push ( response );
		readStatus = strlen ( response );
	}
}

void DMM_PR_STRING_DMMSCPI::setupMathFunc(utl_IPinML const &pins, int sample)
{
	char cmdStr[64];
	sprintf(cmdStr,"SAMP:COUN %d\n",sample);
	Write(pins, StringM1D(1,cmdStr )); // setup sample count
	Write(pins, StringM1D(1,"CALC:FUNC AVER\n")); // setup average function
}

int DMM_PR_STRING_DMMSCPI::getDoubleValueFromMeter(utl_IPinML const &pins, const char *cmd, double &value)
{
	Write(pins, StringM1D(1,cmd));// setup sample count

	StringM1D readBuffer(1, "");
	Read(pins, readBuffer);
	if (readStatus > 0) {
		int ret = sscanf(readBuffer[UTL_SiteInfo::GetFirstActiveSite()][0], "%lf", &value);
		if (ret != 1) {
			UTL_ErrorValueList errors;
			errors.push_back(UTL_ErrorValueInfo("Command", StringS(cmd)));
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "sscanf failed in getDoubleValueFromMeter.", NO_SITES, errors, __FILE__, __LINE__);
		}
	} else {
		value = DMM_NO_VALUE;
	}

	return readStatus;
}

char* DMM_PR_STRING_DMMSCPI::appendOPCtoCmd ( const char *strCmd,char *newCmd ) 
{
	strcpy ( newCmd,"*CLS;");
	strcat ( newCmd, strCmd );

	int lastChar = strlen( newCmd ) - 1;
	if ( newCmd [ lastChar ] == '\n' ) newCmd [ lastChar ] = '\0';

	strcat(newCmd, ";*OPC;*ESR?\n");

	return newCmd;
}

//-----------------------------------------------------------------------------
// UTL_DMM::Set/GetNPLC
//-----------------------------------------------------------------------------
void DMM_PR_NPLC_DMMSCPI::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
    const DMM_NPLC_STRUCT& st = (const DMM_NPLC_STRUCT&)value;

	char cmdStr[64];  // command string

	// For the SCPI, NPLC (number of power line cycles) must be selected with
	// a specific measurement function.
	
	switch(st.Mode)
	{
		case DMM_MODE_MEASURE_V:   // voltage
			sprintf(cmdStr,"VOLT:DC:NPLC %lf\n",st.Nplc);
			break;
		case DMM_MODE_MEASURE_I:   // current 
			sprintf(cmdStr,"CURR:DC:NPLC %lf\n",st.Nplc);
			break;
		case DMM_MODE_MEASURE_R2W:    // 2Wire resistance
			sprintf(cmdStr,"RES:NPLC %lf\n",st.Nplc);
			break;
		case DMM_MODE_MEASURE_R4W:  // 4Wire resistance
			sprintf(cmdStr,"FRES:NPLC %lf\n",st.Nplc);
			break;
		default:	 // incorrect selection
			return ;
			break;
	}
	dmmString->Write(pins, StringM1D(1,cmdStr));
}

void DMM_PR_NPLC_DMMSCPI::Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT  &value)
{
	DMM_NPLC_STRUCT& st = (DMM_NPLC_STRUCT&)value;
	double readRes;
	char cmdStr[64];  // command string
	switch(st.Mode)
	{
		case DMM_MODE_MEASURE_V:   // voltage
			sprintf(cmdStr,"VOLT:DC:NPLC?\n");
			break;
		case DMM_MODE_MEASURE_I:   // current 
			sprintf(cmdStr,"CURR:DC:NPLC?\n");
			break;
		case DMM_MODE_MEASURE_R2W:    // 2Wire resistance
			sprintf(cmdStr,"RES:DC:NPLC?\n");
			break;
		case DMM_MODE_MEASURE_R4W:  // 4Wire resistance
			sprintf(cmdStr,"FRES:DC:NPLC?\n");
			break;
		default:	 // incorrect selection
			return ;
			break;
	}

	dmmString->getDoubleValueFromMeter(pins, cmdStr, readRes);
	st.Nplc = readRes;
}

void DMM_PR_SERIAL_DMMSCPI::Read(utl_IPinML const &pins,  StringM1D &serial)
{
	serial = "000000";
}

void DMM_PR_CONFIG_DMMSCPI::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
	const DMM_CONFIG_STRUCT& val = (const DMM_CONFIG_STRUCT&)value;
  std::string function;
	switch (val.Mode) {
  case DMM_MODE_MEASURE_V: function = "VOLT:DC"; break;   // voltage
  case DMM_MODE_MEASURE_I: function = "CURR:DC"; break;   // current 
  case DMM_MODE_MEASURE_R2W: function = "RES"; break;   // 2Wire resistance
  case DMM_MODE_MEASURE_R4W: function = "FRES"; break;  // 4Wire resistance
	case DMM_MODE_MEASURE_POWER:
	case DMM_DISCONNECTED:
  default:
		break;	 // incorrect selection
	}
  if (!function.empty()) {
    std::ostringstream cmdStr;
    cmdStr << "CONF:" << function;
    // Handle the "special" cases for range and resolution, as documented in
    // the generic dmm driver (DMMDIAG.h).
    if (val.Range >= 0.0) {
			cmdStr << " " << val.Range;
    }
    else if (val.Range == -1.0) {
			cmdStr << " DEF";   // auto-ranging
    }
    else if (val.Range == -2.0) {
			cmdStr << " MIN" ;   // lowest available range
    }
    else if (val.Range == -3.0) {
			cmdStr << " MAX";   // highest available range
    }
    else {
      std::ostringstream msg;
      msg << "Invalid Range " << val.Range << " specified.";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    if (val.Resolution >= 0.0) {
			cmdStr << ", " << val.Resolution << "\n" ;
    }
    else if (val.Resolution == -1.0) {
			cmdStr << ", DEF\n" ;   // best resolution
    }
    else if (val.Resolution == -2.0) {
			cmdStr << ", MIN\n" ;   // least resolution
    }
    else if (val.Resolution == -3.0) {
			cmdStr << ", MAX\n" ;   // default resolution (5 1/2 digits slow)
    }
    else {
      std::ostringstream msg;
      msg << "Invalid Resolution " << val.Resolution << " specified.";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    dmmString->Write(pins, StringM1D(1, cmdStr.str().c_str()));
  }
}

//-----------------------------------------------------------------------------
// UTL_DMM::Set/GetTimeout
//-----------------------------------------------------------------------------
void DMM_PR_TIMEOUT_DMMSCPI::Write(utl_IPinML const &pins,  FloatM1D const &value)
{
	double timeout = value.GetScalarValue();
	if(timeout < 0.0 || timeout > 1000.0)
	{
	    std::ostringstream msg;
	    msg << "Invalid Timeout " << timeout << "Sec specified.";
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
	}

//      Core::Resource rsrc(pins.GetFilteredTesterBusResource());
//      for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
//        ExtRack::BusSM &bus = dynamic_cast<ExtRack::BusSM &>((*sItr).getInstrument().getBus());
//        ExtItf::BusAccess& busAccess = bus.getBusAccess();
//          if (busAccess.getType().compare("GPIB") == 0){
  Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    ExtItf::BusAccess &busAccess = dynamic_cast<ExtRack::BusSM &>((*sItr).getInstrument().getBus()).getBusAccess();
    if(busAccess.getType().compare("GPIB") == 0)
    {
      double	indexedTimeOut;
      int timeIndex = 0;
      if(timeout == 0.0)
        timeIndex = 0;
      else
      {
        for(timeIndex = 1; timeIndex < 17; timeIndex++)
        {
          indexedTimeOut = pow(10.0, (double)(((timeIndex+1)/2)-6));
          if ((timeIndex%2) == 0)
            indexedTimeOut *= 3.0;
          if (indexedTimeOut >= timeout)
            break;
        }
      }
      ExtItf::BusConfigList busConfigList = busAccess.getBusConfigList();
      for (auto it = busConfigList.begin(); it != busConfigList.end(); ++it) {
        if ((*it).setting.compare("IbcTMO") == 0) {
            (*it).value = std::to_string(timeIndex);
        }
      }
      try {
          busAccess.setBusConfig(busConfigList);
      } catch (Cosmos::OutOfBounds &e) {
          std::cout << "Error at: " << e.what() << ":" << e.where() << std::endl;
      };
    }
    else {
          ExtItf::BusConfigList busConfigList = busAccess.getBusConfigList();
          for (auto it = busConfigList.begin(); it != busConfigList.end(); ++it) {
              if ((*it).setting.compare("Timeout") == 0) {
                  (*it).value = std::to_string(timeout * 1000); // ExternalBus takes milliseconds
              }
          }
          try {
              busAccess.setBusConfig(busConfigList);
          } catch (Cosmos::OutOfBounds &e) {
              std::cout << "Error at: " << e.what() << ":" << e.where() << std::endl;
          };
    }
  }
}


void DMM_PR_TIMEOUT_DMMSCPI::Read(utl_IPinML const &pins, FloatM1D &value)
{
  Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    ExtRack::BusSM &bus = dynamic_cast<ExtRack::BusSM &>((*sItr).getInstrument().getBus());
    ExtItf::BusAccess& busAccess = bus.getBusAccess();

    if(busAccess.getType().compare("GPIB") == 0)
    {
      double timeout;
      int timeIndex = dmmString->m_gpibTimeOut;
      timeout = pow(10.0, (timeIndex - 1)/2 - 5);
      if((timeIndex % 2) == 0)
        timeout *= 3.0;
      value = timeout;
    }
    else 
    {
      value = dmmString->m_timeOut * 1e-3;
    }
  }
}
