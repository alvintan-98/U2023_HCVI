/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "udc_hardware.h" // first include to assure can compile standalone.
#include "config/xseries_udc_brick/UDC_Globals.h"
#include "instrument_generic/generic/Instrument.h"
#include "support_lib/rf_core/hwarea_brick/RSGenerator.h"
#include "support_lib/rf/rf_generator.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "udc_driver.h"
#include "rf/diag/RFDiag.h" // For RF_DEBUG_xxx flags.

using namespace LTXC;
using namespace mmWave_UpDownConverter;

//-----------------------------------------------------------------------------------------------
namespace {
	class UdcLoGen : public RFSystem::RSGenerator {
		RFS::SGS _rfsGen; // Use existing RFS gen until new mechanism is in place.
		virtual ~UdcLoGen() {} // Should never be deleted, lives till process dies.
	public:
		UdcLoGen(const Core::InstrumentInfo &iInfo, int genId, const std::string &name,
				 int rsHandle, int rsSerNum):
			RSGenerator(iInfo, genId, name), // for now allow normal range since we have losses to the UDC input. 
			_rfsGen(RFS::MODEL_SGS100A_12G, rsHandle, rsSerNum, -20.0, +25.0, 1e6, 12.75e9, 0.0, 400e-6)
			// Directly define LO to set MaxLevel to protect UDC module input.
			//_rfsGen(RFS::MODEL_SGS100A_12G, rsHandle, rsSerNum, -20.0, ((genId & 1) ? +3.0 : +2.0), 1e6, 12.75e9, 0.0, 400e-6)
		{

		}

		void sendCommand(Core::HWContext&, int cmd, double d1=-1e-20, double d2=-1e-20) {
			_rfsGen.SendCommand((RFS::COMMAND) cmd, d1, d2);
		}
		void sendCommand(Core::HWContext&, const std::string &cmd) {
			_rfsGen.SendCommand(cmd);
		}
		std::string readResponse(Core::HWContext&) {
			return _rfsGen.ReadResponse();
		}

		void initialize(Core::HWContext&) {
			_rfsGen.Initialize(true, 8e9, _rfsGen.GetMinLevel(), 1000e6, 1000e6);
		}
		
		void shutdown(Core::HWContext&) {
			_rfsGen.SetFrequencyAndLevel(8e9, _rfsGen.GetMinLevel());
		}

		void reset(Core::HWContext&, bool full) {
			_rfsGen.Initialize(full, 8e9, _rfsGen.GetMinLevel(), 1000e6, 1000e6);
		}

		UdcLoGen(const UdcLoGen&) = delete; // No copies
		UdcLoGen &operator=(const UdcLoGen&) = delete; // No copies
	};
}

//-----------------------------------------------------------------------------------------------
UDC_HARDWARE::UDC_HARDWARE():
	RFSystem::AreaHardware("UDCv1")
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	RFSystem::HwConfigTable &rfConfig(RFSystem::HwConfigTable::get());
	if (!rfConfig.isConfigValid()) 
		return;  // No config info.
	
	Cosmos::BitMask detectedSlots;
	Core::Resource udcRsrcs(UTL_HWTYPE_UDC); 
	for(Core::SlotRsrcIter slotItr(udcRsrcs); !slotItr.atEnd(); ++slotItr) {
		const Core::ResourceItem &slotRItem(slotItr.getFirstResourceItem()); 
		const RFSystem::HwConfigTable::InstrHelper *bHelper(rfConfig.getHelper(slotRItem));
		if (!bHelper) {
			std::cout<<" Invalid UDC config. UDC detected but not part of RF Config: "<<*slotItr<<std::endl;
			continue;
		}
		int brickId(bHelper->getConfigTypeId());
		detectedSlots += slotItr.getSlotId();
		const Core::Instrument::InstrModList &modList(bHelper->getInstrInfo().getInstr().getModules());
		LTXC::Xseries::RF_ModuleSupportBoard *msb(0);		
		for(unsigned int i(0); (!msb && i < modList.size()); ++i)
			msb = dynamic_cast<LTXC::Xseries::RF_ModuleSupportBoard*>(modList[i]);

		if (!msb) {
			std::cout<<" *** UDCHW: Brick"<<brickId<<" Not configured: "<<bHelper->getInstrInfo()<<std::endl;
			continue; // Nothing to add if brick is not valid.
		}
		UDC_BRICK *brick(new UDC_BRICK(*msb, brickId));
		brick->finalizeConfig();
		setBrick(brick);

		const RFSystem::RfConnectionList &loGens(rfConfig.getBrickLoList(slotRItem));
		for(unsigned int i(0); i < loGens.size(); ++i) {
			const Core::InstrumentInfo &loInfo(loGens[i]->getSrc().getInstrInfo());
			if (!detectedSlots[loInfo.getSlotId()]) {
				detectedSlots += loInfo.getSlotId();

				std::string udcConn(loGens[i]->getConnectionSequence().back().cString());
				int genId = 0;
				if      (udcConn.back() == '3') genId = 1; // LO Source input.
				else if (udcConn.back() == '4') genId = 2; // LO Measure input
				else {
					std::cout<<" *** UDCHW: Brick"<<brickId
							 <<" undefined connection: "<<*loGens[i]
							 <<std::endl;
					continue; // Nothing to add if brick is not valid.
				}
				if ((brickId & 1) == 0) genId +=2; // Even brick.
				static const char *ntbl[5] = { "", "UDC1-SourceLo", "UDC1-MeasureLO", "UDC2-SourceLo", "UDC2-MeasureLO" }; 
				int rsSerNum(atoi(loInfo.getId().serialNum().c_str()));
				int rsHandle(0);
				RFS::SGS::Init(rsSerNum, rsHandle);
				RFSystem::RSGenerator *gen(new UdcLoGen(loInfo, genId, ntbl[genId], rsHandle, rsSerNum));
				gen->finalizeConfig();
				setGenerator(gen);
			}
		}
	}
	dump(hwc, std::cout);
}

UDC_HARDWARE::~UDC_HARDWARE()
{
}
		
UDC_HARDWARE &UDC_HARDWARE::get()
{
	static UDC_HARDWARE *self(new UDC_HARDWARE); // Compiler assures one time thread safe instantiation.
	return *self;
}

mmWave_UpDownConverter::UDC_BRICK* UDC_HARDWARE::getBrick(int id) const
{
	return dynamic_cast<UDC_BRICK*>(RFSystem::AreaHardware::getBrick(id));
}

void UDC_HARDWARE::initialize(Core::HWContext &hwc)
{
	UDC_DRIVER &udc(UDC_DRIVER::get());
	if (udc.IsDebugActive(RF_DEBUG_HARDWARE))
		udc.GetDebugLog()<<"UDC_HARDWARE::Initialize()"<<std::endl;

	/*// only at power up
	if ((ev_i_am_utlrt && full) || LtxSoftwareUnitTest) {
		BuildDIGTables(false);
        FindDIGResources();

		// get cal object pointer (or create new one)
		REDDRAGONCAL = (REDDRAGON_CAL_OBJECT*)UTL_CAL_OBJECTS_LIST::GetCalObject("RED_DRAGON");
		if (!REDDRAGONCAL) {
			REDDRAGONCAL = new REDDRAGON_CAL_OBJECT(GetNumBricks());
			UTL_CAL_OBJECTS_LIST::RegisterCalObject("RED_DRAGON", REDDRAGONCAL);
		}
		if (!using_sim)
			CompareCalBoardsToInstalledBoards();
	}
	*/
	if (udc.IsDebugActive(RF_DEBUG_HARDWARE))
		udc.GetDebugLog()<<"  BRICKS="<<getNumBricks()
						 <<" GENS="<<getNumGenerators()
						 <<std::endl;

	setSbcClock(hwc, 1);
	for(RFSystem::BrickMap::const_iterator itr(getBrickMap().begin()), etr(getBrickMap().end()); itr != etr; ++itr)
		itr->second->initialize(hwc);

	for(RFSystem::GenMap::const_iterator itr(getGenMap().begin()), etr(getGenMap().end()); itr != etr; ++itr)
		itr->second->initialize(hwc);

	setSbcClock(hwc, 0);

	if (udc.IsDebugActive(RF_DEBUG_HARDWARE))
		udc.GetDebugLog()<<"  HARDWARE INITIALIZED"<<std::endl;
}

void UDC_HARDWARE::shutdown(Core::HWContext &hwc)
{
	UDC_DRIVER &udc(UDC_DRIVER::get());
	if (udc.IsDebugActive(RF_DEBUG_HARDWARE))
		udc.GetDebugLog()<<"UDC_HARDWARE::shutdown()"<<std::endl;

	setSbcClock(hwc, 1);
	for(RFSystem::BrickMap::const_iterator itr(getBrickMap().begin()), etr(getBrickMap().end()); itr != etr; ++itr)
		itr->second->shutdown(hwc);

	for(RFSystem::GenMap::const_iterator itr(getGenMap().begin()), etr(getGenMap().end()); itr != etr; ++itr)
		itr->second->shutdown(hwc);
}

#ifdef skipit
#include "rf/reddragon/reddragon.h"
#include "rf/reddragon/reddragon_properties.h"
#include "include/dev/UTLRFConnectionMap.h"

// /vobs/ltx_sys
#include "fftw/mathConstants.h"

// testerbus
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"

// GLOBAL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace REDDRAGON
{
    // pointer to calibration object
    UTL_CAL_OBJECT* REDDRAGONCAL = NULL;
  
    enum { MAX_KSDIG_RESOURCES = 2}; // Support for 1 board, one channel for each brick.

    // awg resources:   Gen1/2 internal HSB,  Gen3/4 external KeySight
    int  awgResources[8][2] = { {-1,-1}, {-1,-1}, {-1,-1}, {-1,-1},  {-1,-1}, {-1,-1}, {-1,-1}, {-1,-1}};
    bool awgInstCoax[8][2] = { {false,false}, {false,false}, {false,false}, {false,false}, {false,false}, {false,false}, {false,false}, {false,false} };
    bool setAwgResources = true;

    void initAwgs() {
        if (setAwgResources && rfConnMap) {
            for (int idx = 0 ; idx < 4 ; idx++) { 
                RF_GENERATOR rfGen = (RF_GENERATOR)(RF_GENERATOR_1 + idx);
                awgResources[idx][0] = rfConnMap->GetAWGConnectionResource(rfGen, false, awgInstCoax[idx][0],0);
                awgResources[idx][1] = rfConnMap->GetAWGConnectionResource(rfGen, true,  awgInstCoax[idx][1],0);
                awgResources[idx+4][0] = rfConnMap->GetAWGConnectionResource(rfGen, false, awgInstCoax[idx+4][0],2);
                awgResources[idx+4][1] = rfConnMap->GetAWGConnectionResource(rfGen, true,  awgInstCoax[idx+4][1],2);
            }
            setAwgResources = false;
        }
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace REDDRAGON;
using namespace RFS;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf connection map to DIG/SWG
extern UTL_RF_CONNECTION_MAP* UTL::rfConnMap;

// evtc or utlrt?
extern int ev_i_am_utlrt;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_HARDWARE METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_HARDWARE::REDDRAGON_HARDWARE()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
REDDRAGON_HARDWARE::REDDRAGON_HARDWARE(bool dmdx) : RFS::HARDWARE(dmdx)
{
  // debug
  if (REDDRAGONDebugActive)
    REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, "REDDRAGON_HARDWARE::REDDRAGON_HARDWARE(dmdx=%c)\n", dmdx ? 'T' : 'F');
    
    for (int i = 0; i < 8; ++i)
    {
        _awg_slot[i] = -1;
    }

  // clear board list
  ClearInstalledBoardSlotMap();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_HARDWARE::AddHardware()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_HARDWARE::AddHardware(RFSystem::RfResourceType rsrcType, const Core::InstrumentInfo &iInfo, const RFSystem::RfConnection *rfCon)
{
    // debug
    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, "REDDRAGON_HARDWARE::AddHardware(name=%s, slot=%d)\n", 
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
        if (REDDRAGONDebugActive)
            REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, " %s %d\n", iInfo.getId().partName().c_str(), iInfo.getSlotId());

        RF_BRICK brick((RF_BRICK) (RF_BRICK_1 + iHelper->getConfigTypeId() -1));
        if (!GetBrick(brick)) { // create brick object (if not created already)
            _num_bricks++;
            SetBrick(brick, new REDDRAGON_BRICK(brick, iInfo.getSlotId(), brick <= RF_BRICK_2));
            if (REDDRAGONDebugActive)
                REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, "  %s @ SLOT %d\n", iInfo.getId().partName().c_str(), iInfo.getSlotId());
        }
    }
    else if (rsrcType == RFSystem::GenRsrcType) {
        RF_GENERATOR generator((RF_GENERATOR) (RF_GENERATOR_1 + iHelper->getConfigTypeId() -1));
        if ((generator >= RF_GENERATOR_1) && (generator <= RF_GENERATOR_4) && !GetGenerator(generator)) {
            int serialNum(atoi(iInfo.getId().serialNum().c_str()));
            int handle(0);
            RFS::SGS::Init(serialNum, handle);
            //  ConfigDriver checks for proper Generator and issues configErr if not correct.
            if (iInfo.getId().partName() == "RFE_GEN_SGMA_20G_ATN_MOD") // Raven verison
                SetGenerator(generator, (RFS::GENERATOR*)(new RFS::SGS100A_20G_ATN_MOD(handle, serialNum)));
            else if (iInfo.getId().partName() == "RFE_GEN_SGMA_40G_ATN_MOD") // Cardinal verison
                SetGenerator(generator, (RFS::GENERATOR*)(new RFS::SGS100A_40G_ATN_MOD(handle, serialNum)));
            else if (iInfo.getId().partName() == "RFE_GEN_SGMA_6G") // RF32 version
                SetGenerator(generator, (RFS::GENERATOR*)(new RFS::SGS100A_6G_ATN_MOD(handle, serialNum)));
            else // RedDragon defaults to 12G generator here.  
                SetGenerator(generator, (RFS::GENERATOR*)(new RFS::SGS100A_12G_ATN_MOD(handle, serialNum)));
            _num_generators++;
            if (REDDRAGONDebugActive)
                REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, "  %s @ SLOT %d :: handle %d\n", 
                                iInfo.getId().partName().c_str(), (int)generator, handle);
        }
    }
    else if (rsrcType == RFSystem::LoRsrcType) {
        int serialNum(atoi(iInfo.getId().serialNum().c_str()));
        int handle(0);
        RFS::LO_GEN_SINGLETON::initLOGen(serialNum, handle);
        SetGenerator(RF_GENERATOR_5, (RFS::GENERATOR*)(RFS::LO_GEN_SINGLETON::getLOInstance(handle, serialNum)));
        if (REDDRAGONDebugActive)
            REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, "  %s @ SLOT %d :: handle %d\n", 
                            iInfo.getId().partName().c_str(), (int)RF_GENERATOR_5, handle);
    }
    else if (rsrcType == RFSystem::AwgRsrcType) {
        RF_GENERATOR generator(RF_GENERATOR_NONE);
        RFSystem::HwConfigTable::InstrHelper *genHelper(rfCon != 0 ? rfCfg.getHelper(rfCon->getDest()) : 0);
        if (genHelper) generator = (RF_GENERATOR) (RF_GENERATOR_1 + genHelper->getConfigTypeId() -1);
        if ((generator >= RF_GENERATOR_1) && (generator <= RF_GENERATOR_4) && GetGenerator(generator)) {
            if (iInfo.getId().partName() == "PXI_M9336A" ) { // Special case handling for Pxi.
                _awg_slot[generator +4 - RF_GENERATOR_1] = iInfo.getSlotId();
                ++_num_awgs;
                if (REDDRAGONDebugActive)
                    REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, "  %s @ slot %d for GEN #%d\n", 
                                    iInfo.getId().partName().c_str(), iInfo.getSlotId(), (int)generator+2);
            }
            else {
                _awg_slot[generator-RF_GENERATOR_1] = iInfo.getSlotId();
                _num_awgs++;
                if (REDDRAGONDebugActive)
                    REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, "  %s @ SLOT %d (GENERATOR %d)\n",
                                    iInfo.getId().partName().c_str(), iInfo.getSlotId(), (int)generator);
            }
        }
    }
    else if (rsrcType == RFSystem::DigRsrcType) {
        _dig_slot[_num_digs] = iInfo.getSlotId();
        _num_digs++;
        if (REDDRAGONDebugActive)
            REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, " %s @ slot %d\n", iInfo.getId().partName().c_str(), iInfo.getSlotId());
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_HARDWARE::Initialize()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_HARDWARE::Initialize(bool full)
{
  // debug
  if (REDDRAGONDebugActive)
    REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, "REDDRAGON_HARDWARE::Initialize(full=%c)\n", full ? 'T' : 'F');

  // only at power up
  if ((ev_i_am_utlrt && full) || LtxSoftwareUnitTest)
  {
  
    BuildDIGTables(false);
        FindDIGResources();

    // get cal object pointer (or create new one)
    REDDRAGONCAL = (REDDRAGON_CAL_OBJECT*)UTL_CAL_OBJECTS_LIST::GetCalObject("RED_DRAGON");
    if (!REDDRAGONCAL)
    {
      REDDRAGONCAL = new REDDRAGON_CAL_OBJECT(GetNumBricks());
      UTL_CAL_OBJECTS_LIST::RegisterCalObject("RED_DRAGON", REDDRAGONCAL);
    }
    if (!using_sim)
      CompareCalBoardsToInstalledBoards();
  }
  if (REDDRAGONDebugActive)
    REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, "  BRICKS=%d GENS=%d AWGS=[%c%c] DIGS=%d\n", _num_bricks, _num_generators, _awg_slot[0] > 0 ? '1' : '-', _awg_slot[1] > 0 ? '2' : '-', _num_digs);
  EnableSBCClock();
    for (RF_BRICK brick = RF_BRICK_1; brick <= RF_BRICK_2; ++brick)
    if (GetBrick(brick))
      GetBrick(brick)->Reset(full);
  if (_num_bricks)
  {
    for (RF_GENERATOR gen = RF_GENERATOR_1; gen <= RF_GENERATOR_4; ++gen)
      if (GetGenerator(gen))
        GetGenerator(gen)->Initialize(full, 12.75e9, -120.0, 1000e6, 1000e6);
    if (GetLOGenerator() && !GetLOGenerator()->hasBeenInit())
      GetLOGenerator()->Initialize(full, 8e9, -20.0, 10e6, 1000e6);
  }
  DisableSBCClock();
  if (REDDRAGONDebugActive)
    REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, "  HARDWARE INITIALIZED\n");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_HARDWARE::ProbeTestModule()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_BRICK REDDRAGON_HARDWARE::ProbeTestModule()
{
  // look for test module in slot 3 or 4
  if (GetBrick(RF_BRICK_3))
  {
    if (GetBrick(RF_BRICK_3)->ProbeModules())
      return RF_BRICK_3;
  }   
  else if (GetBrick(RF_BRICK_4))
  {
    if (GetBrick(RF_BRICK_4)->ProbeModules())
      return RF_BRICK_4;
  }
  // if no modules found
  return RF_BRICK_NONE;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_HARDWARE::BuildDIGTables()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_HARDWARE::BuildDIGTables(bool check_licenses)
{

	// create run time version of the digititzer index table accounting for present boards
	for (RF_BRICK brick = RF_BRICK_1 ; brick <= RF_BRICK_2 ; ++brick)
		for (RF_MODULE module = RF_MODULE_1 ; module <= RF_MODULE_4 ; ++module)
		{
			DIGOptions[module-RF_MODULE_1] = 0;
			for (short option = 1 ; option <= (GetNumDIGs() == 2 ? REDDRAGON_DIG_OPTIONS: REDDRAGON_DIG_OPTIONS / 2) ; option++)
			{
			  unsigned short index = GetNumDIGs() == 2 ? REDDRAGON_CONFIG::GetDIGIndexTwoDIG(brick, module, option) : REDDRAGON_CONFIG::GetDIGIndexOneDIG(brick, module, option);
				DIGIndex[brick-RF_BRICK_1][module-RF_MODULE_1][option-1] = (index <= (GetNumDIGs() == 2 ? NumDIGChannels : NumDIGChannels / 2) ? index : 0);
				if (DIGIndex[brick-RF_BRICK_1][module-RF_MODULE_1][option-1])
					DIGOptions[module-RF_MODULE_1]++;
			}
		}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HARDWARE::FindDIGResources()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_HARDWARE::FindDIGResources()
{
    if (rfConnMap and rfConnMap->RFConnectionMapExists())
    {
        rfConnMap->UpdateHSBResources();
    }

    for (int i(0); i < REDDRAGON_DIG_CHANNELS; i++)
        _dig_resource[i] = -1;

    if (rfConnMap)
    {
        int DIGHBNums = GetNumDIGs();
        for (int i = 0; i < (DIGHBNums == 2 ? REDDRAGON_DIG_CHANNELS : REDDRAGON_DIG_CHANNELS / 2); i++)
        {
            int resource = -1;
            //if only even brick in the system and one digitizer, we look for 5-8 in the offset table in GetRAVENDIGConnectionInstance instead, since
            //the driver still expects to access the dig resource array values 1-4 (due to 1 digitizer), but the user config mapping is done in 5-8
            // 5-8 in the offset table are the B channels, which are always used by the even brick
            if (GetBrick(RF_BRICK_2) && !GetBrick(RF_BRICK_1) && DIGHBNums == 1)
                resource = UTL::rfConnMap->GetRDDIGConnectionResource(i + 4, _dig_coax[i]);
            else
                resource = UTL::rfConnMap->GetRDDIGConnectionResource(i, _dig_coax[i]);

            if (resource >= 0)
            {
                _dig_resource[i] = resource;
                if (REDDRAGONDebugActive)
                    REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, "  DIG RES[%d]=%d\n", i + 1, _dig_resource[i]);
            }
        }
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int REDDRAGON_HARDWARE::GetAWGResource(RF_GENERATOR generator, RF_MODULATION_MODE modulation)
{
    // RfGen1/2 = HSB internal Brick1/2, RFGen3/4 = KeySight external Brick1/2
    int gen = (int)(generator - RF_GENERATOR_1);
    if ((gen > 8) || !rfConnMap)
        return -1;

    if (setAwgResources) initAwgs();
    return awgResources[gen][modulation - RF_MODULATION_I];
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_HARDWARE::GetAWGIndexR()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned short REDDRAGON_HARDWARE::GetAWGIndexR(int utlRsrcNum)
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
// REDDRAGON_HARDWARE::GetDIGIndexR()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned short REDDRAGON_HARDWARE::GetDIGIndex(int instance)
{
  unsigned short index = 0;
  int resource = REDDRAGONRM->GetFirstResource(REDDRAGONRM->GetResourceType("DIGHB")) + instance - 1;
  int loop_num = (GetNumDIGs() == 2 ? REDDRAGON_DIG_CHANNELS : REDDRAGON_DIG_CHANNELS / 2);
  for (index = 1 ; index <= loop_num ; index++)
    if (resource == _dig_resource[index - 1])
      break;
  if (index == loop_num + 1)
    index = 0;
  if (REDDRAGONDebugActive)
    REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, "  DIG: INSTANCE=%d INDEX=%d\n", instance, index);
  return index;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_HARDWARE::GetDIGResourceForPort()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned short REDDRAGON_HARDWARE::GetDIGIndexFromDIGOption(RF_PORT port, int option)
{
    int dig_num = GetNumDIGs();
    RF_BRICK brick = REDDRAGON_BRICK_PORT(port);
    RF_MODULE module = REDDRAGON_PORT_MOD(port);
    if(dig_num == 2) return REDDRAGON_CONFIG::GetDIGIndexTwoDIG(brick, module, option);
    return REDDRAGON_CONFIG::GetDIGIndexOneDIG(brick, module, option);
}

//#####################################################################################################################################################################################################
// GENERATORS
//#####################################################################################################################################################################################################
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_HARDWARE::GetGeneratorMux()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns generator # (RF_GENERATOR_1..RF_GENERATOR_5) based on brick # (RF_BRICK_1..RF_BRICK_2), mux # (RF_MODULE_1..RF_MODULE_3) and mux input (RF_MUX_MODE)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_GENERATOR REDDRAGON_HARDWARE::GetGeneratorMux(RF_BRICK brick, RF_MODULE mux, RF_MUX_MODE mode)
{
  // copied from RF32_HARDWARE
  // source generator
  RF_GENERATOR generator(RF_GENERATOR_NONE);
  if (mux != RF_MODULE_3) {
    RF_MODULE mux_gen = mux;
    if (mode == RF_MUX_INPUT_B)
      mux_gen = REDDRAGON_OTHER_MUX(mux_gen);
    generator = REDDRAGON_GEN_MUX(brick, mux_gen);
    if (!GetGenerator(generator)) {
      generator = REDDRAGON_OTHER_GEN_MUX(brick, mux_gen);
      if (!GetGenerator(generator))
        generator = RF_GENERATOR_NONE;
    }
  }
  else { // lo generator
    if (GetLOGenerator())
      generator = (mode == RF_MUX_INPUT_A ? RF_GENERATOR_5 : RF_GENERATOR_NONE);
    else {
      generator = REDDRAGON_GEN_MUX(brick, mode == RF_MUX_INPUT_A ? RF_MODULE_2 : RF_MODULE_1);
      if (!GetGenerator(generator))
        generator = RF_GENERATOR_NONE;
    }
  }
  return generator;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_HARDWARE::SetupLOGenerator()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setups the LO generator based on the RF frequency and the frequency offset
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
LO_DATA REDDRAGON_HARDWARE::SetupLOGenerator(double offset, double frequency, bool fast_sync)
{
    // save LO IF frequency
    LO_DATA lo_data = GetLOData(offset, frequency, 1.0, GetLOGenerator()->GetMinFrequency(), GetLOGenerator()->GetMaxFrequency());
    lo_data.level = REDDRAGON_LO_LEVEL; // LO Generator Level set to fixed value (15dBm)

    // set LO generator frequency and level
    GetLOGenerator()->SetFrequencyAndLevel(lo_data.frequency, lo_data.level, fast_sync);

    // return LO data
    return lo_data;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_HARDWARE::SetAllPortInputDSAs
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets all the Input DSAs of a brick at the same time
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_HARDWARE::SetAllPortInputDSAs (RF_BRICK brick, double dsaVal)
{

    if (brick == RF_BRICK_ALL)
    {
    
        for (int i = 1; i < RF_BRICK_3; i++)
        {
            REDDRAGON_BRICK* localB = REDDRAGONHW->GetBrick((RF_BRICK)i);
        
            if (!localB)
            continue;
            
            for (int j = 1; j <= RF_MODULE_4; j++)
            {
            
                REDDRAGON_PORT_MODULE * localPM = localB->GetPortModule((RF_MODULE)j);
                if (localPM)
                    localPM->SetPortInputDSA(RF_PORT_SRC_MODE_A, dsaVal);
            
            }
            
        }
   
    
    }
    else
    {
        
        REDDRAGON_BRICK* localB = REDDRAGONHW->GetBrick(brick);
        
        if (!localB)
        return;
        
        for (int i = 1; i <= RF_MODULE_4; i++)
        {
            REDDRAGON_PORT_MODULE * localPM = localB->GetPortModule((RF_MODULE)i);
            
            localPM->SetPortInputDSA(RF_PORT_SRC_MODE_A, dsaVal);
        
        }
    
    }

}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HARDWARE::Dump()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_HARDWARE::Dump()
{
  // dump bricks
  if (REDDRAGONDebug & RF_DEBUG_DUMP)
    for (RF_BRICK brick = RF_BRICK_1; brick <= RF_BRICK_2; ++brick)
      if (GetBrick(brick))
        GetBrick(brick)->Dump();
}
#endif

