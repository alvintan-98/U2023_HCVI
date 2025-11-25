//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_hardware.cpp
//-------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-10 jfulco
//-------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------------------------
#include "raven_hardware.h" // First include to assure can compile standalone
#include "raven.h"
#include "raven_debug.h"
#include "cosmlib/numeric/EngValue.h"
#include "include/dev/UTLRFConnectionMap.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace UTL;
using namespace LTXC;
using namespace RAVEN;

//-------------------------------------------------------------------------------------------------------------------------------------
UTL_CAL_OBJECT* RAVEN::RAVENCAL = NULL;

extern UTL_RF_CONNECTION_MAP* UTL::rfConnMap; // rf connection map to DIG/SWG

//-------------------------------------------------------------------------------------------------------------------------------------
namespace // File private info.
{
    bool _isDmdx(false);

    enum { MAX_SRC_GENERATORS = 4 };
    int _num_awgs(0);  // # of awgs
    int _awg_slot [MAX_SRC_GENERATORS]; // slots for awgs
    int _dig_resource  [RAVEN_DIG_CHANNELS]; // digitizer resource # per channel #
    bool _dig_coax     [RAVEN_DIG_CHANNELS]; // digitizer coax (user/sys) per channel index
			
    // awg resources:   Gen1/2 internal HSB,  Gen3/4 external KeySight
    int  awgResources[4][2] = { {-1,-1}, {-1,-1}, {-1,-1}, {-1,-1}}; 
    bool awgInstCoax[4][2] = { {false,false}, {false,false}, {false,false}, {false,false} };
    bool setAwgResources = true;

    // digitizer channel index per brick, port module and option    
    short DIGIndex[RAVEN_SYSTEM_BRICKS][RAVEN_PORT_MODULES][RAVEN_DIG_OPTIONS];  
    // # of options per port module
    unsigned short DIGOptions[RAVEN_PORT_MODULES];  
			
    // total # of digs available in the tester
    unsigned short NumDIGChannels = 16;            //needs to be modified

    std::vector<int> _digSlots;
    std::vector<int> _digHBSlots;

    // SBC clocks
    bool _keep_clock_enabled(false);
    bool _clock_enabled(false);

    void initAwgs() {
        if (setAwgResources && rfConnMap) {
            for (int idx = 0 ; idx < 4 ; idx++) { 
                RF_GENERATOR rfGen = (RF_GENERATOR)(RF_GENERATOR_1 + idx);
                awgResources[idx][0] = rfConnMap->GetAWGConnectionResource(rfGen, false, awgInstCoax[idx][0]);
                awgResources[idx][1] = rfConnMap->GetAWGConnectionResource(rfGen, true,  awgInstCoax[idx][1]);
				if ((idx >= 2) && (awgResources[idx][0] < 0)) {
					RF_GENERATOR rfGenM = (RF_GENERATOR)(RF_GENERATOR_1 + idx-2); // Update to KeySight in table3/4 position.
					awgResources[idx][0] = rfConnMap->GetAWGConnectionResource(rfGenM, false, awgInstCoax[idx][0], 2);
					awgResources[idx][1] = rfConnMap->GetAWGConnectionResource(rfGenM, true,  awgInstCoax[idx][1], 2);
				}
            }
            setAwgResources = false;
        }
    }

	class RFGenWrapper : public RFSystem::Generator {
		RFS::SGS *_rfsGen; // Use existing RFS gen until new mechanism is in place.
        BasicLimits _limits;
		virtual ~RFGenWrapper();
	public:
        RFGenWrapper(const LTXC::Core::InstrumentInfo &iInfo, int genId, RFS::SGS*);

		RFS::SGS             *rfsGen() const;
        const BasicLimits &getLimits() const { return _limits; }

		void sendCommand(LTXC::Core::HWContext&, int cmd, double d1=-1e-20, double d2=-1e-20);
		void sendCommand(LTXC::Core::HWContext&, const std::string&);
		std::string readResponse(LTXC::Core::HWContext&);
        bool readData(LTXC::Core::HWContext&, int, std::vector<double>&);

		void initialize(LTXC::Core::HWContext&);
		void shutdown(LTXC::Core::HWContext&);
		void reset(LTXC::Core::HWContext&, bool full);

		void dump(LTXC::Core::HWContext&, std::ostream&, const std::string &offs="");

		RFGenWrapper(const RFGenWrapper&) = delete; // No copies
		RFGenWrapper &operator=(const RFGenWrapper&) = delete; // No copies
	};
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_HARDWARE METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_HARDWARE::RAVEN_HARDWARE()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RAVEN_HARDWARE::RAVEN_HARDWARE():
    RFSystem::AreaHardware("RAVEN_HARDWARE")
{
    _isDmdx = LTXC::Core::TesterBusIf().getSystemConfiguratorName()=="PHX";

    // debug
    if (RAVENDebugActive)
        RAVEN_DEBUG(RF_DEBUG_HARDWARE, "RAVEN_HARDWARE::RAVEN_HARDWARE() isPhxTester=%c\n", _isDmdx ? 'T' : 'F');
    
    memset(_awg_slot,    -1, sizeof(_awg_slot));
    memset(_dig_resource, 0, sizeof(_dig_resource));
    memset(_dig_coax,     0, sizeof(_dig_coax));
    memset(DIGIndex,      0, sizeof(DIGIndex));
    memset(DIGOptions,    0, sizeof(DIGOptions));

    // clear board list: in idriver/include/dev/UTLRFCalObject.h 
    ClearInstalledBoardSlotMap();
}

RAVEN_HARDWARE::~RAVEN_HARDWARE()
{
}

RAVEN_HARDWARE *RAVEN_HARDWARE::get() 
{
    static RAVEN_HARDWARE *self(new RAVEN_HARDWARE); // Compiler assures threadsafe one-time instantiation
    return self;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_HARDWARE::AddHardware()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_HARDWARE::AddHardware(RFSystem::RfResourceType rsrcType, const Core::InstrumentInfo &iInfo, const RFSystem::RfConnection *rfCon)
{
    // debug
    if (RAVENDebugActive)
        RAVEN_DEBUG(RF_DEBUG_HARDWARE, "RAVEN_HARDWARE::AddHardware(name=%s, slot=%d)\n", 
                    iInfo.getId().partName().c_str(), iInfo.getSlotId());

    RFSystem::HwConfigTable &rfCfg(RFSystem::HwConfigTable::get());
    RFSystem::HwConfigTable::InstrHelper *iHelper(rfCfg.getHelper(iInfo.getRsrcId()));
    if (!iHelper) return; // Should never happen, but crash protect.

    {
        std::string serNumKey(iInfo.getId().partName()+"-");
        if      (rsrcType == RFSystem::LoRsrcType)  serNumKey += "5";
        else if (rsrcType == RFSystem::GenRsrcType) serNumKey += std::to_string(iHelper->getConfigTypeId());
        else                                        serNumKey += std::to_string(iInfo.getSlotId());
        std::string boardPartNum(iInfo.getId().partNum()
                                 +"-"+iInfo.getId().variationId()
                                 +"-"+iInfo.getId().revisionId());
        int serNum(atoi(iInfo.getId().serialNum().c_str()));
        AddBoardSlotToInstalledMap(serNumKey, boardPartNum, atoi(iInfo.getId().serialNum().c_str()));
    }

    if (rsrcType == RFSystem::BrickRsrcType) {
        if (RAVENDebugActive)
            RAVEN_DEBUG(RF_DEBUG_HARDWARE, " %s %d\n", iInfo.getId().partName().c_str(), iInfo.getSlotId());

        RF_BRICK brick((RF_BRICK) (RF_BRICK_1 + iHelper->getConfigTypeId() -1));
        Xseries::RF_ModuleSupportBoard *msb(dynamic_cast<Xseries::RF_ModuleSupportBoard*>(iInfo.getInstr().findModule("RAVEN")));
        if (msb && !GetBrick(brick)) { // create brick object (if not created already)
            setBrick(new RAVEN_BRICK(*msb, brick));
            if (RAVENDebugActive)
                RAVEN_DEBUG(RF_DEBUG_HARDWARE, " RAVEN brick #%d @ slot %d\n", (int)brick, iHelper->getConfigTypeId());
        }
    }
    else if (rsrcType == RFSystem::GenRsrcType) {
        RF_GENERATOR generator((RF_GENERATOR) (RF_GENERATOR_1 + iHelper->getConfigTypeId() -1));
        if ((generator >= RF_GENERATOR_1) && (generator <= RF_GENERATOR_4) && !GetGenerator(generator)) {
            int serialNum(atoi(iInfo.getId().serialNum().c_str()));
            int handle(0);
            RFS::SGS *sgen(0);
            RFS::SGS::Init(serialNum, handle);
            //  ConfigDriver checks for proper Generator and issues configErr if not correct.
            if (iInfo.getId().partName() == "RFE_GEN_SGMA_12G_ATN_MOD") // RedDragon verison
                setGenerator(new RFGenWrapper(iInfo, generator, sgen = new RFS::SGS100A_12G_ATN_MOD(handle, serialNum)));
            else if (iInfo.getId().partName() == "RFE_GEN_SGMA_6G") // RF32 version
                setGenerator(new RFGenWrapper(iInfo, generator, sgen = new RFS::SGS100A_6G_ATN_MOD(handle, serialNum)));
            else // Raven defaults to 20G generator here.  
                setGenerator(new RFGenWrapper(iInfo, generator, sgen = new RFS::SGS100A_20G_ATN_MOD(handle, serialNum)));
            if (RAVENDebugActive)
                RAVEN_DEBUG(RF_DEBUG_HARDWARE, "  %s @ SLOT %d :: handle %d = %s\n", 
                            iInfo.getId().partName().c_str(), (int)generator, sgen->Address(), sgen->communicationTypeName());
        }
    }
    else if ((rsrcType == RFSystem::LoRsrcType) &&
             !getSystemLO()) { // Check for existence already.  
        int serialNum(atoi(iInfo.getId().serialNum().c_str()));
        RFS::SGS *lo(RFS::LO_GEN_SINGLETON::getLOInstance(serialNum));
        setSystemLO(new RFGenWrapper(iInfo, RF_GENERATOR_5, lo));
        if (RAVENDebugActive)
            RAVEN_DEBUG(RF_DEBUG_HARDWARE, "  %s @ SLOT %d :: handle %d = %s\n", 
                        iInfo.getId().partName().c_str(), (int)RF_GENERATOR_5, lo->Address(), lo->communicationTypeName());
    }
    else if (rsrcType == RFSystem::AwgRsrcType) {
        RF_GENERATOR generator(RF_GENERATOR_NONE);
        RFSystem::HwConfigTable::InstrHelper *genHelper(rfCon != 0 ? rfCfg.getHelper(rfCon->getDest()) : 0);
        if (genHelper) generator = (RF_GENERATOR) (RF_GENERATOR_1 + genHelper->getConfigTypeId() -1);
        if ((generator >= RF_GENERATOR_1) && (generator <= RF_GENERATOR_4) && GetGenerator(generator)) {
            if (iInfo.getId().partName() == "PXI_M9336A" ) { // Special case handling for Pxi.
                _awg_slot[generator +2 - RF_GENERATOR_1] = iInfo.getSlotId();
                ++_num_awgs;
                if (RAVENDebugActive)
                    RAVEN_DEBUG(RF_DEBUG_HARDWARE, "  %s @ slot %d for GEN #%d\n", 
                                iInfo.getId().partName().c_str(), iInfo.getSlotId(), (int)generator+2);
            }
            else {
                _awg_slot[generator-RF_GENERATOR_1] = iInfo.getSlotId();
                _num_awgs++;
                if (RAVENDebugActive)
                    RAVEN_DEBUG(RF_DEBUG_HARDWARE, "  %s @ SLOT %d (GENERATOR %d)\n",
                                iInfo.getId().partName().c_str(), iInfo.getSlotId(), (int)generator);
            }
        }
    }
    else if (rsrcType == RFSystem::DigRsrcType) {
        Core::Resource dighb("DIGHB_ALL");
        if (dighb.hasIntersect(iInfo.getRsrcId())) 
            _digHBSlots.push_back(iInfo.getSlotId());

        _digSlots.push_back(iInfo.getSlotId());
        if (RAVENDebugActive)
            RAVEN_DEBUG(RF_DEBUG_HARDWARE, " %s @ slot %d\n", iInfo.getId().partName().c_str(), iInfo.getSlotId());
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_HARDWARE::Initialize()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_HARDWARE::Initialize(bool full)
{
    // debug
    if (RAVENDebugActive)
        RAVEN_DEBUG(RF_DEBUG_HARDWARE, "RAVEN_HARDWARE::Initialize(full=%c)\n", full ? 'T' : 'F');

    BuildDIGTables(false);
    FindDIGResources();

    // get cal object pointer (or create new one)
    RAVENCAL = (RAVEN_CAL_OBJECT*)UTL_CAL_OBJECTS_LIST::GetCalObject("RAVEN");
    if (!RAVENCAL) {
        RAVENCAL = new RAVEN_CAL_OBJECT(getNumBricks());
        UTL_CAL_OBJECTS_LIST::RegisterCalObject("RAVEN", RAVENCAL);
    }
    if (!using_sim)
        CompareCalBoardsToInstalledBoards();

    if (RAVENDebugActive)
        RAVEN_DEBUG(RF_DEBUG_HARDWARE, "  BRICKS=%d GENS=%d AWGS=[%c%c] DIGS=%d\n", getNumBricks(), getNumGenerators(), _awg_slot[0] > 0 ? '1' : '-', _awg_slot[1] > 0 ? '2' : '-', GetNumDIGs());

    EnableSBCClock();
    for (RF_BRICK brick = RF_BRICK_1 ; brick <= RF_BRICK_2 ; ++brick)
        if (GetBrick(brick))
            GetBrick(brick)->Reset(full);
    if (getNumBricks()) {
        for (RF_GENERATOR gen = RF_GENERATOR_1; gen <= RF_GENERATOR_2; ++gen)
            if (GetGenerator(gen))
                GetGenerator(gen)->Initialize(full, 19e9, 5.0, 1000e6, 1000e6);
        if (GetLOGenerator() && !GetLOGenerator()->hasBeenInit())
            GetLOGenerator()->Initialize(full, 8e9, -20.0, 10e6, 1000e6);
    }
    DisableSBCClock();
  
    if (RAVENDebugActive)
        RAVEN_DEBUG(RF_DEBUG_HARDWARE, "  HARDWARE INITIALIZED\n");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_HARDWARE::BuildDIGTables()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_HARDWARE::BuildDIGTables(bool check_licenses)
{
	// create run time version of the digititzer index table accounting for present boards
	for (RF_BRICK brick = RF_BRICK_1 ; brick <= RF_BRICK_2 ; ++brick)
		for (RF_MODULE module = RF_MODULE_1 ; module <= RF_MODULE_4 ; ++module) {
			DIGOptions[module-RF_MODULE_1] = 0;
			for (short option = 1 ; option <= (GetNumDIGs() == 2 ? RAVEN_DIG_OPTIONS: RAVEN_DIG_OPTIONS / 2) ; option++) {
                unsigned short index = GetNumDIGs() == 2 ? RAVEN_CONFIG::GetDIGIndexTwoDIG(brick, module, option) : RAVEN_CONFIG::GetDIGIndexOneDIG(brick, module, option);
				DIGIndex[brick-RF_BRICK_1][module-RF_MODULE_1][option-1] = (index <= (GetNumDIGs() == 2 ? NumDIGChannels : NumDIGChannels / 2) ? index : 0);
				if (DIGIndex[brick-RF_BRICK_1][module-RF_MODULE_1][option-1])
					DIGOptions[module-RF_MODULE_1]++;
			}
		}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_HARDWARE::FindDIGResources()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_HARDWARE::FindDIGResources()
{
    if (rfConnMap)
		if (rfConnMap->RFConnectionMapExists())
			rfConnMap->UpdateHSBResources();

    for (int i(0); i < RAVEN_DIG_CHANNELS;  i++) _dig_resource[i] = -1;

	if (rfConnMap) {
		int DIGHBNums = GetNumDIGHBs();
		for (int i = 0 ; i < (DIGHBNums == 2 ? RAVEN_DIG_CHANNELS : RAVEN_DIG_CHANNELS / 2) ; i++) {
			int resource = -1;
			//if only even brick in the system and one digitizer, we look for 5-8 in the offset table in GetRAVENDIGConnectionInstance instead, since
			//the driver still expects to access the dig resource array values 1-4 (due to 1 digitizer), but the user config mapping is done in 5-8 
			// 5-8 in the offset table are the B channels, which are always used by the even brick
      		if (GetBrick(RF_BRICK_2) && !GetBrick(RF_BRICK_1) && DIGHBNums == 1)
       			resource = rfConnMap->GetRAVENDIGConnectionResource(i + 4, _dig_coax[i]);
       		else
       			resource = rfConnMap->GetRAVENDIGConnectionResource(i, _dig_coax[i]);

			if (resource >= 0) {
				_dig_resource[i] =  resource;
				if (RAVENDebugActive)
					RAVEN_DEBUG(RF_DEBUG_HARDWARE, "  DIG RES[%d]=%d\n", i+1, _dig_resource[i]);
			}
		}
    }
}
    
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_BRICK RAVEN_HARDWARE::ProbeTestModule()
{
  // look for test module in slot 3 or 4
  if (GetBrick(RF_BRICK_3)) {
      if (GetBrick(RF_BRICK_3)->ProbeModules())
          return RF_BRICK_3;
  }   
  else if (GetBrick(RF_BRICK_4)) {
      if (GetBrick(RF_BRICK_4)->ProbeModules())
          return RF_BRICK_4;
  }
  // if no modules found
  return RF_BRICK_NONE;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace {
    typedef std::set<Xseries::RF_ModuleSupportBoard::SBC_Control*> SbcClkCtrlSet;
    SbcClkCtrlSet *createSbcCtrlSet(const RFSystem::BrickMap &brickMap) {
        SbcClkCtrlSet *clkSet(new SbcClkCtrlSet);
        for(auto &belem : brickMap) {
            RFSystem::MsbBrick *msb(dynamic_cast<RFSystem::MsbBrick*>(belem.second));
            if (!msb) continue;
            Xseries::RF_ModuleSupportBoard::SBC_Control *sbcCtrl=&msb->getConfigMod().getConfigHelper().getSbcControl();
            if (!clkSet->count(sbcCtrl))
                clkSet->insert(sbcCtrl);
        }
        return clkSet; // Return unique set of ClockControl modules. Xseries only 1. DMDx has 1 per RFAdapterBoard.
    }
    SbcClkCtrlSet &getSbcCtrlSet(const RFSystem::BrickMap &brickMap) {
        static SbcClkCtrlSet *self(createSbcCtrlSet(brickMap)); // Compiler assures onetime thread-safe instantiation.
        return *self;
    }
}

void RAVEN_HARDWARE::EnableSBCClock(const bool keep_enabled)
{
	// make it to keep enabled if requested
	if (!_keep_clock_enabled && keep_enabled)
		_keep_clock_enabled = true;

	if (!_clock_enabled) {
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        for(auto clkCtr : getSbcCtrlSet(getBrickMap())) 
            clkCtr->enableDataBusClock(hwc, 1);

		// mark clock as enabled
		_clock_enabled = true;
	}
}

void RAVEN_HARDWARE::DisableSBCClock(const bool keep_enabled)
{
	// only if enabled and not to keep enabled
	if (_clock_enabled && !keep_enabled) {
		// check if all bricks are ready
		if (GetBrick(RF_BRICK_1) || GetBrick(RF_BRICK_2)) {
			int timeout = 1;
			bool ready = false;
			bool ready1, ready2;
			while (!ready) {
				ready1 = (GetBrick(RF_BRICK_1)) ? !(bool)(((GetBrick(RF_BRICK_1)->ReadReg16(0xD0, 0x00)) & 0x7F)) : true;
				ready2 = (GetBrick(RF_BRICK_2)) ? !(bool)(((GetBrick(RF_BRICK_2)->ReadReg16(0xD0, 0x00)) & 0x7F)) : true;
				ready = ready1 && ready2;
				timeout++;
				if (timeout > 10000)
					break;
			}

            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
            for(auto clkCtr : getSbcCtrlSet(getBrickMap())) 
                clkCtr->enableDataBusClock(hwc, 0);
		}
		// mark clock as disabled
		_clock_enabled = false;
	}
	// mark it to not keep enabled if requested
	if (_keep_clock_enabled && !keep_enabled)
		_keep_clock_enabled = false;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFS::LO_DATA RAVEN_HARDWARE::SetupLOGenerator(const double offset, const double frequency, const bool fast_sync)
{
    // adjust frequency if applicable and calculate the actual LO frequency offset
    double multiplier = 2.0; // Raven has X2 in the LO path.
    if (RAVENDebugActive)
        RAVEN_DEBUG(RF_DEBUG_HARDWARE, "RAVEN_HARDWARE::SetupLOGenerator(offset=%f, frequency=%f, multiplier=%f, min_frequency=%f, max_frequency=%f)\n", 
                    offset, frequency, multiplier, GetLOGenerator()->GetMinFrequency(), GetLOGenerator()->GetMaxFrequency());

    double lo_offset = offset;
    double gen_frequency = (frequency + offset) / multiplier;
    if (gen_frequency < GetLOGenerator()->GetMinFrequency() || gen_frequency > GetLOGenerator()->GetMaxFrequency()) {
        gen_frequency = (frequency - offset) / multiplier;
        lo_offset *= -1.0;
    }
    if (RAVENDebugActive)
        RAVEN_DEBUG(RF_DEBUG_HARDWARE, "  FREQ=%fGHz/%fGHz\n", frequency+lo_offset, gen_frequency);

    RFS::LO_DATA lo_data;
    lo_data.if_frequency = (offset < 0 ? -offset : offset);
    lo_data.frequency = frequency + lo_offset;
    lo_data.offset = lo_offset;
    lo_data.level = RAVEN_DATA::GetLOLevel(lo_data.frequency);

    // set LO generator frequency and level
    GetLOGenerator()->SetFrequencyAndLevel(lo_data.frequency / 2.0, lo_data.level, fast_sync);

    // return LO data
    return lo_data;
}

RF_GENERATOR RAVEN_HARDWARE::GetGeneratorMux(const RF_BRICK brick, const RF_MODULE mux)
{
    return (mux == RF_MODULE_1 ? (brick == RF_BRICK_1 && getNumBricks() == 1 ? RF_GENERATOR_1 
                                  : RF_GENERATOR_2) 
            : RF_GENERATOR_5);
}

RFS::GENERATOR* RAVEN_HARDWARE::GetGenerator(const RF_GENERATOR genId)
{
    if (genId == RF_GENERATOR_5) return GetLOGenerator();
    RFGenWrapper *gWrap(static_cast<RFGenWrapper*>(getGenerator(genId)));
    return !gWrap ? 0 : gWrap->rfsGen();
}

RFS::GENERATOR* RAVEN_HARDWARE::GetLOGenerator()
{
    RFGenWrapper *gWrap(static_cast<RFGenWrapper*>(getSystemLO()));
    return !gWrap ? 0 : gWrap->rfsGen();
}    

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int RAVEN_HARDWARE::GetNumAWGs() const
{
    return _num_awgs;
}

int RAVEN_HARDWARE::GetAWGSlot(const RF_GENERATOR generator) const
{
    int idx(generator - RF_GENERATOR_1);
    if (idx < 0 || idx >= MAX_SRC_GENERATORS) return -1;
    return _awg_slot[idx];
}

int RAVEN_HARDWARE::GetAWGResource(const RF_GENERATOR generator, const RF_MODULATION_MODE modulation)
{
    // RfGen1/2 = HSB internal Brick1/2, RFGen3/4 = KeySight external Brick1/2
    int gen = (int)(generator - RF_GENERATOR_1);
    if ((gen > 4) || !rfConnMap)
        return -1;

    if (setAwgResources) initAwgs();
    return awgResources[gen][modulation - RF_MODULATION_I];
}

unsigned short RAVEN_HARDWARE::GetAWGIndexR(int utlRsrcNum)
{
    if (!rfConnMap) return 0; // Not setup yet.
    if (setAwgResources) initAwgs();

    for (int awg = 0, generator = 0 ; awg < 4 ; awg++, generator++)
        for (int modulation = 0 ; modulation < 2 ; modulation++)
            if (utlRsrcNum == awgResources[awg][modulation])
                return (generator);     //	a number from 0 to 3
    return 0;               //	default but may not be correct thing to do 		===>>>> INVESTIGATE
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int RAVEN_HARDWARE::GetNumDIGs() const
{
    return _digSlots.size();
}

int RAVEN_HARDWARE::GetDIGSlot(int index) const
{
    return (index < 0 || index >= _digSlots.size()) ? -1 : _digSlots[index];
}

int RAVEN_HARDWARE::GetDIGResource(int index) const
{
    return _dig_resource[index-1];
}

bool RAVEN_HARDWARE::GetDIGUserCoax(int index) const
{
    return _dig_coax[index-1]; 
}

unsigned short RAVEN_HARDWARE::GetDIGIndexR(int utlRsrcNum)
{
    unsigned short index = 0;
    int loop_num = (GetNumDIGs() == 2 ? RAVEN_DIG_CHANNELS : RAVEN_DIG_CHANNELS / 2);
    for (index = 1 ; index <= loop_num ; index++)
        if (utlRsrcNum == _dig_resource[index - 1])
            break;
        if (index == loop_num + 1)
        index = 0;
    if (RAVENDebugActive)
        RAVEN_DEBUG(RF_DEBUG_HARDWARE, "  DIG: RESOURCE=%d INDEX=%d\n", utlRsrcNum, index);
    return index;
}

unsigned short RAVEN_HARDWARE::GetDIGIndex(const int instance)
{
  unsigned short index = 0;
  
  int firstResourceOfDig = RAVENRM->GetFirstResource(RAVENRM->GetResourceType("DIGHB"));
  
  int resource = firstResourceOfDig + instance - 1;
  
  //if using a mixed brick with two digitizers (one for Reddragon as odd brick, one for Raven as even brick)
  //GetFirstResource() above will still return the first resource of the first digitizer of the system (used by RD). We offset by 4 to look
  //at the right digitizer resources. Above call to GetResource needs to be fixed to avoid this hack. This is a mixed brick problem only
  if (!GetBrick(RF_BRICK_1) && GetBrick(RF_BRICK_2) && GetNumDIGs() == 1 && firstResourceOfDig != _dig_resource[0])
    resource += 4;
   
  int loop_num = (GetNumDIGs() == 2 ? RAVEN_DIG_CHANNELS : RAVEN_DIG_CHANNELS / 2);
  for (index = 1 ; index <= loop_num ; index++)
    if (resource == _dig_resource[index - 1])
      break;
  if (index == loop_num + 1)
    index = 0;
  if (RAVENDebugActive)
    RAVEN_DEBUG(RF_DEBUG_HARDWARE, "  DIG: INSTANCE=%d INDEX=%d\n", instance, index);
  return index;
}

unsigned short RAVEN_HARDWARE::GetDIGIndexFromDIGOption(const RF_PORT port, const int option)
{
    int dig_num = GetNumDIGs();
    RF_BRICK brick = RAVEN_BRICK_PORT(port);
    RF_MODULE module = RAVEN_PORT_MOD(port);
    if(dig_num == 2) return RAVEN_CONFIG::GetDIGIndexTwoDIG(brick, module, option);
    return RAVEN_CONFIG::GetDIGIndexOneDIG(brick, module, option);
}

unsigned short RAVEN_HARDWARE::GetNumDIGHBs()
{
    return _digHBSlots.size();
}

int RAVEN_HARDWARE::GetDIGHBSlot(int index)
{
    return index < 0 || index >= _digHBSlots.size() ? -1 : _digHBSlots[index];
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_HARDWARE::SetAllPortInputDSAs (RF_BRICK brick, const double dsaVal)
{ // sets all the Input DSAs of a brick at the same time

    if (brick == RF_BRICK_ALL) {
    
        for (int i = 1; i < RF_BRICK_3; i++) {
            RAVEN_BRICK* localB = RAVENHW->GetBrick((RF_BRICK)i);
            if (!localB) continue;
            
            for (int j = 1; j <= RF_MODULE_4; j++) {
                RAVEN_PORT_MODULE * localPM = localB->GetPortModule((RF_MODULE)j);
                if (localPM)
                    localPM->SetPortInputDSA(dsaVal);
            }
        }
    }
    else {
        RAVEN_BRICK* localB = RAVENHW->GetBrick(brick);
        if (!localB) return;
        for (int i = 1; i <= RF_MODULE_4; i++) {
            RAVEN_PORT_MODULE * localPM = localB->GetPortModule((RF_MODULE)i);
            localPM->SetPortInputDSA(dsaVal);
        }
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HARDWARE::Dump()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_HARDWARE::Dump()
{
    // dump bricks
    if (RAVENDebug & RF_DEBUG_DUMP)
        for (RF_BRICK brick = RF_BRICK_1; brick <= RF_BRICK_2; ++brick)
            if (GetBrick(brick))
                GetBrick(brick)->Dump();
}

//----------------------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------------------
RFGenWrapper::RFGenWrapper(const Core::InstrumentInfo &iInfo, int genId, RFS::SGS* gen):
    RFSystem::Generator(iInfo, genId), _rfsGen(gen)
{
    if (!gen) {
        _limits.minFreq  = gen->GetMinFrequency();
        _limits.maxFreq  = gen->GetMaxFrequency();
        _limits.minLevel = gen->GetMinLevel();
        _limits.maxLevel = gen->GetMaxLevel();
        _limits.genOptions = 0;
        if (gen->GetMinFrequency(true) > 0.1e-12) _limits.genOptions |= RFSystem::Generator::BasicLimits::HasMod;
        if (gen->GetDelayAttenuator()  > 0.1e-12) _limits.genOptions |= RFSystem::Generator::BasicLimits::HasAttn;
    }
    else memset(&_limits, 0, sizeof(_limits));
}

RFGenWrapper::~RFGenWrapper()
{
}

RFS::SGS *RFGenWrapper::rfsGen() const 
{
    return _rfsGen;
}


void RFGenWrapper::sendCommand(Core::HWContext&, int cmd, double d1, double d2)
{
    if (_rfsGen) {
        if (cmd == RFS::COMMAND::FREQUENCY) {
            d2 = _rfsGen->Level();
            cmd = RFS::COMMAND::FREQUENCY_AND_LEVEL;
        }
        else if (cmd == RFS::COMMAND::LEVEL) {
            d2 = d1; // Move level into position
            d1 = _rfsGen->Frequency();
            cmd = RFS::COMMAND::FREQUENCY_AND_LEVEL;
        }
        _rfsGen->SendCommand((RFS::COMMAND) cmd, d1, d2);
    }
}

void RFGenWrapper::sendCommand(Core::HWContext&, const std::string &cmd)
{
    if (_rfsGen) {
        _rfsGen->SendCommand(cmd);
    }
}

std::string RFGenWrapper::readResponse(Core::HWContext&)
{
    if (_rfsGen) {
        return _rfsGen->ReadResponse();
    }
    return "";
}

bool RFGenWrapper::readData(Core::HWContext&, int cmd, std::vector<double>& data)
{
    if (!_rfsGen || data.empty()) return false;
    if (cmd == RFS::COMMAND::FREQUENCY_AND_LEVEL) {
        data[0] = _rfsGen->Frequency();
        if (data.size() > 1) data[1] = _rfsGen->Level();
    }
    else if (cmd == RFS::COMMAND::FREQUENCY) data[0] = _rfsGen->Frequency();
    else if (cmd == RFS::COMMAND::LEVEL)     data[0] = _rfsGen->Level();
    else return false; 
    return true;
}

void RFGenWrapper::initialize(Core::HWContext &hwc)
{
    reset(hwc, true);
}

void RFGenWrapper::shutdown(Core::HWContext&)
{
    if (_rfsGen) 
        _rfsGen->SetFrequencyAndLevel(8e9, _rfsGen->GetMinLevel());
}

void RFGenWrapper::reset(Core::HWContext&, bool full)
{
    if (_rfsGen) 
        _rfsGen->Initialize(full, 8e9, _rfsGen->GetMinLevel(), 1000e6, 1000e6);
}

void RFGenWrapper::dump(Core::HWContext &hwc, std::ostream &ost, const std::string &offs)
{
    if (_rfsGen) {
        ost<<offs<<"Gen["<<getGenId()<<"]:"<<getName()<<": SN#:"<<getId().serialNum() // Output SN# for usage in sgma_gui tool
           <<", Freq="<<Cosmos::FrequencyValue(_rfsGen->Frequency())
           <<", Level="<<_rfsGen->Level()<<"dBm";
        if (_rfsGen->Modulation()) ost<<", Mod-ON";
        if (_rfsGen->AlcMode() != RFS::GENERATOR::ALC_OFF) 
            ost<<", Alc-"<<(_rfsGen->AlcMode() == RFS::GENERATOR::ALC_ON   ? "ON" :
                            _rfsGen->AlcMode() == RFS::GENERATOR::ALC_AUTO ? "AUTO" : "TABLE");
        if (_rfsGen->HasExtension()) ost<<", HasExtension";
        if (!_rfsGen->hasBeenInit()) ost<<", **NotIntialized**";
        ost<<std::endl;
    }
    else Generator::dump(hwc,ost,offs);
}

//----------------------------------------------------------------------------------------------------------------------
