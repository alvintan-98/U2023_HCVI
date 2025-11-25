#include "UnisonDriver.h"
#include "properties.h"
#include "config/infrastructures/RackInfrastruc/BusSM.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "dmm_3458a.h"
#include <termios.h>
#include <sys/poll.h>
#include <fcntl.h>
#include "boost/lexical_cast.hpp"
#include "boost/algorithm/string/trim.hpp"
#include <iomanip>
#include "externalbus/drivers/ni_gpib/GPIBBusAccess.h"
#include "externalbus/drivers/ni_gpib/GPIBDataAccess.h"
#include <thread>

using namespace LTXC;

namespace {

//#define DMM3458_DEBUG
#ifdef DMM3458_DEBUG
	int showDebug3458A(1);
#else
	int showDebug3458A(0);
#endif

  std::map<std::thread::id, bool> _foundDevice;

  const int DATA_AVAILABLE = 0x80;
  const int READY_FOR_INSTR = 0x10;

	UTL_PROPERTY_MANAGER* propMgr = NULL;
	// Keep the list in the same order they appear in the generic driver.
	DMM_PR_INITIALIZE_DMM3458A*         dmmInitialize = NULL;
	DMM_PR_MEASURE_RANGE_DMM3458A*      dmmMeasureRange = NULL;
	DMM_PR_MEASURE_RESOLUTION_DMM3458A* dmmMeasureResolution = NULL;
	DMM_PR_MEASURE_MODE_DMM3458A*       dmmMeasureMode = NULL;
	DMM_PR_MEASURE_FREQUENCY_DMM3458A*  dmmMeasureFrequency = NULL;
	DMM_PR_MEASURE_LEVEL_DMM3458A*      dmmMeasureLevel = NULL;
	DMM_PR_MEASURE_SAMPLES_DMM3458A*    dmmMeasureSamples = NULL;
	DMM_PR_CONNECT_STATE_DMM3458A*      dmmConnectState = NULL;
	DMM_PR_STRING_DMM3458A*             dmmString = NULL;
	DMM_PR_AUTO_ZERO_DMM3458A*          dmmAutoZero = NULL;
	DMM_PR_NPLC_DMM3458A*               dmmNplc = NULL;
	DMM_PR_TIMEOUT_DMM3458A*         	dmmTimeout = NULL;
	const unsigned int MAX_RESOURCES_PER_IMA = 1;   // one per IMA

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

//-----------------------------------------------------------------------------
//Globals
//-----------------------------------------------------------------------------
void setupMathFunc(utl_IPinML const &pins, int sample)
{

	utl_IPinMLIter pinItr;
	for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
		dmmMeasureSamples->SetCache((*pinItr).GetInstance(), sample);
	}
	dmmString->Write(pins, StringM1D(1,"TRIG HOLD\n"));
	if(sample > 1)
	{            
    char cmdStr[100];
		sprintf(cmdStr,"MEM FIFO;NRDGS %d;MATH STAT\n",sample);
		dmmString->Write(pins, StringM1D(1,cmdStr));
	}
}

int getDoubleValueFromMeter(utl_IPinML const &pins, const char *cmd, double &value)
{
	dmmString->Write(pins, StringM1D(1,cmd));// setup sample count
	StringM1D readBuffer(1, "");
	dmmString->Read(pins, readBuffer);
	sscanf(readBuffer[UTL_SiteInfo::GetFirstActiveSite()][0], "%lf", &value);
	return dmmString->readStatus;
}

enum gpibBusType {
  ni_gpib,
  prologix_gpib,
};  // namespace

unsigned const usbgpib_timeout = 500;

// Key is slot num, second is gpibBusType (ni_gpib or prologix)
typedef std::map<int,int> busMapType;
Cosmos::BitMask usbGpibBusMap;  // bit set means the slot is Prologix GPIB

// For NI GPIB or Prologix USB-GPIB adapter on /dev/ttyUSB*
// Args:
//   boardindex - controller ID, e.g. NI-GPIB card number, or Prologix USB port #
//   pad        - Primary address (NI-GPIB only)
//   sad        - Secondary address (NI-GPIB only)
//   tmo        - timeout for read/write on the port (not for the open)
bool configBus(unsigned pad, unsigned sad, unsigned tmo, ExtItf::BusAccess &busAccess)
{
  
	if (Core::TesterBusIf().isSimMode()) {
		return true;
	}

  ExtItf::BusConfigList busConfigList = busAccess.getBusConfigList();
  for (auto it = busConfigList.begin(); it != busConfigList.end(); ++it) {
    if ((*it).setting.compare("IbcEOT") == 0) {
      (*it).value = "1";
    }
    if ((*it).setting.compare("IbcTMO") == 0) {
      std::stringstream ss;
      ss << tmo;
      (*it).value = ss.str();
    }
    if ((*it).setting.compare("IbcEOSchar") == 0) {
      std::stringstream ss;
      ss << "10";
      (*it).value = ss.str();
    }
  }
  try {
      busAccess.setBusConfig(busConfigList);
  }
  catch (Cosmos::OutOfBounds &e) {
      std::cout << "Error at: " << e.what() << ":" << e.where() << std::endl;
  };    

	return true;
}

bool reset(utl_IPinML const &pins)
{
	dmmString->Write(pins, StringM1D(1,"RESET; TRIG HOLD\n"));
	Cosmos::MicroSecDelay::wait(600000);
	dmmString->Write(pins, StringM1D(1,"PRESET NORM;OFORMAT ASCII;END ALWAYS;TRIG HOLD\n"));
	return true;
}

};


//-----------------------------------------------------------------------------
// UTL_DMM::Initialize
//-----------------------------------------------------------------------------
void DMM_PR_INITIALIZE_DMM3458A::Write(utl_IPinML const &pins, int const &)
{
		timerTS timer(_debug, "DMM_PR_INITIALIZE_DMM3458A::Write");
    if (_foundDevice.count(std::this_thread::get_id()) == 0) {
        for (Core::SlotRsrcIter sItr(pins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr) {
            int slot = sItr.getSlotId();
            ExtRack::BusSM &bus = static_cast<ExtRack::BusSM &>((*sItr).getInstrument().getBus());
            ExtItf::BusAccess& busAccess = bus.getBusAccess();

        dmmInitialize->m_slot = slot;

        m_gpibTimeOut = 0;
            if (!Core::TesterBusIf().isSimMode()) {
                if (busAccess.getType().compare("GPIB") == 0){
                    _foundDevice[std::this_thread::get_id()] = true;
                    static_cast<ExtItf::GPIBBusAccess &>(busAccess).interfaceClear(); // check if location is okay
                }
                else if (busAccess.getType().compare("USBGPIB") == 0) {
                    _foundDevice[std::this_thread::get_id()] = true;
                }
                else {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Failed to find valid meter type",
                                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                }
            }

            if (busAccess.getType().compare("USBGPIB") == 0) { // USB-GPIB
                int gpibAddr = bus.getBusInfo().getBusId();

              // Prologix adapter settings were already done in
              // RackConfigurator.cpp, but they must be done again here,
              // because other threads / processes may be using the same bus.
              // B. White 2018-01-11

                ExtItf::BusConfigList busConfigList = busAccess.getBusConfigList();
                for (auto it = busConfigList.begin(); it != busConfigList.end(); ++it) {
                    if ((*it).setting.compare("addr") == 0) {
                        std::stringstream ss;
                        ss << std::to_string(gpibAddr);
                        (*it).value = ss.str();
                    }
                    if ((*it).setting.compare("auto") == 0) {
                        std::stringstream ss;
                        ss << "0";
                        (*it).value = ss.str();
                    }
                    if ((*it).setting.compare("savecfg") == 0) {
                        std::stringstream ss;
                        ss << "0";
                        (*it).value = ss.str();
                    }
                    if ((*it).setting.compare("eoi") == 0) {
                        std::stringstream ss;
                        ss << "1";
                        (*it).value = ss.str();
                    }
                    if ((*it).setting.compare("eos") == 0) {
                        std::stringstream ss;
                        ss << "3";
                        (*it).value = ss.str();
                    }
                    if ((*it).setting.compare("eot_char") == 0) {
                        std::stringstream ss;
                        ss << "10";
                        (*it).value = ss.str();
                    }
                    if ((*it).setting.compare("eot_enable") == 0) {
                        std::stringstream ss;
                        ss << "0";
                        (*it).value = ss.str();
                    }
                    if ((*it).setting.compare("read_tmo_ms") == 0) {
                        std::stringstream ss;
                        ss << std::to_string(usbgpib_timeout);
                        (*it).value = ss.str();
                    }
                }
                Cosmos::MicroSecDelay::wait(500);
                try {
                    busAccess.setBusConfig(busConfigList);
                }
                catch (Cosmos::OutOfBounds &e) {
                    std::cout << "Error at: " << e.what() << ":" << e.where() << std::endl;
                };
                Cosmos::MicroSecDelay::wait(500000);  
        }
        else { // NI-GPIB
                configBus(bus.getBusInfo().getBusId(),0,LTXC::ExtItf::GPIBBusAccess::msToNiTimeIndex(10000),busAccess); // 10s timeout
        }
      }
    }

    reset(pins);

    setupMathFunc(pins , 1); // # samples = 1
}

DMM_PR_INITIALIZE_DMM3458A::~DMM_PR_INITIALIZE_DMM3458A()
{
}

// The constraint values for DMM measure range depend on measure mode
// (voltage, current, or resistance).
void DMM_PR_MEASURE_RANGE_DMM3458A::getConstraintPerMode(DMM_MEASURE_MODE mode,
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

void DMM_PR_MEASURE_RANGE_DMM3458A::GetConstraints(utl_IPinML const &pins,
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

void DMM_PR_MEASURE_RANGE_DMM3458A::Read(utl_IPinML const &pins, FloatM1D &value)
{
	double data(0.0);
	int readRes;

	{
		// This will read the range value from the hardware unconditionally, and
		// regardless of measure mode (AKA meter function).  It's up to the caller to
		// keep track of what measure mode the meter is set to, as documented in
		// the apps header file DMM.h.
		readRes = getDoubleValueFromMeter(pins, "RANGE?", data);
		value = data;
	}
}

void DMM_PR_MEASURE_RANGE_DMM3458A::Write(utl_IPinML const &pins, FloatM1D const &value)
{
	{
		DMMMeasureModeM1D modeM1D(pins.GetNumPins());
		// GetProperty will read the measure mode from the cache.
		propMgr->GetProperty(DMM_PR_MEASURE_MODE, pins, modeM1D);
		utl_IPinMLIter pinItr;
		utl_IREnumM1DIter modeItr(modeM1D, pinItr);
		utl_IRFloatM1DIter dataItr(value, pinItr);
		for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
			std::string function;
			switch (*modeItr) {
			case DMM_MODE_MEASURE_V  : function = "DCV" ; break;
			case DMM_MODE_MEASURE_I  : function = "DCI" ; break;
			case DMM_MODE_MEASURE_R2W: function = "FIXEDZ OFF;OHM" ; break;
			case DMM_MODE_MEASURE_R4W: function = "FIXEDZ OFF;OHMF"; break;
			case DMM_DISCONNECTED:


				break;
			default:
				UTL_ErrorValueList errors;
				errors.push_back(UTL_ErrorValueInfo("Measure mode", modeM1D));
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid measure range.", NO_SITES, errors, __FILE__, __LINE__);
				return;
			}

			if (!function.empty()) {
				std::ostringstream cmdStr;
				// Get numeric value and discard units string before sending
				// cmd to the meter.
				FloatM f = (*dataItr);
				double const d = f.GetScalarValue();
				cmdStr << function << ',' << d << '\n';
				dmmString->Write(pins, StringM1D(1, cmdStr.str().c_str()));
			}
		}
	}
}

//-----------------------------------------------------------------------------
// UTL_DMM::Measure
//-----------------------------------------------------------------------------

bool DMM_PR_MEASURE_SETUP_DMM3458A::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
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
					"Unsupported API (DMM3458A/DMM_MEASURE)", UTL_VOID, NO_SITES,
					"Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
			return false;
	}
	return true;
}

bool DMM_PR_MEASURE_SETUP_DMM3458A::Validate(int hwType, int pinIndex, UTL_GENERIC_STRUCT const &value) const
{
	DMM_MEASURE_SETUP_STRUCT const &val(static_cast<DMM_MEASURE_SETUP_STRUCT const &>(value));
	return true;
}


void DMM_PR_MEASURE_SETUP_DMM3458A::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
	DMM_MEASURE_SETUP_STRUCT const &val(static_cast<DMM_MEASURE_SETUP_STRUCT const &>(value));
	if (val.Task == DMM_MEASURE_TASK) {

		DMMMeasureModeM1D mode(pins.GetNumPins());
		propMgr->GetProperty(DMM_PR_MEASURE_MODE, pins, mode);
		FloatM1D range(pins.GetNumPins(), FloatM(val.Range));
		dmmMeasureRange->Write(pins, range); // TODO, code similar to below
		double resolution(val.Resolution.GetScalarValue());
		UnsignedM1D samples(pins.GetNumPins());
		propMgr->GetProperty(DMM_PR_MEASURE_SAMPLES, pins, samples);
		if (samples == 0) {
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Number of samples not set.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
			samples = 1;
		}

		char cmdStrRang[100];
		char cmdStrRes[100];
		utl_IPinMLIter pinItr;
		utl_IREnumM1DIter modeItr(mode, pinItr);
		for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      dmmMeasureResolution->SetCache((*pinItr).GetInstance(), resolution);
			SITE site = (*pinItr).GetSite();
			unsigned int firstSample = samples[site][0];
      if ((firstSample <= 0) || (firstSample > MaxSample))
        firstSample = 1;


      std::string function;
			switch (*modeItr) {
      case DMM_MODE_MEASURE_V  : function = "DCV" ; break;
      case DMM_MODE_MEASURE_I  : function = "DCI" ; break;
      case DMM_MODE_MEASURE_R2W: function = "FIXEDZ OFF;OHM" ; break;
      case DMM_MODE_MEASURE_R4W: function = "FIXEDZ OFF;OHMF"; break;
      case DMM_DISCONNECTED:
        // do nothing
				function.clear();
        break;
      default:
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Measure mode", mode));
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid measure mode.", NO_SITES, errors, __FILE__, __LINE__);
        return;
			}

      if (!function.empty()) {
        std::ostringstream cmdStr;
        cmdStr << function << ',' << val.Range.GetScalarValue() << ',' << val.Resolution.GetScalarValue() << '\n';
        dmmString->Write(pins, StringM1D(1,cmdStr.str().c_str()));
        if (firstSample > 1)
          setupMathFunc(pins, firstSample);
      }
		}  // for pinItr

	}
	// should never reach here thanks to validate
}

//-----------------------------------------------------------------------------
// UTL_DMM::Measure
//-----------------------------------------------------------------------------
void DMM_PR_READ_MEASURE_DMM3458A::Read(utl_IPinML const &pins, FloatM1D &value)
{
	double data(0.0);
	int readRes;
	if (!Core::TesterBusIf().isSimMode())
	{
		UnsignedM1D samples(pins.GetNumPins());
		propMgr->GetProperty(DMM_PR_MEASURE_SAMPLES, pins, samples);
		if ( samples > 1 )
		{
			// separate into two calls to allow time/poll status after trig //TODO?
			dmmString->Write(pins, StringM1D(1,"MATH STAT;TRIG SGL\n"));
			readRes = getDoubleValueFromMeter(pins, "RMATH MEAN\n", data);
		} else {
			readRes = getDoubleValueFromMeter(pins, "TRIG SGL\n", data);
		}
	}

	// This assigns a scalar value to the M1D variable.
	value = data;
}

//-----------------------------------------------------------------------------
// UTL_DMM::SetAutoZero
//-----------------------------------------------------------------------------
void DMM_PR_AUTO_ZERO_DMM3458A::Write(utl_IPinML const &pins, const DMMAutoZeroM1D &value)
{
	dmmString->Write(pins,
		StringM1D(1, (value==DMM_AUTO_ZERO_OFF) ? "AZERO OFF\n" :
		             (value==DMM_AUTO_ZERO_ON ) ? "AZERO ON\n"  : "AZERO ONCE\n"));
}


//-----------------------------------------------------------------------------
// UTL_DMM::Set/GetInputImpedance
//-----------------------------------------------------------------------------
void DMM_PR_INPUT_IMPEDANCE_DMM3458A::Write(utl_IPinML const &pins, FloatM1D const &res)
{
	// FIXEDZ OFF means use the 10G ohm input DC voltage measurements, when
	// possible (when Vrange <= 10V).  See the 3458A user manual for details.
	// FIXEDZ ON means use the 10M ohm input for all DC voltage measurements.
	dmmString->Write(pins, StringM1D(1, (res > 10.0E+06) ? "FIXEDZ OFF\n" : "FIXEDZ ON\n"));
}

void DMM_PR_INPUT_IMPEDANCE_DMM3458A::Read(utl_IPinML const &pins, FloatM1D &res)
{
	StringM1D readBuffer(1, "");
	dmmString->Write( pins, StringM1D(1, "FIXEDZ?\n"));
	dmmString->Read( pins, readBuffer);
	// A return value of 1 means FIXEDZ enabled (const 10M ohms), 0 means 10G
	// ohms when available.  See the 3458A user manual for details.
	res = (readBuffer[UTL_SiteInfo::GetFirstActiveSite()][0][0] == '0') ? 10.0E+9 : 10.0E+6;
}

//-----------------------------------------------------------------------------
// UTL_DMM::UsingRearTerminal
//-----------------------------------------------------------------------------
void DMM_PR_REAR_DMM3458A::Read(utl_IPinML const &pins, BoolM1D &value)
{
	dmmString->Write(pins, StringM1D(1,"TERM?\n"));
	StringM1D readBuffer(1, "");
	dmmString->Read(pins, readBuffer);
	// This assigns a scalar value to the M1D variable.
	value = readBuffer[UTL_SiteInfo::GetFirstActiveSite()][0][0] == '2';
}

//-----------------------------------------------------------------------------
// UTL_DMM::DisplayOff
//-----------------------------------------------------------------------------
void DMM_PR_DISPLAY_DMM3458A::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
	const DMM_DISPLAY_CTL_STRUCT& st = (const DMM_DISPLAY_CTL_STRUCT&)value;
	std::ostringstream cmdStr;
	cmdStr << "DISP " << ((st.Enable) ? "OFF" : "ON");
	if (!st.Message.empty())
		cmdStr << "; DISP MSG '" << ((st.Message.size() > 75) ? st.Message.substr(0, 74) : st.Message) << "'";
	cmdStr << "\n";
	dmmString->Write(pins, StringM1D(1,cmdStr.str().c_str()));
}


//-----------------------------------------------------------------------------
// UTL_DMM::Write/ReadString
//-----------------------------------------------------------------------------
void DMM_PR_STRING_DMM3458A::Write(utl_IPinML const &pins, const StringM1D &strCmd)
{
  unsigned int iOut(-1);
  int tmo = 30000000; // microsec
  Cosmos::MicroSecDelay timeout(tmo); // 30 sec
  Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    ExtRack::BusSM &bus = static_cast<ExtRack::BusSM &>((*sItr).getInstrument().getBus());
    ExtItf::DataAccess& dataAccess = bus.getDataAccess();
    ExtItf::BusAccess& busAccess = bus.getBusAccess();
    ExtItf::SemaphoreHelper semaphoreHelper(busAccess.getSemaphoreHelper());

    int pollVal = dataAccess.poll('d', false, semaphoreHelper);
    bool isReady = pollVal & READY_FOR_INSTR;  // ready for instructions
    while(!isReady & !timeout.isDone()) {
      Cosmos::MicroSecDelay::wait(1000);
      pollVal = dataAccess.poll('d', false, semaphoreHelper);
      isReady = (pollVal & READY_FOR_INSTR);
    }
    if (!isReady) {
      std::ostringstream buff;
      buff << "Properties.cpp Write - DMM not ready after " << (tmo / 1000000) << " seconds polling timeout.",

      UTL_ReportError(UTL_ERR_GENERIC_WARNING, buff.str().c_str(),
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }

    if (busAccess.getType().compare("USBGPIB") == 0) {
      std::string cmd = {static_cast<char const *>(strCmd[UTL_SiteInfo::GetFirstActiveSite()][0])};
  std::string cmd2 = std::string(cmd);
  int length = strlen(cmd2.c_str());
  if (showDebug3458A) {
    for (unsigned i=0; i < cmd2.length(); ++i) {
      unsigned char c = cmd2[i];
      if (isprint(c))
            std::cout << c;
      else {
        // Display non-printing characters in hexadecimal format, surrounded
        // by spaces.
        unsigned int n = c;
            std::cout << " 0x" << std::hex << std::setfill('0') << std::setw(2) << n << " " << std::dec ;
      }
    }
        std::cout << ")" << std::endl;
  }
      writeStatus = dataAccess.write(cmd2, semaphoreHelper);

      if (!writeStatus) {
        std::cout << __func__ << " write error " << std::endl;
      }
    }
    else {
      bool success(dataAccess.write(static_cast<std::string>(strCmd[UTL_SiteInfo::GetFirstActiveSite()][0]), semaphoreHelper));
      if (showDebug3458A) {
        if (!success) {
          iOut = dataAccess.getError();
          if ( iOut & ~(LTXC::ExtItf::GPIBDataAccess::isEnd(iOut) | LTXC::ExtItf::GPIBDataAccess::isCmpl(iOut))) {
            std::cout << "   write Errstatus: 0x" << std::hex << iOut << std::dec;
            dataAccess.poll('w', false, semaphoreHelper);
            success = dataAccess.write("ERRSTR?\n", semaphoreHelper);
            iOut = dataAccess.getError();
            std::string res;
            res = dataAccess.read(semaphoreHelper);
            if (res == "") {
              iOut = dataAccess.getError();
              if ( iOut & ~(LTXC::ExtItf::GPIBDataAccess::isEnd(iOut) | LTXC::ExtItf::GPIBDataAccess::isCmpl(iOut)) ) {
                std::cout << "   Error Errstatus: 0x" << std::hex << iOut;
                if (LTXC::ExtItf::GPIBDataAccess::isError(iOut))
                  std::cout << " Error: 0x" << iOut;
                std::cout << std::dec << "  " << res.c_str();
              }
            }
          }
          std::cout << std::endl;
          if (iOut & ~(LTXC::ExtItf::GPIBDataAccess::isEnd(iOut) | LTXC::ExtItf::GPIBDataAccess::isCmpl(iOut)))
            dataAccess.write(static_cast<std::string>(strCmd[UTL_SiteInfo::GetFirstActiveSite()][0]), semaphoreHelper);
        }
      }
    }
  }
}

void DMM_PR_STRING_DMM3458A::Read(utl_IPinML const &pins,  StringM1D &strResponse)
{
  std::string simValue = "0.0";
  unsigned int const BUFSIZE=200;
  const int simValueLength = simValue.length();
  int tmo = 30000000; // microsec
  Cosmos::MicroSecDelay timeout(tmo); // 30 sec
  std::string res = "";
  char response[BUFSIZE] = "";

  if (Core::TesterBusIf().isSimMode()) {
    strResponse[UTL_SiteInfo::GetFirstActiveSite()][0] = simValue.c_str();
    return;
  }

  Core::Resource const rsrc(pins.GetFilteredTesterBusResource());
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      ExtRack::BusSM &bus = static_cast<ExtRack::BusSM &>((*segItr).getInstrument().getBus());
      ExtItf::DataAccess& dataAccess = bus.getDataAccess();
      ExtItf::BusAccess& busAccess = bus.getBusAccess();
      ExtItf::SemaphoreHelper semaphoreHelper(busAccess.getSemaphoreHelper());

      int pollVal = dataAccess.poll('d', false, semaphoreHelper);
      bool isReady = (pollVal & DATA_AVAILABLE);
      while(!isReady && !(timeout.isDone())) {
        Cosmos::MicroSecDelay::wait(1000);
        pollVal = dataAccess.poll('d', false, semaphoreHelper);
        isReady = (pollVal & DATA_AVAILABLE);
      }
      if (!isReady) {
        std::ostringstream buff;
        buff << "Properties.cpp Read - DMM not ready after " << (tmo / 1000000) << " seconds polling timeout.",

        UTL_ReportError(UTL_ERR_GENERIC_WARNING, buff.str().c_str(),
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
      }

      res = dataAccess.read(semaphoreHelper);
      int readLength(res.length());
      if (readLength > 0) { 
          strncpy(response, res.c_str(), BUFSIZE); // copy res into response
          if (readLength > BUFSIZE) { 
              response[BUFSIZE-1] = '\0';
          } else {
              response[readLength] = '\0';
          }
      }
      if (showDebug3458A) {
        std::cout << "\tRead = " << res << std::endl;
        if (res == "") { // If res is blank, the read is either unsuccessful or there is nothing to read
          int cmdStatus = dataAccess.getError();
          if (cmdStatus & ~(LTXC::ExtItf::GPIBDataAccess::isEnd(cmdStatus) | LTXC::ExtItf::GPIBDataAccess::isCmpl(cmdStatus))) { 
            std::cout << "   Status: 0x" << std::hex << cmdStatus;
            if (LTXC::ExtItf::GPIBDataAccess::isError(cmdStatus)) 
              std::cout << " Error: 0x" << cmdStatus;
        std::cout << std::dec;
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
}

//-----------------------------------------------------------------------------
// UTL_DMM::Set/GetNPLC
//-----------------------------------------------------------------------------
void DMM_PR_NPLC_DMM3458A::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
    const DMM_NPLC_STRUCT& st = (const DMM_NPLC_STRUCT&)value;

	// For the 3458A, # of power line cycles (integration time) is a single
	// setting that applies to whatever measurement mode has been selected.  In
	// other words, the command is the same, regardless of whether you measure
	// volts, current, resistance, etc.
	char cmdStr[64];
	sprintf(cmdStr,"NPLC %lg\n", st.Nplc);
	dmmString->Write(pins, StringM1D(1,cmdStr));
}

void DMM_PR_NPLC_DMM3458A::Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT  &value)
{
	DMM_NPLC_STRUCT& st = (DMM_NPLC_STRUCT&)value;
	double readRes;
	getDoubleValueFromMeter(pins, "NPLC?\n",readRes);
	st.Nplc = readRes;
}

void DMM_PR_SERIAL_DMM3458A::Read(utl_IPinML const &pins,  StringM1D &serial)
{
	// There is no 3458A command to get the meter serial number.  Return zeroes
	// instead.
	serial = "000000";
}

void DMM_PR_CONFIG_DMM3458A::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
	const DMM_CONFIG_STRUCT& val = (const DMM_CONFIG_STRUCT&)value;
  std::string function;
	switch (val.Mode) {
  case DMM_MODE_MEASURE_V: function = "DCV"; break;   // voltage
  case DMM_MODE_MEASURE_I: function = "DCI"; break;   // current 
  case DMM_MODE_MEASURE_R2W: function = "FIXEDZ OFF;OHM"; break;   // 2Wire resistance
  case DMM_MODE_MEASURE_R4W: function = "FIXEDZ OFF;OHMF"; break;  // 4Wire resistance
	case DMM_MODE_MEASURE_POWER:
	case DMM_DISCONNECTED:
  default:
		break;	 // incorrect selection
	}
  if (!function.empty()) {
    std::ostringstream cmdStr;
    cmdStr << function;
    // Handle the "special" cases for range and resolution, as documented in
    // the generic dmm driver (DMMDIAG.h).
    if (val.Range >= 0.0) {
        cmdStr << "," << val.Range;
    }
    else if (val.Range == -1.0) {
        cmdStr << ",AUTO";   // auto-ranging
    }
    else {
      std::ostringstream msg;
      msg << "Invalid Range " << val.Range << " specified.";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    if (val.Resolution >= 0.0) {
        // Convert resolution as # of digits to resolution as % of range.  See
        // the RANGE command in the 3458A user manual.
        cmdStr << ", " << (val.Resolution / val.Range * 100.0 );
    }
    else if (val.Resolution == -1.0) {
				// There is no "default" resolution for 3458A, but no value will leave
				// the resolution unchanged.
        ;
    }
    else {
      // There are no "special" resolution values for the 3458A meter.
      std::ostringstream msg;
      msg << "Invalid Resolution " << val.Resolution << " specified.";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    cmdStr << '\n';
    dmmString->Write(pins, StringM1D(1, cmdStr.str().c_str()));
  }
}
//-----------------------------------------------------------------------------
// UTL_DMM::Set/GetTimeout
//-----------------------------------------------------------------------------
void DMM_PR_TIMEOUT_DMM3458A::Write(utl_IPinML const &pins,  FloatM1D const &value)
{
	double timeout = value.GetScalarValue();
	if(timeout < 0.0 || timeout > 1000.0)
	{
	    std::ostringstream msg;
	    msg << "Invalid Timeout " << timeout << "Sec specified.";
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
	}

	if (usbGpibBusMap[dmmInitialize->m_slot]) {
		// The Prologix adapter allows timeouts from 1 to 3000 msec, which is the
		// timeout between each read transaction.  Truncate the value requested by
		// the caller to avoid a device error.
		int tmo = timeout / 1000.0;  // convert to msec
		if ((tmo < 1))
			tmo = 1;
		if ((tmo > 3000))
			tmo = 3000;
		std::string addrStr = "++read_tmo_ms " + (boost::lexical_cast<std::string>(tmo)) + "\n";
		dmmString->Write(pins, StringM1D(1, addrStr.c_str()));
	}
	else {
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

		// timeIndex is not a value in seconds, it refers to one of a discrete
		// list of timeout values supported by GPIB.  See for example,
		// /vobs/lc-comp/csg_build/3rd_party/national_instruments/gpib/2.5.4/linux/include/ni488.h,
		// and search for T10s.
    Core::Resource rsrc(pins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
      ExtItf::BusAccess &busAccess = static_cast<ExtRack::BusSM &>((*sItr).getInstrument().getBus()).getBusAccess();
      ExtItf::BusConfigList busConfigList = busAccess.getBusConfigList();
      for (auto it = busConfigList.begin(); it != busConfigList.end(); ++it) {
        if ((*it).setting.compare("IbcTMO") == 0) {
            (*it).value = timeIndex;
        }
      }
      try {
          busAccess.setBusConfig(busConfigList);
      }
      catch (Cosmos::OutOfBounds &e) {
          std::cout << "Error at: " << e.what() << ":" << e.where() << std::endl;
      };
    }
	}
}

void DMM_PR_TIMEOUT_DMM3458A::Read(utl_IPinML const &pins, FloatM1D &value)
{
	double timeout;
	int timeIndex = dmmInitialize->m_gpibTimeOut;
	timeout = pow(10.0, (timeIndex - 1)/2 - 5);
	if((timeIndex % 2) == 0)
		timeout *= 3.0;
	value = timeout;
}

void DMM_3458A_DRIVER::InitializeProperties()
{
	propMgr = GetPropertyManager();

	// Apps properties are listed in the same order they appear in the generic
	// driver.  The property manager doesn't require this; it's to make code
	// inspection easier.
	RegisterProperty(dmmInitialize         = new DMM_PR_INITIALIZE_DMM3458A());
	RegisterProperty(new DMM_PR_MEASURE_SETUP_DMM3458A());
	RegisterProperty(new DMM_PR_READ_MEASURE_DMM3458A(MAX_RESOURCES_PER_IMA));
	RegisterProperty(dmmMeasureRange       = new DMM_PR_MEASURE_RANGE_DMM3458A(MAX_RESOURCES_PER_IMA));
	RegisterProperty(dmmMeasureResolution  = new DMM_PR_MEASURE_RESOLUTION_DMM3458A(MAX_RESOURCES_PER_IMA));
	RegisterProperty(dmmMeasureMode        = new DMM_PR_MEASURE_MODE_DMM3458A(MAX_RESOURCES_PER_IMA));
	RegisterProperty(dmmMeasureFrequency   = new DMM_PR_MEASURE_FREQUENCY_DMM3458A(MAX_RESOURCES_PER_IMA));
	RegisterProperty(dmmMeasureLevel       = new DMM_PR_MEASURE_LEVEL_DMM3458A(MAX_RESOURCES_PER_IMA));
	RegisterProperty(dmmMeasureSamples     = new DMM_PR_MEASURE_SAMPLES_DMM3458A(MAX_RESOURCES_PER_IMA));
	RegisterProperty(dmmConnectState       = new DMM_PR_CONNECT_STATE_DMM3458A(MAX_RESOURCES_PER_IMA));

	// List is in the same order they appear in the generic driver.
	dmmAutoZero = new DMM_PR_AUTO_ZERO_DMM3458A(MAX_RESOURCES_PER_IMA);
	dmmString   = new DMM_PR_STRING_DMM3458A(MAX_RESOURCES_PER_IMA);
	dmmNplc     = new DMM_PR_NPLC_DMM3458A();
	dmmTimeout  = new DMM_PR_TIMEOUT_DMM3458A(MAX_RESOURCES_PER_IMA);

	// Diag-specific properties are listed in the same order they appear in the
	// generic driver.  The property manager doesn't require this; it's to make
	// code inspection easier.
	if (UTL_DRIVER_MANAGER::IsUDSProgram()) {
		RegisterProperty(new DMM_PR_MEASURE_RATE_DMM3458A(MAX_RESOURCES_PER_IMA));
		RegisterProperty(dmmAutoZero);
		RegisterProperty(new DMM_PR_REAR_DMM3458A(MAX_RESOURCES_PER_IMA));
		RegisterProperty(new DMM_PR_DISPLAY_DMM3458A());
		RegisterProperty(new DMM_PR_SERIAL_DMM3458A(MAX_RESOURCES_PER_IMA));
		RegisterProperty(new DMM_PR_CONFIG_DMM3458A());
		RegisterProperty(dmmTimeout);
	}
  RegisterProperty(dmmString);
  RegisterProperty(dmmNplc);
  RegisterProperty(new DMM_PR_INPUT_IMPEDANCE_DMM3458A(MAX_RESOURCES_PER_IMA));
	RegisterGDTInstrument(new DMM3458A_GDT_Instrument(hwType));
}

//-----------------------------------------------------------------------------
// GDT
//-----------------------------------------------------------------------------
void DMM3458A_GDT_Instrument::InitializeSpecific()
{
  // register the GDT panel for the hardware type
  RegisterPanel("dmm_3458a", DMM_GDT_PANEL, new UTL_GDT_PANEL("GDT_3458A_Link", "dmm_3458A.xml", "dmm_3458a", GetHardwareType()));

  // register the all possible enum values for this physical GDT instrument
  LoadEnum(DMM_GDT_PR_DMM_MEASURE_MODE, 0, "DMM_MODE_MEASURE_V", DMM_MODE_MEASURE_V);
  LoadEnum(DMM_GDT_PR_DMM_MEASURE_MODE, 1, "DMM_MODE_MEASURE_I", DMM_MODE_MEASURE_I);
  LoadEnum(DMM_GDT_PR_DMM_MEASURE_MODE, 2, "DMM_MODE_MEASURE_R2W", DMM_MODE_MEASURE_R2W);
  LoadEnum(DMM_GDT_PR_DMM_MEASURE_MODE, 3, "DMM_MODE_MEASURE_R4W", DMM_MODE_MEASURE_R4W);
  LoadEnum(DMM_GDT_PR_DMM_MEASURE_MODE, 4, "DMM_DISCONNECTED", DMM_DISCONNECTED);

	// Call the DMM Initialize property once per pin (per DMM).  This is
	// necessary to open the I/O port before DMM_GDT_Instrument::GetProperties
	// starts reading / writing to it.
	// Since no pin list is passed in to InitializeSpecific(), synthesize one
	// from string names.
	std::string dmmNames[] = { "Slot208_DMM_1", "Slot210_DMM_1", "Slot212_DMM_1" };
	const unsigned numDmmNames = sizeof(dmmNames) / sizeof(dmmNames[0]);

	for (unsigned i=0; i < numDmmNames; ++i) {
		LTXC::Core::Resource resourceGroup(dmmNames[i]);
		if (! resourceGroup.isEquivalent(Core::Resource("Core::NullResourceGroup"))) {
			// If the resource group is null (empty), the pin name corresponds to a
			// non-existent (uninstalled) pin.  Initialize all installed DMM pins,
			// and silently ignore non-installed pins.
			PinML dmmPin(dmmNames[i].c_str());
			dmmInitialize->Write(UTL_GetInternalPinML(dmmPin), 0);
		}
	}  // for i
}
