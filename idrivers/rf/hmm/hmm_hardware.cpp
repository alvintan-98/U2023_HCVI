/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "hmm_hardware.h" // first include to assure can compile standalone.
#include "hmm_constants.h"
#include "hmm_module.h"
#include "config/xseries_hmm/HMM_Globals.h"
#include "fftw/arrayManipulation.h" // for ArrayShift
#include "instrument_generic/generic/Instrument.h"
#include "support_lib/rf_core/hwarea_brick/RSGenerator.h"
#include "support_lib/rf/rf_generator.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "hmm_driver.h"
#include <unordered_map>
#include <cmath>

using namespace LTXC;
using namespace mmWave_HMM;

extern int ev_i_am_utlrt;
//-----------------------------------------------------------------------------------------------
namespace {
  typedef std::unordered_map<int, int> DigSlots;
  class DigSlotHelper {
    DigSlotHelper();
    ~DigSlotHelper() {};
    DigSlots _slots;
  public:
    static DigSlotHelper& get();
    const DigSlots &getDigSlots() { return _slots; }
    DigSlotHelper(const DigSlotHelper&) = delete;
    DigSlotHelper &operator=(const DigSlotHelper&) = delete;
  };

  DigSlotHelper &DigSlotHelper::get()
  {
    static DigSlotHelper *self(new DigSlotHelper());
    return *self;
  }

  DigSlotHelper::DigSlotHelper() : _slots{}
  {
    Core::Resource hmmRsrcs(UTL_HWTYPE_HMM);
    Core::SlotRsrcIter slotItr(hmmRsrcs);
    const Core::ResourceItem &slotRItem(slotItr.getFirstResourceItem());
    RFSystem::HwConfigTable &rfConfig(RFSystem::HwConfigTable::get());
    const RFSystem::RfConnectionList &digList(rfConfig.getBrickDigList(slotRItem));

    const RFSystem::RfConnectionList::const_iterator eitr(digList.cend());
    int ndx(-1);
    for (RFSystem::RfConnectionList::const_iterator itr(digList.cbegin()); itr != eitr; ++itr)
    {
        const int slot((*itr)->getDest().getSlotId());
        if (_slots.count(slot) == 0)
        {
            _slots[slot] = ++ndx;
        }
    }
  }

  const std::string _getCalName()
  {
    std::string name("HMM_");
    std::string serial("00000000");
    Core::Resource hmmRsrc("HMM");
    if (hmmRsrc.any()) {
        const Core::InstrumentId &instrId(hmmRsrc.getFirstResourceItem().getInstrInfo().getId());
        serial = instrId.serialNum();
    }
    return name + serial;
  }

  class CalObjectHelper
  {

    void registerCalObject();
    CalObjectHelper();
    UTL_HMM_CAL_OBJECT *calObject;
  public:
    static std::string getName();
    static CalObjectHelper &get();
    UTL_HMM_CAL_OBJECT *getCalObject();
    // Disallow copies of any kind.
    CalObjectHelper(const CalObjectHelper&) = delete;
    CalObjectHelper &operator=(const CalObjectHelper&) = delete;
  };
  
  std::string CalObjectHelper::getName()
  {
    static std::string name(_getCalName());
    return name;
  }
  
  void CalObjectHelper::registerCalObject()
  {
    const std::string name(getName());
    UTL_HMM_CAL_OBJECT *existingCalObject(0);
    
    existingCalObject = (UTL_HMM_CAL_OBJECT *)UTL_CAL_OBJECTS_LIST::GetCalObject(name);
    if (NULL == existingCalObject)
    {
        calObject = new UTL_HMM_CAL_OBJECT(8, name);
        UTL_CAL_OBJECTS_LIST::RegisterCalObject(name, calObject);
    } else
        calObject = existingCalObject;
    
  }
  
  CalObjectHelper::CalObjectHelper() : calObject(0)
  {
    registerCalObject();
  }
  
  CalObjectHelper &CalObjectHelper::get()
  {
    static CalObjectHelper &self(*new CalObjectHelper());
    return self;
  }
  
  UTL_HMM_CAL_OBJECT *CalObjectHelper::getCalObject()
  {
    return calObject;
  }
}

const RFS::COMMAND mmWave_HMM::commandConverter(const UTL::RF_GENERATOR_COMMAND command)
{
  switch (command) {
  case RF_GENERATOR_EVENT_COUNTER: return RFS::EVENT_COUNTER;
  case RF_GENERATOR_EXTERNAL_REFERENCE: return RFS:: EXTERNAL_REFERENCE;
  case RF_GENERATOR_EXTERNAL_REFERENCE_FREQUENCY: return RFS::EXTERNAL_REFERENCE_FREQUENCY;
  case RF_GENERATOR_EXTERNAL_REF_OUTPUT_FREQUENCY: return RFS::EXTERNAL_REF_OUTPUT_FREQUENCY;
  case RF_GENERATOR_FAST_SETTINGS: return RFS::FAST_SETTINGS;
  case RF_GENERATOR_FAST_SYNC: return RFS::FAST_SYNC;
  case RF_GENERATOR_FREQUENCY: return RFS::FREQUENCY;
  case RF_GENERATOR_FREQUENCY_AND_LEVEL: return RFS::FREQUENCY_AND_LEVEL;
  case RF_GENERATOR_ID: return RFS::IDS;
  case RF_GENERATOR_INTERNAL_REFERENCE: return RFS::INTERNAL_REFERENCE;
  case RF_GENERATOR_LEVEL: return RFS::LEVEL;
  case RF_GENERATOR_MODULATION_OFF: return RFS::MODULATION_OFF;
  case RF_GENERATOR_MODULATION_ON: return RFS::MODULATION_ON;
  case RF_GENERATOR_OPERATION_COMPLETE: return RFS::OPERATION_COMPLETE;
  case RF_GENERATOR_OPTIONS_ID: return RFS::OPTIONS_ID;
  case RF_GENERATOR_OUTPUT_OFF: return RFS::OUTPUT_OFF;
  case RF_GENERATOR_OUTPUT_ON: return RFS::OUTPUT_ON;
  case RF_GENERATOR_REFERENCE: return RFS::REFERENCE;
  case RF_GENERATOR_RESET: return RFS::RESET;
  case RF_GENERATOR_SELF_TEST: return RFS::SELF_TEST;
  case RF_GENERATOR_SELF_TEST_RESULT: return RFS::SELF_TEST_RESULT;
  case RF_GENERATOR_SELF_TEST_START: return RFS::SELF_TEST_START;
  case RF_GENERATOR_SYSTEM_ERROR_ALL: return RFS::SYSTEM_ERROR_ALL;
  case RF_GENERATOR_SYSTEM_ERROR_STATIC: return RFS::SYSTEM_ERROR_STATIC;
  case RF_GENERATOR_TRIGGER_MODE: return RFS::TRIGGER_MODE;
  case RF_GENERATOR_COMMAND_NUM: return RFS::COMMAND_NUM;
  default: return RFS::COMMAND_NUM;
  }
}


//-----------------------------------------------------------------------------------------------
HMM_HARDWARE::HMM_HARDWARE()
    : RFSystem::AreaHardware("HMMv1")
    , KeepEnabled(false)
    , SBCClockEnabled(false)
    , BricksExist(false)
    , _loGen(0)
    , _hmmBrick(0)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	RFSystem::HwConfigTable &rfConfig(RFSystem::HwConfigTable::get());
	if (!rfConfig.isConfigValid())
    return;  // No config info.
	
	Cosmos::BitMask detectedSlots;
	Core::Resource hmmRsrcs(UTL_HWTYPE_HMM); 
	std::cout<<" HmmHardware::HmmRsrcs="<<hmmRsrcs<<std::endl;
  const Core::InstrumentInfo *loInfo(0);
	for(Core::SlotRsrcIter slotItr(hmmRsrcs); !slotItr.atEnd(); ++slotItr) {
		const Core::ResourceItem &slotRItem(slotItr.getFirstResourceItem()); 
		const RFSystem::HwConfigTable::InstrHelper *bHelper(rfConfig.getHelper(slotRItem));
		if (!bHelper) {
			std::cout<<" Invalid HMM config. HMM detected but not part of RF Config: "<<*slotItr<<std::endl;
			continue;
		}
		int brickId(bHelper->getConfigTypeId());
		detectedSlots += slotItr.getSlotId();
		const Core::Instrument::InstrModList &modList(bHelper->getInstrInfo().getInstr().getModules());
		LTXC::Xseries::RF_ModuleSupportBoard *msb(0);		
		for(unsigned int i(0); (!msb && i < modList.size()); ++i)
			msb = dynamic_cast<LTXC::Xseries::RF_ModuleSupportBoard*>(modList[i]);

		if (!msb) {
			std::cout<<" *** HMMHW: Brick"<<brickId<<" Not configured: "<<bHelper->getInstrInfo()<<std::endl;
			continue; // Nothing to add if brick is not valid.
		}

		_hmmBrick = new HMM_BRICK(*msb, brickId);
		_hmmBrick->finalizeConfig();
		setBrick(_hmmBrick);

    const RFSystem::RfConnectionList &loGens(rfConfig.getBrickLoList(slotRItem));
    if ((0 == loInfo) && !loGens.empty())
    {
        loInfo = &loGens[0]->getSrc().getInstrInfo();
    }
    
	}

  if (0 != loInfo)
  {
    int serialNum(atoi(loInfo->getId().serialNum().c_str()));
    RFS::SGS *lo(RFS::LO_GEN_SINGLETON::getLOInstance(serialNum));
    _loGen = new HMM_LO_GEN(lo);
    if (HMM_DRIVER::IsDebugActive())
        HMM_DRIVER::GetDebugLog()<<"LO Gen: "<<loInfo->getId().partName().c_str()<<" :: handle:"<<lo->Address()<<std::endl;
  }

  // create blackman window arrays
  for (short complex_factor = 1 ; complex_factor <= 2 ; complex_factor++) {
    unsigned int length = HMM_FILTER_SAMPLES / complex_factor;
    const double sqrt_complex_factor = sqrt(complex_factor);
    const double two_pi = 2.0 * M_PI;
    const double four_pi = 2.0 * two_pi;
    for (unsigned int i = 0; i < (length / 2) ; i++) {
      double j_length = (double)i / (double)length;
      HMMBlackmanWindow[complex_factor-1][i] = HMMBlackmanWindow[complex_factor-1][length-i-1] = (double)(0.42 + 0.5 * cos(two_pi * j_length) + 0.08 * cos(four_pi * j_length)) / sqrt_complex_factor;
    }

    // center the window function in the array
    ArrayShift (length, length / 2, HMMBlackmanWindow[complex_factor-1], HMMBlackmanWindow[complex_factor-1]);
  }
  
	dump(hwc, std::cout);
}

HMM_HARDWARE::~HMM_HARDWARE()
{
    UTL_CAL_OBJECTS_LIST::DeRegisterCalObject(CalObjectHelper::getName());
}
		
HMM_HARDWARE &HMM_HARDWARE::get()
{
	static HMM_HARDWARE *self(new HMM_HARDWARE); // Compiler assures one time thread safe instantiation.
	return *self;
}

HMM_LO_GEN *HMM_HARDWARE::getLoGenerator() const
{
  return _loGen;
}

mmWave_HMM::HMM_BRICK* HMM_HARDWARE::getHmm() const
{
	return _hmmBrick;
}

void HMM_HARDWARE::initialize(Core::HWContext &hwc)
{
	HMM_DRIVER &hmm(HMM_DRIVER::get());
	if (hmm.IsDebugActive(RF_DEBUG_HARDWARE))
		hmm.GetDebugLog()<<"HMM_HARDWARE::Initialize()"<<std::endl;

	// only at power up
	if (ev_i_am_utlrt || LtxSoftwareUnitTest) {

	    // get cal object pointer (or create new one)
	    getCalObject();
	}
	if (hmm.IsDebugActive(RF_DEBUG_HARDWARE))
		hmm.GetDebugLog()<<"  BRICKS="<<getNumBricks()
						 <<" GENS="<<getNumGenerators()
						 <<std::endl;

	setSbcClock(hwc, 1);
	for(RFSystem::BrickMap::const_iterator itr(getBrickMap().begin()), etr(getBrickMap().end()); itr != etr; ++itr)
		itr->second->initialize(hwc);

	for(RFSystem::GenMap::const_iterator itr(getGenMap().begin()), etr(getGenMap().end()); itr != etr; ++itr)
		itr->second->initialize(hwc);

	setSbcClock(hwc, 0);

	if (hmm.IsDebugActive(RF_DEBUG_HARDWARE))
		hmm.GetDebugLog()<<"  HARDWARE INITIALIZED"<<std::endl;
}

void HMM_HARDWARE::shutdown(Core::HWContext &hwc)
{
	HMM_DRIVER &hmm(HMM_DRIVER::get());
	if (hmm.IsDebugActive(RF_DEBUG_HARDWARE))
		hmm.GetDebugLog()<<"HMM_HARDWARE::shutdown()"<<std::endl;

	setSbcClock(hwc, 1);
	for(RFSystem::BrickMap::const_iterator itr(getBrickMap().begin()), etr(getBrickMap().end()); itr != etr; ++itr)
		itr->second->shutdown(hwc);

	for(RFSystem::GenMap::const_iterator itr(getGenMap().begin()), etr(getGenMap().end()); itr != etr; ++itr)
		itr->second->shutdown(hwc);
}

const bool HMM_HARDWARE::isDigHsb() const
{
    Core::TesterBus::InstrumentTable &instTable(Core::TesterBus::InstrumentTable::getInstrumentTable());

    Cosmos::BitMask mask(instTable.getLabeledSlots("DIGHSB"));
    return mask.any();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMM_HARDWARE::EnableSBCClock()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// turns SBC clock on
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void HMM_HARDWARE::EnableSBCClock(const bool keep_enabled)
{
	// make it to keep enabled if requested
	if (!KeepEnabled && keep_enabled)
		KeepEnabled = true;

	// only if not enabled
	if (!SBCClockEnabled)
	{
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
		setSbcClock(hwc, 1);
    }

	// mark clock as enabled
	SBCClockEnabled = true;
	// real hardware
	BricksExist = true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMM_HARDWARE::DisableSBCClock()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// turns SBC clock on
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void HMM_HARDWARE::DisableSBCClock(const bool keep_enabled)
{
	// only if enabled and not to keep enabled
	if (SBCClockEnabled && !keep_enabled)
	{
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
		setSbcClock(hwc, 0);

        // mark clock as enabled
	    SBCClockEnabled = false;
    }

    // mark it to not keep enabled if requested
	if (KeepEnabled && !keep_enabled)
		KeepEnabled = false;
}

HMM_LO_GEN::HMM_LO_GEN(RFS::GENERATOR *gen) : _gen(gen) {};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HMM_LO_GEN::SetupLOGenerator()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setups the LO generator based on the RF frequency and the frequency offset
//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
const HMM_LO_DATA HMM_LO_GEN::SetupLOGenerator(const double offset, const double frequency, const bool fast_sync)
{
    // save LO IF frequency
    HMM_LO_DATA lo_data = {0, 0};
    lo_data.if_frequency = fabs(offset);

    // adjust frequency if applicable and calculate the actual LO frequency offset
    lo_data.offset = offset;

    double lo_freq = (frequency + offset)/2;

    if (lo_freq > _gen->GetMaxFrequency())
    {
        lo_freq = (frequency - offset)/2;
        lo_data.offset *= -1.0;
    }

    // save LO frequecy
    lo_data.frequency = frequency + lo_data.offset;

    // get the LO level based on the RF frequency
    lo_data.level = GetLOLevel(lo_freq);

    if (HMM_DRIVER::IsDebugActive()) HMM_DRIVER::GetDebugLog()<<"  SetupLOGenerator: LO Level: "<<lo_data.level<<std::endl;

    // set LO generator frequency and level
    _gen->SetFrequencyAndLevel(lo_freq, lo_data.level, fast_sync);

    // return LO data
    return lo_data;

}

const double HMM_LO_GEN::GetLOLevel(const double frequency) const
{
  // LO genarator levels in dB in steps of 100MHz for HMM measures. LO freq is doubled by HMM so these go from 4GHz to 9GHz
  constexpr double hmm_levels[HMM_LO_LEVELS+1] =
  {  
    15 ,14 ,13 ,12 ,10 ,6 , 5 , 5 , 5 , 5,    //8Ghz - 8.9Ghz
     5	, 5	, 6	, 7	, 8	, 9	, 8	, 7	, 6	, 5,    //9Ghz
     4	, 3	, 2	, 0	,-1	,-1	,-2	,-3	,-3	,-2,    //10GHZ
    -1	,-1	, 0	, 0	, 1	, 1	, 2	, 2	, 3	, 3,    //11Ghz
     3	, 3	, 4 , 3	, 4	, 4	, 4	, 6	, 6	, 6,   //12Ghz         
     7	, 7	, 7	, 7	, 8	, 8	, 8	, 8	, 8	, 7,   //13Ghz     
     7	, 7	, 8	, 8	, 8	, 9	,10	, 9	,10	,10,   //14Ghz    
    11	,11	,11	,11	,12	,12	,12	,12	,12	,12,   //15Ghz    
    12	,12	,13	,13	,13	,13 ,13	,13	,14	,14,   //16Ghz
    14	,15	,15	,15	,15	,15	,15	,15	,15	,15,   //17Ghz
    15 ,15
  };                                                    
  
  // define level index
  unsigned short index  = (unsigned short)((frequency-HMM_LO_FREQ_START) / HMM_LO_FREQUENCY_STEP);

  // get frequencies and levels based on indexes
  double frequency1 = (double)(index * HMM_LO_FREQUENCY_STEP) + HMM_LO_FREQ_START;
  double frequency2 = frequency1 + HMM_LO_FREQUENCY_STEP;
  double level1 = hmm_levels[index];
  double level2 = hmm_levels[index+1];
  double retVal = (level2 - level1) * (frequency - frequency1) / (frequency2 - frequency1) + level1;
  return (retVal);
}

RFS::GENERATOR *HMM_LO_GEN::getGen()
{
  return _gen;
}

const int HMM_HARDWARE::hmmPinToCalPort(const utl_PinSRec &srec)
{
  return srec.GetBoardChannel() + RF_PORT_8;
}

UTL_HMM_CAL_OBJECT *HMM_HARDWARE::getCalObject()
{
    return CalObjectHelper::get().getCalObject();
}

const RF_PORT_DIPLEXER HMM_HARDWARE::GetRcvDiplexer(const double diplexer_frequency)
{
    // select diplexer based on frequency
    constexpr double frequency[] = { 7e6, 50e6, 1e15};
    RF_PORT_DIPLEXER diplexer;
    for (diplexer = RF_PORT_DIPLEXER_7MHZ ; diplexer <= RF_PORT_DIPLEXER_200MHZ ; ++diplexer)
        if (diplexer_frequency <= frequency[diplexer-RF_PORT_DIPLEXER_7MHZ])
        break;
    
    // return diplexer enum value
    return diplexer;
}

const RF_PORT_FILTER HMM_HARDWARE::GetRcvFilter(const double filter_frequency)
{
    // select filter based on frequency
    RF_PORT_FILTER filter;
    if (filter_frequency <= 50e6)
        filter =  RF_HMM_FILTER_LP_50MHz;
    else if (filter_frequency <= 200e6)
        filter =  RF_HMM_FILTER_LP_200MHz;
    else
        filter =  RF_HMM_FILTER_BYPASS;
    // return filter enum value
    return filter;
}

double *HMM_HARDWARE::GetBlackmanWindow(int index)
{
    return HMMBlackmanWindow[index];
}

int HMM_HARDWARE::getNumDIGs() const
{
    return DigSlotHelper::get().getDigSlots().size();
}

int HMM_HARDWARE::getDIGSlot(const int ndx) const
{
    const DigSlots &slots(DigSlotHelper::get().getDigSlots());

    DigSlots::const_iterator eitr(slots.cend());
    for (DigSlots::const_iterator itr(slots.cbegin()); itr != eitr; ++itr)
        if (itr->second == ndx) return itr->first;

    return -1;
}
