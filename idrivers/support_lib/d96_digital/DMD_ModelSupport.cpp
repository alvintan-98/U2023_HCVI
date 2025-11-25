#include <cstring>

#include <set>
#include <vector>
#include <map>
#include "DMD_StoredState.h"
#include "UTL_ModelSupport.h"
#include "DMD_WFCompiler.h"
#include "UTLDMDHelpers.h"
#include "DPIN96.h"
#include "Util.h"
#include "testerbus/manager/TesterBusIf.h"
#include "cosmlib/numeric/EngValue.h"
using namespace UTL;

namespace {
    const double MIN_VOLTAGE_SWING = 200e-3; // 200mV per spec

    static utl_HWAttr &GetD96DigitalFilter()
    {
        static utl_HWAttr DigitalFilter;
        if (DigitalFilter.GetNumHWTypes() == 0) {
            UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
            DigitalFilter.Add(PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_32));
            DigitalFilter.Add(PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_64));
            DigitalFilter.DisableInvalidPins();
        }
        return DigitalFilter;
    }


}

// START DEBUG TRACE - To be expanded as needed
static const unsigned int OPTIONS_INITIALIZED    = (0x80000000); // environment already read
static const unsigned int DMD_DPIN96_DEBUG       = (0x00000001); // digital timing loader
static const unsigned int DMD_DISABLE_EXP_PERIOD = (0x00000002); // disable expanded period
// global debug options
static unsigned int _debug_options;
// decode all debug traces
static void decodeOptions(char *options) {
  if (std::strstr(options, "DPIN96")) {
    _debug_options |= DMD_DPIN96_DEBUG;
  }
  if (std::strstr(options, "DMD_DISABLE_EXP_PERIOD")) {
    _debug_options |= DMD_DISABLE_EXP_PERIOD;
  }
  // add more debug options below
}
// returns a bitmap of debug options set
static unsigned int getDebugOptions() {
  if (!(_debug_options & OPTIONS_INITIALIZED)) { // not initialized
    char *options = getenv("DMD_OPTIONS");
    if (options) {
      decodeOptions(options);
    }
    _debug_options |= OPTIONS_INITIALIZED;
  }
  return _debug_options;
}
// END DEBUG TRACE

DMD_Param_mcl_exec *DMD_Param_mcl_exec::m_instance = 0;

DMD_Param_mcl_exec::DMD_Param_mcl_exec() : _currentStoredState(0)
{
    m_param_func_map[DIG_VIH] = &dmd_dig_vih;
    m_param_func_map[DIG_VIL] = &dmd_dig_vil;
    m_param_func_map[DIG_VOH] = &dmd_dig_voh;
    m_param_func_map[DIG_VOL] = &dmd_dig_vol;
    m_param_func_map[DIG_IOH] = &dmd_dig_ioh;
    m_param_func_map[DIG_IOL] = &dmd_dig_iol;
    m_param_func_map[DIG_VREF] = &dmd_dig_vref;
    m_param_func_map[DIG_CLAMP_HI] = &dmd_dig_clampHi;
    m_param_func_map[DIG_CLAMP_LO] = &dmd_dig_clampLo;
    m_param_func_map[DIG_DELAY] = &dmd_delay;
    
    m_param_func_map[DIG_TG1] = &dmd_dig_marker_tg1;
    m_param_func_map[DIG_TG2] = &dmd_dig_marker_tg2;
    m_param_func_map[DIG_TG3] = &dmd_dig_marker_tg3;
    m_param_func_map[DIG_TG4] = &dmd_dig_marker_tg4;
    m_param_func_map[DIG_PERIOD] = &dmd_dig_marker_per;
}

DMD_Param_mcl_exec::~DMD_Param_mcl_exec()
{
}

DMD_Param_mcl_exec *
DMD_Param_mcl_exec::Instance()
{
    if ( m_instance == 0) {
        m_instance = new DMD_Param_mcl_exec;
    }
    return m_instance;
}

void
DMD_Param_mcl_exec::dmd_delay(void *instrPtr, const utl_IPinML &pins, const FloatM &time, int modifier, int hwType)
{
     // expected to be scalar value. if not, just wait the first site.
    if ( time.GetDataConfig() == SV_SCALAR_S) {
        CSCUtil::wait(time.GetScalarValue());
    }
    else {
        UTL_DMDSites sites((CSCInstrumentType *)instrPtr);
        CSCUtil::wait(time[sites.begin()]);
    }
}

void
DMD_Param_mcl_exec::execute(void *instrument, PARAMS_ENUM param, const utl_IPinML &pins, const FloatM &value, int modifier, int hwType)
{
    // if (_currentStoredState)
        // printf("MCL execute and store: param = %d, modifier = %d, value = %g\n", param, modifier, (float) value[SITE_1]);
    // else
        // printf("MCL execute: param = %d, modifier = %d, value = %g\n", param, modifier, (float) value[SITE_1]);

    m_param_func_map[param](instrument, pins, value, modifier, hwType);

    if (_currentStoredState) {
        _currentStoredState->addRecord(m_param_func_map[param], instrument, param, pins, value, modifier, hwType);
    }
}

void 
DMD_Param_mcl_exec::dmd_dig_vil(void *instrPtr, const utl_IPinML &pins, const FloatM &value, int modifier, int hwType)
{
    if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
        const FloatM1D tmpValue(pins.GetNumPins(), value);
        DMD_Levels_Cache::Instance()->setVilCache(pins, tmpValue);
    }

    csc::SignalID sigId = UTL_DMDGetSignalID(pins, hwType);
    CSCInstrumentType *instrument = (CSCInstrumentType *)instrPtr;
    if ( value.GetDataConfig() == SV_SCALAR_S) {
        instrument->setVIL(sigId, DPIN96_VRANGE_8V, (double)value.GetScalarValue());
        return;
    }
    UTL_DMDSites sites(instrument);
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        instrument->setVIL(sigId, DPIN96_VRANGE_8V, (double)value[site]);
    }   
}

void
DMD_Param_mcl_exec::dmd_dig_vih(void *instrPtr, const utl_IPinML &pins, const FloatM &value, int modifier, int hwType)
{
    if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
        const FloatM1D tmpValue(pins.GetNumPins(), value);
        DMD_Levels_Cache::Instance()->setVihCache(pins, tmpValue);
    }

    csc::SignalID sigId = UTL_DMDGetSignalID(pins, hwType);
    CSCInstrumentType *instrument = (CSCInstrumentType *)instrPtr;
    if ( value.GetDataConfig() == SV_SCALAR_S) {
        instrument->setVIH(sigId, DPIN96_VRANGE_8V, (double)value.GetScalarValue());
        return;
    }
    UTL_DMDSites sites(instrument);
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        instrument->setVIH(sigId, DPIN96_VRANGE_8V, (double)value[site]);
    } 
}

void
DMD_Param_mcl_exec::dmd_dig_vol(void *instrPtr, const utl_IPinML &pins, const FloatM &value, int modifier,
int hwType)
{
    csc::SignalID sigId = UTL_DMDGetSignalID(pins, hwType);
    CSCInstrumentType *instrument = (CSCInstrumentType *)instrPtr;
    if ( value.GetDataConfig() == SV_SCALAR_S) {
        instrument->setVOL(sigId, DPIN96_VRANGE_8V, (double)value.GetScalarValue());
        return;
    }
    UTL_DMDSites sites(instrument);
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        instrument->setVOL(sigId, DPIN96_VRANGE_8V, (double)value[site]);
    }
}

void
DMD_Param_mcl_exec::dmd_dig_voh(void *instrPtr, const utl_IPinML &pins, const FloatM &value, int modifier,
int hwType)
{
    csc::SignalID sigId = UTL_DMDGetSignalID(pins, hwType);
    CSCInstrumentType *instrument = (CSCInstrumentType *)instrPtr;
    if ( value.GetDataConfig() == SV_SCALAR_S) {
        instrument->setVOH(sigId, DPIN96_VRANGE_8V, (double)value.GetScalarValue());
        return;
    }
    UTL_DMDSites sites(instrument);
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        instrument->setVOH(sigId, DPIN96_VRANGE_8V, (double)value[site]);
    }
}

void
DMD_Param_mcl_exec::dmd_dig_vref(void *instrPtr, const utl_IPinML &pins, const FloatM &value, int modifier, int hwType)
{
    csc::SignalID sigId = UTL_DMDGetSignalID(pins, hwType);
    CSCInstrumentType *instrument = (CSCInstrumentType *)instrPtr;
    if ( value.GetDataConfig() == SV_SCALAR_S) {
        instrument->setVIHH(sigId, DPIN96_VRANGE_8V,
(double)value.GetScalarValue());
        return;
    }
    UTL_DMDSites sites(instrument);
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        instrument->setVIHH(sigId, DPIN96_VRANGE_8V, (double)value[site]);
    }
}

void
DMD_Param_mcl_exec::dmd_dig_clampHi(void *instrPtr, const utl_IPinML &pins, const FloatM &value, int modifier, int hwType)
{
}

void
DMD_Param_mcl_exec::dmd_dig_clampLo(void *instrPtr, const utl_IPinML &pins, const FloatM &value, int modifier, int hwType)
{
}

void
DMD_Param_mcl_exec::dmd_dig_iol(void *instrument, const utl_IPinML &pins, const FloatM &value, int modifier,
int hwType)
{
}

void
DMD_Param_mcl_exec::dmd_dig_ioh(void *instrument, const utl_IPinML &pins, const FloatM &value, int modifier,
int hwType)
{
}

static void UTL_DPIN96_ERROR_REPORT(const utl_IPinML &pins, double min, double max, double val, int modifier, int tgIdx, int hwType, bool isPeriod) {
  StringS info("");
  int activeDigitalId = UTLTestProgSupport::GetActiveDigitalID();
  DMD_WFCompiler *dpin96Wfc = DMD_WFCManager::Instance()-> getWFCompiler(activeDigitalId);
  if (dpin96Wfc != NULL) {
    if (isPeriod) {
      dpin96Wfc->GetPeriodInfo(modifier, info);
    }
    else { // edge
      dpin96Wfc->GetTimingInfo(pins, modifier, tgIdx, info);
    }
  }
  const PinML &pinsML = UTL_GetPinMLFromPgid(pins.GetPgid());
  std::ostringstream errStr;
  errStr << "Timing value of " << std::scientific << val << " programmed in PatternSequence " << info;
  errStr << " exceeds DMD hardware limit." << std::endl;
  errStr << "Valid programmable range is from " << min;
  errStr << " to " << max << " in seconds." << std::endl;
  UTLBaseWrapper::DisplayError(hwType, UTLBaseWrapper::Critical, errStr.str().c_str(), pinsML);
}

static void DMD_CheckAndReportTimingValue(CSCInstrumentType *instrPtr, const utl_IPinML &pins, double val, int modifier, int tgIdx, int hwType, bool isPeriod) {
  if (isPeriod) { // period value
    double periodLsb(DMD_TG_TIM_LSB / 256); // default
    instrPtr->getActivePeriodExpLSB(periodLsb);    
    if ((val < (DMD_TG_MIN_EXP_PER_IVAL * periodLsb)) || (val > (DMD_TG_MAX_EXP_PER_IVAL * periodLsb))) {
      UTL_DPIN96_ERROR_REPORT(pins, (DMD_TG_MIN_EXP_PER_IVAL * periodLsb), (DMD_TG_MAX_EXP_PER_IVAL * periodLsb), val, modifier, tgIdx, hwType, isPeriod);
    } // invalid
  }
  else { // edge value
    double timingLsb(DMD_TG_TIM_LSB); // default
    instrPtr->getActiveTimingPeriodLSB(timingLsb);
    if ((val < (DMD_TG_MIN_TIM_IVAL * timingLsb)) || (val > (DMD_TG_MAX_TIM_IVAL * timingLsb))) {
      UTL_DPIN96_ERROR_REPORT(pins, (DMD_TG_MIN_TIM_IVAL * timingLsb), (DMD_TG_MAX_TIM_IVAL * timingLsb), val, modifier, tgIdx, hwType, isPeriod);
    } // invalid
  }
}

void
DMD_Param_mcl_exec::dmd_dig_marker_tg1(void *instrument, const utl_IPinML &pins, const FloatM &value, int modifier, int hwType)
{
  try {
    // write to hw
    const UTLMarkerFixedSet &ms = DMD_WFCMarkerManager::Instance()->GetMarkers(modifier);
    int num_ms(0);
    int *list = ms.GetList(num_ms);
    if (list == NULL) {
      return; // nothing to do
    }
    csc::SignalID sigId = UTL_DMDGetSignalID(pins, hwType);
    CSCInstrumentType *instrPtr = (CSCInstrumentType *) instrument;
    if (value.GetDataConfig() == SV_SCALAR_S) {
      DMD_CheckAndReportTimingValue(instrPtr, pins, value.GetScalarValue(), modifier, OMNI_TG1, hwType, false);
      for (int msIdx = 0; msIdx < num_ms; ++msIdx) {
	// modidier = location, edge = 0, 
	instrPtr->setTiming(sigId, list[msIdx], OMNI_TG1, DMD_TG_PICOSECOND(value.GetScalarValue()));
	if (getDebugOptions() & DMD_DPIN96_DEBUG) {
	  std::cout << "Writing TG1 on pin(s) " << pins.GetPgid() << " location = " << list[msIdx] << " value = " << value.GetScalarValue() << std::endl;
	}
      }
      return;
    }
    UTL_DMDSites sites(instrPtr);
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      DMD_CheckAndReportTimingValue(instrPtr, pins, value[site], modifier, OMNI_TG1, hwType, false);
      for (int msIdx = 0; msIdx < num_ms; ++msIdx) {
	instrPtr->setTiming(sigId, list[msIdx], OMNI_TG1, DMD_TG_PICOSECOND(value[site]));
	if (getDebugOptions() & DMD_DPIN96_DEBUG) {
	  std::cout << "Writing TG1 on pin(s) " << pins.GetPgid() << " location = " << list[msIdx] << " value[ " << site << "] = " << value[site] << std::endl;
	}
      }
    }
  }
  // catches & propagates
  UTL_DMD_HANDLE_EXCEPTIONS(hwType, UTL_VOID);
}

void
DMD_Param_mcl_exec::dmd_dig_marker_tg2(void *instrument, const utl_IPinML &pins, const FloatM &value, int modifier, int hwType)
{
  try {
    // write to hw
    const UTLMarkerFixedSet &ms = DMD_WFCMarkerManager::Instance()->GetMarkers(modifier);
    int num_ms(0);
    int *list = ms.GetList(num_ms);
    if (list == NULL) {
      return; // nothing to do
    }
    csc::SignalID sigId = UTL_DMDGetSignalID(pins, hwType);
    CSCInstrumentType *instrPtr = (CSCInstrumentType *) instrument;
    if (value.GetDataConfig() == SV_SCALAR_S) {
      DMD_CheckAndReportTimingValue(instrPtr, pins, value.GetScalarValue(), modifier, OMNI_TG2, hwType, false);
      for (int msIdx = 0; msIdx < num_ms; ++msIdx) {
	// modidier = location, edge = 1, 
	instrPtr->setTiming(sigId, list[msIdx], OMNI_TG2, DMD_TG_PICOSECOND(value.GetScalarValue()));
	if (getDebugOptions() & DMD_DPIN96_DEBUG) {
	  std::cout << "Writing TG2 on pin(s) " << pins.GetPgid() << " location = " << list[msIdx] << " value = " << value.GetScalarValue() << std::endl;
	}
      }
      return;
    }
    UTL_DMDSites sites(instrPtr);
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      DMD_CheckAndReportTimingValue(instrPtr, pins, value[site], modifier, OMNI_TG2, hwType, false);
      for (int msIdx = 0; msIdx < num_ms; ++msIdx) {
	instrPtr->setTiming(sigId, list[msIdx], OMNI_TG2, DMD_TG_PICOSECOND(value[site]));
	if (getDebugOptions() & DMD_DPIN96_DEBUG) {
	  std::cout << "Writing TG2 on pin(s) " << pins.GetPgid() << " location = " << list[msIdx] << " value[ " << site << "] = " << value[site] << std::endl;
	}
      }
    }
  }
  // catches & propagates
  UTL_DMD_HANDLE_EXCEPTIONS(hwType, UTL_VOID);
}

void
DMD_Param_mcl_exec::dmd_dig_marker_tg3(void *instrument, const utl_IPinML &pins, const FloatM &value, int modifier, int hwType)
{
  try {
    // write to hw
    const UTLMarkerFixedSet &ms = DMD_WFCMarkerManager::Instance()->GetMarkers(modifier);
    int num_ms(0);
    int *list = ms.GetList(num_ms);
    if (list == NULL) {
      return; // nothing to do
    }
    csc::SignalID sigId = UTL_DMDGetSignalID(pins, hwType);
    CSCInstrumentType *instrPtr = (CSCInstrumentType *) instrument;
    if (value.GetDataConfig() == SV_SCALAR_S) {
      DMD_CheckAndReportTimingValue(instrPtr, pins, value.GetScalarValue(), modifier, OMNI_TG3, hwType, false);
      for (int msIdx = 0; msIdx < num_ms; ++msIdx) {
	// modidier = location, edge = 2, 
	instrPtr->setTiming(sigId, list[msIdx], OMNI_TG3, DMD_TG_PICOSECOND(value.GetScalarValue()));
	if (getDebugOptions() & DMD_DPIN96_DEBUG) {
	  std::cout << "Writing TG3 on pin(s) " << pins.GetPgid() << " location = " << list[msIdx] << " value = " << value.GetScalarValue() << std::endl;
	}
      }
      return;
    }
    UTL_DMDSites sites(instrPtr);
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      DMD_CheckAndReportTimingValue(instrPtr, pins, value[site], modifier, OMNI_TG3, hwType, false);
      for (int msIdx = 0; msIdx < num_ms; ++msIdx) {
	instrPtr->setTiming(sigId, list[msIdx], OMNI_TG3, DMD_TG_PICOSECOND(value[site]));
	if (getDebugOptions() & DMD_DPIN96_DEBUG) {
	  std::cout << "Writing TG3 on pin(s) " << pins.GetPgid() << " location = " << list[msIdx] << " value[ " << site << "] = " << value[site] << std::endl;
	}
      }
    }
  }
  // catches & propagates
  UTL_DMD_HANDLE_EXCEPTIONS(hwType, UTL_VOID);
}

void
DMD_Param_mcl_exec::dmd_dig_marker_tg4(void *instrument, const utl_IPinML &pins, const FloatM &value, int modifier, int hwType)
{
  try {
    // write to hw
    const UTLMarkerFixedSet &ms = DMD_WFCMarkerManager::Instance()->GetMarkers(modifier);
    int num_ms(0);
    int *list = ms.GetList(num_ms);
    if (list == NULL) {
      return; // nothing to do
    }
    csc::SignalID sigId = UTL_DMDGetSignalID(pins, hwType);
    CSCInstrumentType *instrPtr = (CSCInstrumentType *) instrument;
    if (value.GetDataConfig() == SV_SCALAR_S) {
      DMD_CheckAndReportTimingValue(instrPtr, pins, value.GetScalarValue(), modifier, OMNI_TG4, hwType, false);
      for (int msIdx = 0; msIdx < num_ms; ++msIdx) {
	// modidier = location, edge = 3, 
	instrPtr->setTiming(sigId, list[msIdx], OMNI_TG4, DMD_TG_PICOSECOND(value.GetScalarValue()));
	if (getDebugOptions() & DMD_DPIN96_DEBUG) {
	  std::cout << "Writing TG4 on pin(s) " << pins.GetPgid() << " location = " << list[msIdx] << " value = " << value.GetScalarValue() << std::endl;
	}
      }
      return;
    }
    UTL_DMDSites sites(instrPtr);
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      DMD_CheckAndReportTimingValue(instrPtr, pins, value[site], modifier, OMNI_TG4, hwType, false);
      for (int msIdx = 0; msIdx < num_ms; ++msIdx) {
	instrPtr->setTiming(sigId, list[msIdx], OMNI_TG4, DMD_TG_PICOSECOND(value[site]));
	if (getDebugOptions() & DMD_DPIN96_DEBUG) {
	  std::cout << "Writing TG4 on pin(s) " << pins.GetPgid() << " location = " << list[msIdx] << " value[ " << site << "] = " << value[site] << std::endl;
	}
      }
    }
  }
  // catches & propagates
  UTL_DMD_HANDLE_EXCEPTIONS(hwType, UTL_VOID);
}

void
DMD_Param_mcl_exec::dmd_dig_marker_per(void *instrument, const utl_IPinML &pins, const FloatM &value, int modifier, int hwType)
{
  try {
    // write to hw
    CSCInstrumentType *instrPtr = (CSCInstrumentType *) instrument;
    const UTLMarkerFixedSet &ms = DMD_WFCMarkerManager::Instance()->GetMarkers(modifier);
    int num_ms(0);
    int *list = ms.GetList(num_ms);
    if ( value.GetDataConfig() == SV_SCALAR_S) {
      DMD_CheckAndReportTimingValue(instrPtr, pins, value.GetScalarValue(), modifier, 0, hwType, true);
      for (int msIdx = 0; msIdx < num_ms; ++msIdx) {
	    // modidier = location, edge = 0,
        if (getDebugOptions() & DMD_DISABLE_EXP_PERIOD)
          instrPtr->setPeriod(list[msIdx], DMD_TG_PICOSECOND(value.GetScalarValue()));
        else
          instrPtr->setPeriod(list[msIdx], value.GetScalarValue());
	    if (getDebugOptions() & DMD_DPIN96_DEBUG) {
          std::cout << "Writing period on pin(s) " << pins.GetPgid() << " location = " << list[msIdx] << " value = " << value.GetScalarValue() << std::endl;
        }
      }
      return;
    }
    UTL_DMDSites sites(instrPtr);
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      DMD_CheckAndReportTimingValue(instrPtr, pins, value[site], modifier, 0, hwType, true);
      for (int msIdx = 0; msIdx < num_ms; ++msIdx) {
        if (getDebugOptions() & DMD_DISABLE_EXP_PERIOD)
          instrPtr->setPeriod(list[msIdx], DMD_TG_PICOSECOND(value[site]));
        else
          instrPtr->setPeriod(list[msIdx], value[site]);
        if (getDebugOptions() & DMD_DPIN96_DEBUG) {
          std::cout << "Writing period on pin(s) " << pins.GetPgid() << " location = " << list[msIdx] << " value[ " << site << "] = " << value[site] << std::endl;
        }
      }
    }
  }
  // catches & propagates
  UTL_DMD_HANDLE_EXCEPTIONS(hwType, value);
}

//>>DMD_Simulator methods
//>>static memebers' initializations
std::vector<DMD_Simulator::BoardInfo> DMD_Simulator::m_boardInfos;
//<<

void DMD_Simulator::addBoardInfo( 
	const BoardInfo& boardInfo	
)
{
	if( UTL_DMD_SIM_NONE == boardInfo.m_simType 
		|| UTL_DMD_SIM_NONE == boardInfo.m_simSubType
	)
	{
		throw "DMD_Simulator::addBoardInfo() Design issue; the boardInfo is not properly initialized";
	}

	//>>check whether another simulated instance is inited with the same Module and Slot values
	std::vector<DMD_Simulator::BoardInfo>::const_iterator iter;
	for(	iter = m_boardInfos.begin();
			iter != m_boardInfos.end();
			++iter 
	)
	{
		if( iter->m_crate == boardInfo.m_crate && iter->m_slot == boardInfo.m_slot )
		{
			return;
		}
	}
	//<<

	//>>add to list
	m_boardInfos.push_back( boardInfo );
	//<<
}

#include <iostream>
void DMD_Simulator::initAll()
{
    /*
    Because the dmd-device layer in simulator mode still initialized from offline_cfg.txt file
    the registers' attributs setup and memory allocations are also moved to dmd-device layer.
    Any register-read write
    */
    return;      

#if 0    
	//>>do nothing, if non-simulaiton mode
	if( false == UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator() )
	{
		return;
	}
	//<<

	//>>Set the simulation flag in DMD-device layer
	CSCCDeviceDriver::setSimulationMode();
	//<<

	//>>iterate on board-list, and init each board
	std::vector<DMD_Simulator::BoardInfo>::const_iterator iter;
	for(	iter = m_boardInfos.begin();
			iter != m_boardInfos.end();
			++iter 
	)
	{
		//>>convert Unison crate, slot values to Diamond module, slot
		unsigned short dmdModule;
		unsigned short dmdSlot;
	
		UTL_DMDHelpers::ConvertCrateSlotToDMDModuleSlot(
			iter->m_crate,
			iter->m_slot,
			dmdModule,
			dmdSlot
		);
		//<<
	
		RegSimManager& dmdRegSim = RegSimManager::getInstance();
		dmdRegSim.RegisterBoard( 
			(DMD_SIMULATOR_TYPES)iter->m_simType,
			(DMD_SIMULATOR_TYPES)iter->m_simSubType,
			dmdModule, 
			dmdSlot 
		);
	}
	//<<iterate on board-list, and init each board
#endif    
}
//<<DMD_Simulator methods

DMD_Levels_Cache::DMD_Levels_Cache():vilCacheMem(), vihCacheMem(), VihVilSepValidatedRsrcs()
{
}

DMD_Levels_Cache::~DMD_Levels_Cache()
{
    vilCacheMem.clear();
    vihCacheMem.clear();
    VihVilSepValidatedRsrcs.clear();
}

DMD_Levels_Cache *
DMD_Levels_Cache::Instance()
{
    static DMD_Levels_Cache m_instance;
    return &(m_instance);
}

void 
DMD_Levels_Cache::setVilCache(const utl_IPinML &pins, const FloatM1D &value)
{
    utl_IPinMLIter iPinItr;
    utl_IRFloatM1DIter ivalue(value, iPinItr);
    for (iPinItr = pins.Begin() ; !iPinItr.End() ; iPinItr++)
    {
        vilCacheMem.assign(iPinItr->GetTesterBusResourceItem(), *ivalue);
        VihVilSepValidatedRsrcs -= iPinItr->GetTesterBusResourceItem().getRsrcNum();
    }
}

void 
DMD_Levels_Cache::setVihCache(const utl_IPinML &pins, const FloatM1D &value)
{
    utl_IPinMLIter iPinItr;
    utl_IRFloatM1DIter ivalue(value, iPinItr);
    for (iPinItr = pins.Begin() ; !iPinItr.End() ; iPinItr++)
    {
        vihCacheMem.assign(iPinItr->GetTesterBusResourceItem(), *ivalue);
        VihVilSepValidatedRsrcs -= iPinItr->GetTesterBusResourceItem().getRsrcNum();
    }
}

bool 
DMD_Levels_Cache::checkVihVilSeparation(const utl_IPinML &pins)
{
    utl_IPinML tmpPins(pins);
    tmpPins.SetFilter(GetD96DigitalFilter());
    int numRsrcError = 0;
    int maxRsrcError = 5;
    std::ostringstream pinError;
    for (utl_IPinMLIter iPinItr = tmpPins.Begin(); !iPinItr.End(); ++iPinItr)
    {
        int rsrc = iPinItr->GetTesterBusResourceItem().getRsrcNum();
        // validated does not necessarily mean values comply with separation constraint; just restricts the error message to be printed once
        if (!VihVilSepValidatedRsrcs[rsrc]) {
            DoubleRsrcMem::iterator vilItr(vilCacheMem.find(iPinItr->GetTesterBusResourceItem()));
            DoubleRsrcMem::iterator vihItr(vihCacheMem.find(iPinItr->GetTesterBusResourceItem()));
            if ( !vilItr.atEnd() && !vihItr.atEnd()) {
                VihVilSepValidatedRsrcs += rsrc;
                if ( (vihItr.data() - vilItr.data()) < MIN_VOLTAGE_SWING && (numRsrcError < maxRsrcError)) {
                    const utl_PinSRec& pRec = (*iPinItr);
                    pinError << "Pin \'" << pRec.GetPinName() << "\'"
                             << ", Site_" << pRec.GetSite()
                             << ", Resource \'" << pRec.GetResourceName() << "\' has VIH = "
                             << vihItr.data() << "V, and VIL = " 
                             << vilItr.data() << "V." << std::endl;
                    if (++numRsrcError >= maxRsrcError) {
                        pinError << "..." << std::endl << std::endl;
                    }
                }
            }
        }
    }
    if (numRsrcError) 
    {
        std::ostringstream msg;
        msg << "DPIN96::Warning: Voltage Swing (VIH-VIL) violates minimum separation constraint value of \'" << LTXC::Cosmos::VoltageValue(MIN_VOLTAGE_SWING) 
            << "\' for Pins:\n" << pinError.str().c_str();
        UTL_ReportExtValidationWarning(msg.str().c_str());
    }
    return true;
}

