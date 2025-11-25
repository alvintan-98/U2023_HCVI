//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf_generator.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-09-07 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// local
#include "rf_generator.h" // First include to assure can compile standalone
#include "cosmlib/autolog/AutoLog.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/time/CpuTickTime.h"
#include "testerbus/hwaccess/HWContext.h"
#include "support_lib/rf_config/RSGenDetector.h"
#include <math.h>

// /vobs/idrivers
#include "include/dev/UnisonDriver.h"

// /vobs/vendor

//----------------------------------------------------------------------------------------------			-------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace RFS;
using namespace LTXC;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// evtc or utlrt?
extern int ev_i_am_utlrt;

namespace {
    bool _simTraceIsActivated(Cosmos::AutoLog::isActivated());

    class LoggerGenTag {
        std::map<int, Cosmos::PooledString> _genNameMap;
        LoggerGenTag() { }
        ~LoggerGenTag() { }

    public:
        static LoggerGenTag& get() {
            static LoggerGenTag *self(new LoggerGenTag); // Compiler assures one time thread safe instantiation.
            return *self;
        }

        void add(int serNum, const std::string &name) {
            std::string tagName;
            tagName = name + ".SN" + std::to_string(serNum);
            Cosmos::PooledString pstr(tagName.c_str());
            _genNameMap[serNum] = pstr;
        }

        const Cosmos::PooledString &tag(int serNum) const {
            auto ftr(_genNameMap.find(serNum));
            if (ftr != _genNameMap.end()) return ftr->second;

            static Cosmos::PooledString dfltName("SGS_Unknow.SN0");
            return dfltName;
        }
    };
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GENERATOR::GENERATOR()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
GENERATOR::GENERATOR(MODEL model, int address, int serial, double min_level, double max_level, double min_freq, double max_freq, double min_freq_mod, double delay, double delay_atten, bool fastMode) : 
  LIBRARY("RF_DEBUG_GENERATOR"),
  _model(model), 
  _address(address), 
  _serial(serial), 
  _min_level(min_level), 
  _max_level(max_level), 
  _min_freq(min_freq), 
  _max_freq(max_freq), 
  _min_freq_mod(min_freq_mod), 
  _delay(delay),
  _delay_atten(delay_atten),
  _fastMode(fastMode),
  _modulation(false),
  _alcMode(ALC_TABLE_ON),
  _internal_alcMode(ALC_AUTO),
  _last_level(-200.0),
  _extension(false),
  _has_been_init(false)
{
  LoggerGenTag::get().add(serial, getModelName(model));

  // debug
  if (debug()) 
    debug("GENERATOR::GENERATOR(address=%d, serial=%d, min_level=%.2fdBm, max_level=%.2fdBm, min_freq=%.2fMHz, max_freq=%.2fGHz, min_freq_mod=%.2fMHz, delay=%.2fms delay_atten=%.2fms fastMode=%c)\n", 
          address, serial, min_level, max_level, min_freq/1e6, max_freq/1e9, min_freq_mod/1e6, delay*1e3, delay_atten*1e3, fastMode ? 'T' : 'F');
}
  
const char *GENERATOR::communicationTypeName()
{
    return RFSystem::RSGenDetector::connectionTypeName(RFSystem::RSGenDetector::getConnectionType(_serial));
}

std::string GENERATOR::getModelName(MODEL model)
{
    switch(model) {
    case MODEL_SGS100A_6G_ATN_MOD:  return "SGS100A_6G_ATN_MOD";
    case MODEL_SGS100A_12G:         return "SGS100A_12G";
    case MODEL_SGS100A_12G_ATN:     return "SGS100A_12G_ATN";
    case MODEL_SGS100A_20G:         return "SGS100A_20G";
    case MODEL_SGS100A_20G_ATN_MOD: return "SGS100A_20G_ATN_MOD";
    case MODEL_SGS100A_40G_ATN_MOD: return "SGS100A_40G_ATN_MOD";
    case MODEL_SGS100A_12G_ATN_MOD: return "SGS100A_12G_ATN_MOD";
    default:
        std::stringstream ss;
        ss<<"UNKNONW_GEN_MODEL("<<model<<")";
        return ss.str();
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GENERATOR::Initialize()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void GENERATOR::Initialize(bool full, double frequency, double level, double input_ref, double output_ref)
{
  // debug
  if (debug()) 
    debug("GENERATOR[%d]::Initialize(full=%c, frequency=%f, level=%f)\n", Serial(), full ? 'T' : 'F', frequency, level);

	// full reset
	if (full) {
		// reset
		SendCommand(RESET);

		// fast mode
		if (FastMode())
			SendCommand(FAST_SETTINGS);

        // The reference can take hours to settle after it has changed.  Want to leave it alone
        // if possible, even across different Unison sessions.
        SendCommand(":ROSCillator:SOURce?;:CONN:REFLo:OUTPut?;ROSC:EXT:FREQ?;:ROSC:OUTPut:FREQ?");
        std::string response(ReadResponse());
        const char* resp(response.c_str());
		
		// set Reference Oscillator source to external reference
		if (strncmp(resp, "EXT", 3))
			SendCommand(EXTERNAL_REFERENCE);

		for ( ; *resp != ';' && *resp; ++resp) {}
		if (*resp)
			++resp;
		//set Reference Oscillator output to REF
		if (strncmp(resp, "REF", 3))
			SendCommand(EXTERNAL_REFERENCE_OUTPUT);

		for ( ; *resp != ';' && *resp; ++resp) {}
		if (*resp)
			++resp;
		double extRefFreq(atof(resp));

		//sets the external reference signal input and output frequencies
		if (ev_i_am_utlrt && fabs(extRefFreq - input_ref*1e-6) > 1)
			SendCommand(EXTERNAL_REFERENCE_FREQUENCY, input_ref);

		for ( ; *resp != ';' && *resp; ++resp) {}
		if (*resp)
			++resp;
		double refOutFreq(atof(resp));
		if (ev_i_am_utlrt && fabs(refOutFreq - output_ref*1e-6) > 1)
			SendCommand(EXTERNAL_REF_OUTPUT_FREQUENCY, output_ref);

		// turn rf on
        SendCommand(OUTPUT_ON);

		// turn off modulation if applicable
		if (CanModulate())
			SendCommand(MODULATION_OFF);

		SetAlcMode(ALC_TABLE_ON);
	}

	// set frequency and level to minimum or override when required
	if (frequency != 0.0)
		SetFrequencyAndLevel(frequency, level);
	else
		SetFrequencyAndLevel(GetMinFrequency(CanModulate()), GetMinLevel());
		
    _has_been_init = true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GENERATOR::SetFrequencyAndLevel()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool GENERATOR::SetFrequencyAndLevel(double frequency, double level, bool fast_sync)
{ 
	//SendCommand(FREQUENCY_AND_LEVEL, frequency, level, fast_sync); 

	return SendCommand(FREQUENCY_AND_LEVEL, frequency, level, fast_sync); 
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GENERATOR::SetModulation()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool GENERATOR::SetModulation(bool modulation)			
{
    ALC_MODE modeToAssign = (modulation) ? ALC_OFF : ALC_TABLE_ON;
 
	if (ALC_AUTO == AlcMode() && modeToAssign != InternalAlcMode())
		SendCommand(ALC, modeToAssign);
	return SendCommand(modulation ? MODULATION_ON : MODULATION_OFF); 
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GENERATOR::SetAlcMode(ALC_MODE alcMode)()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool GENERATOR::SetAlcMode(ALC_MODE alcMode)
{
	bool result(true);
	if (alcMode != ALC_AUTO)
		result = SendCommand(ALC, alcMode); 
	//else cache, acted in SetModulation()
	if (result)
		AlcMode(alcMode);
	return result;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GENERATOR::SetIQWidebandMode(bool modeToSet)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool GENERATOR::SetIQWidebandMode(bool modeToSet)
{
  //only send if different than current value
  if(IQWidebandMode() != modeToSet)
    return SendCommand(IQ_WIDEBAND_MODE, modeToSet);
  else
    return true; 
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GENERATOR::SetExternalRefFrequencies()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void GENERATOR::SetExternalRefFrequencies(double inputRefFreq, double outputRefFreq)
{
  SendCommand(EXTERNAL_REFERENCE_FREQUENCY, inputRefFreq);
  SendCommand(EXTERNAL_REF_OUTPUT_FREQUENCY, outputRefFreq);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SGS::SGS()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace {
    bool hasFastMode(int serNum) {
        auto ctype = RFSystem::RSGenDetector::getConnectionType(serNum);
        return (ctype == RFSystem::RSGenDetector::PCIe_Connection) || (ctype == RFSystem::RSGenDetector::TCPIP_Connection);
    }
}

SGS::SGS(MODEL model, int address, int serial, double min_level, double max_level, double min_freq, double max_freq, 
    double min_freq_mod, double delay, double delay_atten):
    GENERATOR(model, address, serial, min_level, max_level, min_freq, max_freq, min_freq_mod, delay, delay_atten, hasFastMode(serial))
{
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SGS::~SGS()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
SGS::~SGS()
{
  // Restore the generator frequencies to not trip older builds that don't initialize those.
  // Was not working - generators being left unlocked, with red lights on.
  // Non-requirement as of Jan 2020 - we will not support mixed RedDragon and Dragon systems
  // --> removed code to set back to 10MHz.  SPR178961
  
  rssgs_close(Address());
  // Clear the dlerror string in case tssgs_close reported an error
  dlerror();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SGS::SendCommand()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- command version
bool SGS::SendCommand(COMMAND command, double data1, double data2, bool fast_sync)
{
  Cosmos::CpuTickTime tag0(0);
  const char *cmdName = "UNKNOWN";

  // debug
  if (debug()) 
    debug("SGS[%d]::SendCommand(command=%d, data1=%f, data2=%f, fast_sync=%c)\n", Serial(), command, data1, data2, fast_sync ? 'T' : 'F');
    
  // set initial default delay
  double delay = GetDelay();
  bool didchange = true;

  // execute commands
  ViStatus status;
  ViChar vichar[256], vichar2[1024];
  ViInt16 viint16;
  ViInt32 viint32, viint32_1;
  strcpy(vichar, "");  // initialize to make valgrind happy

  if (_simTraceIsActivated) tag0.tag(); // Only read the tick counter if tag may be used.
  switch (command)
  {
    case EVENT_COUNTER:
      sprintf(vichar, ":DIAG:INFO:ECO%d?", (int)data1);
      rssgs_ExtensionQuery(Address(), vichar, sizeof(vichar2), vichar2);
      Result(std::string(vichar2));
      if (debug()) debug("  rssgs_ExtensionQuery(%s)=%s\n", command, vichar2);
      cmdName = "EVENT_COUNTER";
      didchange = false; // Query command has no change effect to wait on.
      break;
      
    case EXTERNAL_REFERENCE:
      //Reference Oscillator source to EXT
      rssgs_SetROSCSource(Address(), RSSGS_SOURCE_EXT);
      if (debug()) debug("  rssgs_SetROSCSource(RSSGS_SOURCE_EXT)\n");
      cmdName = "EXTERNAL_REFERENCE";
      break;
			
	case EXTERNAL_REFERENCE_OUTPUT:
      // Reference Oscillator Output to REF
      // equivalent to rssgs_writeInstrData(Address(), ":CONNector:REFLo:OUTPut REF");
      rssgs_SetFrequencyLocalOscillatorOutput(Address(), RSSGS_LO_OUTPUT_REF);
      if (debug()) debug("  rssgs_SetFrequencyLocalOscillatorOutput(RSSGS_LO_OUTPUT_REF)\n");
      cmdName = "EXTERNAL_REFERENCE_OUTPUT";
      break;

    case EXTERNAL_REFERENCE_FREQUENCY:
      viint32 = (data1 == 1000e6 ? RSSGS_ROSC_EXT_REF_FREQ_EF1000M : RSSGS_ROSC_EXT_REF_FREQ_EF10M);
      rssgs_SetROSCExternalReferenceFrequency(Address(), viint32);
      if (debug()) debug("  rssgs_SetROSCExternalReferenceFrequency(%f)\n", data1);
      cmdName = "EXTERNAL_REFERENCE_FREQUENCY";
      break;
      
    case EXTERNAL_REF_OUTPUT_FREQUENCY:
      viint32 = (data1 == 1000e6 ? RSSGS_ROSC_EXT_REF_FREQ_EF1000M : RSSGS_ROSC_EXT_REF_FREQ_EF10M);
      rssgs_SetROSCReferenceOutputFrequency (Address(), viint32);
      if (debug()) debug("  rssgs_SetROSCExternalReferenceFrequency(%f)\n", data1);    
      cmdName = "EXTERNAL_REF_OUTPUT_FREQUENCY";
      break;

    case FAST_SETTINGS:
      rssgs_UseFastSettings(Address(), VI_TRUE, VI_FALSE);
      if (debug()) debug("  rssgs_UseFastSettings(VI_TRUE, VI_TRUE)\n");
      cmdName = "FAST_SETTINGS";
      break;

    case FAST_SYNC:
      rssgs_FastSync(Address());
      if (debug()) debug("  rssgs_FastSync()\n");
      cmdName = "FAST_SYNC";
      break;

    case FREQUENCY_AND_LEVEL:
      if (data1 >= GetMinFrequency() && data1 <= GetMaxFrequency() && data2 >= GetMinLevel() && data2 <= GetMaxLevel()) {
        rssgs_SetFrequencyAndLevel(Address(), data1, data2);
        if (debug()) debug("  rssgs_SetFrequencyAndLevel(%f, %f)\n", data1, data2);
        Frequency(data1);
        Level(data2);
        if (fast_sync && FastMode())
          SendCommand(FAST_SYNC);
        // if ((data2 >= -20.0 && GetLastLevel() < -20.0) || (data2 < -20.0 && GetLastLevel() >= -20.0))
        //  delay = GetDelayAttenuator();
        SetLastLevel(data2);
      }
      else { 
        if (data1 < GetMinFrequency() || data1 > GetMaxFrequency())
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid SGMA generator frequency", UTL_VOID, NO_SITES, "Value", FloatS(data1), "Min", FloatS(GetMinFrequency()), "Max", 
                          FloatS(GetMaxFrequency()), __FILE__, __LINE__);
        else
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid SGMA generator level", UTL_VOID, NO_SITES, "Value", FloatS(data2), "Min", FloatS(GetMinLevel()), "Max", 
                          FloatS(GetMaxLevel()), __FILE__, __LINE__);
        return false;
      }
      cmdName = "FREQUENCY_AND_LEVEL";
      break;

    case IDS:
      rssgs_IdentificationQuery(Address(), vichar);
      if (debug()) debug("  rssgs_IdentificationQuery(%d) = %s\n", Address(), vichar);
      Result(vichar);
      cmdName = "IDS";
      didchange = false; // Query command has no change effect to wait on.
      break;

    case INTERNAL_REFERENCE:
      rssgs_SetROSCSource(Address(), RSSGS_SOURCE_EXT);
      if (debug()) debug("  rssgs_SetROSCSource(RSSGS_SOURCE_INT)\n");
      cmdName = "INTERNAL_REFERENCE";
      break;

    case MODULATION_OFF:
      if (CanModulate() && Modulation()) {
        rssgs_ConfigureIQ(Address(), VI_FALSE, VI_TRUE);
        if (debug()) debug("  rssgs_ConfigureIQ(VI_FALSE, VI_FALSE)\n");
        Modulation(false);
        if (fast_sync && FastMode())
          SendCommand(FAST_SYNC);
      }
      else didchange = false; // no change.
      cmdName = "MODULATION_OFF";
      break;

    case MODULATION_ON:
      if (CanModulate() && !Modulation()) {
        rssgs_ConfigureIQ(Address(), VI_TRUE, VI_TRUE);
        if (debug()) debug("  rssgs_ConfigureIQ(VI_TRUE, VI_TRUE)\n");
        Modulation(true);
        if (fast_sync && FastMode())
          SendCommand(FAST_SYNC);
      }
      else didchange = false; // no change.
      cmdName = "MODULATION_ON";
      break;

    case OPTIONS_ID:
      rssgs_OptionIdentificationQuery(Address(), vichar);
      if (debug()) debug("  rssgs_OptionIdentificationQuery(%d) = %s\n", Address(), vichar);
      Result(vichar);
      cmdName = "OPTIONS_ID";
      didchange = false; // Query command has no change effect to wait on.
      break;

    case OUTPUT_OFF:
      rssgs_SetRFState(Address(), VI_FALSE);
      if (debug()) debug("  rssgs_SetRFState(VI_FALSE)\n");
      cmdName = "OUTPUT_OFF";
      break;

    case OUTPUT_ON:
      rssgs_SetRFState(Address(), VI_TRUE);
      if (debug()) debug("  rssgs_SetRFState(VI_TRUE)\n");
      cmdName = "OUTPUT_ON";
      break;

    case REFERENCE:
      rssgs_GetROSCSource(Address(), &viint32);
      if (debug()) debug("rssgs_GetROSCSource() = %ld\n", viint32);
      Result((viint32 == 0 ? "INT" : "EXT"));
      cmdName = "REFERENCE";
      didchange = false; // Query command has no change effect to wait on.
      break;

    case RESET:
      rssgs_reset(Address());
      if (debug()) debug("  rssgs_reset(%d)\n", Address());
      Modulation(false);
      InternalAlcMode(ALC_TABLE_ON);
      AlcMode(ALC_TABLE_ON);
      IQWidebandMode(true);
      cmdName = "RESET";
      break;

    case SELF_TEST:
      rssgs_self_test(Address(), &viint16, vichar);
      if (debug()) debug("  rssgs_self_test() = %d %s\n", viint16, vichar);
      Result(vichar);
      cmdName = "SELF_TEST";
      break;

    case SELF_TEST_RESULT:
      rssgs_TESTSelftestResult(Address(), &viint32);
      if (debug()) debug("  rssgs_TESTSelftestResult() = %ld\n", viint32);
      Result() = (viint32 == 2 ? "RUNNING" : (viint32 == 0 ? "PASS" : "ERROR") );
      cmdName = "SELF_TEST_RESULT";
      didchange = false; // Query command has no change effect to wait on.
      break;

    case SELF_TEST_START:
      rssgs_TESTSelftestStart(Address());
      if (debug()) debug("  rssgs_TESTSelftestStart()\n");
      cmdName = "SELF_TEST_START";
      break;

    case SYSTEM_ERROR_ALL:
      rssgs_SYSTemErrorQueueAll(Address(), sizeof(vichar2), vichar2);
      if (debug()) debug("  rssgs_SYSTemErrorQueueAll() = %s\n", vichar2);
      Result(vichar2);
      cmdName = "SYSTEM_ERROR_ALL";
      didchange = false; // Query command has no change effect to wait on.
      break;

    case SYSTEM_ERROR_STATIC:
      rssgs_SYSTemStaticErrorQueue(Address(), sizeof(vichar2), vichar2);
      if (debug()) debug("  rssgs_SYSTemStaticErrorQueue() = %s\n", vichar2);
      Result(vichar2);
      cmdName = "SYSTEM_ERROR_STATIC";
      didchange = false; // Query command has no change effect to wait on.
      break;

    case TRIGGER_MODE:
      rssgs_SetTrigConnnectorOpMode(Address(), (unsigned short)data1);
      if (debug()) debug("  rssgs_SetTrigConnnectorOpMode(%d)\n", (unsigned short)data1);
      cmdName = "TRIGGER_MODE";
      break;

    case ALC: {
      ALC_MODE const alcMode(static_cast<ALC_MODE const>(data1));
      if (alcMode != AlcMode()) {
        rssgs_SetLevelALCState(Address(), alcMode);
        if (debug()) debug("  rssgs_SetLevelALCState(%d)\n", alcMode);
        delay = 7e-6; // 7ms roundtrip setting time
        InternalAlcMode(alcMode);
      }
      else didchange = false; // No change
      // cache updated in caller SetAlcMode()
      cmdName = "ALC";
      break;
    }
    
    case IQ_WIDEBAND_MODE:
      rssgs_SetIQWideband(Address(), data1);
      if (debug()) debug("  rssgs_SetIQWideband(%s)\n", data1 ? "on" : "off");
      IQWidebandMode(data1);
      cmdName = "IQ_WIDEBAND_MODE";
      break;
  }
  Cosmos::CpuTickTime wtag(0);
  if (_simTraceIsActivated) wtag.tag(); // Only read the tick counter if tag may be used.

	// USB check
  if (didchange && !FastMode())
    rssgs_WaittoContinue(Address());

  // post delay
  LTXC::Core::HWContext::getCurrentThreadHWContext().usDelay() |= (int)(delay*1e6);

  if (_simTraceIsActivated) {
      Cosmos::CpuTickTime etag;
      Cosmos::AutoLog logger;
      const Cosmos::PooledString nameTag(LoggerGenTag::get().tag(Serial()));
      if(logger.isEnabled(Cosmos::AutoLog::HwRuntime, nameTag)) {
          logger<<nameTag<<":SendCommand("
                <<cmdName<<"("<<command<<"), d1="<<data1<<",d2="<<data2
                <<"): duration="<<Cosmos::SecondsValue(etag.time(tag0));
          if (!didchange)
              logger<<" noChange";
          else if (!FastMode())
              logger<<" waitToContinue="<<Cosmos::SecondsValue(etag.time(wtag));
          logger<<" postedDelay="<<Cosmos::SecondsValue(delay)
                <<std::endl;
      }
  }
  // if we got here there were no errors
  return true;
}

//---------- scpi version
bool SGS::SendCommand(std::string command)
{
    Cosmos::CpuTickTime tag0(0);
    if (_simTraceIsActivated) tag0.tag(); // Only read the tick counter if tag may be used.

	// mark result as invalid
	Result("__INVALID__");

	// send scpi command
	if (debug()) 
	  debug("  rssgs_writeInstrData(%d) = [%s]\n", Address(), command.c_str());

    bool stat= rssgs_writeInstrData(Address(), (char*)(command.c_str()));
    if (_simTraceIsActivated) {
        Cosmos::CpuTickTime etag;
        Cosmos::AutoLog logger;
        const Cosmos::PooledString nameTag(LoggerGenTag::get().tag(Serial()));
        if(logger.isEnabled(Cosmos::AutoLog::HwRuntime, nameTag)) {
            logger<<nameTag<<":SendCommand("<<command
                  <<"): duration="<<Cosmos::SecondsValue(etag.time(tag0))
                  <<std::endl;
        }
    }

	return stat;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SGS::ReadResponse()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
std::string SGS::ReadResponse()
{
  Cosmos::CpuTickTime tag0(0);
  if (_simTraceIsActivated) tag0.tag(); // Only read the tick counter if tag may be used.

  // debug
  if (debug()) 
    debug("SGS[%d]::ReadResponse()\n", Serial());
    
	// query result if scpi
	ViStatus status = 0;
	if (Result() == "__INVALID__")
	{
		ViChar result[1024] = { "" };
		//FIXif (!using_sim)
		{
			ViInt32 result_size;
			status = rssgs_readInstrData(Address(), 1024, result, &result_size);
			result[result_size - (result_size ? 1 : 0)] = 0;
		}
		Result(result);
	}
	if (debug()) debug("  rssgs_readInstrData = [%s] [%08X]\n", Result().c_str(), status);

    if (_simTraceIsActivated) {
        Cosmos::CpuTickTime etag;
        Cosmos::AutoLog logger;
        const Cosmos::PooledString nameTag(LoggerGenTag::get().tag(Serial()));
        if(logger.isEnabled(Cosmos::AutoLog::HwRuntime, nameTag)) {
            logger<<nameTag<<":ReadResponce() == "<<Result()
                  <<" duration="<<Cosmos::SecondsValue(etag.time(tag0))
                  <<std::endl;
        }
    }
	// return result from last command
	return Result();
}

//------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------
namespace {
    int _debugFlags (Cosmos::EnvAccess::getInt("UTL_RFConfigDebug",0));
    const int MAX_EXTENSIONS = 2;

    class SGSHelper {
        bool _isSimMode;
        SGS100A_12G *_systemLO;
  
        ViInt32 _sgus_found;
        bool _sgu_connected[MAX_EXTENSIONS];
        ViInt32 _sgu_sn[MAX_EXTENSIONS];

        SGSHelper():
            _isSimMode(Core::HWContext::isSimMode()),
            _systemLO(0),
            _sgus_found(0)
        {
            memset(_sgu_connected, 0, sizeof(_sgu_connected));
            memset(_sgu_sn, 0, sizeof(_sgu_sn));
        }
        ~SGSHelper() {
        }

        bool scanSGUs(SGS&);
        bool isSGUConnected(SGS&);
        bool connectExtension(SGS&, int);
        bool disconnectExtension(SGS&);

    public:
        static SGSHelper &get() {
            static SGSHelper *self(new SGSHelper); // Compiler assures thread-safe one-time instantiation.
            return *self;
        }

        bool isSimMode() const { return _isSimMode; }
        void connectToSGU(SGS&);

        SGS100A_12G *getSystemLO(int serNum) {
            if (!_systemLO)
                _systemLO = new RFS::SGS100A_12G(RFSystem::RSGenDetector::getHandle(serNum, true), serNum);

            return _systemLO;
        }
    };
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SGS::Init
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool SGS::Init(int serial, int& address, bool isSystemSgs)
{
    int handle = RFSystem::RSGenDetector::getHandle(serial, isSystemSgs);
    if (handle < 0) {
        address = 0;
        return false;
    }
    address = handle;
    return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SGS helper methods
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool SGSHelper::isSGUConnected(SGS &gen)
{ 
    ViInt32  error = 1, lasttimeout;
    ViStatus status = VI_SUCCESS;
    
    rssgs_getAttribute(gen.Address(), VI_ATTR_TMO_VALUE, &lasttimeout);
    rssgs_setAttribute(gen.Address(), VI_ATTR_TMO_VALUE, 30000);

    status = rssgs_GetTestRFSignalConnection(gen.Address(), &error);

    rssgs_setAttribute(gen.Address(), VI_ATTR_TMO_VALUE, lasttimeout);
    
    return status == VI_SUCCESS && error == 0;
} 

bool SGSHelper::scanSGUs(SGS &gen)
{
    if (!_sgus_found) {
        ViStatus status;
        Cosmos::CpuTickTime tag0;
        status = rssgs_SetExtensionInstScanState(gen.Address(), VI_TRUE);
        if (status == VI_SUCCESS) {
            ViInt32 complete;
            status = rssgs_OperationCompleteQuery(gen.Address(), &complete);
            if (status == VI_SUCCESS) {
                status = rssgs_ExtensionInstSerialNumbers(gen.Address(), MAX_EXTENSIONS, _sgu_sn, &_sgus_found);
                if (status == VI_SUCCESS) {
                    if (_sgus_found <= MAX_EXTENSIONS) {
                        for (int i(0); i < _sgus_found ; ++i)
                            _sgu_connected[i] = false;

                        if (_debugFlags & 1) {
                            Cosmos::CpuTickTime tage;
                            std::cout<<"SGSHelper::RSGen: SGS:"<<gen.Serial()<<" #SGUs:"<<_sgus_found;
                            for (int selection = 1 ; selection <= _sgus_found ; selection++)
                                std::cout<<"#"<<selection<<":"<<(int)_sgu_sn[selection-1]<<" ";
                            std::cout<<" Time="<<Cosmos::SecondsValue(tage.time(tag0))<<std::endl;
                        }
                    }
                    else {
                        printf("RF: GEN: ERROR: Invalid # of SGUs found (%d)\n", (int)_sgus_found);
                        _sgus_found = 0;
                    }
                }
                else
                    printf("RF: GEN: ERROR: Unable to retrieve SGU serial numbers (%08X)\n", (int)status);
            }
            else
                printf("RF: GEN: ERROR: Unable to finish SGU scan (%08X)\n", (int)status);
        }
        else
            printf("RF: GEN: ERROR: Unable to start SGU scan (%08X)\n", (int)status);
    }
    return _sgus_found;
}

bool SGSHelper::connectExtension(SGS &gen, int selection)
{
    ViBoolean connected = VI_FALSE;
    ViBoolean busy = VI_FALSE;
    ViStatus status = rssgs_SetExtensionSelect(gen.Address(), selection);
    if (status == VI_SUCCESS) {
        for (int i = 0 ; i < 100 && !connected ; i++) {
            rssgs_GetExtensionRemoteState(gen.Address(), &connected);
            if (!connected) LTXC::Cosmos::MicroSecDelay::wait(100000);
        }
        if (connected) {
            rssgs_GetExtensionBusyState(gen.Address(), &busy);
            if (busy)
                printf("RF: GEN: ERROR: SGU #%d busy\n", selection);
        }
        else
            printf("RF: GEN: ERROR: Timeout trying to establish connection from SGS:%d to selection #%d\n", gen.Serial(), selection);
    }
    else
        printf("RF: GEN: ERROR: Unable to set selection #%d (%08X)\n", selection, (int)status);

    return connected && !busy;
}

bool SGSHelper::disconnectExtension(SGS &gen)
{
    ViBoolean connected = VI_TRUE;
    ViInt32 selection;
    ViStatus status = rssgs_GetExtensionSelect(gen.Address(), &selection);
    if (status == VI_SUCCESS) {
        if (selection)
            status = rssgs_SetExtensionSelect(gen.Address(), 0);
        if (status == VI_SUCCESS) {
            for (int i = 0 ; i < 100 && connected ; i++) {
                rssgs_GetExtensionRemoteState(gen.Address(), &connected);
                if (connected) LTXC::Cosmos::MicroSecDelay::wait(100000);
            }
            if (connected)
                printf("RF: GEN: ERROR: Timeout trying to disconnect SGS:%d from selection\n", gen.Serial());
        }  
        else
            printf("RF: GEN: ERROR: Unable to clear selection #%d (%08X)\n", selection, (int)status);
    }
    else
        printf("RF: GEN: ERROR: Unable to retrieve selection (%08X)\n", (int)status);

    return !connected;
}

void SGSHelper::connectToSGU(SGS &gen)
{
    if (gen.debug())
        gen.debug("SGS[%d]::ConnectToSGU()\n", gen.Serial());

    if (scanSGUs(gen)) {
        ViInt32 selection;
        bool connected(false);
        Cosmos::CpuTickTime tag0;
        for (selection = 1 ; selection <= _sgus_found ; selection++)
            if (!_sgu_connected[selection-1]) {
                if (disconnectExtension(gen))
                    if (connectExtension(gen, selection))
                        if (connected = isSGUConnected(gen)) {
                            _sgu_connected[selection-1] = true;
                            if (_debugFlags & 1) {                          
                                Cosmos::CpuTickTime tage;
                                std::cout<<"SGSHelper: RSGEN: SGS:"<<gen.Serial()<<" Connected to SGU:"<<_sgu_sn[selection-1]<<" #"<<selection
                                         <<" Time="<<Cosmos::SecondsValue(tage.time(tag0))
                                         <<std::endl;
                            }
                            break;
                        }
                        else
                            disconnectExtension(gen);
            }
            else
                printf("RF: GEN: ERROR: SGS %d already connected\n", gen.Serial());

        if (!connected)
            printf("RF: GEN: ERROR: Unable to connect SGS:%d\n", gen.Serial());
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SGS100A_20G_MOD::SGS100A_20G_MOD()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
SGS100A_20G_ATN_MOD::SGS100A_20G_ATN_MOD(int address, int serial) : SGS(MODEL_SGS100A_20G_ATN_MOD, address, serial, -120.0, +25.0, 1e6, 20e9, 80e6, 2e-3, 25e-3)
{
    SGSHelper::get().connectToSGU(*this);
    SetExtension();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SGS100A_40G_ATN_MOD::SGS100A_40G_ATN_MOD()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
SGS100A_40G_ATN_MOD::SGS100A_40G_ATN_MOD(int address, int serial) : SGS(MODEL_SGS100A_40G_ATN_MOD, address, serial, -120.0, +25.0, 1e6, 40e9, 80e6, 2e-3, 25e-3)
{
    SGSHelper::get().connectToSGU(*this);
    SetExtension();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SGS100A_20G::SGS100A_20G()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
SGS100A_20G::SGS100A_20G(int address, int serial) : SGS(MODEL_SGS100A_20G, address, serial, -100.0, +13.0, 1e6, 20e9, 0.0, 2e-3, 25e-3)
{
	ViInt32 selection;
	rssgs_GetExtensionSelect(Address(), &selection);
	ViInt32 sn[2];
	ViInt32 num;
	if (selection == 0) {
		rssgs_SetExtensionInstScanState(Address(), VI_TRUE);
		ViBoolean state;
        ViBoolean* pstate = &state;
		while (state == VI_TRUE && !using_sim) {
			rssgs_GetExtensionInstScanState(Address(), pstate);
            if (state == VI_TRUE)
                LTXC::Cosmos::MicroSecDelay::wait(1000000);
        }
		rssgs_ExtensionInstSerialNumbers(Address(), 2, sn, &num);
		for (short selection = 1 ; selection <= num ; selection++)
			if (sn[selection-1] >= 100000 && sn[selection-1] <= 199999) {
				rssgs_SetExtensionSelect(Address(), selection);
				selection = selection;
				break;
			}
		if (selection == 0)
			std::cout << "RF HMM LOADBOARD SGU NOT FOUND" << std::endl;
	}
	else {
		rssgs_ExtensionInstSerialNumbers(Address(), 2, sn, &num);
		for (short selection = 1 ; selection <= num ; selection++)
			if (sn[selection-1] >= 100000 && sn[selection-1] <= 199999)
				std::cout << "RF HMM LOADBOARD SGU S/N: " << sn[selection-1] << std::endl;
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// LO_GEN_SINGLETON ::GetLOInstance ()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
SGS100A_12G* LO_GEN_SINGLETON::getLOInstance (int serial)
{
    return SGSHelper::get().getSystemLO(serial);
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
