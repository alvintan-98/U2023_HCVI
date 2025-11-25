/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "reddragon_hardware.h" // First include to assure can compile standalone.

#include "reddragon.h"
#include "include/dev/UTLRFConnectionMap.h"
#include "cosmlib/numeric/EngValue.h"
#include "instrument_generic/generic/Instrument.h"
#include "support_lib/reddragon_support/idriver/RedDragonSupport.h" // For REDDRAGON_SUPPORT::isRD6
#include "reddragon_background.h"
#include <math.h>

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace REDDRAGON;
using namespace LTXC;
using namespace UTL;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GLOBAL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace
{
    // awg resources:   Gen1/2 internal HSB,  Gen3/4 external KeySight
    int  awgResources[8][2] = { {-1,-1}, {-1,-1}, {-1,-1}, {-1,-1},  {-1,-1}, {-1,-1}, {-1,-1}, {-1,-1}};
    bool awgInstCoax[8][2] = { {false,false}, {false,false}, {false,false}, {false,false}, {false,false}, {false,false}, {false,false}, {false,false} };
    bool setAwgResources = true;
    
    void initAwgs() {
        if (setAwgResources) {
			UTL_RF_CONNECTION_MAP &rfMap(UTL_RF_CONNECTION_MAP::get());
            for (int idx = 0 ; idx < 4 ; idx++) { 
                RF_GENERATOR rfGen = (RF_GENERATOR)(RF_GENERATOR_1 + idx);
                awgResources[idx][0] = rfMap.GetAWGConnectionResource(rfGen, false, awgInstCoax[idx][0],0);
                awgResources[idx][1] = rfMap.GetAWGConnectionResource(rfGen, true,  awgInstCoax[idx][1],0);
                awgResources[idx+4][0] = rfMap.GetAWGConnectionResource(rfGen, false, awgInstCoax[idx+4][0],2);
                awgResources[idx+4][1] = rfMap.GetAWGConnectionResource(rfGen, true,  awgInstCoax[idx+4][1],2);
            }
            setAwgResources = false;
        }
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL_CAL_OBJECT *REDDRAGON::REDDRAGONCAL = NULL; // pointer to calibration object

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_HARDWARE METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_HARDWARE::REDDRAGON_HARDWARE()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
REDDRAGON_HARDWARE::REDDRAGON_HARDWARE(bool dmdx) : 
    RFSystem::AreaHardware("RedDragonRFArea"), //RFS::HARDWARE(dmdx)
    _num_bricks(0), _num_awgs(0), _isWdsp(false), _isDMDx(dmdx)
{
    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG(RF_DEBUG_INFO, "REDDRAGON_HARDWARE::REDDRAGON_HARDWARE(dmdx=%c)\n", dmdx ? 'T' : 'F');
    
    for(int i(0); i < REDDRAGON_DIG_CHANNELS; i++) {
        _digResource[i] = -1;
        _digCoax[i]     = false;
    }

    // max allowed freq for source and measure will be 10.6GHz unless system has at least one 6GHz RF32 generators, then use 6e9
    // (updated during AddHardware())
    _maxGenFrequency = REDDRAGON_FREQUENCY_MAX;
    _maxMeasureFrequency = REDDRAGON_FREQUENCY_MAX;

    if (REDDRAGON_SUPPORT::isRD6()) {
         _maxGenFrequency = 6e9;
         _maxMeasureFrequency = 6e9;  
    }
    
    // clear board list
    ClearInstalledBoardSlotMap();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_HARDWARE::AddHardware()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_HARDWARE::AddHardware(RFSystem::RfResourceType rsrcType, const Core::InstrumentInfo &iInfo, const RFSystem::RfConnection *rfCon)
{
    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG(RF_DEBUG_INFO, "REDDRAGON_HARDWARE::AddHardware(name=%s, slot=%d)\n", 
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
        AddBoardSlotToInstalledMap(serNumKey, boardPartNum, serNum);
    }

    if (rsrcType == RFSystem::BrickRsrcType) {
        if (REDDRAGONDebugActive)
            REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, " %s %d\n", iInfo.getId().partName().c_str(), iInfo.getSlotId());

        RF_BRICK brick((RF_BRICK) (RF_BRICK_1 + iHelper->getConfigTypeId() -1));
        Xseries::RF_ModuleSupportBoard *msb(dynamic_cast<Xseries::RF_ModuleSupportBoard*>(iInfo.getInstr().findModule("RED_DRAGON")));
        if (msb && !GetBrick(brick)) { // create brick object (if not created already)
             //only add to total brick number if not a test brick, otherwise test brick is included and setup resolver is confused
			if (brick <= RF_BRICK_2)
				_num_bricks++;

            setBrick(new REDDRAGON_RFBRICK(*msb, brick));
            if (REDDRAGONDebugActive)
                REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, "  %s @ SLOT %d\n", iInfo.getId().partName().c_str(), iInfo.getSlotId());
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
            if (iInfo.getId().partName() == "RFE_GEN_SGMA_20G_ATN_MOD") // Raven verison
                setGenerator(new RFGenWrapper(iInfo, generator, sgen = new RFS::SGS100A_20G_ATN_MOD(handle, serialNum)));
            else if (iInfo.getId().partName() == "RFE_GEN_SGMA_40G_ATN_MOD") // Cardinal verison
                setGenerator(new RFGenWrapper(iInfo, generator, sgen = new RFS::SGS100A_40G_ATN_MOD(handle, serialNum)));
            else if (iInfo.getId().partName() == "RFE_GEN_SGMA_6G") // RF32 version
            {
                setGenerator(new RFGenWrapper(iInfo, generator, sgen = new RFS::SGS100A_6G_ATN_MOD(handle, serialNum)));
                _maxGenFrequency = 6e9; 
                
                //with 6GHz generators, max measure freq is 6GHz for RD6, 8GHz for RD8
                if(_maxMeasureFrequency != 6e9)
                    _maxMeasureFrequency = 8e9; 
            }
            else // RedDragon defaults to 12G generator here.  
                setGenerator(new RFGenWrapper(iInfo, generator, sgen = new RFS::SGS100A_12G_ATN_MOD(handle, serialNum)));

            if (REDDRAGONDebugActive)
                REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, "  %s @ SLOT %d :: handle %d = %s\n", 
                                iInfo.getId().partName().c_str(), (int)generator, sgen->Address(), sgen->communicationTypeName());
        }
    }
    else if ((rsrcType == RFSystem::LoRsrcType) &&
             !getSystemLO()) { // Check for existence already.  
        int serialNum(atoi(iInfo.getId().serialNum().c_str()));
        RFS::SGS *lo(RFS::LO_GEN_SINGLETON::getLOInstance(serialNum));
        setSystemLO(new RFGenWrapper(iInfo, RF_GENERATOR_5, lo));
        if (REDDRAGONDebugActive)
            REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, "  %s @ SLOT %d :: handle %d = %s\n", 
                            iInfo.getId().partName().c_str(), (int)RF_GENERATOR_5, lo->Address(), lo->communicationTypeName());
    }
    else if (rsrcType == RFSystem::AwgRsrcType) {
        RF_GENERATOR generator(RF_GENERATOR_NONE);
        RFSystem::HwConfigTable::InstrHelper *genHelper(rfCon != 0 ? rfCfg.getHelper(rfCon->getDest()) : 0);
        if (genHelper) generator = (RF_GENERATOR) (RF_GENERATOR_1 + genHelper->getConfigTypeId() -1);
        if ((generator >= RF_GENERATOR_1) && (generator <= RF_GENERATOR_4) && GetGenerator(generator)) {
            if (iInfo.getId().partName() == "PXI_M9336A" ) { // Special case handling for Pxi.
                unsigned idx(generator + 4 - RF_GENERATOR_1);
                while(_awgSlots.size() <= idx) _awgSlots.push_back(-1);
                _awgSlots[idx] = iInfo.getSlotId();
                ++_num_awgs;
                if (REDDRAGONDebugActive)
                    REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, "  %s @ slot %d for GEN #%d\n", 
                                    iInfo.getId().partName().c_str(), iInfo.getSlotId(), (int)generator+2);
            }
            else {
                unsigned idx(generator-RF_GENERATOR_1);
                while(_awgSlots.size() <= idx) _awgSlots.push_back(-1);
                _awgSlots[idx] = iInfo.getSlotId();
                _num_awgs++;
                if (REDDRAGONDebugActive)
                    REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, "  %s @ SLOT %d (GENERATOR %d)\n",
                                    iInfo.getId().partName().c_str(), iInfo.getSlotId(), (int)generator);
            }
        }
    }
    else if (rsrcType == RFSystem::DigRsrcType) {
        Core::Resource wdsp("WDSP");
        if (wdsp.hasIntersect(iInfo.getManagedResources())) _isWdsp = true;
        _digSlots.push_back(iInfo.getSlotId());
        if (REDDRAGONDebugActive)
            REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, " %s @ slot %d\n", iInfo.getId().partName().c_str(), iInfo.getSlotId());
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_HARDWARE::Initialize()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_HARDWARE::Initialize(bool full)
{
    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG(RF_DEBUG_INFO, "REDDRAGON_HARDWARE::Initialize(full=%c)\n", full ? 'T' : 'F');

    FindDIGResources();

    // get cal object pointer (or create new one)
    REDDRAGONCAL = (REDDRAGON_CAL_OBJECT*)UTL_CAL_OBJECTS_LIST::GetCalObject("RED_DRAGON");
    if (!REDDRAGONCAL) {
        REDDRAGONCAL = new REDDRAGON_CAL_OBJECT(_num_bricks, (_num_bricks == 1 && GetBrick(RF_BRICK_2)) ? 2 : 1);
        UTL_CAL_OBJECTS_LIST::RegisterCalObject("RED_DRAGON", REDDRAGONCAL);
    }
    if (!using_sim)
        CompareCalBoardsToInstalledBoards();

    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, "  BRICKS=%d GENS=%d AWGS=[%c%c] DIGS=%d\n", 
                        getNumBricks(), getNumGenerators(), _awgSlots[0] > 0 ? '1' : '-', _awgSlots[1] > 0 ? '2' : '-', getNumDIGs());

    if (getNumBricks()) {
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        RFSystem::BrickClockContext(hwc, *this); // Assure Brick clock is on.
        for (RF_BRICK brick = RF_BRICK_1; brick <= RF_BRICK_2; ++brick)
            if (GetBrick(brick))
                GetBrick(brick)->reset(hwc, full);
        
        for (RF_GENERATOR gen = RF_GENERATOR_1; gen <= RF_GENERATOR_4; ++gen) {
            auto generator = GetGenerator(gen);
            RFS::GENERATOR *rsGen(generator ? generator->rfsGen() : nullptr);
            if (rsGen) {
                BackGroundMgr::get().waitForGenBusy(gen); // Assure no background tasks are running to execute commmand.
                //park the generator at its max allowed frequency and lowest level
                if (_maxGenFrequency == 6e9)
                    rsGen->Initialize(full, 6e9, -120.0, 1000e6, 1000e6);
                else
                    rsGen->Initialize(full, 12.75e9, -120.0, 1000e6, 1000e6);
                //for red dragon only for now: enable ALC_AUTO (=ALC OFF for modulated mode and TABLE_ON for CW):     
                rsGen->SetAlcMode(RFS::GENERATOR::ALC_AUTO);
            }
        }
        auto loGenerator = GetLOGenerator();
        RFS::GENERATOR *loGen(loGenerator ? loGenerator->rfsGen() : nullptr);
        if (loGen) {
            BackGroundMgr::get().waitForGenBusy(GetLOGenerator()->getGenId()); // Assure no background tasks are running to execute commmand.
            if (!loGen->hasBeenInit()) 
                loGen->Initialize(full, 8e9, -20.0, 10e6, 1000e6);
        }
    }
    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, "  HARDWARE INITIALIZED\n");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_HARDWARE::ProbeTestModule()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_BRICK REDDRAGON_HARDWARE::ProbeTestModule()
{
    // look for test module in slot 3 or 4
    REDDRAGON_RFBRICK *getBrick3(GetBrick(RF_BRICK_3));
    if (getBrick3 && getBrick3->ProbeModules())
        return RF_BRICK_3;
    else 
    {
        REDDRAGON_RFBRICK *getBrick4(GetBrick(RF_BRICK_4));
        if (getBrick4 && getBrick4->ProbeModules())
            return RF_BRICK_4;
    }
    // if no test modules found
    return RF_BRICK_NONE;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HARDWARE::FindDIGResources()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_HARDWARE::FindDIGResources()
{
    UTL_RF_CONNECTION_MAP &rfMap(UTL_RF_CONNECTION_MAP::get());
    if (rfMap.RFConnectionMapExists()) 
        rfMap.UpdateHSBResources();

    for(int i(0); i < REDDRAGON_DIG_CHANNELS; i++)
        _digResource[i] = -1;

    int DIGHBNums = GetNumDIGs();
    for (int i = 0; i < (DIGHBNums == 2 ? REDDRAGON_DIG_CHANNELS : REDDRAGON_DIG_CHANNELS / 2); i++) {
        //if only even brick in the system and one digitizer, we look for 5-8 in the offset table in GetRDDIGConnectionResource instead, since
        //the driver still expects to access the dig resource array values 1-4 (due to 1 digitizer), but the user config mapping is done in 5-8
        // 5-8 in the offset table are the B channels, which are always used by the even brick
        int resource((GetBrick(RF_BRICK_2) && !GetBrick(RF_BRICK_1) && DIGHBNums == 1) 
                     ? rfMap.GetRDDIGConnectionResource(i + 4, _digCoax[i])
                     : rfMap.GetRDDIGConnectionResource(i, _digCoax[i]));

        if (resource >= 0) {
            _digResource[i] = resource;
            if (REDDRAGONDebugActive)
                REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, "  DIG RES[%d]=%d\n", i + 1, _digResource[i]);
        }
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int REDDRAGON_HARDWARE::GetAWGResource(RF_GENERATOR generator, RF_MODULATION_MODE modulation)
{
    // RfGen1/2 = HSB internal Brick1/2, RFGen3/4 = KeySight external Brick1/2
    int gen = (int)(generator - RF_GENERATOR_1);
    if (gen > 8) return -1;

    if (setAwgResources) initAwgs();
    return awgResources[gen][modulation - RF_MODULATION_I];
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_HARDWARE::GetAWGIndexR()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned short REDDRAGON_HARDWARE::GetAWGIndexR(int utlRsrcNum)
{
    if (setAwgResources) initAwgs();

    for (int awg = 0, generator = 0 ; awg < 4 ; awg++, generator++)
        for (int modulation = 0 ; modulation < 2 ; modulation++)
            if (utlRsrcNum == awgResources[awg][modulation])
                return (generator);     //	a number from 0 to 3
    return 0;               //	default but may not be correct thing to do 		===>>>> INVESTIGATE
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_HARDWARE::GetDIGResource()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int REDDRAGON_HARDWARE::GetDIGResource(int index)
{
    bool coax;
    return  UTL_RF_CONNECTION_MAP::get().GetRDDIGConnectionResource(index - 1, coax);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_HARDWARE::GetDIGIndexR()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned short REDDRAGON_HARDWARE::GetDIGIndexR(int utlRsrcNum)
{
    unsigned short index = 0;
    int loop_num = (GetNumDIGs() == 2 ? REDDRAGON_DIG_CHANNELS : REDDRAGON_DIG_CHANNELS / 2);
    for (index = 1 ; index <= loop_num ; index++)
        if (utlRsrcNum == _digResource[index - 1])
            break;
    if (index == loop_num + 1) index = 0;

    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG(RF_DEBUG_HARDWARE, "  DIG: RESOURCE=%d INDEX=%d\n", utlRsrcNum, index);
    return index;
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
REDDRAGON_HARDWARE::LO_DATA REDDRAGON_HARDWARE::SetupLOGenerator(double offset, double frequency, bool update_lo_level, bool fast_sync)
{
    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG(RF_DEBUG_INFO, "REDDRAGON_HARDWARE::LO_DATA REDDRAGON_HARDWARE::SetupLOGenerator(offs=%0.3f, freq=%0.3f)", offset, frequency);

    auto loGenerator = GetLOGenerator();
    RFS::GENERATOR *loGen(loGenerator ? loGenerator->rfsGen() : nullptr);
    if (!loGen) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Error: LO generator not found.");
        return LO_DATA();
    }
    BackGroundMgr::get().waitForGenBusy(GetLOGenerator()->getGenId()); // Assure no background tasks are running to execute commmand.

    // adjust frequency if applicable and calculate the actual LO frequency offset
    double lo_offset(offset);
    double gen_frequency(frequency + offset);
    if ((gen_frequency < loGen->GetMinFrequency()) ||
        (gen_frequency > loGen->GetMaxFrequency())) {
        gen_frequency = (frequency - offset);
        lo_offset *= -1.0;
    }
    REDDRAGON_HARDWARE::LO_DATA lo_data;
    lo_data.if_frequency = fabs(offset);
    lo_data.frequency = frequency + lo_offset;
    lo_data.offset = lo_offset;

    if (update_lo_level == true) {
        // Update the lo power level based on GetLOSetup() rules
        bool dummy_lo_mux_gain = false; double dummy_lo_mux_dsa_in = 0.0; double dummy_low_mux_dsa_out = 0.0;
        lo_data.level = REDDRAGON_DATA::GetLOSetup(lo_data.frequency, dummy_lo_mux_gain, dummy_lo_mux_dsa_in, dummy_low_mux_dsa_out);
    }
    else {
        // Do not update the level, use the last programmed cached LO level
        lo_data.level = loGen->Level();
    }

    // set LO generator frequency and level
    loGen->SetFrequencyAndLevel(lo_data.frequency, lo_data.level, fast_sync);

    // return LO data
    return lo_data;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HARDWARE::Dump()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_HARDWARE::Dump()
{
    if (REDDRAGONDebug & RF_DEBUG_DUMP)
        for(RF_BRICK bId(RF_BRICK_1); bId <= RF_BRICK_2; ++bId) {
            REDDRAGON_RFBRICK *brick(GetBrick(bId));
            if (brick)
                brick->dump(Core::HWContext::getCurrentThreadHWContext(), std::cout, "");
        }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
REDDRAGON_MODULE *REDDRAGON_HARDWARE::GetModule(RF_BRICK bId, RF_MODULE mId)
{
    REDDRAGON_RFBRICK *brick(GetBrick(bId));
    return brick ? brick->GetModule(mId) : NULL;
}

REDDRAGON_MUX_MODULE *REDDRAGON_HARDWARE::GetMuxModule(RF_BRICK bId, RF_MODULE mId)
{ 
    if (mId == RF_MODULE_3)
        return GetLOMuxModule(bId);
    REDDRAGON_RFBRICK *brick(GetBrick(bId));
    return brick ? brick->GetMuxModule(mId) : NULL;
}

REDDRAGON_MUX_MODULE *REDDRAGON_HARDWARE::GetLOMuxModule(RF_BRICK bId)
{
    REDDRAGON_RFBRICK *brick(GetBrick(bId));
    return brick ? brick->GetLOMuxModule() : NULL; 
}

REDDRAGON_PORT_MODULE *REDDRAGON_HARDWARE::GetPortModule(RF_BRICK bId, RF_MODULE mId)
{
    REDDRAGON_RFBRICK *brick(GetBrick(bId));
    return brick ? brick->GetPortModule(mId) : NULL; 
}

REDDRAGON_PORT_MODULE *REDDRAGON_HARDWARE::GetPortModule(RF_PORT pId) 
{
    REDDRAGON_RFBRICK *brick(GetBrick(REDDRAGON_BRICK_PORT(pId)));
    return brick ? brick->GetPortModule(REDDRAGON_PORT_MOD(pId)) : NULL; 
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
REDDRAGON::RFGenWrapper *REDDRAGON_HARDWARE::GetGenerator(RF_GENERATOR genId) const
{
    if (genId == RF_GENERATOR_5) return GetLOGenerator();
    REDDRAGON::RFGenWrapper *rfsWrapper(static_cast<REDDRAGON::RFGenWrapper*>(getGenerator(genId)));
    return rfsWrapper; // ? rfsWrapper->rfsGen() : 0;
}

REDDRAGON::RFGenWrapper *REDDRAGON_HARDWARE::GetLOGenerator() const
{
    REDDRAGON::RFGenWrapper *rfsWrapper(static_cast<REDDRAGON::RFGenWrapper*>(getSystemLO()));
    return rfsWrapper; // ? rfsWrapper->rfsGen() : 0;
}

REDDRAGON_RFBRICK *REDDRAGON_HARDWARE::GetBrick(UTL::RF_BRICK id) const
{
    return static_cast<REDDRAGON_RFBRICK*>(getBrick(id)); 
}

int REDDRAGON_HARDWARE::GetNumBricks() const
{
    if (getNumBricks() > 1) // Do not count test bricks.
        return (getBrick(RF_BRICK_1) && (getBrick(RF_BRICK_2))) ? 2 : 1;
    return getNumBricks(); 
}

int REDDRAGON_HARDWARE::GetAWGSlot(UTL::RF_GENERATOR gen)
{
    return getAWGSlot(gen);
}

int REDDRAGON_HARDWARE::GetDIGSlot(int digId)
{
    return getDIGSlot(digId);
}

int REDDRAGON_HARDWARE::GetNumGenerators() const
{
    return getNumGenerators(); 
}

int REDDRAGON_HARDWARE::GetNumAWGs() const
{
    return getNumAWGs();
}

int REDDRAGON_HARDWARE::GetNumDIGs() const
{
    return getNumDIGs();
}

bool REDDRAGON_HARDWARE::IsDigWDSP() const
{
    return _isWdsp;
}

bool REDDRAGON_HARDWARE::IsDMDx() const
{
    return _isDMDx;
}

//----------------------------------------------------------------------------------------------------------------
// Apis needed to fill in to replace RFCommonBrick noop defaults
int REDDRAGON_HARDWARE::getNumDIGs() const
{ 
    return _digSlots.size();
}

int REDDRAGON_HARDWARE::getNumAWGs() const 
{
    return _num_awgs; 
}

int REDDRAGON_HARDWARE::getAWGSlot (int genId) const // gen index is 1 based.
{
    unsigned idx(genId -1); // Convert to zero base.
    return idx < _awgSlots.size() ? _awgSlots[idx] : -1;
}

int REDDRAGON_HARDWARE::getDIGSlot(int digId) const // dig index is 0 based.
{
    unsigned idx(digId);
    return idx < _digSlots.size() ? _digSlots[idx] : -1;
}

int REDDRAGON_HARDWARE::getDIGResource(int digChan) const
{
    return _digResource[digChan];
}

bool REDDRAGON_HARDWARE::getDIGUserCoax(int digChan) const
{
    return _digCoax[digChan];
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
        BackGroundMgr::get().waitForGenBusy(getGenId()); // Assure no background tasks are running to execute commmand.
        _rfsGen->SendCommand((RFS::COMMAND) cmd, d1, d2);
    }
}

void RFGenWrapper::sendCommand(Core::HWContext&, const std::string &cmd)
{
    if (_rfsGen) {
        BackGroundMgr::get().waitForGenBusy(getGenId()); // Assure no background tasks are running to execute commmand.
        _rfsGen->SendCommand(cmd);
    }
}

std::string RFGenWrapper::readResponse(Core::HWContext&)
{
    if (_rfsGen) {
        BackGroundMgr::get().waitForGenBusy(getGenId()); // Assure no background tasks are running to execute commmand.
        return _rfsGen->ReadResponse();
    }
    return "";
}

bool RFGenWrapper::readData(Core::HWContext&, int cmd, std::vector<double>& data)
{
    if (!_rfsGen || data.empty()) return false;
    BackGroundMgr::get().waitForGenBusy(getGenId()); // Assure no background tasks are running to execute commmand.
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
        BackGroundMgr::get().waitForGenBusy(getGenId()); // Assure no background tasks are running to execute commmand.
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
