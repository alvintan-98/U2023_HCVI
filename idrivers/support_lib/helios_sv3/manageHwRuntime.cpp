/****************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
// manageHwRuntime.cpp
// This is HwRuntime manager for the Helios instrument.
// *****************************************************************************
#include "manageHwRuntime.h" // First include to assure can compile standalone
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentModule.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SiteHelper.h"
#include "testerbus/resource/SiteRsrcIter.h"
#include "support_lib/hsix/cal_data/HSI1xCalData.h"

// For HELIOS_FPGA registers.
// For SV3D registers.
#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "config/phx_hsi1x/SV3RegBus.h"

#include "config/phx_hsi1x/SV3DModule.h"

#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"

// For HSI2X_FPGA registers.
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
#include <boost/lexical_cast.hpp>


// for InstrumentTable
#include "testerbus/manager/InstrumentTable.h" 

using namespace LTXC::Helios;
using namespace LTXC;
using namespace UTL;
using namespace LTXC::PHX_HSI2x::SEG1::HS2;
using Helios::RuntimeManager;
using Helios::SV3DResourceConverter;

namespace {
    int dbgFlags(Cosmos::EnvAccess::getInt("HELIOS_DRIVER_DEBUG"));
    int  dutTestMode(Cosmos::EnvAccess::getInt("HSI1X_REVA_FINGERBOARD",0));

    class PatAllocator {
        Core::HWContext &_hwc;     // Context passed in, captured for use in all methods (including destruction).
        RuntimeManager::SequenceList &_seqList; // List of selected sequences to load. Cleared on destruction

        Cosmos::BitMask _rxMemReqSlots; // Slots requesting Rx pattern memory
        Cosmos::BitMask _txMemReqSlots; // Slots requesting Tx pattern memory
        void markRequestedSlots(Helios::DataImage*, const Cosmos::BitMask &rx, const Cosmos::BitMask &tx);
        bool loadImage(Core::SitelessHwResource&, Helios::DataImage*, bool patImage, RuntimeManager::PatType, bool digitalData);

    public:
        PatAllocator(Core::HWContext&, RuntimeManager::SequenceList&, bool clearSelectedSeqs);
        ~PatAllocator();
        bool validateSequences();
        void findMemoryUsage();
        bool loadPatterns();
        bool loadSequences();
        void getPatternSlotsUsed(StringS targetPatName, std::map<int, std::vector<int>>* patSlots);

        const Cosmos::BitMask getRxSlots() const { return _rxMemReqSlots; } // Slots requesting Rx pattern memory
        const Cosmos::BitMask getTxSlots() const { return _txMemReqSlots; } // Slots requesting Tx pattern memory

    private: // Disallow copies of any kind.
        PatAllocator(const PatAllocator&);
        PatAllocator &operator=(const PatAllocator&);
        bool clearSeq;
    };
}

int numImageLoads = 0;

//--------------------------------------------------------------------------------
RuntimeManager::RuntimeManager():
    _mutex(Helios::DataManager::Reference().getMutex()),
    _allHwLanes(Core::Resource("Helios_SV3D")), // SV3D lanes. RX / TX are same lane different registers.
    _allTxRsrcs(Core::Resource(Helios::UTL_HWTYPE_HSI_COMMON_TX)),  // TX-AdapterBoard pins's == Seg1 Connect/PMU resource's 
    _allRxRsrcs(Core::Resource(Helios::UTL_HWTYPE_HSI_COMMON_RX)),  // RX-AdapterBoard pins's == Seg1 Connect/PMU resource's  
    _allHSI1xRsrcs(LTXC::Core::Resource(Helios::UTL_INSTR_NAME_HSI1x)),  // HSI1x Rsc
    _maxNumRxRsrcs(0), _currentPrepCount(1), _currentPatSetupId(-1), _bertSyncErrThreshold(3)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register  &reg(hwc.getRegister());
    bool switchedFW = false;
    for (Core::SlotRsrcIter slotItr(_allHwLanes); !slotItr.atEnd(); ++slotItr) {
        PerInstrumentInfo *pInfo(new PerInstrumentInfo(slotItr.getInstrInfo()));
        _instrTable[slotItr.getSlotId()] = pInfo;
        _pStoreTable[pInfo->getBusA().getUid()] = &pInfo->patStoreA();
        _pStoreTable[pInfo->getBusB().getUid()] = &pInfo->patStoreB();

        Core::Resource allHsi1xRsrc(UTL_INSTR_NAME_HSI1x);
        allHsi1xRsrc &= Core::Resource(slotItr.getRsrcId());
        if (allHsi1xRsrc.any())
            pInfo->setHeliosDriverType(Hsi1xDriver);
        else 
            pInfo->setHeliosDriverType(Hsi2xDriver);

        int sv3Rev = pInfo->getSV3dRev();
        SV3DType sv3dType = pInfo->getSV3dType();
        bool txOnlyPersonality = (sv3dType == TX32Type || sv3dType == TX16Type);

        if (((sv3Rev >= Hw32BitParallelLoadRev) || txOnlyPersonality) && pInfo->getHeliosDriverType() == Hsi2xDriver) {
            pInfo->patStoreA().enableParallelLoad();
            pInfo->patStoreB().enableParallelLoad();
        }

        Core::RegisterBus &seg1(pInfo->getInstrInfo().getInstr().getRegisterBusByName("Seg1"));
        _busyFlgTable.insert(pInfo->getBusA().getBaseRsrc(), static_cast<Core::HwRegisterStatus*>(seg1.getStatusItem("BUSA_BUSY").get()));
        _busyFlgTable.insert(pInfo->getBusB().getBaseRsrc(), static_cast<Core::HwRegisterStatus*>(seg1.getStatusItem("BUSB_BUSY").get()));


        std::string variationId(pInfo->getInstrInfo().getId().variationId()); 
        if ( variationId.compare("00") == 0 )       pInfo->setSpeedGrade(HwSpeedGrade_12p8G);
        else if ( variationId.compare("10") == 0 )  pInfo->setSpeedGrade(HwSpeedGrade_8G);
        else if ( variationId.compare("20") == 0 )  pInfo->setSpeedGrade(HwSpeedGrade_4G);
        else                                        pInfo->setSpeedGrade(HwSpeedGrade_4G);

        if ( !hwc.isSimMode() && ((sv3Rev >= HwSpeedGradeCheckRev) || txOnlyPersonality)) { // verify part number and licensed speed grade match; cache speed grade
            HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(pInfo->getHeliosDriverType()));

            const Core::ResourceItem &rItm(slotItr.getFirstResourceItem());
            reg.setResource(rItm);
            Cosmos::ulong64 max_data_rate_value = reg.read64 (HELIOS::SV3D::MAX_DATA_RATE); // reads max data rate value supported by module
            HwSpeedGrade actualSpeedGrade(HwSpeedGrade_4G);
            if (max_data_rate_value >= HwSpeedGradeValue[HwSpeedGrade_12p8G]) actualSpeedGrade = HwSpeedGrade_12p8G;
            else if (max_data_rate_value >= HwSpeedGradeValue[HwSpeedGrade_8G]) actualSpeedGrade = HwSpeedGrade_8G;
            else if (max_data_rate_value >= HwSpeedGradeValue[HwSpeedGrade_4G]) actualSpeedGrade = HwSpeedGrade_4G;
            else actualSpeedGrade = HwSpeedGrade_4G; // any unrecognized value, default it to HwSpeedGrade_4G

            HwSpeedGrade speedGrade(pInfo->getSpeedGrade());

            if ( speedGrade != actualSpeedGrade) {
                ostringstream msg;
                msg << "Unable to initialize the " << heliosDriver->GetDriverName() << " instrument in slot " << slotItr->getSlotId() 
                    << " due to hardware speed license violation. The instrument revision number and the installed hardware speed"
                    << " license are incompatible.  The Part Number and revision of \"" << (pInfo->getInstrInfo().getId().partNum()) 
                    << "-" << (pInfo->getInstrInfo().getId().variationId()) << "\" requires " 
                    << (speedGrade==HwSpeedGrade_8G ? "an " : "a ") << HwSpeedGradeString[speedGrade] << " license; however " 
                    << (actualSpeedGrade==HwSpeedGrade_8G ? "an " : "a ") << HwSpeedGradeString[actualSpeedGrade] << " license is installed.";
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, msg.str().c_str());
            }
        }

        // get the TX BBus resources
        Core::Resource TXBbusRsrcs;
        std::string basePinName = std::string("Slot");
        basePinName += boost::lexical_cast<std::string>(slotItr.getSlotId());
        basePinName += std::string(".TX_");
        for (int pinIndex = 16; pinIndex < 32; pinIndex++) {
            const Core::Resource txPinRrc(basePinName+boost::lexical_cast<std::string>(pinIndex+1)+"_P");
            TXBbusRsrcs += txPinRrc;
        }
        pInfo->setTxBbusRsrcs(TXBbusRsrcs);
    }

    if (switchedFW) {
        // wait for firmware to switch to complete
        hwc.usDelay().wait(5000000);
    }

 
    _maxNumRxRsrcs = (_allRxRsrcs.getFirstResourceItem().getInstrTypeInfo().getInstrumentList().size() 
                      * MAX_SERDES_LANES_PER_BOARD);

    _fanOutMode2Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX2Stream1")));
    _fanOutMode2Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX2Stream2")));
    _fanOutMode2Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX2Stream3")));
    _fanOutMode2Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX2Stream4")));
    _fanOutMode2Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX2Stream5")));
    _fanOutMode2Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX2Stream6")));
    _fanOutMode2Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX2Stream7")));
    _fanOutMode2Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX2Stream8")));
    _fanOutMode2Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX2Stream9")));
    _fanOutMode2Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX2Stream10")));
    _fanOutMode2Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX2Stream11")));
    _fanOutMode2Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX2Stream12")));
    _fanOutMode2Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX2Stream13")));
    _fanOutMode2Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX2Stream14")));
    _fanOutMode2Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX2Stream15")));
    _fanOutMode2Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX2Stream16")));

    _fanOutMode4Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX4Stream1")));
    _fanOutMode4Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX4Stream2")));
    _fanOutMode4Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX4Stream3")));
    _fanOutMode4Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX4Stream4")));
    _fanOutMode4Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX4Stream5")));
    _fanOutMode4Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX4Stream6")));
    _fanOutMode4Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX4Stream7")));
    _fanOutMode4Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX4Stream8")));

    _fanOutMode8Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX8Stream1")));
    _fanOutMode8Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX8Stream2")));
    _fanOutMode8Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX8Stream3")));
    _fanOutMode8Table.push_back(SV3DResourceConverter(Core::Resource("FanOutModeX8Stream4")));


    clearUserStorage();
}

//--------------------------------------------------------------------------------
RuntimeManager::~RuntimeManager() 
{
    for(PerInstrTable::iterator itr(_instrTable.begin()); itr != _instrTable.end(); ++itr)
	    delete itr->second;
}

//--------------------------------------------------------------------------------
// Static method for access to manager.
RuntimeManager &RuntimeManager::Reference() 
{
    static RuntimeManager *self(new RuntimeManager); // Compiler assure thread-safe one-time creation.
    return *self;
}

// Static method for access to manager.
Core::HwStatus::TagPtr RuntimeManager::getSV3BusyTag(Core::Register &reg, unsigned int usTagDelay)
{
    Core::HwStatus::TagPtr tag(reg.getTag(0)); // 20ms time-out for this level of delay.
    tag->append(Core::HwStatus::Event(reg.getStatusItem("SV3D_BUSY"), Core::HwStatus::IsClear), 20000);
    return tag;
}

// Error count Threshold to be used during Bert Sync in Sequence start
void RuntimeManager::setBertSyncErrThreshold(unsigned int value) 
{
    Cosmos::Mutex::Lock lock(_mutex);
    value = (value<3) ? 3 : value; 
    _bertSyncErrThreshold = value;
}

namespace {
    bool isBusy(Core::HwRegisterStatus *hstat) {
        if (!hstat) return false;
        return hstat->isSet();
    }
}

// lanes must be pushed into hwc by a caller
void RuntimeManager::waitForBusy(Core::HWContext &hwc, double timeOut, const std::string &name) 
{
    static bool alreadyPrinted(false);
    if (!alreadyPrinted) {
        alreadyPrinted = true;
        if (dbgFlags != 0)
            std::cout<<" HSI::RuntimeManager dbgFlags=0x"
                     <<std::hex<<dbgFlags
                     <<std::dec<<std::endl;
    }

    if (hwc.isSimMode()) {
        hwc.usDelay().clear();
        return;
    }
    Cosmos::CpuTickTime stime;
    hwc.usDelay().wait();

    bool needDly(false);
    for(Core::SegmentRsrcIter segLaneItr(hwc.getResource()); !segLaneItr.atEnd() && !needDly; ++segLaneItr) 
        needDly |= isBusy(_busyFlgTable[segLaneItr.getIterId()]);

    double actWait(0);
    double tryWait(timeOut + 0.5);
    while (needDly && (actWait < tryWait)) {

        for(Core::SegmentRsrcIter segLaneItr(hwc.getResource()); !segLaneItr.atEnd(); ++segLaneItr) 
            if (isBusy(_busyFlgTable[segLaneItr.getIterId()])) {
                Core::HwStatus::TagPtr tag(segLaneItr.getRegisterBus().getTag(0)); 
                tag->append(Core::HwStatus::Event(_busyFlgTable[segLaneItr.getIterId()], Core::HwStatus::IsClear), 2000000);
                hwc.usDelay() |= tag.get();
            }
        hwc.usDelay().wait(); // 2 Second timeout.
        
        needDly = false;
        std::string busList;
        for(Core::SegmentRsrcIter segLaneItr(hwc.getResource()); !segLaneItr.atEnd(); ++segLaneItr) 
            if (isBusy(_busyFlgTable[segLaneItr.getIterId()])) {
                needDly = true;
                if (!busList.empty()) busList += ",";
                busList += segLaneItr.getRegisterBus().getName();
            }
        if (needDly) {
            actWait = Cosmos::CpuTickTime().time(stime);
            if (needDly && (dbgFlags & 0x2))
            std::cout<<" **** "<<name<<" still busy on "<<busList
                     <<", WaitTime="<<Cosmos::SecondsValue(actWait)
                     <<", TimeOut="<<Cosmos::SecondsValue(timeOut)
                     <<std::endl;
        }
    }
}

//--------------------------------------------------------------------------------
void RuntimeManager::postLoadInitHardware()
{
    _jitterDetLanes.clear();
    _jitterRanLanes.clear();
    _driveStaticLanes.clear();
    _driveLoopLanes.clear();
    _driveLowLanes.clear();
    _driveHiLanes.clear();
    _drivePatLanes.clear();

    _compareOffLanes.clear();
    _seqStartedTxLanes.clear();
    _seqStartedRxLanes.clear();
    _cPhyModeRsrcs.clear();

    _bertSyncErrThreshold=3; // reset error count to min supported by HW

    waitForCommitDataRate(); // call this method before any SV3D register read/write

    // Write the TX Disable State Reg to (2) for HKA to go to All Zeros.
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher pushit(hwc, _allHwLanes); // push in the context for other to use.
    for(Core::SegmentRsrcIter segLaneItr(_allHwLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        Core::RegisterBus &rbus(segLaneItr.getRegisterBus());
        reg.setRegisterBus(rbus);
	reg.write(HELIOS::SV3D::PAT_TXDIS_SEL, 0x02); // Write State to AllZeros
	hwc.usDelay() |= getSV3BusyTag(reg, 0).get();
    }

    forceHomeKeepalive(SV3DResourceConverter(_allTxRsrcs), SV3DResourceConverter(_allRxRsrcs)); // Put all Helios lanes into HomeKeepAlive
}

//--------------------------------------------------------------------------------
RuntimeManager::PatternStore *RuntimeManager::getPatStore(int segId, RuntimeManager::PatType ptype) const
{
    PatStoreTable::const_iterator fItr(_pStoreTable.find(segId));
    if ((fItr != _pStoreTable.end()) && (fItr->second != 0)) {
        if (ptype == Rx)  return fItr->second->getRxStorage();
        if (ptype == Tx)  return fItr->second->getTxStorage();
        if (ptype == Seq) return fItr->second->getSeqStorage();
    }
    return 0;
}


// returns the  memory usage for the board which has the least slots available, Also returns that
// boards patSlotsUsed, maxPatternSlots and the segId of that board. 
long long RuntimeManager::getMemoryUsage(int& patSlotsUsed, int& totalPatSlots, int& targetSegId)
{
    long long maxMemoryUsed = 0;
    int maxPatSlotsUsed = 0;
    int minFreeSlots = Num_PatternLocations1024;
    for(PatStoreTable::iterator itr(_pStoreTable.begin()); itr != _pStoreTable.end(); ++itr) {
        int segId = itr->first;
        PatternStore* pstore = itr->second->getTxStorage();
        long long memUsed = pstore->getUsedSize();
        int maxPatSlots = pstore->getMaxPatSlots() -4;
        int slotsUsed = pstore->getPatSlotsUsed();
        int freePatSlots = maxPatSlots - slotsUsed;
        // save the patSlotsUsed and memoryUsed from the board with the minimum number of free slots
        // this is the worst case usage
        if (freePatSlots < minFreeSlots) {
            minFreeSlots = freePatSlots;;
            maxMemoryUsed = memUsed;
            patSlotsUsed = slotsUsed;
            totalPatSlots = maxPatSlots;
            targetSegId = segId;
        }
    }
    return maxMemoryUsed;
 }


std::map<int, long long> RuntimeManager::
getPatSlotSizes(int segId)
{
    std::map<int, long long> slotSizes;
    RuntimeManager::PatternStore* pstr = getPatStore(segId, Tx);
    if (pstr != NULL) {
        slotSizes = pstr->getPatSlotSizes();
    }
    return slotSizes;
}


//--------------------------------------------------------------------------------
void RuntimeManager::clearUserStorage()
{
    waitForCommitDataRate(); // call this method before any SV3D register read/write
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    for(PatStoreTable::iterator itr(_pStoreTable.begin()); itr != _pStoreTable.end(); ++itr) {
        Core::Resource segRsrc(itr->second->getBus().getRsrcId());
        Core::HWContext::ResourcePusher p(hwc, segRsrc);
	    itr->second->stopForInitialization(hwc); // Assure everything is quite before memory access.
    }
    for(PatStoreTable::iterator itr(_pStoreTable.begin()); itr != _pStoreTable.end(); ++itr) {
        Core::Resource segRsrc(itr->second->getBus().getRsrcId());
        Core::HWContext::ResourcePusher p(hwc, segRsrc);
	    itr->second->initializeStorage(hwc);
    }
}

//--------------------------------------------------------------------------------
void RuntimeManager::forceHomeKeepalive(const Core::SitelessHwResource &txLanes, const Core::SitelessHwResource &rxLanes) 
{
    Helios::RuntimeManager::PatType ptype(Seq);

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    waitForCommitDataRate(); // call this method before any SV3D register read/write

    for(Core::SegmentRsrcIter segLaneItr(txLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        Core::RegisterBus &rbus(segLaneItr.getRegisterBus());
        Cosmos::BitMask currMsk(segLaneItr.getCurrIterMask());
        currMsk &= segLaneItr.getOrigSiteAdjMask();
        unsigned int chanMsk(currMsk.extract(rbus.getBaseRsrc()));
        reg.setResource(*segLaneItr);
        reg.write(HELIOS::SV3D::TX_POL_INV,       0); // Set TX to non-invert (normal).
        reg.write(HELIOS::SV3D::PAT_STOP,   chanMsk); // Stop TX  return to default pattern.
        RuntimeManager::PatternStore *pstr(getPatStore(segLaneItr.getRegisterBus().getUid(), ptype));
        pstr->enableTxDriveMask(chanMsk);
        reg.write(HELIOS::SV3D::CFG_TARGT_MSK, pstr->getTxDriveMask());
        reg.write(HELIOS::SV3D::TX_FORCE_ZERO, 1);
        hwc.usDelay() |= getSV3BusyTag(reg, 0).get();
    }

    for(Core::SegmentRsrcIter segLaneItr(rxLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        Core::RegisterBus &rbus(segLaneItr.getRegisterBus());
        Cosmos::BitMask currMsk(segLaneItr.getCurrIterMask());
        currMsk &= segLaneItr.getOrigSiteAdjMask();
        unsigned int chanMsk(currMsk.extract(rbus.getBaseRsrc()));
        reg.setResource(*segLaneItr);
        reg.write(HELIOS::SV3D::RX_POL_INV,       0); // Set RX to non-invert (normal).
        reg.write(HELIOS::SV3D::BRT_STOP,   chanMsk); // Stop Bert
        hwc.usDelay() |= getSV3BusyTag(reg, 0).get();
    }
}

bool RuntimeManager::checkMemoryLicense(const Cosmos::BitMask &rxMemRequest, const Cosmos::BitMask &txMemRequest)
{
    bool status(true);

    int numHsi1xTxLicenses = 0;
    int numHsi1xRxLicenses = 0;
    int numHsi2xTxLicenses = 0;
    int numHsi2xRxLicenses = 0;

    LTXC::Cosmos::BitMask checkedHsi1xTxMemSlots;
    LTXC::Cosmos::BitMask checkedHsi1xRxMemSlots;
    LTXC::Cosmos::BitMask checkedHsi2xTxMemSlots;
    LTXC::Cosmos::BitMask checkedHsi2xRxMemSlots;

    // calculate Licenses for slots that are already loaded
    for(PerInstrTable::const_iterator itr(_instrTable.begin()), etr(_instrTable.end()); itr != etr; ++itr) {
        if (itr->second->getHeliosDriverType() == Hsi1xDriver) {
            if (itr->second->patStoreA().getTxStorage()->getUsedSize() > 0) {
                ++numHsi1xTxLicenses;
                checkedHsi1xTxMemSlots += (itr->first);
            }
            if (itr->second->patStoreA().getRxStorage()->getUsedSize() > 0) {
                ++numHsi1xRxLicenses;
                checkedHsi1xRxMemSlots += (itr->first);
            }
        } else {
            if (itr->second->patStoreA().getTxStorage()->getUsedSize() > 0) {
                ++numHsi2xTxLicenses;
                checkedHsi2xTxMemSlots += (itr->first);
            }
            if (itr->second->patStoreA().getRxStorage()->getUsedSize() > 0) {
                ++numHsi2xRxLicenses;
                checkedHsi2xRxMemSlots += (itr->first);
            }
        }
    }

    // calculate Licenses for requested slots
    LTXC::Cosmos::BitMask::iterator txMemRequestIter = txMemRequest.begin();
    for (; txMemRequestIter!=txMemRequest.end(); ++txMemRequestIter) {
        if ( ! checkedHsi1xTxMemSlots[(*txMemRequestIter)] ) {
            ++numHsi1xTxLicenses;
        }
        if ( ! checkedHsi2xTxMemSlots[(*txMemRequestIter)] ) {
            ++numHsi2xTxLicenses;
        }
    }

    LTXC::Cosmos::BitMask::iterator rxMemRequestIter = rxMemRequest.begin();
    for (; rxMemRequestIter!=rxMemRequest.end(); ++rxMemRequestIter) {
        if ( ! checkedHsi1xRxMemSlots[(*rxMemRequestIter)] ) {
            ++numHsi1xRxLicenses;
        }
        if ( ! checkedHsi2xRxMemSlots[(*rxMemRequestIter)] ) {
            ++numHsi2xRxLicenses;
        }
    }

    HELIOS_DRIVER *heliosHsi1xDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(Hsi1xDriver));
    if (heliosHsi1xDriver) {
        status = heliosHsi1xDriver->CheckLicense("HSI1X-TX-M8G", numHsi1xTxLicenses);
        if (status)
        status = heliosHsi1xDriver->CheckLicense("HSI1X-RX-M1M", numHsi1xRxLicenses);
    }

    HELIOS_DRIVER *heliosHsi2xDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(Hsi2xDriver));
    if (heliosHsi2xDriver) {
        status = heliosHsi2xDriver->CheckLicense("HSI1X-TX-M8G", numHsi2xTxLicenses);
        if (status)
            status = heliosHsi2xDriver->CheckLicense("HSI1X-RX-M1M", numHsi2xRxLicenses);
    }

    return status;
}

//--------------------------------------------------------------------------------
void RuntimeManager::setConnectState(const Core::Resource &rsrc, int state)
{
    Cosmos::Mutex::Lock lock(_mutex);
    if (state == CONNECT_ON) {
        _connPins |= rsrc; // Or in connected resources.
    }
    else  {
        _connPins -= rsrc; // Knock out non-connected resources.

        HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(rsrc));
        Core::Resource txPins(rsrc);
        Core::Resource rxPins(rsrc);
        txPins &= heliosDriver->getHWAttrTX().getTesterBusResource();
        rxPins &= heliosDriver->getHWAttrRX().getTesterBusResource();
        SV3DResourceConverter txLanes(txPins);
        SV3DResourceConverter rxLanes(rxPins);

        _seqStartedTxLanes -= txLanes; // Knock out non-connected Tx lanes.
        _seqStartedRxLanes -= rxLanes; // Knock out non-connected Rx lanes.
        forceHomeKeepalive(txLanes, rxLanes); // Force HKA on disconnect lanes.
    }
}

//--------------------------------------------------------------------------------
void RuntimeManager::setTriggerState(const Core::SitelessHwResource &backplaneLanes, const Core::SitelessHwResource &dutLanes, int state)
{
    Cosmos::Mutex::Lock lock(_mutex);
    if (state == CONNECT_ON) {
        _trigBackplaneLanes += backplaneLanes;
        _trigBackplaneLanes -= dutLanes;
        _trigDutLanes += dutLanes;
        _trigDutLanes -= backplaneLanes;

    }
    else  { // SERDES.DisconnectTrigger() does not pass in type(backplane v dut), remove from pins from both list
        _trigBackplaneLanes -= backplaneLanes;
        _trigBackplaneLanes -= dutLanes; // redundant, usually empty
        _trigDutLanes -= backplaneLanes;
        _trigDutLanes -= dutLanes; // redundant, usually empty
    }
}

//--------------------------------------------------------------------------------

void RuntimeManager::setJitterStartState(
    const Core::SitelessHwResource& jitterDetOffLanes,
    const Core::SitelessHwResource& jitterDetOnLanes, 
    const Core::SitelessHwResource& jitterRanOffLanes,
    const Core::SitelessHwResource& jitterRanOnLanes)
{
    Cosmos::Mutex::Lock lock(_mutex);

    _jitterDetLanes -= jitterDetOffLanes; // Knock out off-jitter rsrcs.
    _jitterDetLanes -= jitterRanOnLanes;  // Knock out random jitter rsrcs.
    _jitterDetLanes -= jitterRanOffLanes; // Knock out off-jitter rsrcs.
    _jitterDetLanes |= jitterDetOnLanes;  // Or in deterministic jitter rsrcs. Need to do this after knock out.
    _jitterRanLanes -= jitterRanOffLanes; // Knock out off-jitter rsrcs.
    _jitterRanLanes -= jitterDetOnLanes;  // Knock out deterministic jitter rsrcs.
    _jitterRanLanes -= jitterDetOffLanes; // Knock out off-jitter rsrcs.
    _jitterRanLanes |= jitterRanOnLanes;  // Or in random jitter rsrcs. Need to do this after knock out.

    Core::SitelessHwResource jitterOnLanes(_jitterDetLanes);
    jitterOnLanes |= _jitterRanLanes;
    Core::SitelessHwResource jitterOffLanes(jitterDetOffLanes);
    jitterOffLanes |= jitterRanOffLanes;

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    waitForCommitDataRate(); // call this method before any SV3D register read/write

    {
        Core::HWContext::ResourcePusher pushit(hwc, jitterOnLanes); // push in the context for other to use.
        Core::SitelessHwResource grpLanes;
        for(Core::SegmentRsrcIter segLaneItr(jitterOnLanes); !segLaneItr.atEnd(); ++segLaneItr) {
            grpLanes.clear();
            for(Helios::TxGroupLaneIter txItr(*segLaneItr); !txItr.atEnd(); ++txItr)
                grpLanes |= txItr->getFirstResourceItem(); // Use HwResource rsrcId, not userpin rsrcId
            
            reg.setResource(grpLanes);
            reg.write(HELIOS::SV3D::TX_JT_START, 0xff); // Start Jitter immediate
            hwc.usDelay() |= getSV3BusyTag(reg, 0).get();
        }
    }

    {
        Core::HWContext::ResourcePusher pushit(hwc, jitterOffLanes); // push in the context for other to use.
        Cosmos::BitMask currMsk; // Build up TxGroupMask for TxLanes to turn off.
        for(Core::SegmentRsrcIter segLaneItr(jitterOffLanes); !segLaneItr.atEnd(); ++segLaneItr) {
	    currMsk.clear();
            for(Helios::TxGroupLaneIter txItr(*segLaneItr); !txItr.atEnd(); ++txItr)
		currMsk += txItr->getFirstResourceItem().getRsrcNum(); // Use HwResource rsrcId, not userpin rsrcId
	    
            Core::RegisterBus &rbus(segLaneItr.getRegisterBus());
	    unsigned int grpMsk(currMsk.extract(rbus.getBaseRsrc()));
	    reg.setRegisterBus(rbus);
	    reg.write(HELIOS::SV3D::TX_JT_STOP, grpMsk); // Stop Jitter injection
	    hwc.usDelay() |= getSV3BusyTag(reg, 0).get();
	}
    }
}

//--------------------------------------------------------------------------------
void RuntimeManager::setDCGainCache (const Core::SitelessHwResource &lanes, int hwValue)
{
    _hwDCGainLaneCache.assign(lanes, hwValue);
}


//--------------------------------------------------------------------------------
const UIntLaneMem &RuntimeManager::getDCGainCache () const
{
    return _hwDCGainLaneCache;
}


//--------------------------------------------------------------------------------
void RuntimeManager::setEqualizationCache (const Core::SitelessHwResource &lanes, int hwValue)
{
    _hwEqualizationLaneCache.assign(lanes, hwValue);
}


//--------------------------------------------------------------------------------
const UIntLaneMem &RuntimeManager::getEqualizationCache () const
{
    return _hwEqualizationLaneCache;
}


//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
// Data Rate control

void RuntimeManager::setDataRate(const Core::SitelessHwResource &lanes, Cosmos::ulong64 data_rate)
{
    Cosmos::Mutex::Lock lock(_mutex);

    // The update and clearing of _patternSetupLanes should not be done here. Currently there
    // is no clean event into the SerDes drivers to notify that the PatternSetup has changed
    // this will need to be updated. HZ 12-20-18

    PatternSetup pat_setup = RunTime.GetActivePatternSetup();
    if (pat_setup.Valid()) {
        // pwt context
        int setup_id = pat_setup.GetIdentifier();
        if (setup_id != _currentPatSetupId) {
            _patternSetupLanes = lanes;
            _currentPatSetupId = setup_id;
        }
        else {
            _patternSetupLanes |= lanes;
        }
    }
    else {
        // dcv context
        _patternSetupLanes |= lanes;
    }

    for(PerInstrTable::const_iterator itr(_instrTable.begin()), etr(_instrTable.end()); itr != etr; ++itr) {
        if (lanes.hasIntersect(SV3DResourceConverter(itr->second->getInstrInfo().getRsrcId())))
        {
            itr->second->setDataRate(data_rate);
        }
    }
}

namespace {
  void readId(Core::Register &reg, unsigned int func, unsigned int nbytes, std::string &id, const char *simVal) {
    if (reg.isSimMode()) {
      if (simVal != 0) id = simVal;
      return;
    }

    Cosmos::ArrayOfInt rdArr((nbytes+3)/sizeof(int));
    reg.dmaRead(func, rdArr); // Read the data from the hw.
    const char *cptr((char*)rdArr.getBuffer());
    id.clear();
    for(int i(0); i<nbytes; ++i)
      if (isprint(cptr[i])) id += cptr[i];
      else break;
  }
}


std::string abName;
int abNumPins =0;


void RuntimeManager::
createSpecialGroups(const Core::InstrumentInfo & instrInfo, bool withRx, bool withBBus)
{

  Core::ResourceManager &rMgr(Core::ResourceManager::Reference());

  Cosmos::BitMask tMsk, rMsk, txMsk, rxMsk, pMsk, nMsk, aMsk, bMsk, brdHSIMsk, brdHeliosMsk, pinMsk;

  // Get the current HELIOS_SV3D resources from the resource group
  LTXC::Core::Resource origHeliosRsrcs(Core::Resource("Helios_SV3D"));                // Current Helios_SV3D Rsc
  Cosmos::BitMask origHeliosResourceMask;
  origHeliosRsrcs.constructMask(origHeliosResourceMask, false);

  LTXC::Core::Resource origHSICommonRsrcs(Core::Resource(Helios::UTL_INSTR_NAME_HSI_COMMON)); // Current HSI_COMMON Rsc 
  Cosmos::BitMask origHSIResourceMask;
  origHSICommonRsrcs.constructMask(origHSIResourceMask, false);

  Cosmos::BitMask HSI1xResourceMask;
  _allHSI1xRsrcs.constructMask(HSI1xResourceMask, false);

  // Create uniquely numbered pre-defined names for resources's.
  //  ** Do the individual Names first so the Resources pick up these names.
  std::string slotName = "Slot";
  slotName += boost::lexical_cast<std::string>(instrInfo.getSlotId());
  std::string txBase = slotName + ".TX_";
  std::string rxBase = slotName + ".RX_";
  std::string laneBase = slotName + ".Lane_";
  // Rsrcs: 0-127, TX_P= 0-31, RX_P= 32-63, TX_N= 64-95, RX_N=96-127

  brdHeliosMsk = 0;
  brdHSIMsk = 0;

  int baseRsrc = instrInfo.getBaseRsrc(); // First name is the User AdapterBoard channel ID.
  for (int idx(0); idx < MAX_SERDES_LANES_PER_BOARD; ++idx) { // Process user resources.
    tMsk = 0; rMsk = 0; pinMsk = 0;
    pinMsk += idx + baseRsrc;
    brdHSIMsk += pinMsk;      // add all the pin channels to the brdHSIMsk (add TX_P rsc)
    
    if (idx < 16 || withBBus) {
        tMsk += idx + baseRsrc; // First name is the User AdapterBoard channel ID.
        txMsk += tMsk; // add to tx channel list
        pMsk += tMsk; // Add to positive Mask.
    }
    rMgr.createResourceGroup(txBase+boost::lexical_cast<std::string>(idx+1)+"_P", tMsk);
    tMsk.shift(MAX_SERDES_LANES_PER_BOARD); // Shift to RX_P position
    pinMsk.shift(MAX_SERDES_LANES_PER_BOARD); // Shift to RX_P position
    brdHSIMsk += pinMsk;      // add all the pin channels to the brdHSIMsk (add RX_P rsc)

    if (withRx) {
        pMsk += tMsk; // Add to positive Mask.
        rxMsk += tMsk; // add to rx channel list
        rMsk = tMsk;
    }
    rMgr.createResourceGroup(rxBase+boost::lexical_cast<std::string>(idx+1)+"_P", rMsk);  // empty mask for rx pins
    tMsk.shift(MAX_SERDES_LANES_PER_BOARD); // Shift to TX_N position
    pinMsk.shift(MAX_SERDES_LANES_PER_BOARD); // Shift to TX_N position
    brdHSIMsk += pinMsk;      // add all the pin channels to the brdHSIMsk (add TX_N rsc)
    if (idx < 16 || withBBus) {
        txMsk += tMsk; // add to tx channel list
        nMsk += tMsk;
    }
    rMgr.createResourceGroup(txBase+boost::lexical_cast<std::string>(idx+1)+"_N", tMsk);
    tMsk.shift(MAX_SERDES_LANES_PER_BOARD); // Shift to RX_N position
    pinMsk.shift(MAX_SERDES_LANES_PER_BOARD); // Shift to RX_N position
    brdHSIMsk += pinMsk;      // add all the pin channels to the brdHSIMsk (add RX_N rsc)
    if (withRx) {
        nMsk += tMsk; // Add to negative Mask.
        rxMsk += tMsk; // add to rx channel list
        rMsk = tMsk;
    }
    rMgr.createResourceGroup(rxBase+boost::lexical_cast<std::string>(idx+1)+"_N", rMsk);  // empty mask for rx pins
  }

  int sv3Base(instrInfo.getBaseRsrc()+MAX_DUTCHANNELS_PER_BOARD);
  // SV3BUSA= Lane1-16, SV3BUSB= Lane17-32

  for (int idx(0); idx < MAX_SERDES_LANES_PER_BOARD; ++idx) { // Process user resources.
      brdHeliosMsk += idx + sv3Base; 
      if (idx < MAX_SERDES_LANES_PER_BOARD/2 || withBBus) {
          tMsk = 0; tMsk += idx + sv3Base; 
          rMgr.createResourceGroup(laneBase+boost::lexical_cast<std::string>(idx+1), tMsk); 
          if (idx < MAX_SERDES_LANES_PER_BOARD/2) aMsk += tMsk; // add to ABus 
          else                                    bMsk += tMsk; // add to ABus 
      }
  }
  rMgr.createResourceGroup(slotName+"_SV3BusA", aMsk); 
  rMgr.createResourceGroup(slotName+"_SV3BusB", bMsk); 

  origHSIResourceMask -= brdHSIMsk;

  tMsk  = txMsk;
  tMsk |= rxMsk;

  Cosmos::BitMask tMskHSI2xAll, txMskHSI2x, rxMskHSI2x,tMskHSIAll, txMskHSIAll, rxMskHSIAll, txPMskHSI2xAll, txNMskHSI2xAll, rxPMskHSI2xAll, rxNMskHSI2xAll;
  tMskHSI2xAll = (origHSIResourceMask + tMsk) - HSI1xResourceMask;
  tMskHSIAll = origHSIResourceMask + tMsk;
  txMskHSIAll = origHSIResourceMask + txMsk;
  rxMskHSIAll  = origHSIResourceMask + rxMsk;
  txPMskHSI2xAll = (origHSIResourceMask + (txMsk & pMsk)) - HSI1xResourceMask;
  txNMskHSI2xAll = (origHSIResourceMask + (txMsk & nMsk)) - HSI1xResourceMask;
  rxPMskHSI2xAll = (origHSIResourceMask + (rxMsk & pMsk)) - HSI1xResourceMask;
  rxNMskHSI2xAll = (origHSIResourceMask + (rxMsk & nMsk)) - HSI1xResourceMask;
  txMskHSI2x = txMskHSIAll - HSI1xResourceMask;
  rxMskHSI2x = rxMskHSIAll - HSI1xResourceMask;

  rMgr.createResourceGroup(Helios::UTL_INSTR_NAME_HSI2x, tMskHSI2xAll);
  rMgr.createResourceGroup(Helios::UTL_INSTR_NAME_HSI_COMMON, tMskHSIAll);
  rMgr.createResourceGroup(Helios::UTL_HWTYPE_HSI_COMMON_TX, txMskHSIAll);
  rMgr.createResourceGroup(Helios::UTL_HWTYPE_HSI_COMMON_RX, rxMskHSIAll);
  rMgr.createResourceGroup("HSI2x_TXP", txPMskHSI2xAll); // Make a Group of all HSI2x TXP channels.
  rMgr.createResourceGroup("HSI2x_RXP", rxPMskHSI2xAll); // Make a Group of all HSI2x RXP channels.
  rMgr.createResourceGroup("HSI2x_TXN", txNMskHSI2xAll); 
  rMgr.createResourceGroup("HSI2x_RXN", rxNMskHSI2xAll);     
  
  rMgr.createResourceGroup(Helios::UTL_HWTYPE_HSI2x_TX, txMskHSI2x);
  rMgr.createResourceGroup(Helios::UTL_HWTYPE_HSI2x_RX, rxMskHSI2x);
  rMgr.createResourceGroup(Helios::UTL_HWTYPE_HSI2x_PGEN_TX, txMskHSI2x);
  rMgr.createResourceGroup(Helios::UTL_HWTYPE_HSI2x_PGEN_RX, rxMskHSI2x);


    
  tMsk  = aMsk;
  tMsk |= bMsk;

  origHeliosResourceMask -= brdHeliosMsk;
  Cosmos::BitMask ABMsk;
  ABMsk = origHeliosResourceMask+tMsk;
  rMgr.createResourceGroup("Helios_SV3D", ABMsk);
}


// Switch the firmware to the requested target type, if neededb
void RuntimeManager::switchSV3DType (Core::Register &reg, PerInstrumentInfo *instInfo, SV3DType targetType, bool& comboFirmware, bool& firmwareSwitched)
{
    comboFirmware = true;
    firmwareSwitched = false;
    reg.setRegisterBus(instInfo->getBusA()); 
    
    // read the firmware rev, only try to switch if the rev is > 0
    int fwRev = 0;
    std::string fwStr;
    readId(reg, 0x0202, 24, fwStr, "HW000004FW000000SW000005");
    std::string FWRevName(fwStr.substr(14,2));
    if (!FWRevName.empty())
        fwRev = atoi(FWRevName.c_str());
    if (fwRev > 0) {
        
        // switch the firmware based on the targetType
        // read the current personality type
        std::string cName;
        unsigned ctype = 9;
        readId(reg, 0x0208, 24, cName, "FWIESPSV3D11A006");
        if (cName.empty() == false) {
            std::string typeName(cName.substr(10,2));
            if (!typeName.empty())
                ctype = atoi(typeName.c_str());
        }
            
            
        // check to see if we need to switch the firmware or not
        if ((ctype == 11 && targetType == TX32RX24Type) || (ctype == 9 && targetType != TX32RX24Type)) {
            // write comment to switch the firmware
            reg.write(0x2FB, 0);
            if (dbgFlags & 0x2)
                std::cout << "Switch to type " << targetType << " firmware " << std::endl;
            
            firmwareSwitched = true;
        }
    }
    else {
        instInfo-> setSV3dType(TX32RX24Type);
        comboFirmware = false;
    }
}
            
bool RuntimeManager::completeSwitchSV3DType (Core::Register &reg, PerInstrumentInfo *instInfo, SV3DType targetType, bool& specialGroupsUpdated)
{
            
    bool status = false;
    reg.setRegisterBus(instInfo->getBusA()); 


    // verify the firmware switched
    std::string mName;
    unsigned itype = 9;
    readId(reg, 0x0208, 24, mName, "FWIESPSV3D11A006");
    if (mName.empty() == false) {
        std::string typeName(mName.substr(10,2));
        if (!typeName.empty())
            itype = atoi(typeName.c_str());
    }
    if (((targetType == TX32RX24Type && itype == 9) || ((targetType == TX32Type || targetType == TX16Type) && (itype == 11))) || (reg.isSimMode()))
        status = true;
    if (status == false) return status;
        
    if (dbgFlags & 0x2)
        std::cout << "##### completeSwitchSV3DType SV3 name = " << mName << ", current type = " << itype << std::endl;
        
    SV3DType prevType = instInfo-> getSV3dType();
    instInfo-> setSV3dType(targetType);
        
    // modify the special resource groups based on the type
    bool groupsChanged = false;
    switch (targetType) {
    case InitialType:
    case TX32RX24Type:
        if (prevType == TX16Type || prevType == TX32Type) {
            createSpecialGroups(instInfo->getInstrInfo(), true, true);  // true -> add RX resources, true -> add BBus resources
            groupsChanged = true;
        }
        break;
    case TX32Type:
    case TX16Type:
        
        // change the mode for 16 or 32 channels
        if (targetType == TX16Type)
            reg.write(0x2FC, 1);
        else if (targetType == TX32Type) {
            reg.write(0x2FC, 0);
        }
        
        
        // clk commit after swithing channel mode
        reg.write(0x880, 1);
        if (targetType == TX32Type) {
            // write commit to BusA and BusB (using both buses in 32ch mode)
            reg.setRegisterBus(instInfo->getBusB()); 
            reg.write(0x880, 1);
            reg.setRegisterBus(instInfo->getBusA()); 
        }
        
        if (targetType == TX32Type) {
            createSpecialGroups(instInfo->getInstrInfo(), false, true);  // false -> remove RX resource, true -> add BBus resources
            groupsChanged = true;
        }
        else {
            // targetType == TX16Type
            createSpecialGroups(instInfo->getInstrInfo(), false, false);  // false -> remove RX resources, false -> remove BBus resources
            groupsChanged = true;
        }
        break;
    }

    // init SV3D clock
    SV3DSelfReset(instInfo, targetType == TX16Type);

    if (groupsChanged) {
        // update the resources saved resources
        specialGroupsUpdated = true;
    }
            
    return status;         
}

//--------------------------------------------------------------------------------
// force firmware switcb on boards associated with pins 
bool  RuntimeManager::setSV3dType(const utl_IPinML& pins,SV3DType targetType) 

{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register  &reg(hwc.getRegister());

    const LTXC::Core::ResourceId & pinsRsrcID = pins.GetInternalTesterBusResourceId();
    Core::Resource pinRsrc(pinsRsrcID);

    bool comboFirmware = true;
    bool firmwareSwitched = false;
    std::map<int, bool> containsComboFirmware;

    for(PerInstrTable::const_iterator itr(_instrTable.begin()), etr(_instrTable.end()); itr != etr; ++itr )    {
        PerInstrumentInfo *info(itr->second);
        int slotId = itr->first;
        Core::Resource brdRsrc(info->getInstrInfo().getRsrcId());
        if (brdRsrc.hasIntersect (pinRsrc)) {
            // modify the firmware for this PerInstrumentInfo class
            bool switched = false;  // did we switch the firmware for this board
            switchSV3DType(reg, info, targetType, comboFirmware, switched);
            if (switched)
                firmwareSwitched = true;
            containsComboFirmware[slotId] = comboFirmware;
        }
        else
            containsComboFirmware[slotId] = false;
    }

    if (firmwareSwitched) {
        // wait for firmware to switch to complete
        hwc.usDelay().wait(5000000);
    }

    // Verify the change and update resources if required.
    bool bstatus = true;
    bool specialGroupsUpdated = false;
    for(PerInstrTable::const_iterator itr(_instrTable.begin()), etr(_instrTable.end()); itr != etr && bstatus == true; ++itr )    {
        PerInstrumentInfo *info(itr->second);
        int slotId = itr->first;
        if (containsComboFirmware[slotId]) {
            bstatus = completeSwitchSV3DType(reg, info, targetType, specialGroupsUpdated);
        }
    }

    UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
    if (!abName.empty() && specialGroupsUpdated) {
        ab.UpdateResourceCache();
        _allHwLanes = (Core::Resource("Helios_SV3D"));
        clearUserStorage();
    }


    return bstatus;
}
        

////////////

bool RuntimeManager::reflashComboSV3d(const utl_IPinML& pins)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register  &reg(hwc.getRegister());

    const LTXC::Core::ResourceId & pinsRsrcID = pins.GetInternalTesterBusResourceId();
    Core::Resource pinRsrc(pinsRsrcID);

    bool firmwareReflashed = false;

    for(PerInstrTable::const_iterator itr(_instrTable.begin()), etr(_instrTable.end()); itr != etr; ++itr )    {
        PerInstrumentInfo *info(itr->second);
        int slotId = itr->first;
        Core::Resource brdRsrc(info->getInstrInfo().getRsrcId());
        if (brdRsrc.hasIntersect (pinRsrc)) {

            // reflash the firmware for this PerInstrumentInfo class
            reg.setRegisterBus(info->getBusA()); 
   
            // read the firmware rev, only try to reflash if the rev is > 0
            int fwRev = 0;
            std::string fwStr;
            readId(reg, 0x0202, 24, fwStr, "HW000004FW000000SW000005");
            std::string FWRevName(fwStr.substr(14,2));
            if (!FWRevName.empty())
                fwRev = atoi(FWRevName.c_str());

            if (fwRev > 0) {
                // write command to reflash the firmware
                reg.write(0x2FA, 0);
                firmwareReflashed = true;
            }
        }
    }

    if (firmwareReflashed) {
        // wait for firmware reflash to complete
        hwc.usDelay().wait(5000000);
    }
    return firmwareReflashed;
}

bool RuntimeManager::dumpSV3dType(const utl_IPinML& pins)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register  &reg(hwc.getRegister());

    const LTXC::Core::ResourceId & pinsRsrcID = pins.GetInternalTesterBusResourceId();
    Core::Resource pinRsrc(pinsRsrcID);

    bool personalityValid = false;

    for(PerInstrTable::const_iterator itr(_instrTable.begin()), etr(_instrTable.end()); itr != etr; ++itr )    {
        PerInstrumentInfo *info(itr->second);
        int slotId = itr->first;
        Core::Resource brdRsrc(info->getInstrInfo().getRsrcId());
        if (brdRsrc.hasIntersect (pinRsrc)) {

            reg.setRegisterBus(info->getBusA()); 
            // read the firmware personality
            std::string mName;
            readId(reg, 0x0208, 24, mName, "FWIESPSV3D11A006");
            if (mName.empty() == false) {
                std::cout << "dumpSV3dType: current SV3D Personality " << mName << std::endl;
                personalityValid = true;
            }
            else
                std::cout << "SV3D Personality: empty" << std::endl;
        }
    }

    return personalityValid;
}

void RuntimeManager::SV3DSelfReset(const utl_IPinML& pins)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register  &reg(hwc.getRegister());

    const LTXC::Core::ResourceId & pinsRsrcID = pins.GetInternalTesterBusResourceId();
    Core::Resource pinRsrc(pinsRsrcID);

    for(PerInstrTable::const_iterator itr(_instrTable.begin()), etr(_instrTable.end()); itr != etr; ++itr )    {
        PerInstrumentInfo *info(itr->second);
        int slotId = itr->first;
        Core::Resource brdRsrc(info->getInstrInfo().getRsrcId());
        if (brdRsrc.hasIntersect (pinRsrc)) {
            SV3DSelfReset(info, false);
        }
    }
}

bool RuntimeManager::
containsComboFirmware()
{
    bool containsCombo = false; 

    // find the first board that has combo firmware (by definition, if all HSI2x boards in the system will be combo or not
    // there will not be a mixture of boards in the system
    for(PerInstrTable::const_iterator itr(_instrTable.begin()), etr(_instrTable.end()); itr != etr && containsCombo==false; ++itr )    {
        PerInstrumentInfo *info(itr->second);
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register  &reg(hwc.getRegister());
        reg.setRegisterBus(info->getBusA()); 
    
        int fwRev = 0;
        std::string fwStr;
        readId(reg, 0x0202, 24, fwStr, "HW000004FW000000SW000005");
        std::string FWRevName(fwStr.substr(14,2));
        if (!FWRevName.empty())
            fwRev = atoi(FWRevName.c_str());
        if (fwRev > 0)  
            containsCombo = true;
    }
    return containsCombo;
}


//--------------------------------------------------------------------------------
// notification of adapterboard change
void RuntimeManager::adapterboardChange()
{

    bool initialAdapterBoard = false;
    UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
    if (abName.empty()) {
        initialAdapterBoard = true;
        abName = std::string((const char*)ab.GetName());
        abNumPins = ab.GetNumberOfPins();
    }
    if (initialAdapterBoard == false) {
        // adapterboard was modified from the original load
        std::string curAdName = std::string((const char*)ab.GetName());
        int curAdNumPins = ab.GetNumberOfPins();
        if (abName == curAdName && abNumPins == curAdNumPins) return;
        abName = curAdName;
        abNumPins = curAdNumPins;
    }
    
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register  &reg(hwc.getRegister());

    // get the SV3DType based on the current adapterboard
    SV3DType targetType = TX32RX24Type;

    const UTL::PinML &allPins = ab.GetPinList();
    SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
    utl_IPinML iPins = UTL_GetInternalPinML(allPins);
    std::string rescName = std::string("PinML");
    Core::Resource allRsrcs(rescName+boost::lexical_cast<std::string>(iPins.GetPgid()));
    Core::Resource rxRsrcs = allRsrcs;
    
    rxRsrcs &= _allRxRsrcs;

    // clear any pending DataRate changes
    Cosmos::Mutex::Lock lock(_mutex);
    bool bstatus = true;
    bool firmwareSwitched = false;
    std::map<int, SV3DType> targetTypePerSlot;
    std::map<int, bool> containsComboFirmware;
    
    // do firmware switch for all boards that need it based on the adapterboard

    for(PerInstrTable::const_iterator itr(_instrTable.begin()), etr(_instrTable.end()); itr != etr && bstatus == true; ++itr)    {
        PerInstrumentInfo *info(itr->second);
        int slotId = itr->first;

        // clear any pending DataRate changes
        info->clearStagedDataRate();
        
        // check to see if the firmware needs to be changed based on the pins in the adapterboard

        Core::Resource brdRsrc(info->getInstrInfo().getRsrcId());
        targetType = TX32RX24Type;
        // check if there are any resources from the adapterboard used on this board
        if (brdRsrc.hasIntersect(allRsrcs) == true) {

            if (rxRsrcs.empty() == false && brdRsrc.hasIntersect(rxRsrcs)) {
                // adapterboard has RX pins, and some of the RX pins are on this board
                targetType = TX32RX24Type;
            }
            else {
                Core::Resource txRsrcs = allRsrcs;
                // check for BBus pios
                txRsrcs &= info->getTxBbusRsrcs();
                if (txRsrcs.empty())
                    targetType = TX16Type;
                else
                    targetType = TX32Type;
            }
        }

        bool comboFirmware = true;
        bool switched = false;
        switchSV3DType(reg, info, targetType, comboFirmware, switched);
        if (switched)
            firmwareSwitched = true;

        containsComboFirmware[slotId] = comboFirmware;
        if (comboFirmware == false)
            targetTypePerSlot[slotId] = TX32RX24Type;
        else 
            targetTypePerSlot[slotId] = targetType;

    }


    if (firmwareSwitched) {
        // wait for firmware to switch to complete
        hwc.usDelay().wait(5000000);
    }


    bool specialGroupsUpdated = false;

    // verify the change and update resources if required
    for(PerInstrTable::const_iterator itr(_instrTable.begin()), etr(_instrTable.end()); itr != etr && bstatus == true; ++itr)    {
        PerInstrumentInfo *info(itr->second);
        int slotId = itr->first;

        Core::Resource brdRsrc(info->getInstrInfo().getRsrcId());
        // check if there are any resources from the adapterboard used on this board
        if (brdRsrc.hasIntersect(allRsrcs) == true) {
            if (containsComboFirmware[slotId]) {
                SV3DType targetType = targetTypePerSlot[slotId];
                bstatus = completeSwitchSV3DType(reg, info, targetType, specialGroupsUpdated);
        
                if (bstatus == false) {
                    std::stringstream errDetail;
                    HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(itr->second->getHeliosDriverType()));
                    errDetail << "Internal error - Cannot switch the firmware  << ""\" in " << (heliosDriver->GetDriverName()) << " instrument.";
                    UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errDetail.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return;
                }
            }
        }
    }

    // clear fixture calibration support structures
    clearFixtureCalibration();

    if (specialGroupsUpdated) {
        ab.UpdateResourceCache();
        _allHwLanes = (Core::Resource("Helios_SV3D"));
        clearUserStorage();
    }

}

//--------------------------------------------------------------------------------
// clock initialization needed when switching personality
void RuntimeManager::SV3DSelfReset(PerInstrumentInfo *instInfo, bool tx16Mode)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    Core::Instrument::InstrModList modList = instInfo->getInstrInfo().getInstr().getModules();

    for(Core::Instrument::InstrModList::iterator modIter(modList.begin()), modEnd(modList.end()); modIter != modEnd; ++modIter) {
        Core::InstrumentModule *mod((*modIter));
        if ((mod->getName()).find("HSI1PG") != std::string::npos) {
            SV3DModule *sv3dMod = (SV3DModule*)mod;
            sv3dMod->selfReset(hwc, tx16Mode);
        }
    }
    instInfo->clearStagedDataRate();
}


//--------------------------------------------------------------------------------
void RuntimeManager::commitDataRate()
{
    if (! checkSpeedLicense() )
        return; 

    Cosmos::Mutex::Lock lock(_mutex);

    // Find the boards whose dataRate is going to change
    Core::SitelessHwResource activeLanes;
    for(PerInstrTable::const_iterator itr(_instrTable.begin()), etr(_instrTable.end()); itr != etr; ++itr) {
        PerInstrumentInfo *info(itr->second);
        SV3DType type =  info->getSV3dType();
        if (info->needToActivateDataRate()) {
            activeLanes |= info->getBusA().getRsrcId();
            if (type == TX32RX24Type || type == TX32Type) 
                activeLanes |= info->getBusB().getRsrcId();
        }
    }

    if (activeLanes.empty()) 
        return;  

    if (! _commitDataRateLanes.empty()) 
        waitForCommitDataRate();  // wait for previous commit to complete  

    // Stop any sequences still running on affected boards // TO_DO_KK what if one of the InActiveSites have pins on affected boards
    for(int i(_activeSeqs.size()); --i >= 0; )
        if ( (_activeSeqs[i] != 0) && (! activeLanes.isAndEmpty(SV3DResourceConverter(_activeSeqs[i]->getPins().GetFilteredTesterBusResource()))) )
            stopSequence(_activeSeqs[i]);        

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register  &reg(hwc.getRegister());

    Cosmos::CpuTickTime tag1;
    activeLanes.clear();
    for(PerInstrTable::const_iterator itr(_instrTable.begin()), etr(_instrTable.end()); itr != etr; ++itr) {
        PerInstrumentInfo *info(itr->second);
        if (info->needToActivateDataRate()) {
            Cosmos::ulong64 dataRate(info->activateDataRate());// get and update active DataRate.
            reg.setRegisterBus(info->getBusA());  // Program section A, lanes 1-16
            // Progam new dataRate, write sequence A>B
            reg.write64(HELIOS::SV3D::SYS_DATA_RATE, dataRate);
            SV3DType type =  info->getSV3dType();
            if (type == TX32RX24Type || type == TX32Type) {
                reg.setRegisterBus(info->getBusB()); //    then section B, lanes 17-32
                reg.write64(HELIOS::SV3D::SYS_DATA_RATE, dataRate);
                reg.write  (HELIOS::SV3D::DCV_HSTAT_CLR, 0x6);  // Clear the clk errs before a new commit
            }
            reg.setRegisterBus(info->getBusA());  // Program section A, lanes 1-16
            reg.write  (HELIOS::SV3D::DCV_HSTAT_CLR, 0x6);  // Clear the clk errs before a new commit
            // Ready to commit, write sequence A>B
            reg.write  (HELIOS::SV3D::CLK_CMT_CHG, 0);

            if (type == TX32RX24Type || type == TX32Type) {
                reg.setRegisterBus(info->getBusB()); //    then section B, lanes 17-32
                reg.write  (HELIOS::SV3D::CLK_CMT_CHG, 0);
                hwc.usDelay() |= getSV3BusyTag(reg, 0).get(); // Busy flag is instr global (both BusA & BusB)
            }
            activeLanes |= info->getBusA().getRsrcId();
            if (type == TX32RX24Type || type == TX32Type) {
                activeLanes |= info->getBusB().getRsrcId();
            }
            // reset clock lock status
            info->setClockLockStatus(true);
        }
    }
    _commitDataRateLanes = activeLanes;
}

//--------------------------------------------------------------------------------
void RuntimeManager::waitForCommitDataRate()
{
    Cosmos::Mutex::Lock lock(_mutex);

    if (_commitDataRateLanes.empty()) 
        return;  // no commit in-progress  

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register  &reg(hwc.getRegister());

    Cosmos::CpuTickTime tag1;
    Core::HWContext::ResourcePusher pushit(hwc, _commitDataRateLanes);
        waitForBusy(hwc,60.0,"ClockCommit"); // Wait for 1 upto 1 minute for period to lock in before proceeding.
        double chgTime(Cosmos::CpuTickTime().time(tag1));
        if ((chgTime > 1.0) && (dbgFlags & 0x2))
        std::cout<<" ClockCommit:"<<" ProgTime:"<<Cosmos::SecondsValue(chgTime)
                 <<std::endl;

        // read and cache period lock status
    for(Core::SegmentRsrcIter segLaneItr(_commitDataRateLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        PerInstrTable::const_iterator itr(_instrTable.find(segLaneItr.getSlotId()));
        if (itr == _instrTable.end()) continue;  // Should never happen, but crash protect.
        PerInstrumentInfo *info(itr->second);
        
        SV3DType   type =  info->getSV3dType();

        const Core::ResourceItem &rItm(segLaneItr.getFirstResourceItem());
        reg.setResource(rItm);
        unsigned int hwStat  = reg.read(HELIOS::SV3D::DCV_HSTAT);
        if ((hwStat & 0x2) || (hwStat & 0x4) )
            itr->second->setClockLockStatus(false);
        unsigned int txDataRatio  = reg.read(HELIOS::SV3D::PAT_RATIO_RD);
        itr->second->setTxDataRatio(txDataRatio);
        if (type == TX32RX24Type) {
            unsigned int rxDataRatio  = reg.read(HELIOS::SV3D::RX_RATIO_RD);
            itr->second->setRxDataRatio(rxDataRatio);

            // After a clock commit the SV3D module resets the RX Equalization and the
            // RX DCGain values. The following code restores those values
            Helios::HelperMethods::writeUIntRMem(hwc, _hwEqualizationLaneCache, HELIOS::SV3D::RX_EQ_CTRL);
            Helios::HelperMethods::writeUIntRMem(hwc, _hwDCGainLaneCache,       HELIOS::SV3D::RX_EQ_DCGAIN);
        }
        if ( hwc.isSimMode()) {itr->second->setRxDataRatio(2); };  // KK_ToDo: set Tx/Rx DataRatio in Simulator

        if (dutTestMode < 0) {
        for(Core::SegmentRsrcIter segLaneItr(_commitDataRateLanes); !segLaneItr.atEnd(); ++segLaneItr) {
            reg.setRegisterBus(segLaneItr.getRegisterBus());
                reg.write(HELIOS::SV3D::DCV_LPBK_EN, 0xffff);  // Put in RX loopback mode
                hwc.usDelay() |= getSV3BusyTag(reg, 0).get();
            }
        }

    }


    //--------------------------------------------------------------------------------
    // Update the fixture calibration settings (affected due to data-rate change, thus a decimationLSB change)
    resolveFixtureCalibration();

    // Reset the lane-to-lane delay values (coarse and fine) to their default state after a clock-commit
    // This needs to performed after the data-ratio is set
    //
    // TX_CRS_DELAY & TX_FIN_DELAY require a double write for calibration values to take effect. The first write
    // will be to the max user delay. The second write will be to their default values + fixture calibration 
    // offset values

    //--------------------------------------------------------------------------------
    // Coarse Delay (first "dummy" write)
    UIntLaneMem coarseDelaySteps;
    coarseDelaySteps.assign(_commitDataRateLanes, HELIOS_COARSE_DELAY_MIN);                  // set to max user delay for the first write (register is negated; thus using HELIOS_COARSE_DELAY_**MIN** value)
    Helios::HelperMethods::writeUIntRMem(hwc, coarseDelaySteps, HELIOS::SV3D::TX_CRS_DELAY); // First write (1:2)

    //--------------------------------------------------------------------------------
    // Coarse Delay (second write with fixture calibration factors applied)
    coarseDelaySteps.clear();
    applyFixtureCalibration (CoarseDelay, _commitDataRateLanes, HELIOS_COARSE_DELAY_USER_DEFAULT, coarseDelaySteps);
    Helios::HelperMethods::writeUIntRMem(hwc, coarseDelaySteps, HELIOS::SV3D::TX_CRS_DELAY); // Second write (2:2)

    //--------------------------------------------------------------------------------
    // Fine Delay (first "dummy" write)
    Core::SitelessHwResource activeGrpLanes;
    for(Helios::TxGroupLaneIter txLaneIter(_commitDataRateLanes); !txLaneIter.atEnd(); ++txLaneIter) {
        Core::SitelessHwResource tmp;
        txLaneIter.getGroupRsrc(tmp);
        activeGrpLanes |= tmp;
    }
    UIntLaneMem fineDelayValue;
    fineDelayValue.assign(activeGrpLanes, HELIOS_FINE_DELAY_MAX);                            // set to max user delay for the first write
    Core::HWContext::ResourcePusher pushit_1(hwc, activeGrpLanes);
    Helios::HelperMethods::writeUIntRMem(hwc, fineDelayValue, HELIOS::SV3D::TX_FIN_DELAY);   // First write (1:2)
    
    //--------------------------------------------------------------------------------
    // Fine Delay (second write to fine with fixture calibration factors applied)
    fineDelayValue.clear();
    applyFixtureCalibration (FineDelay, activeGrpLanes, HELIOS_FINE_DELAY_USER_DEFAULT, fineDelayValue);
    for (Core::SegmentRsrcIter segLaneItr(activeGrpLanes); !segLaneItr.atEnd(); ++segLaneItr) {  // Second write (2:2)
        for(UIntLaneMem::iterator tpItr(fineDelayValue.findPerValue(*segLaneItr)); !tpItr.atEnd(); ++tpItr) {
            reg.setResource (tpItr.getResource());
            reg.write (HELIOS::SV3D::TX_FIN_DELAY, (int)tpItr.data());
        }
    }
    // Note, the for-loop above was used vs: "Helios::HelperMethods::writeUIntRMem(hwc, fineDelayValue, HELIOS::SV3D::TX_FIN_DELAY);"
    // Using writeUIntRMem on the TxGroup lanes causes AckErrors

    _commitDataRateLanes.clear(); // clear cache

    // After a clock commit the SV3D module resets the Polariy invert register, the setDriveMode
    // call restores thje values that were set originally
    setDriveMode(_driveLowLanes, _driveHiLanes, _drivePatLanes, _driveLoopLanes);


}

//--------------------------------------------------------------------------------
// Lane-to-lane skew control
void RuntimeManager::setDriveOffset (const utl_IPinML& ipins, const FloatM1D& value)
{
    // convert the value into two components (coarse and fine)
    // write the two components to hardware

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    SV3DResourceConverter lanes(ipins.GetFilteredTesterBusResource());
    Cosmos::ulong64 dataRate = 0;
    double decimationLsb = 0.0;
    bool isScalar = true;

    waitForCommitDataRate(); // call this method before obtaining the data-rate or decimation rate

    if (value.GetDataConfig() == SV_SCALAR_S) {
        // if the user value is scalar, check to ensure the instrument 
        // data rates are also scalar
        for (Core::SegmentRsrcIter segLaneItr(lanes); !segLaneItr.atEnd(); ++segLaneItr) {
            PerInstrTable::const_iterator itr(_instrTable.find(segLaneItr.getSlotId()));
            if (itr == _instrTable.end()) continue;  // Should never happen, but crash protect.
            if (dataRate == 0) {
                dataRate = itr->second->getDataRate() / 10;  // PerInstrTable stores dataRate as dataRate*10
                decimationLsb = itr->second->getDecimationLsb();
            }
            else {
                if (dataRate != itr->second->getDataRate() / 10) {
                    isScalar = false;
                    break;
                }
            }
        }
    }
    else {
        isScalar = false;
    }

    if (isScalar == true) {
        double timingValue (value.GetScalarValue());
        TXOffsetConverter cvt(decimationLsb);
        unsigned int hwDelaySteps = cvt.getHwVal(timingValue);

        UIntLaneMem coarseDelaySteps;
        applyFixtureCalibration (CoarseDelay, lanes, hwDelaySteps, coarseDelaySteps);
        Core::HWContext::ResourcePusher pushit(hwc, lanes);
        Helios::HelperMethods::writeUIntRMem(hwc, coarseDelaySteps, HELIOS::SV3D::TX_CRS_DELAY);
    }
    else {
        utl_IPinMLIter pinIter;
        utl_IRFloatM1DIter valueIter(value, pinIter);
        std::map<Core::SitelessHwResource, unsigned int> hwDelaySteps;

        for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
            const Core::SitelessHwResource lane(SV3DResourceConverter(pinIter->GetTesterBusResourceItem()));
            PerInstrTable::const_iterator perInstrTableIter(_instrTable.find(lane.getSlotId()));
            if (perInstrTableIter == _instrTable.end()) continue;  // Should never happen, but crash protect.
            decimationLsb = perInstrTableIter->second->getDecimationLsb();

            TXOffsetConverter cvt(decimationLsb);
            unsigned int hwDelayStep = cvt.getHwVal(*valueIter);
            hwDelaySteps.insert(std::pair<Core::SitelessHwResource, unsigned int>(lane, hwDelayStep));
        }
        UIntLaneMem coarseDelaySteps;
        applyFixtureCalibration (CoarseDelay, hwDelaySteps, coarseDelaySteps);
        Core::HWContext::ResourcePusher pushit(hwc, lanes);
        Helios::HelperMethods::writeUIntRMem(hwc, coarseDelaySteps, HELIOS::SV3D::TX_CRS_DELAY);
    }
}


//--------------------------------------------------------------------------------
bool RuntimeManager::checkSpeedLicense()
{
    bool status(true);
    int numHsi1xLicenses(0), numHsi2xLicenses(0);

    for(PerInstrTable::const_iterator itr(_instrTable.begin()), etr(_instrTable.end()); itr != etr; ++itr) {
        if (_patternSetupLanes.hasIntersect(SV3DResourceConverter(itr->second->getInstrInfo().getRsrcId()))) {
            
            Cosmos::ulong64 dataRate(itr->second->getDataRate());
            HwSpeedGrade speedGrade(itr->second->getSpeedGrade());

            // check HW license
            if ( !( (dataRate > HwSpeedGradeValue[HwSpeedGrade_8G] && dataRate <= HwSpeedGradeValue[HwSpeedGrade_12p8G] && speedGrade > HwSpeedGrade_8G) ||
                    (dataRate > HwSpeedGradeValue[HwSpeedGrade_4G] && dataRate <= HwSpeedGradeValue[HwSpeedGrade_8G] && speedGrade > HwSpeedGrade_4G) ||
                    (dataRate <= HwSpeedGradeValue[HwSpeedGrade_4G]) ) ) { // Hw min speed grade is 4G
                HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(itr->second->getHeliosDriverType()));
                ostringstream msg;
                msg << "Unable to program the data rate for PatternSetup \"" << RunTime.GetActivePatternSetup().GetName() << "\" for the "; 
                msg << heliosDriver->GetDriverName() << " instrument in slot " << (itr->second->getInstrInfo().getSlotId());
                msg << " due to HW Speed License violation. The PatternSetup is attempting to program the data rate of " << std::fixed << std::setprecision(10) << (dataRate/1e+10);
                msg << " Gbps. However the instrument HW license is limited to " << HwSpeedGradeString[speedGrade] << "."; 
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, msg.str().c_str());
                return false;
            }

            // check SW license
            int numLicenses(0);
            if (dataRate > SwSpeedGradeValue[SwSpeedGrade_8G])
                numLicenses += 3;
            else if (dataRate > SwSpeedGradeValue[SwSpeedGrade_4G])
                numLicenses += 2;
            else if (dataRate > SwSpeedGradeValue[SwSpeedGrade_2G]) // upto 2G is free in SW
                numLicenses += 1;

            if (itr->second->getHeliosDriverType() == Hsi1xDriver)
                numHsi1xLicenses += numLicenses;
            else 
                numHsi2xLicenses += numLicenses;
        }
    }

    HeliosDriverMrg* heliosMrg = HeliosDriverMrg::getInstance();
    if (heliosMrg != NULL) {
        auto* helios1xDriver = heliosMrg->getHeliosDriver(Hsi1xDriver);
        auto* helios2xDriver = heliosMrg->getHeliosDriver(Hsi2xDriver);
    if( helios1xDriver )
        status  = helios1xDriver->CheckLicense("HS-F4G", numHsi1xLicenses);
    else if( helios2xDriver )
        status = helios2xDriver->CheckLicense("HS-F4G", numHsi2xLicenses);
    }
    return status;
}

//--------------------------------------------------------------------------------
void RuntimeManager::getConnected(Core::Resource &rsrc) const
{
    Cosmos::Mutex::Lock lock(_mutex);
    rsrc = _connPins;
}

//--------------------------------------------------------------------------------
void RuntimeManager::setDeterministicJitterStart(const Core::SitelessHwResource &lanes)
{
    Cosmos::Mutex::Lock lock(_mutex);
    Core::SitelessHwResource jitterOnLanes(lanes);
    jitterOnLanes &= _jitterDetLanes;

    if (! jitterOnLanes.any())
        return;

    waitForCommitDataRate(); // call this method before any SV3D register read/write

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, jitterOnLanes); // push in the context for other to use.

    Core::Register &reg(hwc.getRegister());
    Core::SitelessHwResource grpLanes;
    for(Core::SegmentRsrcIter segLaneItr(jitterOnLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        grpLanes.clear();
        for(Helios::TxGroupLaneIter txItr(*segLaneItr); !txItr.atEnd(); ++txItr)
            grpLanes |= txItr->getFirstResourceItem(); // Use HwResource rsrcId, not userpin rsrcId
            
        reg.setResource(grpLanes);
        reg.write(HELIOS::SV3D::TX_JT_START, 0xff); // Start Jitter immediate
        hwc.usDelay() |= getSV3BusyTag(reg, 0).get();
    }
}

//--------------------------------------------------------------------------------
void RuntimeManager::setRandomJitterStart(const Core::SitelessHwResource &lanes)
{
    Cosmos::Mutex::Lock lock(_mutex);
    Core::SitelessHwResource jitterOnLanes(lanes);
    jitterOnLanes &= _jitterRanLanes;

    if (! jitterOnLanes.any())
        return;

    waitForCommitDataRate(); // call this method before any SV3D register read/write

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, jitterOnLanes); // push in the context for other to use.

    Core::Register &reg(hwc.getRegister());
    Core::SitelessHwResource grpLanes;
    for(Core::SegmentRsrcIter segLaneItr(jitterOnLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        grpLanes.clear();
        for(Helios::TxGroupLaneIter txItr(*segLaneItr); !txItr.atEnd(); ++txItr)
            grpLanes |= txItr->getFirstResourceItem(); // Use HwResource rsrcId, not userpin rsrcId
            
        reg.setResource(grpLanes);
        reg.write(HELIOS::SV3D::TX_JT_START, 0xff); // Start Jitter immediate
        hwc.usDelay() |= getSV3BusyTag(reg, 0).get();
    }
}

//--------------------------------------------------------------------------------
const Core::SitelessHwResource & RuntimeManager::getSeqStartedTxLanes() const
{
    Cosmos::Mutex::Lock lock(_mutex);
    return _seqStartedTxLanes;
}

//--------------------------------------------------------------------------------
const Core::SitelessHwResource & RuntimeManager::getSeqStartedRxLanes() const
{
    Cosmos::Mutex::Lock lock(_mutex);
    return _seqStartedRxLanes;
}

//--------------------------------------------------------------------------------
const Core::SitelessHwResource & RuntimeManager::getCompareOffResource() const
{
    Cosmos::Mutex::Lock lock(_mutex);
    return _compareOffLanes;
}

//--------------------------------------------------------------------------------
const Core::SitelessHwResource & RuntimeManager::getLoopbackLanes() const
{
    Cosmos::Mutex::Lock lock(_mutex);
    return _driveLoopLanes;
}

//--------------------------------------------------------------------------------
const Core::SitelessHwResource & RuntimeManager::getCPhyModeResources() const
{
    Cosmos::Mutex::Lock lock(_mutex);
    return _cPhyModeRsrcs;
}

//--------------------------------------------------------------------------------
void RuntimeManager::getTriggerConnectedLanes(Core::Resource &lanes) const
{
    Cosmos::Mutex::Lock lock(_mutex);
    lanes  = _trigBackplaneLanes;
    lanes |= _trigDutLanes;
}

//--------------------------------------------------------------------------------
const Core::Resource & RuntimeManager::getPatternSetupLanes() const
{
    Cosmos::Mutex::Lock lock(_mutex);
    return _patternSetupLanes;
}

//--------------------------------------------------------------------------------
Cosmos::ulong64 RuntimeManager::getDataRate(const Core::ResourceItem &laneItm) const
{
    Cosmos::Mutex::Lock lock(_mutex);
    PerInstrTable::const_iterator itr(_instrTable.find(laneItm.getSlotId()));
    if (itr == _instrTable.end())
        return 0; // No matching instruments (should never happen).

    return itr->second->getDataRate();
}

//--------------------------------------------------------------------------------
FanOutMode RuntimeManager::getFanOutMode(const Core::ResourceItem &laneItm) const
{
    Cosmos::Mutex::Lock lock(_mutex);
    PerInstrTable::const_iterator itr(_instrTable.find(laneItm.getSlotId()));
    if (itr == _instrTable.end())
        return X1Mode; // No matching instruments (should never happen).

    return itr->second->getFanOutMode();
}

//--------------------------------------------------------------------------------
Core::SitelessHwResource RuntimeManager::getFanOutPrimaryRsrc(const Core::ResourceItem& laneItm) const
{
    Cosmos::Mutex::Lock lock(_mutex);
    Core::SitelessHwResource primaryLanes;
    TxGroupTbl groupTable;

    FanOutMode fanOutMode(getFanOutMode(laneItm));
    switch (fanOutMode) {
    case X8Mode: 
        groupTable = _fanOutMode8Table;
        break;
    case X4Mode: 
        groupTable = _fanOutMode4Table;
        break;
    case X2Mode: 
        groupTable = _fanOutMode2Table;
        break;
    default:
        break;
    }

    Core::SitelessHwResource userLane(laneItm);
    bool found(false);
    for(TxGroupTbl::iterator grpItr(groupTable.begin()); (grpItr != groupTable.end()); ++grpItr) {
        SV3DResourceConverter grpLanes(*grpItr); // contains all slot resources for Tx group; assigning to Siteless var removes siteMask;      
        if (userLane.hasIntersect(grpLanes)) {
            // filter resources for slots;  there should be only one slot (since this function is called for ResourceItem)
            for(Core::SlotRsrcIter slotItr(userLane); !slotItr.atEnd(); ++slotItr) {
               grpLanes &= slotItr.getRsrcId();
               primaryLanes = grpLanes.getFirstResourceItem();
               found = true;
               break;
            }
        }
        if (found) break;
    }
    return primaryLanes;
}

//--------------------------------------------------------------------------------
void RuntimeManager::selectSequence (UserSequence *seq)
{
    Cosmos::Mutex::Lock lock(_mutex);
    _selectedSeqs.push_back(seq);
}

//--------------------------------------------------------------------------------
bool RuntimeManager::prepareSequence (bool clearSelectedSeqs)
{
    bool status  = true;
    numImageLoads = 0;
    bool digitalData = false;

    if (dbgFlags & 0x2)
        std::cout << " RuntimeManager::prepareSequence () " << std::endl;

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Cosmos::Mutex::Lock lock(_mutex);

    _currentPrepCount++;
 
    while(!_activeSeqs.empty()) // First clear active list (without memory free).
        _activeSeqs.pop_back();

    Core::SitelessHwResource selectedLanes;
    Core::Resource txRsrc;
    Core::Resource rxRsrc;
    for(int i(_selectedSeqs.size()); --i >= 0; )
        if (_selectedSeqs[i] != 0) {
            selectedLanes |= SV3DResourceConverter(_selectedSeqs[i]->getPins().GetFilteredTesterBusResource());
            txRsrc |= _selectedSeqs[i]->getPins().GetFilteredTesterBusResource();
            rxRsrc |= _selectedSeqs[i]->getPins().GetFilteredTesterBusResource();
            UserSequence* seq = _selectedSeqs[i];
            digitalData = seq->isDigitalData();

        }

    digitalData = false;
    if (digitalData == false)
        selectedLanes -= _driveStaticLanes; // Disable the static lanes.

    selectedLanes -= _driveLoopLanes;   // Disable the loopback lanes. 

    txRsrc &= _allTxRsrcs;
    SV3DResourceConverter txLanes(txRsrc);

    if (digitalData == false)
        txLanes -= _driveStaticLanes; // Disable the static lanes.

    txLanes -= _driveLoopLanes;   // Disable the loopback lanes.
    rxRsrc &= _allRxRsrcs;
    SV3DResourceConverter rxLanes(rxRsrc);
    forceHomeKeepalive(txLanes, rxLanes); // Force affected instruments to Homekeepalive for load process.

    {
        Core::HWContext::ResourcePusher pushit(hwc, selectedLanes); // And push in the context for other to use.
        PatAllocator pat(hwc, _selectedSeqs, clearSelectedSeqs); // Allocator cleans up allocations (& selectSeqs) if on destruction if clearSelectedSeqs = true
        // Handle error returns to support unit-test env which may return from UTL exception handler.
        if (!pat.validateSequences()) return false; // Validate all sequences are good.
        pat.findMemoryUsage();  // Find slot Rx/Tx memory usage.

        if (!checkMemoryLicense(pat.getRxSlots(), pat.getTxSlots())) return false; // Issues exception if hw/license capability exceeded.

        status =  pat.loadPatterns();    // All ok, load all patterns that need loaded.
        if (status == false) return status;

        status = pat.loadSequences();   // Then load all the sequence tables.
        if (status == false) return status;
    } // _selectedSeqs auto-cleared by PatAllocator destructor.
    return status;
}


void RuntimeManager::clearPatSlots(const std::map<int, std::vector<int>>* patSlots, bool overwrite)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    for (std::map<int, std::vector<int>>::const_iterator slotUsageIter = patSlots->begin(); slotUsageIter != patSlots->end(); ++slotUsageIter) {
        int segId = slotUsageIter->first;
        RuntimeManager::PatternStore *pstr = (RuntimeManager::Reference().getPatStore(segId, Tx));
        if (pstr == NULL) return; // prevent crash 

        std::set<int> slotsCleared;
        const std::vector<int> &slotsUsed = slotUsageIter->second;
        for (std::vector<int>::const_iterator piter = slotsUsed.begin(); piter != slotsUsed.end(); ++piter) {
            int slot = *piter;
            if (slot > 0) {
                if (slotsCleared.find(slot) == slotsCleared.end()) {
                    pstr->clearPatSlot(slot, hwc, overwrite);
                    slotsCleared.insert(slot);
                }
            }
        }
    }
}


void RuntimeManager::getPatternSlotsUsed(StringS patternName, std::map<int, std::vector<int>>* patSlots, bool lastEntry)
{
    if (_selectedSeqs.size() == 0) return;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    Core::SitelessHwResource selectedLanes;
    for(int i(_selectedSeqs.size()); --i >= 0; )
        if (_selectedSeqs[i] != 0) {
            selectedLanes |= SV3DResourceConverter(_selectedSeqs[i]->getPins().GetFilteredTesterBusResource());
        }

    selectedLanes -= _driveStaticLanes; // Disable the static lanes.
    selectedLanes -= _driveLoopLanes;   // Disable the loopback lanes. 

    {
        Core::HWContext::ResourcePusher pushit(hwc, selectedLanes); // And push in the context for other to use.
        PatAllocator pat(hwc, _selectedSeqs, lastEntry); // Allocator cleans up allocations (& selectSeqs) on destruction if lastEntry=true.
        StringS targetPatName = patternName;                    
        if (patSlots != NULL && patSlots->size() == 0)
            // slot information needs to be determined
            pat.getPatternSlotsUsed(targetPatName, patSlots);
    }
}
//--------------------------------------------------------------------------------
// Usage Model control


void RuntimeManager::setUsageModel(const Core::SitelessHwResource &lanes, UsageModel usage)

{
    // find the instruments that are used by the spedified lanes and set the usage
    for(PerInstrTable::const_iterator itr(_instrTable.begin()), etr(_instrTable.end()); itr != etr; ++itr) {
        if (lanes.hasIntersect(SV3DResourceConverter(itr->second->getInstrInfo().getRsrcId())))
        {
            itr->second->setUsageModel(usage);
        }
    }
}

UsageModel RuntimeManager::getUsageModel(const Core::SitelessHwResource &lanes)
{
    PerInstrTable::const_iterator itr(_instrTable.find(lanes.getSlotId()));
    if (itr != _instrTable.end())
        return itr->second->getUsageModel();
    return LTXC::Helios::UsageModel::UndefinedUsage;
}

bool RuntimeManager::SerdesUsageModelCheck (const utl_IPinML &ipins)
{
    RuntimeManager &rt_manager = Helios::RuntimeManager::Reference();

    utl_IPinMLIter piter;
    for (piter = ipins.Begin(); !piter.End(); ++piter) {
        const Core::Resource lanes(SV3DResourceConverter(piter->GetTesterBusResourceItem()));
        if (rt_manager.getUsageModel(lanes) != LTXC::Helios::UsageModel::SerdesUsage)
            return false;
    }

    return true;
}

namespace {

const unsigned char LsbMsbSwap[256] = { // LSB order=index to Msb order value.
    0x00, 0x80, 0x40, 0xC0, 0x20, 0xA0, 0x60, 0xE0, 0x10, 0x90, 0x50, 0xD0, 0x30, 0xB0, 0x70, 0xF0,
    0x08, 0x88, 0x48, 0xC8, 0x28, 0xA8, 0x68, 0xE8, 0x18, 0x98, 0x58, 0xD8, 0x38, 0xB8, 0x78, 0xF8,
    0x04, 0x84, 0x44, 0xC4, 0x24, 0xA4, 0x64, 0xE4, 0x14, 0x94, 0x54, 0xD4, 0x34, 0xB4, 0x74, 0xF4,
    0x0C, 0x8C, 0x4C, 0xCC, 0x2C, 0xAC, 0x6C, 0xEC, 0x1C, 0x9C, 0x5C, 0xDC, 0x3C, 0xBC, 0x7C, 0xFC,
    0x02, 0x82, 0x42, 0xC2, 0x22, 0xA2, 0x62, 0xE2, 0x12, 0x92, 0x52, 0xD2, 0x32, 0xB2, 0x72, 0xF2,
    0x0A, 0x8A, 0x4A, 0xCA, 0x2A, 0xAA, 0x6A, 0xEA, 0x1A, 0x9A, 0x5A, 0xDA, 0x3A, 0xBA, 0x7A, 0xFA,
    0x06, 0x86, 0x46, 0xC6, 0x26, 0xA6, 0x66, 0xE6, 0x16, 0x96, 0x56, 0xD6, 0x36, 0xB6, 0x76, 0xF6,
    0x0E, 0x8E, 0x4E, 0xCE, 0x2E, 0xAE, 0x6E, 0xEE, 0x1E, 0x9E, 0x5E, 0xDE, 0x3E, 0xBE, 0x7E, 0xFE,
    0x01, 0x81, 0x41, 0xC1, 0x21, 0xA1, 0x61, 0xE1, 0x11, 0x91, 0x51, 0xD1, 0x31, 0xB1, 0x71, 0xF1,
    0x09, 0x89, 0x49, 0xC9, 0x29, 0xA9, 0x69, 0xE9, 0x19, 0x99, 0x59, 0xD9, 0x39, 0xB9, 0x79, 0xF9,
    0x05, 0x85, 0x45, 0xC5, 0x25, 0xA5, 0x65, 0xE5, 0x15, 0x95, 0x55, 0xD5, 0x35, 0xB5, 0x75, 0xF5,
    0x0D, 0x8D, 0x4D, 0xCD, 0x2D, 0xAD, 0x6D, 0xED, 0x1D, 0x9D, 0x5D, 0xDD, 0x3D, 0xBD, 0x7D, 0xFD,
    0x03, 0x83, 0x43, 0xC3, 0x23, 0xA3, 0x63, 0xE3, 0x13, 0x93, 0x53, 0xD3, 0x33, 0xB3, 0x73, 0xF3,
    0x0B, 0x8B, 0x4B, 0xCB, 0x2B, 0xAB, 0x6B, 0xEB, 0x1B, 0x9B, 0x5B, 0xDB, 0x3B, 0xBB, 0x7B, 0xFB,
    0x07, 0x87, 0x47, 0xC7, 0x27, 0xA7, 0x67, 0xE7, 0x17, 0x97, 0x57, 0xD7, 0x37, 0xB7, 0x77, 0xF7,
    0x0F, 0x8F, 0x4F, 0xCF, 0x2F, 0xAF, 0x6F, 0xEF, 0x1F, 0x9F, 0x5F, 0xDF, 0x3F, 0xBF, 0x7F, 0xFF };

    void swapBits(unsigned int & value)
    {
        union {
            unsigned char  bytes[4];
            unsigned int   word;    
        } origValue;
        
        unsigned int swapped = 0;
        origValue.word = value;
        for (int byteIndex = 0; byteIndex < 4; byteIndex++)
            swapped |= (LsbMsbSwap[origValue.bytes[byteIndex]] << 8*byteIndex);
        value = swapped;
    }
    
}

bool RuntimeManager::
verifyPatternData(StringS PatternName, 
                  const utl_IPinML& pins, 
                  const std::map<int, vector<int>>* patSlotUsage, 
                  const UnsignedM2D& expectData, 
                  const std::map<int,int>* pgidLookup,
                  bool kapPat)
{

    bool verifyStatus = true;
    if (pins.GetNumPins() <= 0) return verifyStatus;
    if (patSlotUsage == NULL || pgidLookup == NULL)  return false;

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource allPinsRsrc(pins.GetFilteredTesterBusResource());
    Core::Register &reg(hwc.getRegister());
    const UnsignedS2D& expectedPinData = expectData[SITE_1];

    std::set<int> segsUsed;
    std::set<int> segB;

    SV3DResourceConverter allLanes(allPinsRsrc);
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        const Core::SitelessHwResource &segLanes(*segLaneItr);
        reg.setResource(segLanes); // Read all lanes for each segment.

        int segId = segLaneItr.getRegisterBus().getUid();
        if (segsUsed.find(segId) == segsUsed.end()) {
            segsUsed.insert(segId);
            std::string busName = segLaneItr.currRegisterBus()->getName();
            std::size_t found = busName.find("SV3BusB");
            if (found != std::string::npos)
                segB.insert(segId);
        }
        if (segB.find(segId) != segB.end()) 
            continue;   // cannot read pattern data from BusB, all patter slots are part of segId A in the patSlotMap

        std::map<int, std::vector<int>>::const_iterator segiter = patSlotUsage->find(segId);
        if (segiter != patSlotUsage->end()) {
            const std::vector<int>& slotsUsed = segiter->second;
            int pgid = 0;
            for (std::vector<int>::const_iterator patSlotIter = slotsUsed.begin(); patSlotIter != slotsUsed.end(); patSlotIter++) {
                int patSlot = *patSlotIter;
                if (patSlot != -1) {
                    // read the data in the patSlot, then compare it to the expect data 
                    std::map<int, int>::const_iterator pgidlookupIter = pgidLookup->find(pgid);
                    if (pgidlookupIter != pgidLookup->end()) {
                        int pgidIndex = pgidlookupIter->second;
                        if (pgidIndex >= 0 ) {
                            UTL::UnsignedS1D patSlotData;
                            reg.write(HELIOS::SV3D::CFG_TARGT_MSK, patSlot); // Point to pattern ID.
                            int patSize = reg.read(HELIOS::SV3D::PAT_DATA_LEN);
                            int patSizeWords = (patSize +3) / 4;
                            patSlotData.Resize(patSizeWords);
                            unsigned int* patData = NULL;
                            unsigned int* endData = NULL;
                            patSlotData.GetPointers(patData, endData);
                            hwc.usDelay().wait(100);
            
                            if (patSizeWords <= 0x800) {
                                // read the pattern data in one block
                                Cosmos::ArrayOfInt rdat((int*)patData, patSizeWords, false);
                                reg.dmaRead(HELIOS::SV3D::PAT_DATA_MEM, rdat); // Read the pattern data block
                            }
                            else {
                                reg.write(HELIOS::SV3D::CFG_TARGT_MSK, patSlot); // Set to block mode.
                                for(int tsize(0), wsize(0); tsize < patSizeWords; tsize += wsize) {
                                    hwc.usDelay().wait(100);
                                    wsize = patSizeWords - tsize;
                                    if (wsize > 0x800) wsize = 0x800;
                                    Cosmos::ArrayOfInt rdat((int*)&patData[tsize], wsize, false);
                                    reg.dmaRead(HELIOS::SV3D::PAT_DATA_MEM, rdat); // Read the pattern data block
                                    reg.write(HELIOS::SV3D::CFG_TARGT_MSK, 0x80000000 | patSlot); // Set to block mode.
                                }
                                reg.write(HELIOS::SV3D::CFG_TARGT_MSK, patSlot); // Done writing, disable block mode.    }
                            }
                            
                            for (int index = 0; index < patSizeWords; index++)
                                swapBits(patData[index]);

                            UnsignedS1D expectPData = expectedPinData[pgidIndex];

                            bool dataGood = false;
                            dataGood = (patSlotData == expectPData);
                            if (dataGood == false && kapPat && expectPData.GetSize() != patSlotData.GetSize()) {
                                // kap patterns of 32 vectors are expanded to 64 vectors. Check that the pattern is correct.
                                if (patSlotData[0] == expectPData[0] && patSlotData[1] == expectPData[0])
                                    dataGood = true;
                            }

                            if (dataGood == false) {
                                verifyStatus = false;
                                printf ("Verify Error, Pattern %s,  vector data for segId = %d,  pgid = %d, is not loaded correctly\n", (const char*)PatternName,  segId, pgid);
                                int expectPDataSize = expectPData.GetSize();
                                int patSlotDataSize = patSlotData.GetSize();
                                std::cout << "expectSize = " << expectPDataSize << " hwSize = " << patSlotDataSize << std::endl;
                                if (expectPDataSize == patSlotDataSize) {
                                    for (int dindex = 0; dindex < expectPDataSize; dindex++) {
                                        if (expectPData[dindex] != patSlotData[dindex])
                                            std::cout << "FAIL - expectData[" << dindex << "] = " <<std::hex<< expectPData[dindex] <<std::dec << ", hwdata[" << dindex << "] = " <<std::hex<< patSlotData[dindex] << std::dec << std::endl;
                                    }
                                }
                            }
                        }
                        else {
                            char errMsg[1024];
                            sprintf(errMsg, "Problems encountered in \"VerifyPattern\" invaid pgid (%d).",pgid);
                            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
                        }
                    }
                }
                pgid++;
            }
        }
    }
    return verifyStatus;
}

//--------------------------------------------------------------------------------
void RuntimeManager::deleteSequence (UserSequence *seq)
{
    Cosmos::Mutex::Lock lock(_mutex);
    if (!seq) {
        // Put all started Helios lanes into HomeKeepAlive
        Core::SitelessHwResource txRsrcs;
        for(Core::SlotRsrcIter slotItr(_seqStartedTxLanes); !slotItr.atEnd(); ++slotItr) {
            txRsrcs |= slotItr.getRsrcId();
        }
        SV3DResourceConverter txLanes(txRsrcs);
        _seqStartedTxLanes -= txLanes;  // Knock out from seqStarted Tx lanes.
        txLanes -= _driveStaticLanes;   // Disable the static lanes.
        txLanes -= _driveLoopLanes;     // Disable the loopback lanes.

        Core::SitelessHwResource rxRsrcs;
        for(Core::SlotRsrcIter slotItr(_seqStartedRxLanes); !slotItr.atEnd(); ++slotItr) {
            rxRsrcs |= slotItr.getRsrcId();
        }
        SV3DResourceConverter rxLanes(rxRsrcs);
        _seqStartedRxLanes -= rxLanes;  // Knock out from seqStarted Rx lanes.

        forceHomeKeepalive(txLanes, rxLanes);

        // Null == De-reference all selected and active sequences. They will be deleted.
        while (!_selectedSeqs.empty()) 
            _selectedSeqs.pop_back();
        while (!_activeSeqs.empty())
            _activeSeqs.pop_back(); // Then clear trailing empties.
    } 
    else { 
        // Force homeKeep alive before touching pattern setup.
        Core::Resource txRsrc(seq->getPins().GetFilteredTesterBusResource());
        txRsrc &= _allTxRsrcs;
        SV3DResourceConverter txLanes(txRsrc);
        _seqStartedTxLanes -= txLanes;  // Knock out from seqStarted Tx lanes.
        txLanes -= _driveStaticLanes;   // Disable the static lanes.
        txLanes -= _driveLoopLanes;     // Disable the loopback lanes.
        Core::Resource rxRsrc(seq->getPins().GetFilteredTesterBusResource());
        rxRsrc &= _allRxRsrcs;
        SV3DResourceConverter rxLanes(rxRsrc);
        _seqStartedRxLanes -= rxLanes;  // Knock out from seqStarted Rx lanes.
        forceHomeKeepalive(txLanes, rxLanes);

        // De-reference seq in selected and active lists.  It is going to be deleted.
        for(int i(_selectedSeqs.size()); --i >= 0; )
            if (seq == _selectedSeqs[i]) {
                _selectedSeqs[i] = 0; // Clear from active sequence list.
                while (!_selectedSeqs.empty() && (_selectedSeqs.back() == 0))
                    _selectedSeqs.pop_back(); // Then clear trailing empties.
                break;
            }

        for(int i(_activeSeqs.size()); --i >= 0; )
            if (seq == _activeSeqs[i]) {
                _activeSeqs[i] = 0; // Clear from active sequence list.
                while (!_activeSeqs.empty() && (_activeSeqs.back() == 0))
                    _activeSeqs.pop_back(); // Then clear trailing empties.
                break;
            }
    }
}

//--------------------------------------------------------------------------------
bool RuntimeManager::isSequenceLoaded(UserSequence *seq)
{
    if (!seq) return false;

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Cosmos::Mutex::Lock lock(_mutex);

    SV3DResourceConverter seqLanes(seq->getPins().GetFilteredTesterBusResource());
    seqLanes -= _driveStaticLanes; // Disable the static lanes.
    seqLanes -= _driveLoopLanes;   // Disable the loopback lanes. 

    Core::HWContext::ResourcePusher pushit(hwc, seqLanes); // Push rsrc in the context for load check.
    return seq->isLoaded(hwc);
}

//--------------------------------------------------------------------------------
// checks Fanout mapping for the mode; fill-in startLanes and startLane memory;
// this function is called for each slot with StreamMap contains streams for that slot
bool RuntimeManager::checkFanOutMapping(
    FanOutMode fanOutMode,
    StreamMap &streamMap,
    Core::SitelessHwResource &startLanes,
    Helios::UIntLaneMem &startLaneMemory)
{
    Core::SitelessHwResource usedLanes;
    Core::SitelessHwResource activeLanes;

    TxGroupTbl groupTable;
    switch (fanOutMode) {
    case X8Mode: 
        groupTable = _fanOutMode8Table;
        break;
    case X4Mode: 
        groupTable = _fanOutMode4Table;
        break;
    case X2Mode: 
        groupTable = _fanOutMode2Table;
        break;
    default:
        groupTable = _fanOutMode8Table;  //dummy
        break;
    }
    
    for(StreamMap::iterator streamItr(streamMap.begin()); streamItr != streamMap.end(); ++streamItr) { 
        if (fanOutMode == X1Mode ) {  // for X1Mode, no need to check anything; just fill-in startLanes & startLaneMemory
            startLanes |= streamItr->second;
            startLaneMemory.assign(streamItr->second, streamItr->first);
            continue;
        }

        activeLanes = streamItr->second;           
        if (activeLanes.hasIntersect(usedLanes)) { // used by another stream
            return false;
        }

        for(TxGroupTbl::iterator grpItr(groupTable.begin()); (!activeLanes.empty() && grpItr != groupTable.end()); ++grpItr) {
            Core::SitelessHwResource grpLanes(*grpItr); // contains all slot resources for Tx group, assigning to Siteless var removes siteMask

            if (activeLanes.hasIntersect(grpLanes)) {
                // filter resources for slots;  there should be only one slot (since this function is called for each slot)
                for(Core::SlotRsrcIter slotItr(activeLanes); !slotItr.atEnd(); ++slotItr) { // filter resources for slot used by ActiveSites
                   Core::SitelessHwResource grpLaneForCurrentSlot(grpLanes);
                   grpLaneForCurrentSlot &= slotItr.getRsrcId();

                   startLanes |= grpLaneForCurrentSlot.getFirstResourceItem(); // add primary resource
                   startLaneMemory.assign(grpLaneForCurrentSlot.getFirstResourceItem(), streamItr->first);
                   usedLanes |= grpLaneForCurrentSlot; // add primary and non-primary resources to usedLanes 
                   activeLanes -= grpLaneForCurrentSlot;
                }
            }
        }
    }
    return true;
}

//--------------------------------------------------------------------------------
// prints Fanout mapping error message if checkFanoutMapping() fails;
void RuntimeManager::printFanOutMapError(
    HELIOS_DRIVER *heliosDriver,
    const Core::SitelessHwResource slotLanes,
    const std::string &seqName,
    const utl_IPinML &seqPins,
    Cosmos::ulong64 dataRate,
    StreamMap &streamMap,
    FanOutMode fanOutMode,
    std::set<std::string> &setError,
    std::ostream &detail,
    bool firstError)
{
    static std::map<std::string, Cosmos::BitMask> mapFan;
    static std::map<std::string, std::string> mapFanString;

    if (mapFan.size() <=0) {
        mapFan["FanOutModeX2Stream1"] = Cosmos::BitMask("1,5"); mapFanString["FanOutModeX2Stream1"] = "1:2 Group A";
        mapFan["FanOutModeX2Stream2"] = Cosmos::BitMask("2,6"); mapFanString["FanOutModeX2Stream2"] = "1:2 Group B";
        mapFan["FanOutModeX2Stream3"] = Cosmos::BitMask("3,7"); mapFanString["FanOutModeX2Stream3"] = "1:2 Group C";
        mapFan["FanOutModeX2Stream4"] = Cosmos::BitMask("4,8"); mapFanString["FanOutModeX2Stream4"] = "1:2 Group D";
        mapFan["FanOutModeX2Stream5"] = Cosmos::BitMask("9,11"); mapFanString["FanOutModeX2Stream5"] = "1:2 Group E";
        mapFan["FanOutModeX2Stream6"] = Cosmos::BitMask("10,12"); mapFanString["FanOutModeX2Stream6"] = "1:2 Group F";
        mapFan["FanOutModeX2Stream7"] = Cosmos::BitMask("13,15"); mapFanString["FanOutModeX2Stream7"] = "1:2 Group G";
        mapFan["FanOutModeX2Stream8"] = Cosmos::BitMask("14,16"); mapFanString["FanOutModeX2Stream8"] = "1:2 Group H";
        mapFan["FanOutModeX2Stream9"] = Cosmos::BitMask("17,20"); mapFanString["FanOutModeX2Stream9"] = "1:2 Group I";
        mapFan["FanOutModeX2Stream10"] = Cosmos::BitMask("18,22"); mapFanString["FanOutModeX2Stream10"] = "1:2 Group J";
        mapFan["FanOutModeX2Stream11"] = Cosmos::BitMask("19,23"); mapFanString["FanOutModeX2Stream11"] = "1:2 Group K";
        mapFan["FanOutModeX2Stream12"] = Cosmos::BitMask("21,24"); mapFanString["FanOutModeX2Stream12"] = "1:2 Group L";
        mapFan["FanOutModeX2Stream13"] = Cosmos::BitMask("25,27"); mapFanString["FanOutModeX2Stream13"] = "1:2 Group M";
        mapFan["FanOutModeX2Stream14"] = Cosmos::BitMask("26,28"); mapFanString["FanOutModeX2Stream14"] = "1:2 Group N";
        mapFan["FanOutModeX2Stream15"] = Cosmos::BitMask("29,31"); mapFanString["FanOutModeX2Stream15"] = "1:2 Group O";
        mapFan["FanOutModeX2Stream16"] = Cosmos::BitMask("30,32"); mapFanString["FanOutModeX2Stream16"] = "1:2 Group P";

        mapFan["FanOutModeX4Stream1"] = Cosmos::BitMask("1,5,9,11"); mapFanString["FanOutModeX4Stream1"] = "1:4 Group A";
        mapFan["FanOutModeX4Stream2"] = Cosmos::BitMask("2,6,10,12"); mapFanString["FanOutModeX4Stream2"] = "1:4 Group B";
        mapFan["FanOutModeX4Stream3"] = Cosmos::BitMask("3,7,13,15"); mapFanString["FanOutModeX4Stream3"] = "1:4 Group C";
        mapFan["FanOutModeX4Stream4"] = Cosmos::BitMask("4,8,14,16"); mapFanString["FanOutModeX4Stream4"] = "1:4 Group D";
        mapFan["FanOutModeX4Stream5"] = Cosmos::BitMask("17,20,25,27"); mapFanString["FanOutModeX4Stream5"] = "1:4 Group E";
        mapFan["FanOutModeX4Stream6"] = Cosmos::BitMask("18,22,26,28"); mapFanString["FanOutModeX4Stream6"] = "1:4 Group F";
        mapFan["FanOutModeX4Stream7"] = Cosmos::BitMask("19,23,29,31"); mapFanString["FanOutModeX4Stream7"] = "1:4 Group G";
        mapFan["FanOutModeX4Stream8"] = Cosmos::BitMask("21,24,30,32"); mapFanString["FanOutModeX4Stream8"] = "1:4 Group H";

        mapFan["FanOutModeX8Stream1"] = Cosmos::BitMask("1,5,9,11,17,20,25,27"); mapFanString["FanOutModeX8Stream1"] = "1:8 Group A";
        mapFan["FanOutModeX8Stream2"] = Cosmos::BitMask("2,6,10,12,18,22,26,28"); mapFanString["FanOutModeX8Stream2"] = "1:8 Group B";
        mapFan["FanOutModeX8Stream3"] = Cosmos::BitMask("3,7,13,15,19,23,29,31"); mapFanString["FanOutModeX8Stream3"] = "1:8 Group C";
        mapFan["FanOutModeX8Stream4"] = Cosmos::BitMask("4,8,14,16,21,24,30,32"); mapFanString["FanOutModeX8Stream4"] = "1:8 Group D";
    }

    Core::SitelessHwResource usedLanes;
    Core::SitelessHwResource activeLanes;

    TxGroupTbl groupTable;
    switch (fanOutMode) {
    case X8Mode: 
        groupTable = _fanOutMode8Table;
        break;
    case X4Mode: 
        groupTable = _fanOutMode4Table;
        break;
    case X2Mode: 
        groupTable = _fanOutMode2Table;
        break;
    default:
        groupTable = _fanOutMode8Table;  //dummy
        break;
    }

    std::string errorData[100][7];
    int slot = slotLanes.getSlotId();
    int numEntry(0);
    int streamId(0);
    for(StreamMap::iterator streamItr(streamMap.begin()); streamItr != streamMap.end(); ++streamItr) {        
        activeLanes = streamItr->second;
        activeLanes &= slotLanes;
        for(TxGroupTbl::iterator tblItr(groupTable.begin()); (!activeLanes.empty() && tblItr != groupTable.end()); ++tblItr) {
            if (activeLanes.hasIntersect((*tblItr))) {
                std::stringstream ss; ss << slot;
                errorData[numEntry][0] = ss.str();
                std::stringstream ss1; ss1 << std::fixed << std::setprecision(6) << (dataRate/1e+10) << " Gbps";
                errorData[numEntry][1] = ss1.str(); 
                std::stringstream ss2; ss2 << slot << "-" << streamId;
                errorData[numEntry][2] = ss2.str();
                std::stringstream ss4; ss4 << FanOutModeString[fanOutMode];
                errorData[numEntry][4] = ss4.str();
                std::stringstream ss5; ss5 << mapFanString[tblItr->getName()];
                errorData[numEntry][5] = ss5.str();
                errorData[numEntry][6] = "";

                Core::SitelessHwResource utilLanes(activeLanes);
                utilLanes &= (*tblItr);
                int localEntry = numEntry;
                for(Core::RsrcItemIter rItr(utilLanes); !rItr.atEnd(); ++rItr) {
                    if (localEntry != numEntry) {
                        errorData[localEntry][0] = "";
                        errorData[localEntry][1] = "";
                        errorData[localEntry][2] = "";
                        errorData[localEntry][4] = "";
                        errorData[localEntry][5] = "";
                        errorData[localEntry][6] = "";
                    }
                    const Core::ResourceItem &errLane(rItr.getResourceItem());
                    utl_PinSRec errPin;
                    for(utl_IPinMLIter pItr(seqPins.Begin()); !pItr.End (); ++pItr) {
                        if (SV3DResourceConverter(pItr->GetTesterBusResourceItem()).contains(errLane)) {
                            errPin = *pItr;
                            break;
                        }
                    }

                    std::stringstream ss3; ss3 << errPin.GetBoardChannel();
                    errorData[localEntry][3] = ss3.str();

                    if (usedLanes.hasIntersect(*rItr)) {
                        std::stringstream ss6; ss6 << "*** Error *** Channel ";
                        ss6 << errPin.GetBoardChannel() << " (" << errPin.GetTesterBusResourceItem().getName() << ")"; // user pin name
                        errorData[localEntry][6] = ss6.str(); 

                        std::stringstream warningDetail;
                        warningDetail << "Unable to start the sequence \"" << seqName << "\" on the " << heliosDriver->GetDriverName(); 
                        warningDetail << " instrument.  Channels within a \"Fan-out Group\" can utilize only one pattern stream.  Pin \"";
                        warningDetail << errPin.GetTesterBusResourceItem().getName() << "\", channel " << errPin.GetBoardChannel() << " of slot " << slot;
                        warningDetail << ", violates this rule. Refer to the online documentation for details regarding the ";
                        warningDetail << heliosDriver->GetDriverName() << " Fan-out Modes. See the transcript pad for additional details";
                        UTL_ReportError (UTL_ERR_GENERIC_WARNING, warningDetail.str().c_str());
                    }
                    ++localEntry;
                }

                // update set 
                std::stringstream ss7;
                ss7 << mapFanString[tblItr->getName()] << " Channels are: " << mapFan[tblItr->getName()];
                setError.insert(ss7.str());

                usedLanes |= *tblItr;
                activeLanes -= *tblItr;
                numEntry = localEntry;
                ++numEntry;
            }
        } // for tblItr
        ++streamId;
        if (numEntry >=100) { break; }; // just for code safety
    } // for streamItr

    if (firstError) {
        detail << "Unable to start the sequence \"" << seqName << "\" on the " << (heliosDriver->GetDriverName()); 
        detail << " instrument.  Channels within a \"Fan-out Group\" can utilize only one pattern stream.  The following table identifies the ";
        detail << "channel usage requirements for the sequence. Refer to the online documentation for details regarding the ";
        detail << (heliosDriver->GetDriverName()) << " Fan-out Modes. \n\n";
        detail << "       Programmed       User Pattern   Utilized                  Fan-out\n";
        detail << "Slot   Data Rate        Stream ID      Channels   Fan-out Mode   Channel Group\n";
        detail << "______________________________________________________________________________\n";

    }
    
    for (int ii=0; ii<numEntry; ++ii) {
        detail << std::setw(4) << errorData[ii][0];
        detail << "   " << std::setw(14) << errorData[ii][1];
        detail << "   " << std::setw(6) << errorData[ii][2] << "      ";
        detail << "   " << std::setw(2) << errorData[ii][3] << "      ";
        detail << "   " << std::setw(3) << errorData[ii][4] << "         ";
        detail << "   " << errorData[ii][5] << "  ";
        detail << "   " << errorData[ii][6] << "\n";
    }

    return;
}

//--------------------------------------------------------------------------------
// prints Fanout stream error message if number of stream exceeds supported streams;
void RuntimeManager::printFanOutStreamError(int slot, const std::string &seqName, Cosmos::ulong64 dataRate, int numStreams, FanOutMode fanOutMode, std::ostream &detail, bool firstError)
{
    HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(_instrTable[slot]->getHeliosDriverType()));
    if (firstError) {
        detail << "Unable to start the sequence \"" << seqName << "\". The " << (heliosDriver->GetDriverName()); 
        detail << " instrument supports a limited number of TX pattern streams depending on the programmed data rate. ";
        detail << "The following table identifies pattern stream requirements for the sequence. Refer to the online documentation for details regarding the ";
        detail << (heliosDriver->GetDriverName()) << " Fan-out Modes. \n\n";
        detail << "                                       Maximum          Maximum Number of                    \n";
        detail << "       Programmed                      Data Rate for    Pattern Streams for   Number of User \n";
        detail << "Slot   Data Rate        Fan-out Mode   Fan-out Mode     Fan-out Mode          Pattern Streams\n";
        detail << "_____________________________________________________________________________________________\n";

    }
    detail << std::setw(4) << slot << "   ";
    detail << std::fixed << std::setprecision(6) << (FanOutSpeed[fanOutMode]/1e+10) << " Gbps ";
    detail << "   " << std::setw(3) << FanOutModeString[fanOutMode] << "         ";
    detail << "   " << std::fixed << std::setprecision(6) << (dataRate/1e+10) << " Gbps ";
    detail << "   " << std::setw(2) << FanOutStreams[fanOutMode] << "                 ";
    detail << "   " << std::setw(2) << numStreams << "             ";
    detail << "   *** Error ***\n";

    std::stringstream warningDetail;
    warningDetail << "Unable to start the sequence \"" << seqName << "\". The " << (heliosDriver->GetDriverName()); 
    warningDetail << " instrument supports a maximum of " << FanOutStreams[fanOutMode] << " unique user defined TX pattern streams per instrument when executing ";
    warningDetail << "at data rates of upto " << std::fixed << std::setprecision(6) << (FanOutSpeed[fanOutMode]/1e+10) << " Gbps" << ". The given sequence requires " << numStreams;
    warningDetail << " unique TX pattern streams on the instrument in slot " << slot << "; thus violating the rule. Refer to the online documentation for details"; 
    warningDetail << " regarding the " << (heliosDriver->GetDriverName()) << " Fan-out Modes. See the transcript pad for additional details.";
    UTL_ReportError (UTL_ERR_GENERIC_WARNING, warningDetail.str().c_str());

    return;
}


//--------------------------------------------------------------------------------
void RuntimeManager::startSequence(UserSequence *seq, bool hwTrig)
{
    Cosmos::CpuTickTime sTim0;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register  &reg(hwc.getRegister());

    waitForCommitDataRate(); // call this method before any SV3D register read/write

    // First get the active resources and push into the context for others to use.
    const Core::Resource seqRsrc(seq->getPins().GetFilteredTesterBusResource());
    HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(seqRsrc));

    bool isTx(seqRsrc.hasIntersect(_allTxRsrcs));
    SV3DResourceConverter seqLanes(seqRsrc);
    Core::HWContext::ResourcePusher pushit(hwc, seqLanes); // And push in the context for other to use.

    Cosmos::Mutex::Lock lock(_mutex); // Lock for object and HW 
    _activeSeqs.push_back(seq); // Push onto activeList.

    HwStorage *seqStore(seq->getHwStorage());
    bool isPrbs(seqStore->usesPrbsBuiltin(seqLanes));

    if (!isSequenceLoaded(seq)){ // Verify should have trigger an error.  Print message and return.
        std::cout<< " **** Sequence "<<seq->getName()<<" not loaded, skipping start"<<std::endl;
        return; // Should never get here. Stop/Prepare is needed to preload sequence.
    }

    // Step_1: Pattern Source setup

    Core::SitelessHwResource startLanes;
    if (isTx && !isPrbs) {
        seqLanes -= _driveStaticLanes; // Disable the static lanes. (seqLanes already part of Context).
        seqLanes -= _driveLoopLanes;  // Disable the loopback lanes. (seqLanes already part of Context).

        UIntLaneMem startLaneMemory;
        std::map<int, int> fanOutModeMap;  // <slot, fanOutMode>

        bool fanOutError(false);
        bool fanOutMapError(false);
        std::stringstream fanOutErrorDetail;
        std::stringstream fanOutMapErrorDetail;
        std::set<std::string> setFanOutMapError;

        // determine Fanout mode for each slot in Tx User Patterns.        
        for(Core::SlotRsrcIter slotItr(seqLanes); !slotItr.atEnd(); ++slotItr) {
            // get DataRate for the slot
            Cosmos::ulong64 slotSpeed = _instrTable[slotItr.getSlotId()]->getDataRate();            

            // determine number of dataStreams and rsrcMapping for current slot
            StreamMap streamMap; // map<StreamID, Resource>
            for(Helios::UIntLaneMem::iterator idItr(seqStore->getHwLaneIdMap().findPerValue(*slotItr)); !idItr.atEnd(); ++idItr) {
                streamMap[idItr.data()] = idItr.getResource();
            }

            FanOutMode fanOutMode(X1Mode);

            if (slotSpeed <= FanOutSpeed[X1Mode]) // X1Mode;  No need to check anything, just get Rsrc and RsrcMemory filled-in;
                fanOutMode = X1Mode;
            else if (slotSpeed <= FanOutSpeed[X2Mode])
                fanOutMode = X2Mode;
            else if (slotSpeed <= FanOutSpeed[X4Mode])
                fanOutMode = X4Mode;
            else if (slotSpeed <= FanOutSpeed[X8Mode])
                fanOutMode = X8Mode;
            else  { // should never get here
                std::stringstream errDetail;
                errDetail << "Error starting sequence '"<< (seq->getName()) << "'. Slot=" << (slotItr.getSlotId()) << ", Fanout Error - Data Rate > 12.8G";
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errDetail.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return;
            }

            if (streamMap.size() > FanOutStreams[fanOutMode]) {
                printFanOutStreamError(slotItr.getSlotId(), seq->getName(), slotSpeed, streamMap.size(), fanOutMode, fanOutErrorDetail, !fanOutError);
                fanOutError = true;
                continue;
            } 

            if ( !checkFanOutMapping(fanOutMode, streamMap, startLanes, startLaneMemory) ) {
                printFanOutMapError(
                    heliosDriver,
                    (*slotItr),
                    seq->getName(),
                    seq->getPins(),
                    slotSpeed,
                    streamMap,
                    fanOutMode,
                    setFanOutMapError,
                    fanOutMapErrorDetail,
                    !fanOutMapError);
                fanOutMapError = true;
            }

            fanOutModeMap[slotItr.getSlotId()] = fanOutMode; 

        } // for slotItr

        if (fanOutError || fanOutMapError) {
            if (fanOutError) {
                std::stringstream errorDetail;
                errorDetail << "Unable to start the sequence \"" << seq->getName() << "\". See the transcript pad for additional details.";
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorDetail.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                std::cout << fanOutErrorDetail.str().c_str() << std::endl;
            }
            if (fanOutMapError) {
                std::stringstream errorDetail;
                errorDetail << "Unable to start the sequence \"" << seq->getName() << "\". See the transcript pad for additional details.";
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorDetail.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);

                fanOutMapErrorDetail << "\n";
                for (std::set<std::string>::iterator iter=setFanOutMapError.begin(); iter!=setFanOutMapError.end(); ++iter) {
                    fanOutMapErrorDetail << (*iter) << "\n";
                }
                std::cout << fanOutMapErrorDetail.str().c_str() << std::endl;

            }
            return;
        }
        
        for (std::map<int,int>::iterator fanItr = fanOutModeMap.begin(); fanItr != fanOutModeMap.end(); ++fanItr) {
            PerInstrTable::const_iterator itr(_instrTable.find(fanItr->first));
            if (itr != _instrTable.end()) { 
                PerInstrumentInfo *info(itr->second);
                SV3DType   type =  info->getSV3dType();

                itr->second->setFanOutMode((FanOutMode)fanItr->second); 
                Core::Register  &reg2(hwc.getRegister());
                reg2.setRegisterBus(itr->second->getBusA());  // Fanout Mode, A side register
                reg2.write(HELIOS::SV3D::GBL_TX_FANOUT, fanItr->second);
                if (type == TX32RX24Type || type == TX32Type) {

                    reg2.setRegisterBus(itr->second->getBusB());  // Fanout Mode, A side register
                    reg2.write(HELIOS::SV3D::GBL_TX_FANOUT, fanItr->second);
                }
                hwc.usDelay() |= getSV3BusyTag(reg2, 0).get();
            }

        }

        // Do pattern setup first. (assign SrtreamID for lanes)
        {
            Core::HWContext::ResourcePusher pushit(hwc, startLanes);

            // true -> individual register writes because of timing issue causing ACK errors because of timing issuees
            // this change was made to fix the problem in SPR187161
            HelperMethods::writeUIntRMem(hwc, startLaneMemory, HELIOS::SV3D::TX_PAT_SELCT, true); 
        }
    } // (isTx && !isPrbs)
    else if (isTx) {
        seqLanes -= _driveStaticLanes; // Disable the static lanes. (seqLanes already part of Context).
        seqLanes -= _driveLoopLanes;  // Disable the loopback lanes. (seqLanes already part of Context).

        seqStore->initForStart(hwc, isTx); // Do pattern setup first.

        // set Fanout Mode to default state
        for(Core::SlotRsrcIter slotItr(seqLanes); !slotItr.atEnd(); ++slotItr) {
            PerInstrTable::const_iterator itr(_instrTable.find(slotItr.getSlotId()));
            if (itr != _instrTable.end()) { 
                PerInstrumentInfo *info(itr->second);
                SV3DType   type =  info->getSV3dType();

                itr->second->setFanOutMode((FanOutMode)X1Mode); 
                reg.setRegisterBus(itr->second->getBusA()); // SW Trig TX, A side register
                reg.write(HELIOS::SV3D::GBL_TX_FANOUT, X1Mode);    
                if (type == TX32RX24Type || type == TX32Type) {
                    reg.setRegisterBus(itr->second->getBusB());
                    reg.write(HELIOS::SV3D::GBL_TX_FANOUT, X1Mode);    
                }
                hwc.usDelay() |= getSV3BusyTag(reg, 0).get();
            }
        }
    }
    else {
        seqStore->initForStart(hwc, isTx); // Do pattern setup first.
    }

    // Step_2: Pattern Start setup
    
    bool rxEye(!isTx && (_eyeMaskTest.hasSetup(seqLanes) ||
                         _eyeScanTest.hasSetup(seqLanes)));
    bool rxBitCapture(!isTx && _bitStreamCapture.hasSetup(seqLanes));
    bool rxAnalogCapture(!isTx && _analogCapture.hasSetup(seqLanes));
    bool rxMeasPath (rxEye || rxBitCapture || rxAnalogCapture);
    Cosmos::CpuTickTime sTim1, sTim2(0), sTim3(0), sTim4(0);
    if (isTx) {
        Helios::RuntimeManager::PatType ptype(Seq);
        if (!isPrbs) { // uses Core::SitelessHwResource(startLanes)
            // for Tx with Fanout mode use startLanes which starts only representative channel for the mode
            // e.g. X2Mode, only Ch_1 is started & Ch_5 not started, otherwise Ch_5 will use-up bandwindth even though it is tied to Ch_1
            for(Core::SegmentRsrcIter segLaneItr(startLanes); !segLaneItr.atEnd(); ++segLaneItr) {
                Core::SitelessHwResource sitelessSegLanes(*segLaneItr);
                reg.setResource(sitelessSegLanes);
                reg.write(HELIOS::SV3D::TX_POL_INV,    seqStore->needsInvert(sitelessSegLanes)?1:0);
                reg.write(HELIOS::SV3D::PAT_START_CND, (hwTrig?1:0xff));
                hwc.usDelay() |= getSV3BusyTag(reg, 0).get();
                if (!sTim2.count()) sTim2.tag();
            }
        }
        else { // uses Core::Resource(seqLanes)
            for(Core::SegmentRsrcIter segLaneItr(seqLanes); !segLaneItr.atEnd(); ++segLaneItr) {
                reg.setResource(*segLaneItr);
                reg.write(HELIOS::SV3D::TX_POL_INV,    seqStore->needsInvert(*segLaneItr)?1:0);

                // Lane 1 of module must be included StartCND to trigger prbs generator startup.
                int baseLanes(segLaneItr.getRegisterBus().getBaseRsrc());
                Cosmos::BitMask tmpLanes(segLaneItr.getCurrIterMask()); // Mask to our resources.
                tmpLanes &= segLaneItr.getOrigSiteAdjMask();
                unsigned int rmsk(tmpLanes.extract(baseLanes));
                rmsk |= 1; // Include lane1 to start TX-Prbs generator.
                reg.write(HELIOS::SV3D::CFG_TARGT_MSK, rmsk);
                reg.write(HELIOS::SV3D::PAT_START_CND, (hwTrig?1:0xff));
                hwc.usDelay() |= getSV3BusyTag(reg, 0).get();
                if (!sTim2.count()) sTim2.tag();
            }
        }

        // Mask/UnMask
        for(Core::SegmentRsrcIter segLaneItr(seqLanes); !segLaneItr.atEnd(); ++segLaneItr) {
            reg.setResource(*segLaneItr);
            Cosmos::BitMask currMsk(segLaneItr.getCurrIterMask());
            currMsk &= segLaneItr.getOrigSiteAdjMask();
            unsigned int chanMsk(currMsk.extract(segLaneItr.getRegisterBus().getBaseRsrc()));

            RuntimeManager::PatternStore *pstr(getPatStore(segLaneItr.getRegisterBus().getUid(), ptype));

            pstr->disableTxDriveMask(chanMsk);
            reg.write(HELIOS::SV3D::CFG_TARGT_MSK, ~(pstr->getTxDriveMask()));
            reg.write(HELIOS::SV3D::TX_FORCE_ZERO, 0);
            reg.setResource(*segLaneItr);

            hwc.usDelay() |= getSV3BusyTag(reg, 0).get();
            if (!sTim2.count()) sTim2.tag();
        }
        _seqStartedTxLanes |= seqLanes;
    }
    else { // Rx
        bool trackOn(true); // Default to tracking on.
        UTL_SERDES_SEQUENCE *useq(seq->getSequence());
        if ((useq != 0) && (useq->GetWaveletCount() > 0)) {
            SerdesWaveletControlSettingsStruct &settings(useq->GetWaveletStructSettings(0));
            if (settings.TrackDetected) trackOn = settings.Track;
        }
        int refClk(trackOn?1:0); // 1 = CDR (default), 0 = sysRef.
        if (!rxMeasPath && !refClk) { // DataPath && sysRef is not supported
            std::stringstream errorDetail;
            errorDetail << "Unable to start the sequence \"" << seq->getName() << "\". The current context does not have an EyeMeasure or BitStreamCapture or AnalogCapture setup enabled, therefore TRACK OFF cannot be used in the sequence.";
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorDetail.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }

        int syncDur(seq->calcSyncDuration());
        for(Core::SegmentRsrcIter segLaneItr(seqLanes); !segLaneItr.atEnd(); ++segLaneItr) {
            reg.setResource(*segLaneItr);
            reg.write(HELIOS::SV3D::RX_REFCLK_SRC,1^refClk); // Toggle RX clock source.
            reg.write(HELIOS::SV3D::RX_POL_INV,    seqStore->needsInvert(*segLaneItr)?1:0);
            if (dutTestMode > 0) {
                reg.write(HELIOS::SV3D::CFG_TARGT_MSK, 0xfffe);
                reg.write(HELIOS::SV3D::RX_POL_INV,    1); // Invert channels 2-16 (per segment).
                reg.setResource(*segLaneItr);
            }
            reg.write(HELIOS::SV3D::RX_CDR_PATH,  rxMeasPath?1:0); // RX-Clock Path: rxMeasPath = Measure path : else Data path.
            reg.write(HELIOS::SV3D::BRT_CMP_MODE, 0); // Standard Bert mode
            reg.write(HELIOS::SV3D::BRT_CNT_MODE, 0); // SingleShot mode.
            reg.write(HELIOS::SV3D::BRT_SYNC_ETHS, _bertSyncErrThreshold);
            reg.write(HELIOS::SV3D::BRT_SST_DUR, syncDur);
            reg.write(HELIOS::SV3D::RX_PHS_DELAY, 0); // Set 0 phase delay for initial syncronization
            reg.write(HELIOS::SV3D::RX_REFCLK_SRC,refClk); // Re-select RX clock source. (end of toggle)
            reg.write(HELIOS::SV3D::RX_FIFO_RST,  0); // Reset the RX Fifo after clock changes.
            hwc.usDelay() |= getSV3BusyTag(reg, 0).get();
            if (!sTim2.count()) sTim2.tag();
        }
        _seqStartedRxLanes |= seqLanes;
    }

    // Step_3: Start pattern generator

    if (!hwTrig) {
        hwc.usDelay().wait();  // Wait for all transactions to complete before triggering.
        sTim3.tag();

        if (isTx && !isPrbs) { // uses Core::SitelessHwResource(startLanes)
            for(Core::SlotRsrcIter slotLaneItr(startLanes); !slotLaneItr.atEnd(); ++slotLaneItr) {
                PerInstrTable::const_iterator itr(_instrTable.find(slotLaneItr.getSlotId()));
                if (itr != _instrTable.end()) { 
                    reg.setRegisterBus(itr->second->getBusA());
                    reg.write(HELIOS::SV3D::PAT_START_TRG, 0);    // SW Trig TX, A side register
                    hwc.usDelay() |= getSV3BusyTag(reg, 0).get();
                }
            }
        }
        else if (isTx) { // uses Core::Resource(seqLanes)
            for(Core::SlotRsrcIter slotLaneItr(seqLanes); !slotLaneItr.atEnd(); ++slotLaneItr) {
                PerInstrTable::const_iterator itr(_instrTable.find(slotLaneItr.getSlotId()));
                if (itr != _instrTable.end()) { 
                    reg.setRegisterBus(itr->second->getBusA());
                    reg.write(HELIOS::SV3D::PAT_START_TRG, 0);    // SW Trig TX, A side register
                    hwc.usDelay() |= getSV3BusyTag(reg, 0).get();
                }
            }
        }
        else { // RX side, first issue a Strobe Sync to lock the bert unit to the DUT pattern
            std::string const hsiRXP(heliosDriver->getHeliosDriverType() == Hsi1xDriver ? "HSI1x_RXP" : "HSI2x_RXP");
            seqLanes &= SV3DResourceConverter(Core::Resource(hsiRXP)); // Mask to valid RXp channels.
            Core::HWContext::ResourcePusher pushit(hwc, seqLanes);

            // RX start = First sync to the pattern.
            for(Core::SegmentRsrcIter segLaneItr(seqLanes); !segLaneItr.atEnd(); ++segLaneItr) {
                reg.setResource(*segLaneItr);
                reg.write(HELIOS::SV3D::STB_SYNC_STRT, 0xff); // SW Trig - StrobeSync for reliablity.
                hwc.usDelay() |= getSV3BusyTag(reg, 0).get();
            }
            sTim4.tag();

            if (rxMeasPath ) {
            if (rxEye) { // Do the EyeMeasure
                _eyeMaskTest.performTest(hwc, *seq);
                _eyeScanTest.performScan(hwc, *seq);
            }
                if (rxAnalogCapture) { // Do Analog Capture
                    _analogCapture.performCapture(hwc, *seq);
                }
            }
            else  // Basic test mode, do a Single point BertMeasure.
                _goNogoTest.performTest(hwc, *seq);

                if (rxBitCapture) { // Do BitStream Capture
                    _bitStreamCapture.performCapture(hwc, *seq);
                }
        }
    }
    Cosmos::CpuTickTime sTim5;

    if (dbgFlags & 0x1) {
        std::cout<<" startSeq "<<seq->getName()<<" execTime:"<<Cosmos::SecondsValue(sTim5.time(sTim0))
                 <<" "<<Cosmos::SecondsValue(sTim1.time(sTim0))
                 <<" "<<Cosmos::SecondsValue(sTim2.time(sTim1));
        if (sTim3.count()) {
            std::cout<<" CpuTrig: wait: "<<Cosmos::SecondsValue(sTim3.time(sTim2))
                     <<"  trig: "<<Cosmos::SecondsValue(sTim5.time(sTim3));
            if (sTim4.count()) 
                std::cout<<" "<<Cosmos::SecondsValue(sTim4.time(sTim3));
        }
        std::cout<<std::endl;
    }
}

//--------------------------------------------------------------------------------
void RuntimeManager::stopSequence (UserSequence *seq)
{
    Cosmos::Mutex::Lock lock(_mutex);
    if (!seq) {
        Core::SitelessHwResource txRsrcs;
        for(Core::SlotRsrcIter slotItr(_seqStartedTxLanes); !slotItr.atEnd(); ++slotItr) {
            txRsrcs |= slotItr.getRsrcId();
        }
        SV3DResourceConverter txLanes(txRsrcs);
        _seqStartedTxLanes -= txLanes;  // Knock out from seqStarted Tx lanes.
        txLanes -= _driveStaticLanes;   // Disable the static lanes.
        txLanes -= _driveLoopLanes;     // Disable the loopback lanes.

        Core::SitelessHwResource rxRsrcs;
        for(Core::SlotRsrcIter slotItr(_seqStartedRxLanes); !slotItr.atEnd(); ++slotItr) {
            rxRsrcs |= slotItr.getRsrcId();
        }
        SV3DResourceConverter rxLanes(rxRsrcs);
        _seqStartedRxLanes -= rxLanes;  // Knock out from seqStarted Rx lanes.

        forceHomeKeepalive(txLanes, rxLanes);  // Put all started Helios lanes into HomeKeepAlive

        while (!_activeSeqs.empty()) // Clear activeSequence List.
            _activeSeqs.pop_back();
    }
    else {
        Core::Resource txRsrc(seq->getPins().GetFilteredTesterBusResource());
        txRsrc &= _allTxRsrcs;
        SV3DResourceConverter txLanes(txRsrc);
        _seqStartedTxLanes -= txLanes;  // Knock out from seqStarted Tx lanes.
        txLanes -= _driveStaticLanes;   // Disable the static lanes.
        txLanes -= _driveLoopLanes;     // Disable the loopback lanes.
        Core::Resource rxRsrc(seq->getPins().GetFilteredTesterBusResource());
        rxRsrc &= _allRxRsrcs;
        SV3DResourceConverter rxLanes(rxRsrc);
        _seqStartedRxLanes -= rxLanes;  // Knock out from seqStarted Rx lanes.
        forceHomeKeepalive(txLanes, rxLanes);  // Force homeKeep alive before touching pattern setup.

        for(int i(_activeSeqs.size()); --i >= 0; )
            if (seq == _activeSeqs[i]) {
                _activeSeqs[i] = 0; // Clear from active sequence list.
                while (!_activeSeqs.empty() && (_activeSeqs.back() == 0))
                    _activeSeqs.pop_back(); // Then clear trailing empties.
                break;
            }
    } 
}

//--------------------------------------------------------------------------------
void RuntimeManager::waitForDone(TMResultM &rslt, UserSequence *seq, UserWaveform *wfm)
{
    bool found(false); // Assure we have an active sequence.
    for(int i(_activeSeqs.size()); --i >= 0 && !found; )
        found = seq == _activeSeqs[i];
    { // Initialize Result to TM_PASS if seq found, else TM_FAIL
        SiteIter site_iter = ActiveSites.Begin ();
        for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
            SITE site = site_iter.GetValue ();
            rslt[site] = found ? TM_PASS : TM_FAIL;
        }
    } // Assure SiteIter is destroyed to restore SiteContext to all activeSites for HW scan.
    if (!found) 
        return;

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register  &reg(hwc.getRegister());

    waitForCommitDataRate(); // call this method before any SV3D register read/write

    double usrTimeOut(_userTimeout);
    unsigned int usecTimeout(usrTimeOut * 1e-6);
    const Core::Resource &usrRsrcs(seq->getPins().GetFilteredTesterBusResource());
    const SV3DResourceConverter usrLanes(usrRsrcs);
    Cosmos::Mutex::Lock lock(_mutex);
    for(Core::SegmentRsrcIter segLaneItr(usrLanes); !segLaneItr.atEnd(); ++segLaneItr)
        if (isBusy(_busyFlgTable[segLaneItr.getIterId()])) {
            Core::HwStatus::TagPtr tag(segLaneItr.getRegisterBus().getTag(0)); 
            tag->append(Core::HwStatus::Event(_busyFlgTable[segLaneItr.getIterId()], Core::HwStatus::IsClear), usecTimeout);
            hwc.usDelay() |= tag.get();
        }
    hwc.usDelay().wait();

    // We need to deal with shared resources
    std::map<int, LTXC::Cosmos::BitMask> mapRsrcToSharedSites;
    std::map<int, LTXC::Cosmos::BitMask>::iterator iterMap;
    const utl_IPinML ipins = seq->getPins();
    int numPins = ipins.GetNumPins();
    SiteIter site_iter = ActiveSites.Begin ();
    for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
        for (int pinIdx=0; pinIdx < numPins; pinIdx++) {
            utl_PinSRec pinRec = ipins.GetPinRec((site_iter.GetValue()), pinIdx);
            int rsrcId = pinRec.GetTesterBusResourceItem().getRsrcNum();
            iterMap = mapRsrcToSharedSites.find(rsrcId);
            if (iterMap != mapRsrcToSharedSites.end()) {
                (iterMap->second) += site_iter.GetValue();
            }
            else {
                LTXC::Cosmos::BitMask siteMask;
                siteMask +=site_iter.GetValue();
                mapRsrcToSharedSites.insert(std::pair<int, LTXC::Cosmos::BitMask>(rsrcId, siteMask));
            }
        }
    }
    // We need to deal with shared resources

    // Check busy without touching HW so Busy does not go active.
    for(Core::SegmentRsrcIter segLaneItr(usrLanes); !segLaneItr.atEnd(); ++segLaneItr)
        if (isBusy(_busyFlgTable[segLaneItr.getIterId()])) {
            SV3DSiteLaneConverter siteRsrcs(*segLaneItr); // Normal Sited Resource;
            siteRsrcs &= usrRsrcs;
            for(Core::SiteRsrcIter siteItr(siteRsrcs); !siteItr.atEnd(); ++siteItr) {
                SITE site((SITE)siteItr.getSiteId());
                if ( site == NO_SITES ) { // shared pin
                    for (Core::RsrcItemIter rItr(*siteItr); !rItr.atEnd(); ++rItr) {
                        const Core::ResourceItem &rItm(rItr.getResourceItem());
                        iterMap = mapRsrcToSharedSites.find(rItm.getRsrcNum());
                        if (iterMap != mapRsrcToSharedSites.end()) {
                            LTXC::Cosmos::BitMask::iterator bitMaskItr = iterMap->second.begin();
                            unsigned int sharedSite = (*bitMaskItr);
                            rslt[(UTL::SITE) sharedSite] = TM_TIMEOUT;
                        } 
                    }                
                } // shared pin
                else { 
                rslt[(SITE)siteItr.getSiteId()] = TM_TIMEOUT;
                }
            }
        }

    HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(usrRsrcs));

    Core::Resource txRsrcs(usrRsrcs);
    txRsrcs &= _allTxRsrcs;
    SV3DResourceConverter txLanes(txRsrcs);

    bool underflow(false);
    for(Core::SegmentRsrcIter segLaneItr(txLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        PerInstrTable::const_iterator instItr(_instrTable.find(segLaneItr.getSlotId()));
        if (instItr == _instrTable.end()) continue;  // Should never happen, but crash protect.

        reg.setResource(*segLaneItr);
        unsigned int underflowVal(reg.read(HELIOS::SV3D::GBL_UNDERFLW));

        if (instItr->second->isClockLocked() && !underflowVal)
            continue;

        if (underflowVal)
                    underflow = true;

        SV3DSiteLaneConverter siteRsrcs(*segLaneItr); // Normal Sited Resource;
        siteRsrcs &= txRsrcs;
        for(Core::SiteRsrcIter siteItr(siteRsrcs); !siteItr.atEnd(); ++siteItr) {
            SITE site((SITE)siteItr.getSiteId());
            if ( site == NO_SITES ) { // shared pin
                for (Core::RsrcItemIter rItr(*siteItr); !rItr.atEnd(); ++rItr) {
                    const Core::ResourceItem &rItm(rItr.getResourceItem());
                    iterMap = mapRsrcToSharedSites.find(rItm.getRsrcNum());
                    if (iterMap != mapRsrcToSharedSites.end()) {
                        LTXC::Cosmos::BitMask::iterator bitMaskItr = iterMap->second.begin();
                        unsigned int sharedSite = (*bitMaskItr);
                        if (rslt[(UTL::SITE) sharedSite] == TM_PASS) // Only convert to Fail if still a pass.
                            if (!instItr->second->isClockLocked() || underflowVal) // The instrument should be on period lock status to be a pass.
                                rslt[(UTL::SITE) sharedSite] = TM_FAIL;
                    } 
                }                
            } // shared pin
            else if ( (site != NO_SITES) && rslt[site] == TM_PASS) { // Only convert to Fail if still a pass.
                if (!instItr->second->isClockLocked() || underflowVal) // The instrument should be on period lock status to be a pass.
                    rslt[site] = TM_FAIL;
            }
        }

        if (underflow) {
            std::stringstream errDetail;
            errDetail << "Internal error - Underflow detected for sequence \""<< seq->getName() << "\" in " << (heliosDriver->GetDriverName()) << " instrument.";
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errDetail.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        }
    }

    bool isEyeMask(_eyeMaskTest.hasSetup(usrLanes));
    bool isEyeScan(_eyeScanTest.hasSetup(usrLanes));

    Core::Resource rxRsrcs(usrRsrcs);
    rxRsrcs &= _allRxRsrcs;
    SV3DResourceConverter rxLanes(rxRsrcs);
    rxLanes -= _compareOffLanes; //knock out COMP_OFF pins

    for(Core::SegmentRsrcIter segLaneItr(rxLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        PerInstrTable::const_iterator instItr(_instrTable.find(segLaneItr.getSlotId()));
        if (instItr == _instrTable.end()) continue;  // Should never happen, but crash protect.

        reg.setResource(*segLaneItr);
        unsigned int cdrLock(reg.read(HELIOS::SV3D::RX_CDR_STAT)); // CDR lock status.
        unsigned int syncVal(reg.read(HELIOS::SV3D::STB_SYNC_RSLT));

        Core::RegisterBus &rbus(segLaneItr.getRegisterBus());

        SV3DSiteLaneConverter siteRsrcs(*segLaneItr); // Normal Sited Resource;
        siteRsrcs &= rxRsrcs;
        for(Core::SiteRsrcIter siteItr(siteRsrcs); !siteItr.atEnd(); ++siteItr) {
            SITE site((SITE)siteItr.getSiteId());
            if ( site == NO_SITES ) { // shared pin
                for (Core::RsrcItemIter rItr(*siteItr); !rItr.atEnd(); ++rItr) {
                    const Core::ResourceItem &rItm(rItr.getResourceItem());
                    iterMap = mapRsrcToSharedSites.find(rItm.getRsrcNum());
                    if (iterMap != mapRsrcToSharedSites.end()) {
                        LTXC::Cosmos::BitMask::iterator bitMaskItr = iterMap->second.begin();
                        unsigned int sharedSite = (*bitMaskItr);
                        if (rslt[(UTL::SITE) sharedSite] == TM_PASS) { // Only convert to Fail if still a pass.
                            Cosmos::BitMask tmpMsk(siteItr.getOrigSiteAdjMask());
                            tmpMsk &= siteItr.getCurrIterMask();
                            unsigned int rxMask(tmpMsk.extract(rbus.getBaseRsrc()));
                            rxMask &= 0xffff;

                            if (!instItr->second->isClockLocked()) // The instrument should be on period lock status to be a pass.
                                rslt[(UTL::SITE) sharedSite] = TM_FAIL;
                            if ((cdrLock & rxMask) != rxMask) // All pins on site must show a CDR lock(1) to be a pass.
                                rslt[(UTL::SITE) sharedSite] = TM_FAIL;
                            if ((syncVal & rxMask) != rxMask) // All pins on site must show a sync(1) to be a pass.
                                rslt[(UTL::SITE) sharedSite] = TM_FAIL;

                            if(rslt[(UTL::SITE) sharedSite] == TM_PASS) // Still a pass.
                                if ((isEyeMask && _eyeMaskTest.checkForFail(SV3DResourceConverter(*siteItr))) ||
                                    (isEyeScan && _eyeScanTest.checkForFail(SV3DResourceConverter(*siteItr))) ||
                                    ((!isEyeMask) && (!isEyeScan) && _goNogoTest.checkForFail(SV3DResourceConverter(*siteItr)))) 
                                    rslt[(UTL::SITE) sharedSite] = TM_FAIL; // Set fail.
                        }
                    } 
                }                
            } // shared pin
            else if ( (site != NO_SITES) && rslt[site] == TM_PASS) { // Only convert to Fail if still a pass.
                Cosmos::BitMask tmpMsk(siteItr.getOrigSiteAdjMask());
                tmpMsk &= siteItr.getCurrIterMask();
                unsigned int rxMask(tmpMsk.extract(rbus.getBaseRsrc()));
                rxMask &= 0xffff;

                if (!instItr->second->isClockLocked()) // The instrument should be on period lock status to be a pass.
                    rslt[site] = TM_FAIL;
                if ((cdrLock & rxMask) != rxMask) // All pins on site must show a CDR lock(1) to be a pass.
                    rslt[site] = TM_FAIL;
                if ((syncVal & rxMask) != rxMask) // All pins on site must show a sync(1) to be a pass.
                    rslt[site] = TM_FAIL;

                if(rslt[site] == TM_PASS) // Still a pass.
                    if ((isEyeMask && _eyeMaskTest.checkForFail(SV3DResourceConverter(*siteItr))) ||
                        (isEyeScan && _eyeScanTest.checkForFail(SV3DResourceConverter(*siteItr))) ||
                        ((!isEyeMask) && (!isEyeScan) && _goNogoTest.checkForFail(SV3DResourceConverter(*siteItr))))
                        rslt[site] = TM_FAIL; // Set fail.
            }
        }
        if (dbgFlags & 0x1) {
            std::cout<<" WaitForDone "<<seq->getName()<<" "<<segLaneItr.getRegisterBus().getName()<<":"
                     <<" PeriodLock="<<(instItr->second->isClockLocked() ? "true" : "false")
                     <<" CDR/Sync="<<std::hex<<std::setfill('0')
                     <<std::setw(4)<<cdrLock<<" "<<std::setw(4)<<syncVal
                     <<std::dec<<std::setfill(' ')
                     <<std::endl;
        }
    }
}

//--------------------------------------------------------------------------------
void RuntimeManager::getActiveSequenceName (const utl_IPinML& pins, StringM1D& seqName)
{
    if (seqName.GetSize() < pins.GetNumPins())
        return;
      
    for (utl_IPinMLIter iPinIter = pins.Begin (); !iPinIter.End (); iPinIter++) {
        int masterPinResource = iPinIter->GetResource();
        int slavePinResource = (masterPinResource & 0x1) ? (masterPinResource-1) : (masterPinResource+1);
        bool found(false);
        for (int i=_activeSeqs.size()-1; i >=0; --i) {
            if (_activeSeqs[i] != 0) {                        
                for (utl_IPinMLIter iSeqPinIter = _activeSeqs[i]->getPins().Begin (); !iSeqPinIter.End (); iSeqPinIter++) {                
                    if ( (iSeqPinIter->GetResource() == masterPinResource) || (iSeqPinIter->GetResource() == slavePinResource) ) {
                        seqName[(*iPinIter).GetSite()][(*iPinIter).GetPinIndex()] = _activeSeqs[i]->getName().c_str();
                        found = true;
                        break;
                    }
                }
            }
            if (found) break;
        }
    } 
}

//--------------------------------------------------------------------------------
namespace {
    class CountConverter : public Helios::HwValConverter {
        int _inc;
    public:
        CountConverter(int i): _inc(i) {}
        ~CountConverter() {}
        int  dmaInc() const { return _inc; } // Num 32bit words per entry.
        int getHwVal (double val) const { return val;   }
        double getDbl (int hwVal) const { return hwVal; }
    };
}

void RuntimeManager::readCounter(const utl_IPinML &rpins, CounterType ctype, UnsignedM1D &rslts)
{
    Cosmos::Mutex::Lock lock(_mutex);
    using namespace HELIOS::SV3D;
    Helios::RuntimeManager::Reference().waitForCommitDataRate(); // call this method before any SV3D register read/write

    switch (ctype) {
    case ErrCount: {
        utl_IPinMLIter pinItr;
        utl_IRWUnsignedM1DIter rsltsItr(rslts, pinItr);
        RuntimeManager &mgr(RuntimeManager::Reference());
        for(pinItr = rpins.Begin(); !pinItr.End(); ++pinItr) {
            const Core::ResourceItem &laneItem(SV3DResourceConverter((*pinItr).GetTesterBusResourceItem()).getFirstResourceItem());
            unsigned failCnt;
            if (mgr.getCompareOffResource().fullyContains(laneItem)) { // COMPARE_OFF Pins faildata set to 0
                *rsltsItr = 0;
            }
            else if (_analogCapture.hasSetup(laneItem)) { // faildata is invalid if Analog capture is enabled
                *rsltsItr = -1;
            }
            else if (_eyeMaskTest.hasSetup(laneItem)) { 
                _eyeMaskTest.getMaxFailCount(laneItem, failCnt);
                *rsltsItr = failCnt;
            }
            else if (_eyeScanTest.hasSetup(laneItem)) { 
                _eyeScanTest.getMaxFailCount(laneItem, failCnt);
                *rsltsItr = failCnt;
            }
            else { 
                _goNogoTest.getFailCount(laneItem, failCnt);
                *rsltsItr = failCnt;
            }
        }
        break;
    }
    case TestCount:
        Helios::HelperMethods::hwRead(rpins, rslts, BRT_RCV_BCNT, CountConverter(2));
        break;
    case FirstFailCount:
        Helios::HelperMethods::hwRead(rpins, rslts, BRT_FER_BCNT, CountConverter(2));
        break;
    default:
        break;
    }
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
// EyeMeasure access / control
void RuntimeManager::clearEyeMeasureSetup(const utl_IPinML& pins)
{
    Cosmos::Mutex::Lock lock(_mutex);
    _eyeMaskTest.clearSetup(pins);
    _eyeScanTest.clearSetup(pins);
}

void RuntimeManager::setupEyeMeasure(const utl_IPinML& pins, const UTL_SERDES_EYE_MEASURE_STRUCT &eyeCtrl)
{
    Cosmos::Mutex::Lock lock(_mutex);
    if (eyeCtrl.eyeScan) _eyeScanTest.setupScan(pins, eyeCtrl);
    else
        if ((eyeCtrl.testPointsTime  == UTL_VOID) || 
            (eyeCtrl.testPointsLevel == UTL_VOID) ) 
            clearEyeMeasureSetup(pins); // Clear setup if either setting is VOID.
        else
            _eyeMaskTest.setupMask(pins, eyeCtrl.testPointsTime, eyeCtrl.testPointsLevel);
}

//--------------------------------------------------------------------------------
// EyeMeasure queries
void RuntimeManager::readEyeMeasureResult(const utl_IPinML& pins, TMResultM& result, UnsignedM2D& eyeMeaureFailData)
{
    Cosmos::Mutex::Lock lock(_mutex);
    const SV3DResourceConverter lanes(pins.GetFilteredTesterBusResource());
    if (_eyeMaskTest.hasSetup(lanes)) _eyeMaskTest.readResults(pins, result, eyeMeaureFailData);
    else _eyeScanTest.readResults(pins, result, eyeMeaureFailData);
}

void RuntimeManager::getEyeMeasureSetupAndResults(const utl_IPinML& pins, UTL_SERDES_EYE_MEASURE_RESULT_STRUCT& st)
{
    Cosmos::Mutex::Lock lock(_mutex);
    const SV3DResourceConverter lanes(pins.GetFilteredTesterBusResource());
    if (_eyeMaskTest.hasSetup(lanes)) return _eyeMaskTest.getAllInfo(pins, st);
    return _eyeScanTest.getAllInfo(pins, st);
}

bool RuntimeManager::checkIfEyeMeasAndFail(const Core::SitelessHwResource &lanes, bool &hasFail)
{
    Cosmos::Mutex::Lock lock(_mutex);
    hasFail = false;
    Core::SitelessHwResource l_lanes(lanes);
    l_lanes -= _compareOffLanes;  // knock out COMPARE_OFF pins.
    if (_eyeMaskTest.hasSetup(l_lanes))
        hasFail = _eyeMaskTest.checkForFail(l_lanes);
    else if (_eyeScanTest.hasSetup(l_lanes)) 
        hasFail = _eyeScanTest.checkForFail(l_lanes);
    else return false; // No setup for eyemeas on these pins.
    return true;
}

bool RuntimeManager::checkIfEyeMeasure(const Core::SitelessHwResource &lanes)
{
    Cosmos::Mutex::Lock lock(_mutex);
    if ((_eyeMaskTest.hasSetup(lanes)) || (_eyeScanTest.hasSetup(lanes)))
        return true;
    return false;
}


//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
// BitStream Capture access / control
void RuntimeManager::clearBitStreamCapture(const utl_IPinML& pins)
{
    Cosmos::Mutex::Lock lock(_mutex);
    _bitStreamCapture.clearSetup(pins);
}

void RuntimeManager::setupBitStreamCapture(const utl_IPinML& pins, const UTL_SERDES_BITSTREAM_CAPTURE_STRUCT &captureCtrl)
{
    Cosmos::Mutex::Lock lock(_mutex);
    _bitStreamCapture.setupCapture(pins, captureCtrl.NumUI);
}

void RuntimeManager::readBitStreamCapture(const utl_IPinML& pins, UnsignedM2D& captureData)
{
    Cosmos::Mutex::Lock lock(_mutex);
    _bitStreamCapture.readCaptureData(pins, captureData);
}

bool RuntimeManager::checkIfBitStreamCapture(const Core::SitelessHwResource &lanes)
{
    Cosmos::Mutex::Lock lock(_mutex);
    if (_bitStreamCapture.hasSetup(lanes))
        return true;
    return false;
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
// Analog Capture access / control
void RuntimeManager::clearAnalogCapture(const utl_IPinML& pins)
{
    Cosmos::Mutex::Lock lock(_mutex);
    _analogCapture.clearSetup(pins);
}

void RuntimeManager::setupAnalogCapture(const utl_IPinML& pins, const UTL_SERDES_ANALOG_CAPTURE_STRUCT &captureCtrl)
{
    Cosmos::Mutex::Lock lock(_mutex);
    _analogCapture.setupCapture(pins, captureCtrl.NumUI, captureCtrl.MinVoltage, captureCtrl.MaxVoltage, captureCtrl.UIOffset);
}

void RuntimeManager::readAnalogCapture(const utl_IPinML& pins, FloatM2D& captureData, FloatM1D& sampleInterval)
{
    Cosmos::Mutex::Lock lock(_mutex);
    _analogCapture.readCaptureData(pins, captureData, sampleInterval);
}

bool RuntimeManager::checkIfAnalogCapture(const Core::SitelessHwResource &lanes)
{
    Cosmos::Mutex::Lock lock(_mutex);
    if (_analogCapture.hasSetup(lanes))
        return true;
    return false;
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------

void RuntimeManager::setDriveMode(
    const Core::SitelessHwResource& driveLoLanes,
    const Core::SitelessHwResource& driveHiLanes,
    const Core::SitelessHwResource& drivePatLanes,
    const Core::SitelessHwResource& driveLoopLanes)
{
    Cosmos::Mutex::Lock lock(_mutex);
    _driveStaticLanes -= drivePatLanes;
    _driveStaticLanes -= driveLoopLanes;
    _driveStaticLanes |= driveLoLanes;
    _driveStaticLanes |= driveHiLanes;
    _driveLoopLanes   -= drivePatLanes;
    _driveLoopLanes   -= driveLoLanes;
    _driveLoopLanes   -= driveHiLanes;
    _driveLoopLanes   |= driveLoopLanes;
    _seqStartedTxLanes   -= driveLoLanes;
    _seqStartedTxLanes   -= driveHiLanes;
    _driveLoopLanes   |= driveLoopLanes;
    
    _driveHiLanes = driveHiLanes;
    _driveLowLanes = driveLoLanes;
    _drivePatLanes = drivePatLanes;

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register  &reg(hwc.getRegister());

    waitForCommitDataRate(); // call this method before any SV3D register read/write

    Helios::RuntimeManager::PatType ptype(Seq);

    // setup the drive lo lanes
    {
        Core::HWContext::ResourcePusher pushit(hwc, driveLoLanes); // push in the context for other to use.
        for(Core::SegmentRsrcIter segLaneItr(driveLoLanes); !segLaneItr.atEnd(); ++segLaneItr) {
            reg.setResource(*segLaneItr);
            reg.write(HELIOS::SV3D::TX_POL_INV,    0);

            Core::RegisterBus &rbus(segLaneItr.getRegisterBus());
            Cosmos::BitMask currMsk(segLaneItr.getCurrIterMask());
            currMsk &= segLaneItr.getOrigSiteAdjMask();
            unsigned int chanMsk(currMsk.extract(rbus.getBaseRsrc()));
            RuntimeManager::PatternStore *pstr(getPatStore(segLaneItr.getRegisterBus().getUid(), ptype));
            pstr->enableTxDriveMask(chanMsk);
            pstr->setPinModesDirty(true);
            //reg.write(HELIOS::SV3D::CFG_TARGT_MSK, chanMsk);
            reg.write(HELIOS::SV3D::CFG_TARGT_MSK, pstr->getTxDriveMask());
            reg.write(HELIOS::SV3D::TX_FORCE_ZERO, 1);
            hwc.usDelay() |= getSV3BusyTag(reg, 0).get();
        }

    }
    // setup the drive hi lanes
    {
        Core::HWContext::ResourcePusher pushit(hwc, driveHiLanes); // push in the context for other to use.
        for(Core::SegmentRsrcIter segLaneItr(driveHiLanes); !segLaneItr.atEnd(); ++segLaneItr) {
            reg.setResource(*segLaneItr);
	    reg.write(HELIOS::SV3D::TX_POL_INV,    1);

            Core::RegisterBus &rbus(segLaneItr.getRegisterBus());
            Cosmos::BitMask currMsk(segLaneItr.getCurrIterMask());
            currMsk &= segLaneItr.getOrigSiteAdjMask();
            unsigned int chanMsk(currMsk.extract(rbus.getBaseRsrc()));
            RuntimeManager::PatternStore *pstr(getPatStore(segLaneItr.getRegisterBus().getUid(), ptype));
            pstr->enableTxDriveMask(chanMsk);
            pstr->setPinModesDirty(true);
            //reg.write(HELIOS::SV3D::CFG_TARGT_MSK, chanMsk);
            reg.write(HELIOS::SV3D::CFG_TARGT_MSK, pstr->getTxDriveMask());
            reg.write(HELIOS::SV3D::TX_FORCE_ZERO, 1);
	    hwc.usDelay() |= getSV3BusyTag(reg, 0).get();
	}
    }

    // Program the loopback lanes for loopback
    {
        Core::HWContext::ResourcePusher pushit(hwc, driveLoopLanes); // push in the context for other to use.
        for(Core::SegmentRsrcIter segLaneItr(driveLoopLanes); !segLaneItr.atEnd(); ++segLaneItr) {
            reg.setResource(*segLaneItr);
	    reg.write(HELIOS::SV3D::TX_PAT_SELCT, 0x00020000); // Rx Loopback is bit17
	    reg.write(HELIOS::SV3D::TX_POL_INV,    0);
	    reg.write(HELIOS::SV3D::PAT_START_CND, 0xff);

            Core::RegisterBus &rbus(segLaneItr.getRegisterBus());
            Cosmos::BitMask currMsk(segLaneItr.getCurrIterMask());
            currMsk &= segLaneItr.getOrigSiteAdjMask();
            unsigned int chanMsk(currMsk.extract(rbus.getBaseRsrc()));
            RuntimeManager::PatternStore *pstr(getPatStore(segLaneItr.getRegisterBus().getUid(), ptype));
            pstr->disableTxDriveMask(chanMsk);
            reg.write(HELIOS::SV3D::CFG_TARGT_MSK, ~(pstr->getTxDriveMask()));
            reg.write(HELIOS::SV3D::TX_FORCE_ZERO, 0);

	    hwc.usDelay() |= getSV3BusyTag(reg, 0).get();
	}
    }

    // mark pattern pins dirty
    {
        Helios::RuntimeManager::PatType ptype(Tx);
        for(Core::SegmentRsrcIter segLaneItr(drivePatLanes); !segLaneItr.atEnd(); ++segLaneItr) {
            RuntimeManager::PatternStore *pstr(getPatStore(segLaneItr.getRegisterBus().getUid(), ptype));
            pstr->setPinModesDirty(true);
	}
    }

    
    // Now start the loopback pins
    {
        Core::HWContext::ResourcePusher pushit(hwc, driveLoopLanes); // push in the context for other to use.
	hwc.usDelay().wait();
        for(Core::SegmentRsrcIter segLaneItr(driveLoopLanes); !segLaneItr.atEnd(); ++segLaneItr) {
            reg.setResource(*segLaneItr);
	    reg.write(HELIOS::SV3D::PAT_START_TRG, 0);    // SW Trig TX
	    hwc.usDelay() |= getSV3BusyTag(reg, 0).get();
	}
    }

}

//--------------------------------------------------------------------------------
void RuntimeManager::setCompareMode(const Core::SitelessHwResource& compareOffLanes, const Core::SitelessHwResource& comparePatLanes)
{
    Cosmos::Mutex::Lock lock(_mutex);
    _compareOffLanes -= comparePatLanes; // knock out pattern pins.
    _compareOffLanes |= compareOffLanes; // OR in Off Lanes
}

//--------------------------------------------------------------------------------
extern bool LtxUnitTestProgram; 
void RuntimeManager::setInstrumentMode(const Core::SitelessHwResource& diffRsrcs, const Core::SitelessHwResource& cPhyRsrcs)
{
    Cosmos::Mutex::Lock lock(_mutex);

    Helios::HSIxCalDataUtil *calDataUtil(Helios::HSIxCalDataUtil::getInstance());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register  &reg(hwc.getRegister());
    
    Core::ResourceManager &rMgr(Core::ResourceManager::Reference());

    Core::SitelessHwResource modeRsrcs = cPhyRsrcs;
    modeRsrcs += diffRsrcs;

    static Core::Resource TxNRsrc("HSI2x_TXN");
    Core::SitelessHwResource cPhyPPins, diffPPins;

    for (Core::SegmentRsrcIter sItr(modeRsrcs); !sItr.atEnd(); ++sItr) {    
        int const slotId(sItr->getSlotId());

        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
        Helios::HSI2xCalData &calData(Helios::HSI2xCalData::reference(instr->getInstrInfo()));

        if ((!hwc.isSimMode() && !UTL_DRIVER_MANAGER::IsUDSProgram()) || LtxUnitTestProgram) {
            if (cPhyRsrcs.any() && !calData.factoryCal.cmcphy.isValid()) {
                std::stringstream errorDetail;
                int counter = 0;
                errorDetail << "Error. Unable to SetInstrumentMode to C_PHY for pins: ";
                for (Core::RsrcItemIter itr(cPhyRsrcs); !itr.atEnd(); ++itr) {
                    const Core::ResourceItem &rItm(itr.getResourceItem());
                    if (counter != 0)
                        errorDetail << ", " << rItm.getName();
                    else 
                        errorDetail << rItm.getName();
                    counter++;
                }
                errorDetail << ". Unable to load the C Phy calibration table.";
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorDetail.str().c_str());
            }       

            if (diffRsrcs.any() && !calData.factoryCal.cm.isValid()) {
                std::stringstream errorDetail;
                int counter = 0;
                errorDetail << "Error. Unable to SetInstrumentMode to DIFF for pins: ";
                for (Core::RsrcItemIter itr(diffRsrcs); !itr.atEnd(); ++itr) {
                    const Core::ResourceItem &rItm(itr.getResourceItem());
                    if (counter != 0)
                        errorDetail << ", " << rItm.getName();
                    else 
                        errorDetail << rItm.getName();
                    counter++;
                }
                errorDetail << ". Unable to load default calibration table.";
                UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorDetail.str().c_str());
            } 
        }

        for (Core::RsrcItemIter itr(*sItr); !itr.atEnd(); ++itr) {
            const Core::ResourceItem &rTemp(itr.getResourceItem());
    
            const Core::ResourceItem &rItem(TxNRsrc.contains(rTemp) ? rMgr.getResourceItem(rTemp.getRsrcNum() - 64) : rTemp);                                    //only write cal offsets and gain for TXP pins

            if (_cPhyModeRsrcs.fullyContains(rItem)){
                if (cPhyRsrcs.fullyContains(rTemp)){
                    continue;
                }
            }
            else {
                 if (diffRsrcs.fullyContains(rTemp)){
                    continue;
                }
            }
        
            if (cPhyRsrcs.fullyContains(rTemp)) {
                cPhyPPins += rItem;
            }
            else
                diffPPins += rItem;

            int const chanId(rItem.getInstrRelativeId()); 
            Cosmos::ConstArrayOfDouble const &cmCoeff(cPhyRsrcs.fullyContains(rTemp) ? calData.factoryCal.cmcphy.getElement()[chanId].getDArray() : calData.factoryCal.cm.getElement()[chanId].getDArray());
 
            double const cmOffset(cmCoeff[0]);
            double const cmGain(cmCoeff[1]);

            unsigned int const offsetValue(calDataUtil->convertTwosComplement(cmOffset, CM_VCAL_OFFSET_VAL_LSB, CM_VCAL_OFFSET_VAL));
            unsigned int const gainValue(lround(cmGain / CM_VCAL_GAIN_VAL_LSB) & CM_VCAL_GAIN_VAL);

            Core::Resource rItemResource(rItem.getName());
            Core::HWContext::ResourcePusher pushit(hwc, rItemResource);
            reg.setResource(hwc.getResource()); 

            reg.write(CM_VCAL_OFFSET, offsetValue);
            reg.write(CM_VCAL_GAIN, gainValue);
        }
    }

    _cPhyModeRsrcs -= diffPPins;  // knock out differential Mode resources
    _cPhyModeRsrcs |= cPhyPPins;  // OR in CPHY mode resources

}
//--------------------------------------------------------------------------------
void RuntimeManager::submitFixtureCalibration (std::map <Core::SitelessHwResource, unsigned int> &values)
{
    _fixtureCal.submit (values);
}

//--------------------------------------------------------------------------------
void RuntimeManager::resolveFixtureCalibration()
{
    _fixtureCal.resolve();
}

//--------------------------------------------------------------------------------
void RuntimeManager::clearFixtureCalibration()
{
    _fixtureCal.clearSetup();
}

//--------------------------------------------------------------------------------
bool RuntimeManager::applyFixtureCalibration (CalControl control, const Core::SitelessHwResource &lanes, unsigned int userValue, UIntLaneMem &result) const
{
    return (_fixtureCal.apply(control, lanes, userValue, result));
}

//--------------------------------------------------------------------------------
bool RuntimeManager::applyFixtureCalibration (CalControl control, const std::map<Core::SitelessHwResource, unsigned int> &userValues, UIntLaneMem &result) const
{
    return (_fixtureCal.apply(control, userValues, result));
}

//--------------------------------------------------------------------------------
void RuntimeManager::debugDump(FILE *fp, int indent) const
{
    Cosmos::Mutex::Lock lock(_mutex);
    fprintf(fp, "\n%sStart of RuntimeManager::debugDump()\n", EV_NS(ev_Indent(indent)));
    fprintf(fp, "%sthis = 0x%p\n", EV_NS(ev_Indent(indent+1)), this);
    _eyeMaskTest.debugDump(fp, indent+1);
    _eyeScanTest.debugDump(fp, indent+1);
    _fixtureCal.debugDump(fp, indent+1);
    fprintf(fp, "%sEnd of RuntimeManager::debugDump()\n", EV_NS(ev_Indent(indent)));
}

//--------------------------------------------------------------------------------
int RuntimeManager::calcRxIndex(const Core::ResourceItem &rItem) const
{
    int idx(rItem.getInstrInfo().getInstanceIndex() * MAX_SERDES_LANES_PER_BOARD);
    idx += rItem.getInstrRelativeId() % MAX_SERDES_LANES_PER_BOARD;
    return (idx < _maxNumRxRsrcs) ? idx : 0;
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
namespace {
    class DRamPatStore : public RuntimeManager::PatternStore { // Only 1 per instrument.
        Core::RegisterBus &_seg1;
        Core::RegisterBus &_busB;
        RuntimeManager::PatternStore* parent;

    public:
        DRamPatStore(const RuntimeManager::PerInstrumentInfo* parent, RuntimeManager::PatternStore* parentPatStore, int numRamPats, Core::RegisterBus &s1, Core::RegisterBus &busA, Core::RegisterBus &busB):
            PatternStore(parent, busA, numRamPats, NumDeepMemPages), parent(parentPatStore), _seg1(s1), _busB(busB) {}
        ~DRamPatStore() {}
        PatternStore *getTxStorage() { return this; }
        void initializeStorage(Core::HWContext &hwc) { 
            SV3DType type = getSV3DType();
            Core::Register &reg(hwc.getRegister());
            reg.setRegisterBus(getBus());  // Both A/B sides are stopped not using Dram space.
            reg.write(HELIOS::SV3D::PAT_DATA_CLR, 0); // Now Trigger memory clear in Deep memory.
            if (type != TX16Type) {
                reg.setRegisterBus(_busB); 
                reg.write(HELIOS::SV3D::PAT_DATA_CLR, 0); // Clear Bside memory allocation table.
            }
            PatternStore::initializeStorage(hwc); // Assure built-ins are loaded
        }

        void clearPatSlot(int patSlot, Core::HWContext& hwc, bool overwrite) {
            if (overwrite == false)
                releaseId(hwc, patSlot);
            PatternStore::clearPatSlot(patSlot, hwc,overwrite); // clear slot usage in memTbl
        }

        int getIdType() const { return UserPType; }
        bool isParallelLoadEnabled() const {return  parent->doParallelLoad(); }
        
        void parallelLoad(Core::HWContext &hwc, Core::RegisterBus &bus, int id, int pdatReg, int alocReg, const Cosmos::ConstArrayOfInt &patData, bool allocOnly)
        { // Write image to HW.

            int memBlkSize = 4096;
            if (dbgFlags & 0x2)
                std::cout << "PatternStore::parallelLoad Loading " << patData.size() << "  id = " << hex <<  id << dec << "  load #  " << numImageLoads++ << endl;
            
            Core::Register &reg(hwc.getRegister()); 
            reg.setRegisterBus(bus);
            
            id &= SV3dIdMask;
            reg.write(HELIOS::SV3D::CFG_TARGT_MSK, id); // Point to pattern ID.
            int allocSize(0);            
            
            // Allocate pattern space (in bytes).
            reg.write(alocReg, patData.size()*4); 
            hwc.usDelay().wait(100);
            if ( !hwc.isSimMode()) {
                for (int ii=0; ii<10; ii++) {  

                    allocSize = reg.read(pdatReg == HELIOS::SV3D::PAT_PTI_MEM ? HELIOS::SV3D::PAT_DATA_LEN : HELIOS::SV3D::PAT_RDAT_LEN);
                    if (allocSize == (patData.size()*4)) { break; }
                    if (dbgFlags & 0x2)
                        std::cout << "ReadBack of Alloc Size timeout, index = " << ii << std::endl;
                    
                    hwc.usDelay().wait(100);
                }
            }
            
            // Verify the pattern memory was allocated 
            if ( !hwc.isSimMode() && (allocSize != (patData.size()*4)) ) {
                if (dbgFlags & 0x2)
                    std::cout << "######## Cannot Allocate memory, timeout, id = " << hex << id << dec << std::endl;
                std::stringstream errorDetail;
                HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(getBus().getRsrcId()));
                errorDetail << "Internal failure allocation error during pattern load for \"" << (heliosDriver->GetDriverName()) << "\" instrument.";
                UTL_ReportError (UTL_ERR_INTERNAL, errorDetail.str().c_str());
                return;
            }
            if (allocOnly) return;

            
            reg.write(HELIOS::SV3D::CFG_TARGT_MSK, 0x80000000 | id);   // Set to block mode.
            
            reg.write(0x1C8, 1) ;  // reset the PTI transfer
            reg.waitForTag(RuntimeManager::getSV3BusyTag(reg, 0));
            
            reg.setRegisterBus(_seg1);                                 
            reg.write(PHX_HSI2x::SEG1::HS2::SV_CSR, 0x3000);       // Write SV_CSR tp set the TRNSFER_MD to write 


            for(int tsize(0), wsize(0); tsize < patData.size(); tsize += wsize) {
                wsize = patData.size() - tsize;
                if (wsize > memBlkSize) wsize = memBlkSize;
                const Cosmos::ConstArrayOfInt wdat(&patData[tsize], wsize, false);
                    
                // write using the parallel interface
                reg.setRegisterBus(bus);              
                reg.write(HELIOS::SV3D::GBL_PTI_LEN, wsize*4);       // write PTI Transfer Length to SV3D FPGA
                reg.waitForTag(RuntimeManager::getSV3BusyTag(reg, 0));
                
                reg.setRegisterBus(_seg1);              
                reg.write(PHX_HSI2x::SEG1::HS2::SV_PTI_CNT, wsize);  //  write SV_PTI_CNT to num words
                reg.write(PHX_HSI2x::SEG1::HS2::SV_DAT_P, 0x1000);   //  write SV_DAT_P to 0
                reg.dmaWrite(PHX_HSI2x::SEG1::HS2::SV_DAT, wdat);    //  write wdat to SV_DAT buffer
                
                reg.setRegisterBus(bus);              
                reg.write(HELIOS::SV3D::GBL_PTI_START, 0x2);         // write PTI Transfer start to SV3D FPGA, arm the transfer
                reg.waitForTag(RuntimeManager::getSV3BusyTag(reg, 0));
                
                reg.setRegisterBus(_seg1);              
                reg.write(PHX_HSI2x::SEG1::HS2::SV_CSR, PHX_HSI2x::SEG1::HS2::SV_CSR_TRNSFR_ST);                 //  write SV_CSR to start the transfer from Helios -> SV3D,  Helios FPGA
                
                reg.setRegisterBus(bus);              
                reg.write(pdatReg, wsize*4);       // transfer data from TPI Memory to pattern slot.  
               
                 if (!hwc.isSimMode()) {
                     // wait for the SV3D module to be ready to write more data
                     bool busy = true;
                     busy = (reg.read(HELIOS::SV3D::GBL_PTI_STAT) == 0);
                     
                     for (int tindex = 0; tindex < 10 && busy; tindex++) {
                         hwc.usDelay().wait(200);
                         busy = (reg.read(HELIOS::SV3D::GBL_PTI_STAT) == 0);
                         std::cout << "PTI busy, in busy loop = " << busy << " , index = " << tindex << std::endl;
                     }
                     if (busy == true) {
                         std::stringstream errorDetail;
                         HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(getBus().getRsrcId()));
                         errorDetail << "Internal failure transfer timeout,  during parallel pattern load for \"" << (heliosDriver->GetDriverName()) << "\" instrument.";
                         UTL_ReportError (UTL_ERR_INTERNAL, errorDetail.str().c_str());
                         return;
                     }
                 }
            }
        }
        
        
        void loadId(Core::HWContext &hwc, bool userTxPatMem, int id, const Cosmos::ConstArrayOfInt &dat) {
            SV3DType type = getSV3DType();
            if (dat.size() < 2048 || (isParallelLoadEnabled() == false) || userTxPatMem == false ) {
                Core::Register &reg(hwc.getRegister()); 
                reg.setRegisterBus(getBus());
                imageLoad(reg, dat, id, HELIOS::SV3D::PAT_DATA_MEM, HELIOS::SV3D::PAT_DATA_ALOC, false);

                // do not access the reg bus if this is the BBus and we are in TX only 16 channel mode
                if (type != TX16Type) {
                    reg.setRegisterBus(_busB); // Load to Bsize so processor knows about pattern.
                    imageLoad(reg, dat, id, HELIOS::SV3D::PAT_DATA_MEM, HELIOS::SV3D::PAT_DATA_ALOC, true);
                }
            }
            else {
                parallelLoad(hwc, getBus(), id, HELIOS::SV3D::PAT_PTI_MEM, HELIOS::SV3D::PAT_DATA_ALOC, dat, false);
                if (type != TX16Type) {
                    parallelLoad(hwc, _busB, id, HELIOS::SV3D::PAT_PTI_MEM, HELIOS::SV3D::PAT_DATA_ALOC, dat, true);
                }
            }
        }
        void releaseId(Core::HWContext &hwc, int id) {
            SV3DType type = getSV3DType();
            Core::Register &reg(hwc.getRegister()); 
            reg.setRegisterBus(getBus());
            PatternStore::releaseId(reg, id, HELIOS::SV3D::PAT_DATA_ALOC);
            if (type != TX16Type) {
                reg.setRegisterBus(_busB); // Clear Bside allocation table also.
                PatternStore::releaseId(reg, id, HELIOS::SV3D::PAT_DATA_ALOC);
            }
        }
    };
    class SeqPatStore : public RuntimeManager::PatternStore { // 1 per segment.
    public:
        SeqPatStore(const RuntimeManager::PerInstrumentInfo* parent, Core::RegisterBus &bus): PatternStore(parent, bus, NumSeqPats, 0) { }
        ~SeqPatStore() {}
        PatternStore *getSeqStorage() { return this; }
        int getIdType() const { return SeqPType; }
        void loadBuiltins(Core::HWContext &hwc) { } // Seq does not have builtin.
        void loadId(Core::HWContext &hwc, bool userTxPatMem, int id, const Cosmos::ConstArrayOfInt &dat) {
            SV3DType type = getSV3DType();
            // do not access the reg bus if this is the BBus and we are in TX only 16 channel mode
            if (type != TX16Type || (type == TX16Type && isABus())) {
                Core::Register &reg(hwc.getRegister()); 
                reg.setRegisterBus(getBus());
                imageLoad(reg, dat, id, HELIOS::SV3D::PAT_SEQ_MEM, 0, false);
            }
        }
        void clearPatSlot(int patSlot, Core::HWContext&, bool overwrite) {}

        void releaseId(Core::HWContext &, int) {
            // writing a 0 length entry for the seq memory causes an ACK error, this method now does nothing
            // no need to clear the sequence memory slot
        }
    };
    class TxDeepRxSeqStore : public RuntimeManager::PatternStore {
        SeqPatStore   _seqRam;    // Our segment sequence memory.
    public:
        TxDeepRxSeqStore(const RuntimeManager::PerInstrumentInfo* parent, Core::RegisterBus &bus, int numRamPats):
            PatternStore(parent, bus, numRamPats, NumFpgaMemPages), // Our Fpga memory is RX only.
            _seqRam(parent, bus) { }
        ~TxDeepRxSeqStore() { }

        virtual PatternStore *getTxStorage() = 0;
        PatternStore *getRxStorage()  { return this; }
        PatternStore *getSeqStorage() { return &_seqRam; }

        void stopForInitialization(Core::HWContext &hwc) {
            SV3DType type = getSV3DType();
            // do not access the reg bus if this is the BBus and we are in TX only 16 channel mode
            if (type != TX16Type || (type == TX16Type && isABus())) {
                    Core::Register &reg(hwc.getRegister()); 
                    reg.setRegisterBus(getBus());
                    reg.write(HELIOS::SV3D::TX_JT_STOP,  AllChanMask); // Stop Jitter injection all channels
                    reg.write(HELIOS::SV3D::BRT_STOP,    AllChanMask); // Stop Bert
                    reg.write(HELIOS::SV3D::PAT_STOP,    AllChanMask); // Stop TX  return to default pattern.
                    reg.write(HELIOS::SV3D::RX_CDR_PATH,  0); // RX-Clk back to DataPath mode.
                    reg.write(HELIOS::SV3D::PAT_RDAT_CLR, 0); // Trigger memory clear in RX Fpga memory.
                }
        }
        void initializeStorage(Core::HWContext &hwc) {
            _seqRam.initializeStorage(hwc);
            PatternStore::initializeStorage(hwc); // Assure built-ins are loaded
        }

        void clearPatSlot(int patSlot, Core::HWContext&, bool overwrite) {} // not a pattern do nothing

        int getIdType() const { return UserPType; }
        void loadId(Core::HWContext &hwc, bool userTxPatMem, int id, const Cosmos::ConstArrayOfInt &dat) {
            SV3DType type = getSV3DType();
            // do not access the reg bus if this is the BBus and we are in TX only 16 channel mode
            if (type != TX16Type || (type == TX16Type && isABus())) {

                Core::Register &reg(hwc.getRegister()); 
                reg.setRegisterBus(getBus());
                imageLoad(reg, dat, id, HELIOS::SV3D::PAT_RDAT_MEM, HELIOS::SV3D::PAT_RDAT_ALOC, false);
            }
        }
        void releaseId(Core::HWContext &hwc, int id) {
            SV3DType type = getSV3DType();
            // do not access the reg bus if this is the BBus and we are in TX only 16 channel mode
            if (type != TX16Type || (type == TX16Type && isABus())) {
                Core::Register &reg(hwc.getRegister()); 
                reg.setRegisterBus(getBus());
                PatternStore::releaseId(reg, id, HELIOS::SV3D::PAT_RDAT_ALOC);
            }
        }
    };


    class TxAPatStore : public TxDeepRxSeqStore {
        DRamPatStore _txDram;
    public:
        TxAPatStore(const RuntimeManager::PerInstrumentInfo* parent, const Core::InstrumentInfo &iInfo, int numRamPats):
            TxDeepRxSeqStore(parent, iInfo.getInstr().getRegisterBusByName("SV3BusA"), numRamPats),
            _txDram(parent, this, numRamPats, iInfo.getInstr().getRegisterBusByName("Seg1"),
                    iInfo.getInstr().getRegisterBusByName("SV3BusA"),
                    iInfo.getInstr().getRegisterBusByName("SV3BusB")) {}
        ~TxAPatStore() { }
        PatternStore *getTxStorage()  { return &_txDram; }
        void initializeStorage(Core::HWContext &hwc) {
            _txDram.initializeStorage(hwc); // assure builtins are loaded.
            TxDeepRxSeqStore::initializeStorage(hwc);
        }
        void clearPatSlot(int patSlot, Core::HWContext& hwc, bool overwrite) {
            _txDram.clearPatSlot(patSlot, hwc, overwrite);
        }
    };
    class TxBPatStore : public TxDeepRxSeqStore {
        PatternStore *_txDram;
    public:
        TxBPatStore(const RuntimeManager::PerInstrumentInfo* parent, const Core::InstrumentInfo &iInfo, int numRamPats, RuntimeManager::PatternStore *tx):
            TxDeepRxSeqStore(parent, iInfo.getInstr().getRegisterBusByName("SV3BusB"), numRamPats), _txDram(tx) {}
        ~TxBPatStore() { }
        PatternStore *getTxStorage()  { return _txDram; }
    };

    class OldRevSeqStore : public RuntimeManager::PatternStore {
        SeqPatStore _seqRam;    // Our segment sequence memory.
    public:
        OldRevSeqStore(const RuntimeManager::PerInstrumentInfo* parent,Core::RegisterBus &bus, int numRamPats): 
            PatternStore(parent, bus, numRamPats, NumFpgaMemPages), // Our Fpga memory is TX&RX.
            _seqRam(parent, bus) {}
        ~OldRevSeqStore() {}

        PatternStore *getTxStorage()  { return this; } // Tx & Rx share the FPGA memory
        PatternStore *getRxStorage()  { return this; }
        PatternStore *getSeqStorage() { return &_seqRam; }

        void stopForInitialization(Core::HWContext &hwc) {
            SV3DType type = getSV3DType();
            // do not access the reg bus if this is the BBus and we are in TX only 16 channel mode
            if (type != TX16Type || (type == TX16Type && isABus())) {
                Core::Register &reg(hwc.getRegister()); 
                reg.setRegisterBus(getBus());
                reg.write(HELIOS::SV3D::TX_JT_STOP,  AllChanMask); // Stop Jitter injection all channels
                reg.write(HELIOS::SV3D::BRT_STOP,    AllChanMask); // Stop Bert
                reg.write(HELIOS::SV3D::PAT_STOP,    AllChanMask); // Stop TX  return to default pattern.
                reg.write(HELIOS::SV3D::RX_CDR_PATH,  0); // RX-Clk back to DataPath mode.
                reg.write(HELIOS::SV3D::PAT_DATA_CLR, 0); // Trigger memory clear in Fpga memory.
            }
        }
        void initializeStorage(Core::HWContext &hwc) {
            _seqRam.initializeStorage(hwc); // assure builtins are loaded.
            PatternStore::initializeStorage(hwc);
        }
        void clearPatSlot(int patSlot, Core::HWContext&, bool overwrite) {}

        int getIdType() const { return UserPType; }
        void loadId(Core::HWContext &hwc, bool userTxPatMem, int id, const Cosmos::ConstArrayOfInt &dat) {
            SV3DType type = getSV3DType();
            // do not access the reg bus if this is the BBus and we are in TX only 16 channel mode
            if (type != TX16Type || (type == TX16Type && isABus())) {
                Core::Register &reg(hwc.getRegister()); 
                reg.setRegisterBus(getBus());
                imageLoad(reg, dat, id, HELIOS::SV3D::PAT_DATA_MEM, HELIOS::SV3D::PAT_DATA_ALOC, false);
            }
        }
        void releaseId(Core::HWContext &hwc, int id) {
            SV3DType type = getSV3DType();
            // do not access the reg bus if this is the BBus and we are in TX only 16 channel mode
            if (type != TX16Type || (type == TX16Type && isABus())) {
                Core::Register &reg(hwc.getRegister()); 
                reg.setRegisterBus(getBus());
                PatternStore::releaseId(reg, id, HELIOS::SV3D::PAT_DATA_ALOC);
            }
        }
    };
}

//--------------------------------------------------------------------------------
RuntimeManager::PerInstrumentInfo::PerInstrumentInfo (const Core::InstrumentInfo &iInfo):
    _iInfo (iInfo), _activeDataRate (0), _stagedDataRate (0), _isClockLocked (true), _txDataRatio (0), _rxDataRatio(0), _fanOutMode(X1Mode), _speedGrade(HwSpeedGrade_4G), _type(InitialType), _usageModel(SerdesUsage)

{
    const std::string &name(iInfo.getInstr().getModule(UTL_HSI_PATTERN_GENERATOR).getId().getName()); // "HSIPG"
    std::string var(name.substr(10,2));
    std::string rev(name.substr(13,3));
    int irev(0);
    if ((var == "09") && !rev.empty()) irev = atoi(rev.c_str());

    int ivar(0);
    if (var.empty() == false) ivar = atoi(var.c_str());
    _type = TX32RX24Type;
    if (ivar == 11) 
        _type = TX32Type;

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    if (hwc.isSimMode()) {
        irev = 12; // keep this to latest rev;
        bool use1024Slots = (getenv("HSI2X_1024_PAT_SLOTS") != NULL);
        if (use1024Slots)
            irev = Hw1024PatSlotRev;
    }
    _rev = irev;

    int numRamPats = Num_PatternLocations;
    if (_rev >= Hw1024PatSlotRev || _type == TX32Type)
        numRamPats = Num_PatternLocations1024;    

    if (irev >= 10 || _type == TX32Type) {
        _sectionA   = new TxAPatStore(this, iInfo, numRamPats);
        _sectionB   = new TxBPatStore(this, iInfo, numRamPats, _sectionA->getTxStorage());
    }
    else {
        _sectionA = new OldRevSeqStore(this, iInfo.getInstr().getRegisterBusByName("SV3BusA"), numRamPats);
        _sectionB = new OldRevSeqStore(this, iInfo.getInstr().getRegisterBusByName("SV3BusB"), numRamPats);
    }
}

//--------------------------------------------------------------------------------
RuntimeManager::PerInstrumentInfo::~PerInstrumentInfo ()
{
    delete _sectionA;
    delete _sectionB;
}

//--------------------------------------------------------------------------------
void RuntimeManager::PerInstrumentInfo::setDataRate (Cosmos::ulong64 data_rate)
{
    _stagedDataRate = data_rate;
}

Cosmos::ulong64 RuntimeManager::PerInstrumentInfo::getDataRate() const
{
    return _stagedDataRate;
}

Cosmos::ulong64 RuntimeManager::PerInstrumentInfo::getActiveDataRate() const
{
    return _activeDataRate;
}

void RuntimeManager::PerInstrumentInfo::clearStagedDataRate()
{
    _stagedDataRate = 0;
    _activeDataRate = 0;
}

Cosmos::ulong64 RuntimeManager::PerInstrumentInfo::activateDataRate() 
{
    if (_stagedDataRate != 0) _activeDataRate = _stagedDataRate;
    return _activeDataRate;
}

bool RuntimeManager::PerInstrumentInfo::needToActivateDataRate() const 
{
    return (_stagedDataRate != 0) && (_stagedDataRate != _activeDataRate);
}

void RuntimeManager::PerInstrumentInfo::setClockLockStatus (bool status)
{
    _isClockLocked = status;
}

void RuntimeManager::PerInstrumentInfo::setTxDataRatio (unsigned int data_ratio)
{
    _txDataRatio = data_ratio;
}

void RuntimeManager::PerInstrumentInfo::setRxDataRatio (unsigned int data_ratio)
{
    _rxDataRatio = data_ratio;
}

void RuntimeManager::PerInstrumentInfo::setFanOutMode (FanOutMode fanOutMode)
{
    _fanOutMode = fanOutMode;
}

double RuntimeManager::PerInstrumentInfo::getDecimationLsb () const
{
    unsigned int dataRatio = _txDataRatio;

    if (_activeDataRate > 0) {
        // Determine the value of the data-ratio replication period
        if (dataRatio == 0) { // sim support
            if      ((_activeDataRate/10) > 6.4e9)   dataRatio =  1;
            else if ((_activeDataRate/10) > 3.2e9)   dataRatio =  2;
            else if ((_activeDataRate/10) > 1.6e9)   dataRatio =  4;
            else if ((_activeDataRate/10) > 800.0e6) dataRatio =  8;
            else                                     dataRatio = 16;
        }
        return (1/(double) (_activeDataRate/10)) / dataRatio;
    }
    else {
        dataRatio = 1;
        return (1/(double) (12.8e9)) / dataRatio; // something went wrong; set it to the default value (fastest rate, 12.8G)
    }       
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
RuntimeManager::PatternStore::PatternStore(const PerInstrumentInfo* parent,Core::RegisterBus &b, int numEntries, int numPages):
    _perInstrParent(parent), _myBus(b), _numItems(numEntries), _numPages(numPages), 
    _memTbl(new StoredImage[numEntries]), 
    _oldestPrepCount(0), _txDriveMask(0xffff), _doParallelLoad(false), _pinModesDirty(true)
{
}

RuntimeManager::PatternStore::~PatternStore()
{
    delete[] _memTbl;
}

const Helios::BitImage &RuntimeManager::PatternStore::getImage(int id) const
{
	    id &= SV3dIdMask;
		    if (id < _numItems) return _memTbl[id].getImage();
			    return BitImage::nullImage();
}

bool RuntimeManager::PatternStore::checkAndMarkLoaded(int id, const Helios::BitImage &img)
{
    Helios::RuntimeManager &mgr(Helios::RuntimeManager::Reference());

    id &= SV3dIdMask;
    if (id < _numItems) 
        if (_memTbl[id].getImage() == img) {
            _memTbl[id].setLastPrepId(mgr.getCurrentPrepCount());
            return true;
        }
    return false;
}

int RuntimeManager::PatternStore::loadImage(Core::HWContext &hwc, RuntimeManager::PatternStore::LoadableImage &img, RuntimeManager::PatType ptype, bool digitalData)
{
    Helios::RuntimeManager &mgr(Helios::RuntimeManager::Reference());

    uint64_t usedPages(0), currentPrepUsedPages(0);
    int freeIdx(-1);
    int firstItem((_numItems==NumSeqPats)?0:FirstUserPat);
    for(int i(firstItem); i<_numItems; ++i) {
        if (!_memTbl[i].getLastPrepId()) {
            if (freeIdx == -1) freeIdx = i;
        }
        else if (_memTbl[i].compareMerge(img)) {
            _memTbl[i].setLastPrepId(mgr.getCurrentPrepCount());
            return i | getIdType(); // Return existing image location
        } 
        else if (_numPages != 0) {
            if (_memTbl[i].getLastPrepId() == mgr.getCurrentPrepCount())
                currentPrepUsedPages += ((_memTbl[i].getLoadedBits()+MinPatBitSize-1) / MinPatBitSize);
            usedPages += ((_memTbl[i].getLoadedBits()+MinPatBitSize-1) / MinPatBitSize);
        }
    }

    unsigned int neededPages(!_numPages?0:(img.getLoadableBits()+MinPatBitSize-1) / MinPatBitSize);
    unsigned int availPgs(_numPages - usedPages);

    std::string imgType("image");
    std::string imgName = img.getName().cString();
    std::string seqName(imgName);
    std::string datasetName(imgName);
    bool containsSequence = false;
    if (imgName.find("-Dataset:") != std::string::npos) {
        imgType="Dataset";
        std::size_t found = imgName.find("-Dataset:");
        seqName = imgName.substr(0, found);
        datasetName = imgName.substr(found+9);
    }
    else if (imgName.find("-Wavelet:") != std::string::npos) {
        imgType="Wavelet";
        std::size_t found = imgName.find("-Wavelet:");
        seqName = imgName.substr(0, found);
        datasetName = imgName.substr(found+9);
    }
    else if (imgName.find("-Seq:") != std::string::npos) {
        imgType="image";
        std::size_t found = imgName.find("-Seq:");
        seqName = imgName.substr(0, found);
        datasetName = imgName;
        containsSequence = true;
    }
    else if (imgName.find("-Mrg") != std::string::npos) {
        imgType="image";
        std::size_t found = imgName.find("-Mrg");
        seqName = imgName.substr(0, found);
        datasetName = imgName;
    }
    
    HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(getBus().getRsrcId()));
    if ( (neededPages + currentPrepUsedPages) > _numPages) {
        Cosmos::ulong64 maxPages = _numPages;
        Cosmos::ulong64 maxMemAvailable = maxPages * MinPatBitSize; 
        std::stringstream errorDetail;
        if (digitalData == false) {
            errorDetail << "Unable to load sequece \"" << seqName << "\". Unable to allocate memory for " << imgType;
            errorDetail << " \"" << datasetName << "\". The " << imgType << " requires " << (neededPages * MinPatBitSize);
            errorDetail << " data bits while only " << (availPgs * MinPatBitSize) << " bits are available. Previously allocated memory consumed " << (currentPrepUsedPages * MinPatBitSize);
            errorDetail << " data bits out of maximum " << maxMemAvailable << " data bits for \"" << (heliosDriver->GetDriverName()) << "\" instrument.";
        }
        else {
            // the pattern being loaded is a digital pattern
            errorDetail << "Unable to load pattern \"" << datasetName << "\". Unable to allocate enough memory. The Pattern requires " << (neededPages*MinPatBitSize);
            errorDetail << " vectors of memory while only " << (availPgs*MinPatBitSize) << " vectors are available. Previously allocated memory consumed " << (currentPrepUsedPages*MinPatBitSize);
            errorDetail << " vectors out of maximum " << (maxPages*MinPatBitSize) << " vectorss for \"" << (heliosDriver->GetDriverName()) << "\" instrument.";
        }
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorDetail.str().c_str());
        return -1;
    }

    if ((freeIdx < 0) || (availPgs < neededPages)) {

        if (dbgFlags & 0x4)
            std::cout<<"****"<<_myBus.getName()<<" Creating space for: "<<img.getName()<<" NeededBits:"<<img.getLoadableBits()
                     <<", NeededPages:"<<neededPages<<", UsedPages:"<<usedPages<<", currentPrepUsedPages:"<<currentPrepUsedPages
                     <<", availablePages:"<<availPgs
                     <<std::endl;

        unsigned int availPgs(_numPages - usedPages);
        unsigned int preAvail(_numPages);
        Helios::DataManager &dMgr(Helios::DataManager::Reference());
        bool containsDigital = (dMgr.containsDigital() && ptype == PatType::Tx);

        while(containsDigital == false && ((digitalData == false || containsSequence == true) && ((freeIdx < 0) ||  ((availPgs < neededPages) && (preAvail != availPgs)))))  {
            preAvail = availPgs;
            unsigned int oldest = mgr.getCurrentPrepCount();
            int Idx(-1);
            for(int i(firstItem); i<_numItems; ++i) {
                unsigned int lid(_memTbl[i].getLastPrepId());
                if ((lid != 0) && (lid < oldest)) { oldest = lid; Idx=i; }
            }
            freeIdx = Idx; // reuse oldest sequence slot.           
            if (freeIdx < 0) break;
            if (_oldestPrepCount == oldest) _oldestPrepCount = oldest+1;

            availPgs += ((_memTbl[freeIdx].getLoadedBits()+MinPatBitSize-1) / MinPatBitSize);
            if (dbgFlags & 0x4)
                std::cout<<"****"<<_myBus.getName()<<" Releasing space of: "<<(_memTbl[freeIdx].getName())<<", Index:"<<freeIdx
                         <<" ReleasingBits:"<<(_memTbl[freeIdx].getLoadedBits())
                         <<", ReleasingPages:"<<((_memTbl[freeIdx].getLoadedBits()+MinPatBitSize-1) / MinPatBitSize)
                         <<", availablePages:"<<availPgs
                         <<std::endl;

            releaseId(hwc, freeIdx);
        }
        if (freeIdx < 0) {
            std::stringstream errorDetail;
            if (digitalData == false) {
                errorDetail << "Unable to load sequece \"" << seqName << "\". Unable to free-up memory for " << imgType;
                errorDetail << " \"" << datasetName << "\". The " << imgType << " exceeds the maximum number of Pattern slots 124 available for \"";  
                errorDetail << (heliosDriver->GetDriverName()) << "\" instrument.";
            }

            else {

                if (containsSequence == false) {
                    int maxPatternSlots = Num_PatternLocations-4;
                    // the pattern being loaded is a digital pattern
                    errorDetail << "Unable to load pattern \"" << datasetName << "\". The maximum number of Pattern slots " << maxPatternSlots << " have been used for the \"";
                    errorDetail << (heliosDriver->GetDriverName()) << "\" instrument.";
                }
                else {
                    // the sequence being loaded is a digital pattern
                    errorDetail << "Unable to burst \"" << seqName << "\". The maximum number of Sequence slots " << Num_SequenceLocations << " have been used for the \"";
                    errorDetail << (heliosDriver->GetDriverName()) << "\" instrument.";
                }
            }
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorDetail.str().c_str());
            return -1;
        }
        if (neededPages > availPgs) {
            std::stringstream errorDetail;
            Cosmos::ulong64 maxPages = _numPages;
            Cosmos::ulong64 maxMemAvailable = maxPages * MinPatBitSize; 
            if (digitalData == false) {
                errorDetail << "Unable to load sequece \"" << seqName << "\". Unable to free-up memory for " << imgType;
                errorDetail << " \"" << datasetName << "\". The " << imgType << " requires " << (neededPages * MinPatBitSize);
                errorDetail << " data bits while only " << (availPgs * MinPatBitSize) << " bits are available. Previously allocated memory consumed " << (currentPrepUsedPages * MinPatBitSize);
                errorDetail << " data bits out of maximum " << maxMemAvailable << " data bits for \"" << (heliosDriver->GetDriverName()) << "\" instrument.";
            }
            else {
                // the pattern being loaded is a digital pattern
                errorDetail << "Unable to load pattern \"" << datasetName << "\". Unable to allocate enough memory. The Pattern requires " << (neededPages*MinPatBitSize);
                errorDetail << " vectors of memory while only " << (availPgs*MinPatBitSize) << " vectors are available. Previously allocated memory consumed " << (currentPrepUsedPages*MinPatBitSize);
                errorDetail << " vectors out of maximum " << (maxPages*MinPatBitSize) << " vectorss for \"" << (heliosDriver->GetDriverName()) << "\" instrument.";
            }
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorDetail.str().c_str());
            return -1;
        }
    }
    else if (!_oldestPrepCount) _oldestPrepCount = mgr.getCurrentPrepCount();

    _memTbl[freeIdx].updateImage(img);
    _memTbl[freeIdx].setLastPrepId(mgr.getCurrentPrepCount());    
    
    
    if (dbgFlags & 0x4)
        std::cout<<_myBus.getName()<<" allocated "<<(_numPages==0?"Seq":_numPages==NumFpgaMemPages?"Fpga":"DRam:")
                 <<img.getName()<<" Index:"<<freeIdx<<", PrepCount:"<<mgr.getCurrentPrepCount()
                 <<", UsedPages:"<<usedPages<<", Needed:"<<neededPages
                 <<std::endl;

    int hwId(freeIdx | getIdType());
    loadId(hwc, (ptype == RuntimeManager::PatType::Tx) ? true : false, hwId, img.getLoadableImage());
    return hwId;
}

void RuntimeManager::PatternStore::releaseImage(Core::HWContext &hwc, int id, const BitImage &img) 
{
    id &= SV3dIdMask;
    if (id < _numItems) 
        if (_memTbl[id].getImage() == img) {
            _memTbl[id].clearImage();
            releaseId(hwc, id);
        }
}

void RuntimeManager::PatternStore::initializeStorage(Core::HWContext &hwc) 
{
    for(int i(0); i<_numItems; ++i)  // clear MemTbl
        _memTbl[i].clearImage();

    loadBuiltins(hwc); 

    // Mark useCount so nothing matches any existing object incase one still exists.
    _oldestPrepCount = 0;
}

void RuntimeManager::PatternStore::clearPatSlot(int patSlot, Core::HWContext&, bool) 
{
    _memTbl[patSlot].clearImage();
}


//-----------------------------------------------------
void RuntimeManager::PatternStore::loadBuiltins(Core::HWContext &hwc) 
{
    // Load the builtin images to HW.
    int darr[5];  // 2 Words for zero/toggle pattern.
    darr[0] = 0, darr[1] = 0;
    const Cosmos::ConstArrayOfInt buf2(darr, 2, false);
    loadId(hwc, false, BltInZeroIdx, buf2); // Load Zero pattern ID.
    darr[0] = 0xffffffff, darr[1] = 0xffffffff;
    loadId(hwc, false, BltInOneIdx, buf2); // Load One pattern ID.
    darr[0] = 0xaaaaaaaa, darr[1] = 0xaaaaaaaa;
    loadId(hwc, false, BltInToggIdx, buf2); // Load Toggle pattern ID
    
    darr[0]=0xeb53b03e, darr[1]=0x53b03e05, darr[2]=0xb03e05eb, darr[3]=0x3e05eb53, darr[4]=0x5eb53b0;
    const Cosmos::ConstArrayOfInt buf5(darr, 5, false);
    loadId(hwc, false, BltInK28p5Idx, buf5); // Load K28p5 pattern ID
}



void RuntimeManager::PatternStore::imageLoad(Core::Register &reg, const Cosmos::ConstArrayOfInt &patData, 
                                             int id, int pdatReg, int alocReg, bool allocOnly)
{ // Write image to HW.

    if (dbgFlags & 0x2)
        std::cout << "PatternStore::imageLoad Loading " << patData.size() << " integer values. id = " << hex <<  id << dec << endl;

    id &= SV3dIdMask;
    reg.write(HELIOS::SV3D::CFG_TARGT_MSK, id); // Point to pattern ID.
    int allocSize(0);
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    int numWords = patData.size();
    if (numWords <= 0x800) {
        reg.dmaWrite(pdatReg, patData); // Write pattern data directly.
    }
    else { // Large block mode needed.
        reg.write(alocReg, patData.size()*4); // First allocate pattern space (in bytes).
        hwc.usDelay().wait(100);
        // SPR172960 - if readback of allocated size is not same as requested, the SV3 module is about to throw Timeout error;
        //           - temp fix: reading the reg multiple times, enables the driver to recover.
        if ( !hwc.isSimMode()) {
            for (int ii=0; ii<10; ii++) {  
                allocSize = reg.read(pdatReg == HELIOS::SV3D::PAT_DATA_MEM ? HELIOS::SV3D::PAT_DATA_LEN : HELIOS::SV3D::PAT_RDAT_LEN);
                if (allocSize == (patData.size()*4)) { break; }
                if (dbgFlags & 0x2)
                    std::cout << "ReadBack of Alloc Size timeout, index = " << ii << std::endl;
                
                hwc.usDelay().wait(100);
            }
        }

        if ( !hwc.isSimMode() && (allocSize != (patData.size()*4)) ) {
            if (dbgFlags & 0x2)
                std::cout << "######## Cannot Allocate memory, timeout, id = " << hex << id << dec << std::endl;
            std::stringstream errorDetail;
            HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(getBus().getRsrcId()));
            errorDetail << "Internal failure during pattern load for \"" << (heliosDriver->GetDriverName()) << "\" instrument.";
            UTL_ReportError (UTL_ERR_INTERNAL, errorDetail.str().c_str());
            return;
        }

        if (allocOnly) return;

        reg.write(HELIOS::SV3D::CFG_TARGT_MSK, 0x80000000 | id); // Set to block mode.
        for(int tsize(0), wsize(0); tsize < patData.size(); tsize += wsize) {
            wsize = patData.size() - tsize;
            if (wsize > 0x800) wsize = 0x800;
            const Cosmos::ConstArrayOfInt wdat(&patData[tsize], wsize, false);
            reg.dmaWrite(pdatReg, wdat); // Write pattern data block
        }
        reg.write(HELIOS::SV3D::CFG_TARGT_MSK, id); // Done writing, disable block mode.
    }

    if ((allocSize != 0) && (dbgFlags & 0x2)) {
        int patSize(reg.read(pdatReg == HELIOS::SV3D::PAT_DATA_MEM ? HELIOS::SV3D::PAT_DATA_LEN : HELIOS::SV3D::PAT_RDAT_LEN));
        std::cout<<((pdatReg==HELIOS::SV3D::PAT_DATA_MEM)?" TX":" RX")
                 <<" PatternStore::ImageLoad: "<<reg.getRegisterBusName()<<" writeSize="<<patData.size()*4
                 << " allocSize="<<allocSize
                 << " imageSize="<<patSize
                 <<std::endl;
    }
}

void RuntimeManager::PatternStore::releaseId(Core::Register &reg, int id, int paloc)
{
    id &= SV3dIdMask;
    reg.write(HELIOS::SV3D::CFG_TARGT_MSK, id); // Point to pattern ID.
    reg.write(paloc, 0);  // Clear SV3D memory allocation.
}

long long RuntimeManager::PatternStore::getUsedSize()
{
    int usedPages(0);
    int firstItem((_numItems==NumSeqPats)?0:FirstUserPat);
    for(int i(firstItem); i<_numItems; ++i) {
        if (_memTbl[i].getLastPrepId()) {
            usedPages += ((_memTbl[i].getLoadedBits()+MinPatBitSize-1) / MinPatBitSize);
        }
    }

    return (usedPages *MinPatBitSize);
}


std::map<int, long long> RuntimeManager::PatternStore::getPatSlotSizes()
{
    std::map<int, long long> slotSize;
    int firstItem((_numItems==NumSeqPats)?0:FirstUserPat);
    for(int i(firstItem); i<_numItems; ++i) {
        if (_memTbl[i].getLastPrepId()) {
            slotSize[i] =  ((_memTbl[i].getLoadedBits()+MinPatBitSize-1) / MinPatBitSize)*MinPatBitSize;
        }
    }

    return slotSize;
}

int RuntimeManager::PatternStore::getPatSlotsUsed()
{
    int usedPages(0);
    int firstItem((_numItems==NumSeqPats)?0:FirstUserPat);
    int slotsUsed = 0;
    for(int i(firstItem); i<_numItems; ++i) {
        if (_memTbl[i].getLastPrepId()) 
            slotsUsed++;
    }

    return slotsUsed;
}

void RuntimeManager::PatternStore::enableTxDriveMask(unsigned int chanMask)
{
    _txDriveMask = (_txDriveMask | chanMask) & (0xffff);
}

void RuntimeManager::PatternStore::disableTxDriveMask(unsigned int chanMask)
{
    _txDriveMask = (_txDriveMask & (~chanMask)) & (0xffff);
}

//--------------------------------------------------------------------------------
RuntimeManager::PatternStore::StoredImage::StoredImage():
    _expandedRpts(0), _lastPrepId(0)
{
}

RuntimeManager::PatternStore::StoredImage::~StoredImage()
{
}

void RuntimeManager::PatternStore::StoredImage::clearImage()
{
    _bitImage     = BitImage::nullImage();
    _expandedRpts = 0;
    _name         = Cosmos::PooledString::nullStr();
    _lastPrepId   = 0;
}

bool RuntimeManager::PatternStore::StoredImage::compareMerge(LoadableImage &img)
{
    return img.compareAndMergeIfSame(_bitImage, _expandedRpts);
}

void RuntimeManager::PatternStore::StoredImage::updateImage(LoadableImage &img)
{
    _bitImage     = img.getImage();
    _expandedRpts = img.getExpandedRpts();
    _name         = img.getName();
}

void RuntimeManager::PatternStore::StoredImage::setLastPrepId(unsigned int id)
{
    _lastPrepId = id;
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
RuntimeManager::PatternStore::LoadableImage::LoadableImage(const Cosmos::PooledString &n, const Helios::BitImage &i, int r): 
    _name(n), _parImage(i), _expandRpts(r), _wasMerged(false)
{
}

RuntimeManager::PatternStore::LoadableImage::LoadableImage(const LoadableImage &rhs):
    _name(rhs._name), _parImage(rhs._parImage), _expandRpts(rhs._expandRpts), _wasMerged(rhs._wasMerged)
{
}

RuntimeManager::PatternStore::LoadableImage::~LoadableImage()
{
}

bool RuntimeManager::PatternStore::LoadableImage::operator<(const LoadableImage &rhs) const 
{
    if (_expandRpts <  rhs._expandRpts) return true;
    if (_expandRpts != rhs._expandRpts) return false; // if not equal do not look at bitImage;
    return _parImage < rhs._parImage;
}

bool RuntimeManager::PatternStore::LoadableImage::compareAndMergeIfSame(const Helios::BitImage &lhs, unsigned int eRpts)
{
    if (getExpandedRpts() != eRpts) return false; // Expansion must match.
    if (lhs.getUid() == _parImage.getUid()) return true; // We match exact objects.

    // If match content.  Merge so we reference same internal ByteArray object.
    if (!lhs.compareAndMergeIfSame(_parImage, _wasMerged)) 
        return false; // No match
    if (!_wasMerged) {
        if (!_parImage.compareAndMergeIfSame(lhs, true))
            return false; // No match
        _wasMerged = true;
    }
    return true;
}

namespace {
    int calcGcd(int a, int b) {
        int tmp;
        while (b != 0) {
            tmp = b;
            b = a % b;
            a = tmp;
        }
        return a;
    }

    void printExpnd(const RuntimeManager::PatternStore::LoadableImage &img, const Cosmos::ConstArrayOfInt &eArr) {
        const Cosmos::ConstArrayOfOctet bArr(img.getImage().get());

        std::cout<<" "<<img.getName()<<" Img:"<<img.getImage().validBits();
        if (img.getExpandedRpts() > 1) std::cout<<",Expand:"<<img.getLoadableBits();
        std::cout<<" =="<<std::hex<<std::setfill('0');
        for(int i(0); i<bArr.size(); ++i) 
            std::cout<<" "<<std::setw(2)<<(unsigned int)bArr[i];

        std::cout<<std::dec<<"\n Loaded:"<<eArr.size()*32<<"=="<<std::hex;
        for(int i(0); i<eArr.size(); ++i) 
            std::cout<<" "<<std::setw(8)<<eArr[i];

        std::cout<<std::dec<<std::setfill(' ')<<std::endl;
    }
}

const Cosmos::ConstArrayOfInt &RuntimeManager::PatternStore::LoadableImage::getLoadableImage() const
{
    const unsigned int imgBits(_parImage.validBits());
    if ((_constImage.size() == 0) && (imgBits > 0)) {
        unsigned int loadSize(imgBits);
        if (getExpandedRpts() > 1) { // Determine min size to write, must be 64bit multiple.
            loadSize = ((64 * imgBits) / calcGcd(64, imgBits));
            if (loadSize > 512) { // Let small patterns try to fit in 512 word size. Big pats need full expansion.
                if (dbgFlags & 0x2) std::cout<<"GetLoadableImage()"<<getExpandedRpts()<<" "<<loadSize;
                loadSize = ((512 * imgBits) / calcGcd(512, imgBits));
                if (dbgFlags & 0x2) std::cout<<"  final LoadSize= "<<loadSize<<std::endl;
            }
        }

        if (loadSize > imgBits) {
            _expndImage.resize(loadSize / 32);
            //-----------------------------------------------------
            // Expand image to loadSize.
            //  Image array is bytes, must read as bytes so not to over-run the memory and get an unitialize memory read error.
            const unsigned char * const imgPtr(_parImage.get().getBuffer());
            unsigned char *destPtr((unsigned char*)_expndImage.getBuffer());
            unsigned int genBits(0);
            if ((imgBits %8) == 0) { // Even byte size, do simple copy loop.
                for(int x(imgBits/8); genBits<loadSize; genBits+=imgBits, destPtr+=x)
                    memcpy(destPtr, imgPtr, x);
            }
            else { // Do serial bitStream expansion
                union {
                    unsigned char btbl[2]; // Insertion on byte0, extraction on byte1.
                    unsigned short whole; // Shift occurs on whole object.
                } splitter;
                const unsigned char *srcPtr(imgPtr);
                int srcBits(imgBits);
                splitter.whole = *srcPtr++;  // Start with first byte of imagePtr.
                int shift((srcBits >= 8) ? 8 : srcBits);
                unsigned int validBits(8); // Image bits are packed to MSB.
                unsigned int spaceBits(8 - shift);
                srcBits -= shift;
                if (!srcBits) {
                    srcPtr  = imgPtr; // Restart new image.
                    srcBits = imgBits;
                }
                while(true) {
                    splitter.whole <<= shift;
                    validBits += shift;
                    spaceBits += shift;
                    if (validBits >= 16) {
                        *destPtr++ = splitter.btbl[1]; // Extract shifter bits 15-8
                        genBits  += 8; 
                        if (genBits >= loadSize) break; // Exit loop.
                        validBits -= 8;
                    }
                    if (spaceBits >= 8) {
                        splitter.whole |= (*srcPtr++ & 0x00ff);
                        if (srcBits > 8) {
                            spaceBits = 0;
                            shift     = 8;
                            srcBits  -= 8;
                        }
                        else {
                            spaceBits = 8 - srcBits; // LSB = spaceBits.
                            shift     = srcBits;
                            srcPtr    = imgPtr; // Restart new image.
                            srcBits   = imgBits;
                        }
                    }
                    else shift = 8 - spaceBits; // Re-align for insert.

                    if ((validBits+shift) > 16) // Re-align for extract.
                        shift = 16 - validBits;
                }
            }
            _constImage.setBuffer(_expndImage.getBuffer(), _expndImage.size(), false);
        }
        else  // Size match: make const Int array directly reference BitImage ByteArray
            _constImage.setBuffer((const int*)_parImage.get().getBuffer(), _parImage.get().size()/4, false);
        
        if (dbgFlags & 0x4)
            printExpnd(*this, _constImage);
    }
    return _constImage;
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
RuntimeManager::FixtureCal::FixtureCal() : _calValues(), _maxValue(0)
{
}


//--------------------------------------------------------------------------------
RuntimeManager::FixtureCal::~FixtureCal()
{
}


//--------------------------------------------------------------------------------
void RuntimeManager::FixtureCal::clearSetup ()
{
    _calValues.clear();
    _maxValue = 0;
}


//--------------------------------------------------------------------------------
// Submit calibration factors (Adapterboard trace lengths). The argument is a map
// indexed by SitelessHwResource and contains calibration value in femtoseconds
void RuntimeManager::FixtureCal::submit (std::map <Core::SitelessHwResource, unsigned int> &values)
{
    for(std::map <Core::SitelessHwResource, unsigned int>::iterator valueIter=values.begin(); valueIter!=values.end(); ++valueIter) {
        std::map <Core::SitelessHwResource, CalValues>::iterator calStructIter = _calValues.find(valueIter->first);
        if (calStructIter != _calValues.end()) {       // update the existing entry
            CalValues cal_values(valueIter->second);
            calStructIter -> second = cal_values;
        }
        else {                                         // add a new entry
            CalValues cal_values(valueIter->second);
            _calValues.insert(std::pair<Core::Resource, CalValues>(valueIter->first, cal_values));
        }
    }
}


//--------------------------------------------------------------------------------
void RuntimeManager::FixtureCal::resolve ()
{
    // The FixtureCal resolve routine needs to be called after a data-rate change. This is
    // because the data rate affects the coarse TX delay resolution. Hence with each
    // data rate change the delay values have to be recalculated.
    // The resolve routine will use both coarse and fine adjust capabilities of the SV3D
    // module. The resolve routine caches both values. The SERDES.SetDriveOffset() API
    // will also use the coarse value for controlling the user delay. Therefore, the 
    // SERDES.SetDriveOffset() API needs to have access to the coarse delay value from the
    // fixture calibration delay. The SERDES.SetDriveOffset() API will add the user delay
    // and the fixture calibration delay and write the value to FW (as there is one FW
    // egister that we use for fixture cal and user-lane-delay).
    // 
    // The resolve routine performs the following:
    //     1) Determine the decimation lsb 
    //     2) Normalize the trace prop delay values within a TXGroup to half decimation lsb
    //     3) Determine the slowest lane (max user trace prop. delay). This is used to 
    //        calculate the per lane coarse delay setting and the per TX group fine delay
    //     4) Iterate through all the fixture cal resourece, calculate the delta between it
    //        and the max lane. Then calculate the coarse delay value.
    //     5) Iterate through all the TX groups, average the (upto) 4 lane values and compare 
    //        it to the max lane value. Calculate the fine adjust based off that delta.
    //
    //

    if (_calValues.size() <= 0) // no fixture calibration specified
        return;

    // Step #1 - Obtain the decimation-LSB for each of the instruments and clear previous coarse and fine settings.
    Helios::RuntimeManager &mgr(Helios::RuntimeManager::Reference());
    Core::SitelessHwResource lanes;
    std::vector<Cosmos::ulong64> decimationLSBs;                                                  // indexed by slot contains the decimation LSB of the instrument
    for (std::map <Core::SitelessHwResource, CalValues>::iterator iter=_calValues.begin(); iter!=_calValues.end(); ++iter) {
        lanes |= iter->first;
        PerInstrTable::const_iterator instrIter(mgr._instrTable.find((iter->first).getSlotId()));
        if (instrIter != mgr._instrTable.end()) {
            int const slot(instrIter -> second -> getInstrInfo().getSlotId());
            if ((slot >= 0) && (static_cast<unsigned int> (slot) >= decimationLSBs.size()))
                decimationLSBs.resize(slot + 1);
            decimationLSBs[slot] = instrIter->second->getDecimationLsb() * 1e15;                  // decimation LSB in terms of femto seconds
        }
        iter->second.coarseSteps = 0;
        iter->second.fineDelay = 0;
    }

    // Step #2 - Loop through the TxGroups and normalize the (upto 4) TX lanes to 1/2 lsb. Store the results in calValues.coarseSteps
    for(Helios::TxGroupLaneIter txLaneIter(lanes); !txLaneIter.atEnd(); ++txLaneIter) {
        Cosmos::ulong64 groupMin = 0xffffffffffffffff;
        Cosmos::ulong64 groupMax = 0;
        Core::SitelessHwResource grpLanes;
        txLaneIter.getGroupRsrc(grpLanes);
        for(Core::RsrcItemIter rIter(grpLanes); !rIter.atEnd(); ++rIter) {                        // iterate through the group of upto 4 lanes
            std::map <Core::SitelessHwResource, CalValues>::iterator calStructIter = _calValues.find(rIter.getRsrcId());
            if (calStructIter != _calValues.end()) {
                if (calStructIter->second.userDefinedRsrc == true) {
                    if (calStructIter->second.fixtureCalTxValue < groupMin)
                        groupMin = calStructIter->second.fixtureCalTxValue;
                    if (calStructIter->second.fixtureCalTxValue > groupMax)
                        groupMax = calStructIter->second.fixtureCalTxValue;
                }
            }
        }
        int const slot(txLaneIter.getFirstResourceItem().getSlotId());
        if ((slot >= 0) && (static_cast<unsigned int> (slot) < decimationLSBs.size())) {
            Cosmos::ulong64 halfLSB = decimationLSBs[slot] / 2;
            if ((groupMax - groupMin) > halfLSB) {
                for(Core::RsrcItemIter rIter(grpLanes); !rIter.atEnd(); ++rIter) {                    // iterate through the group of upto 4 lanes
                    std::map <Core::SitelessHwResource, CalValues>::iterator calStructIter = _calValues.find(rIter.getRsrcId());
                    if ((calStructIter != _calValues.end()) && (calStructIter->second.userDefinedRsrc == true)) {
                        int numSteps = (groupMax - calStructIter->second.fixtureCalTxValue + halfLSB) / decimationLSBs[slot];
                        calStructIter->second.coarseSteps = numSteps;
                    }
                }
            }
        }
    }

    // Step #3 - Find the max lane
    _maxValue = 0;
    for (std::map <Core::SitelessHwResource, CalValues>::iterator calStructIter=_calValues.begin(); calStructIter!=_calValues.end(); ++calStructIter) {
        if (calStructIter->second.userDefinedRsrc == true) {
            int const slot(calStructIter->first.getSlotId());
            if ((slot >= 0) && (static_cast<unsigned int> (slot) < decimationLSBs.size())) {
                Cosmos::ulong64 coarseDelay = calStructIter->second.coarseSteps * decimationLSBs[slot];
                if ((calStructIter->second.fixtureCalTxValue + coarseDelay) > _maxValue) {
                    _maxValue = calStructIter->second.fixtureCalTxValue + coarseDelay;
                }
            }
        }
    }

    // Step #4 - Determine the Coarse value
    for (std::map <Core::SitelessHwResource, CalValues>::iterator calStructIter=_calValues.begin(); calStructIter!=_calValues.end(); ++calStructIter) {
        if (calStructIter->second.userDefinedRsrc == true) {
            int const slot(calStructIter->first.getSlotId());
            if ((slot >= 0) && (static_cast<unsigned int> (slot) < decimationLSBs.size())) {
                Cosmos::ulong64 delta = _maxValue - (calStructIter->second.fixtureCalTxValue + (calStructIter->second.coarseSteps * decimationLSBs[slot]));
                calStructIter->second.coarseSteps += delta / decimationLSBs[slot];
            }
        }
    }

    // Step #5 - Use fine adjust to normalize the TX groups
    for(Helios::TxGroupLaneIter txLaneIter(lanes); !txLaneIter.atEnd(); ++txLaneIter) {
        int const slot(txLaneIter.getFirstResourceItem().getSlotId());
        if ((slot >= 0) && (static_cast<unsigned int> (slot) < decimationLSBs.size())) {
            if (decimationLSBs[slot] > 0) {
                Core::SitelessHwResource grpLanes;
                txLaneIter.getGroupRsrc(grpLanes);
                int counter = 0;
                unsigned int aveGrpValue = 0;                                                     // used to calculate the average of the TG Group    (fixture cal delay + coarse delay) / num_lanes
                for(Core::RsrcItemIter rIter(grpLanes); !rIter.atEnd(); ++rIter) {                // iterate through the group of upto 4 lanes
                    std::map <Core::SitelessHwResource, CalValues>::iterator calStructIter = _calValues.find(rIter.getRsrcId());
                    if ((calStructIter != _calValues.end()) && (calStructIter->second.userDefinedRsrc == true)) {
                        aveGrpValue += (calStructIter->second.coarseSteps * decimationLSBs[slot]) + calStructIter->second.fixtureCalTxValue;
                        counter++;
                    }
                }
                if (counter > 1)
                    aveGrpValue = aveGrpValue / counter;
                
                int delta = _maxValue - aveGrpValue;
                for(Core::RsrcItemIter rIter(grpLanes); !rIter.atEnd(); ++rIter) {                // iterate through the group of upto 4 lanes
                    std::map <Core::SitelessHwResource, CalValues>::iterator calStructIter =  _calValues.find(rIter.getRsrcId());
                    if (calStructIter != _calValues.end()) {
                        calStructIter->second.fineDelay = delta;
                    }
                    else {
                        CalValues cal_values (0, 0, delta);                                       // the user may not have this resource, but create it as it drives the fine-delay (unique addressing)
                        _calValues.insert(std::pair<Core::Resource, CalValues>(rIter.getRsrcId(), cal_values));
                    }
                }
            }
        }
    }
}


//--------------------------------------------------------------------------------
bool RuntimeManager::FixtureCal::apply (CalControl control, const Core::SitelessHwResource &lanes, unsigned int userDelay, UIntLaneMem &result) const
{
    std::map<Core::SitelessHwResource, unsigned int> delay;
    for(Core::RsrcItemIter rIter(lanes); !rIter.atEnd(); ++rIter)
        delay.insert(std::pair<Core::SitelessHwResource, unsigned int>(*rIter, userDelay));
    return (apply (control, delay, result));
}


//--------------------------------------------------------------------------------
bool RuntimeManager::FixtureCal::apply (CalControl control, const std::map<Core::SitelessHwResource, unsigned int> &userValues, UIntLaneMem &result) const
{
    bool status = true;
    switch (control) {
        case CoarseDelay: {
            for(std::map <Core::SitelessHwResource, unsigned int>::const_iterator valueIter=userValues.begin(); valueIter!=userValues.end(); ++valueIter) {
                std::map <Core::SitelessHwResource, CalValues>::const_iterator calStructIter = _calValues.find(valueIter->first);
                int hwDelay = HELIOS_COARSE_DELAY_MAX - (valueIter->second + (calStructIter != _calValues.end() ? calStructIter->second.coarseSteps : 0));
                if (hwDelay >= HELIOS_COARSE_DELAY_MIN) {                               // reverse logic due to flipped HW Min/Max values (see header file)
                    result.assign (valueIter->first, hwDelay);
                }
                else {
                    // Constraint error condition
                    status = false;

                    // Reverse lookup the "lane" to user resources
                    std::stringstream errorPins;
                    //const Core::ResourceItem &resItem(valueIter->first.getResourceItem());
                    SV3DSiteLaneConverter rsrc(valueIter->first);
                    Core::Resource allTXRes(Core::Resource(Helios::UTL_HWTYPE_HSI_COMMON_TX));
                    int counter = 0;
                    for(Core::SiteRsrcIter siteIter(rsrc); !siteIter.atEnd(); ++siteIter) {
                        for (Core::RsrcItemIter rItr(*siteIter); !rItr.atEnd(); ++rItr) {
                            if (allTXRes.contains(rItr.getResourceItem())) {
                                const Core::ResourceItem &rItm(rItr.getResourceItem());
                                if (counter == 0)
                                    errorPins << "\"" << rItm.getName() << "\"";
                                else
                                    errorPins << ", \"" << rItm.getName() << "\"";
                                counter++;
                            }
                        }
                    }

                    HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(valueIter->first));
                    RuntimeManager &mgr(RuntimeManager::Reference());
                    PerInstrTable::const_iterator itr(mgr._instrTable.find(valueIter->first.getSlotId()));
                    if (itr == mgr._instrTable.end()) continue;
                    Cosmos::ulong64 dataRate = itr->second->getDataRate() / 10;
                    double decimationLsb = itr->second->getDecimationLsb();
                    TXOffsetConverter cvt(decimationLsb);
                    double minDelayConstraint, maxDelayConstraint;
                    cvt.getRange(minDelayConstraint, maxDelayConstraint);

                    int fixtureCalDelay = calStructIter != _calValues.end() ? calStructIter->second.coarseSteps : -1;
                    int userDelay = valueIter->second != 0 ? valueIter->second : -1.0;

                    // Three possible error conditions; each requiring different error messages
                    // 
                    // 1) fixture cal enabled and fixture cal exceeded max limit
                    // 2) fixture cal enabled and fixture cal + user delay exceeded max limit
                    // 3) fixture cal disabled and user delay exceeded max limit
                    //
                    // Error #1 - fixture cal enabled and fixture cal exceeded max limit
                    if (fixtureCalDelay > (HELIOS_COARSE_DELAY_MAX - HELIOS_COARSE_DELAY_MIN)) {
                        std::stringstream errorDetail;
                        errorDetail << "Unable to apply fixture calibration values for pin(s) " << errorPins.str().c_str();
                        errorDetail << " on the " << heliosDriver->GetDriverName() << " instrument.";
                        errorDetail << " The fixture calibration value of " << Cosmos::SecondsValue(fixtureCalDelay * decimationLsb);
                        errorDetail << " exceeds the maximum range of " << Cosmos::SecondsValue(maxDelayConstraint);
                        errorDetail << " given the data rate of " << Cosmos::RealValue(dataRate, "bps") << ".";
                        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorDetail.str().c_str());
                    }
                    // Error #2 - fixture cal enabled and fixture cal + user delay exceeded max limit
                    else if (calStructIter != _calValues.end() && ((fixtureCalDelay + userDelay) > (HELIOS_COARSE_DELAY_MAX - HELIOS_COARSE_DELAY_MIN))) {
                        std::stringstream errorDetail;
                        errorDetail << "Unable to program the DriveOffset value for pin(s) " << errorPins.str().c_str();
                        errorDetail << " on the " << heliosDriver->GetDriverName() << " instrument.";
                        errorDetail << " The drive offset value of " << Cosmos::SecondsValue((fixtureCalDelay + userDelay) * decimationLsb);
                        errorDetail << " exceeds the maximum range of " << Cosmos::SecondsValue(maxDelayConstraint);
                        errorDetail << " given the data rate of " << Cosmos::RealValue(dataRate, "bps") << ".";
                        errorDetail << std::endl << "The drive offset control is shared between fixture calibration and the SERDES.SetDriveOffset() API.";
                        errorDetail << " The drive offset value of " << Cosmos::SecondsValue((fixtureCalDelay + userDelay) * decimationLsb);
                        errorDetail << " is the combination of " << Cosmos::SecondsValue(fixtureCalDelay * decimationLsb) << " from fixture calibration";
                        errorDetail << " and " << Cosmos::SecondsValue(userDelay * decimationLsb) << " from the drive offset API.";
                        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorDetail.str().c_str());
                    }
                    // Error #3 - fixture cal disabled and user delay exceeded max limit
                    else if (userDelay > (HELIOS_COARSE_DELAY_MAX - HELIOS_COARSE_DELAY_MIN)) {
                        std::stringstream errorDetail;
                        errorDetail << "Unable to program the DriveOffset value for pin(s) " << errorPins.str().c_str();
                        errorDetail << " on the " << heliosDriver->GetDriverName() << " instrument.";
                        errorDetail << " The drive offset value of " << Cosmos::SecondsValue(userDelay * decimationLsb);
                        errorDetail << " exceeds the maximum range of " << Cosmos::SecondsValue(maxDelayConstraint);
                        errorDetail << " given the data rate of " << Cosmos::RealValue(dataRate, "bps") << ".";
                        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorDetail.str().c_str());
                    }
                    // Error #4 - fixture cal disabled and user delay failed
                    else {
                        std::stringstream errorDetail;
                        errorDetail << "Internal error. Unable to program the DriveOffset value for pin(s) " << errorPins.str().c_str() << " of " << Cosmos::SecondsValue((fixtureCalDelay + userDelay) * decimationLsb) << "on the " << heliosDriver->GetDriverName() << " instrument. Fixture delay " << fixtureCalDelay << ", user delay " << userDelay << ", decimation " << Cosmos::SecondsValue(decimationLsb);
                        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorDetail.str().c_str());
                    }
                }
            }
            break;
        }
        case FineDelay: {
            Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
            for(std::map <Core::SitelessHwResource, unsigned int>::const_iterator valueIter=userValues.begin(); valueIter!=userValues.end(); ++valueIter) {
                std::map <Core::SitelessHwResource, CalValues>::const_iterator calStructIter = _calValues.find(valueIter->first);
                int hwDelay = HELIOS_FINE_DELAY_MIN + valueIter->second + (calStructIter != _calValues.end() ? calStructIter->second.fineDelay : 0);
                Helios::TxGroupLaneIter txGrpIter(valueIter->first);
                Core::SegmentRsrcIter segLaneItr(valueIter->first);
                Core::Resource txGrpRsrc = rmgr.getResourceId(segLaneItr.getRegisterBus().getBaseRsrc() + txGrpIter.getGroupId()); // get representative resource for TxGroup that "valueIter-first"
                if ((hwDelay >= HELIOS_FINE_DELAY_MIN) && (hwDelay <= HELIOS_FINE_DELAY_MAX)) {
                    result.assign (txGrpRsrc, hwDelay);
                }
                else {
                    result.assign (txGrpRsrc, HELIOS_FINE_DELAY_MIN); // this can only happen if the coarse delay exceeded its range
                }
            }
            break;
        }
        default: {
            status = false;
            break;
        }
    }
    return status;
}


//--------------------------------------------------------------------------------
void RuntimeManager::FixtureCal::debugDump (FILE *fp, int indent) const
{
    fprintf (fp, "\n%sStart of RuntimeManager::FixtureCal::debugDump()\n", EV_NS(ev_Indent(indent)));

    int minError = 0;
    int maxError = 0;
    unsigned int minUser = 0xffffffff;
    unsigned int maxUser = 0;
    RuntimeManager &mgr(RuntimeManager::Reference());
    std::cout << EV_NS(ev_Indent(indent)) << "  max value: " << _maxValue << std::endl;

    Core::SitelessHwResource lanes;
    for (std::map <Core::SitelessHwResource, CalValues>::const_iterator iter=_calValues.begin(); iter!=_calValues.end(); ++iter)
        lanes |= iter->first;

    for(Helios::TxGroupLaneIter txLaneIter(lanes); !txLaneIter.atEnd(); ++txLaneIter) {
        int slot = txLaneIter.getFirstResourceItem().getSlotId();
        PerInstrTable::const_iterator perInstrIter(mgr._instrTable.find(slot));
        unsigned int decimationLSB = (perInstrIter != mgr._instrTable.end()) ? perInstrIter->second->getDecimationLsb() * 1e15 : 0;

        Core::SitelessHwResource grpLanes;
        txLaneIter.getGroupRsrc(grpLanes);
        std::cout << EV_NS(ev_Indent(indent)) << "    slot: " << slot << ", group-id: " << txLaneIter.getGroupId() << ", group-rsrc: " << grpLanes << std::endl;
        for(Core::RsrcItemIter rIter(grpLanes); !rIter.atEnd(); ++rIter) {                        // iterate through the group of upto 4 lanes
            std::map <Core::SitelessHwResource, CalValues>::const_iterator calStructIter = _calValues.find(rIter.getRsrcId());
            if (calStructIter != _calValues.end()) {
                unsigned int fixtureCalValue = calStructIter->second.fixtureCalTxValue;
                unsigned int coarseDelayStep = calStructIter->second.coarseSteps;
                int fineDelayValue = calStructIter->second.fineDelay;

                unsigned int coarseDelayValue = coarseDelayStep * decimationLSB;
                unsigned int totalDelay = fixtureCalValue + coarseDelayValue + fineDelayValue;
                int errorDelta = _maxValue - totalDelay;

                if (calStructIter->second.userDefinedRsrc) {
                    if (fixtureCalValue < minUser)
                        minUser = fixtureCalValue;
                    if (fixtureCalValue > maxUser)
                        maxUser = fixtureCalValue;

                    if ((errorDelta > 0) && (errorDelta > maxError))
                        maxError = errorDelta;
                    if ((errorDelta < 0) && (errorDelta < minError))
                        minError = errorDelta;
                }

                std::cout << EV_NS(ev_Indent(indent)) << "    lane: " << rIter.getRsrcId() << ", userDef: " << calStructIter->second.userDefinedRsrc
                          << ", user fixture cal: " << fixtureCalValue << ", coarse step: " << coarseDelayStep << ", coarse val: " << coarseDelayValue 
                          << ", fine val: " << fineDelayValue << ", total delay: " << totalDelay << ", error: " << errorDelta << ", decimationLSB: " << decimationLSB << std::endl;
            }
        }
        std::cout << std::endl;
    }
    std::cout << EV_NS(ev_Indent(indent)) << "  min user:  " << Cosmos::SecondsValue(minUser * 1e-15) <<  ", max user:  " << Cosmos::SecondsValue(maxUser * 1e-15) <<  ", spread: " << Cosmos::SecondsValue((maxUser - minUser) * 1e-15)   << std::endl;
    std::cout << EV_NS(ev_Indent(indent)) << "  min error: " << Cosmos::SecondsValue(minError * 1e-15) << ", max error: " << Cosmos::SecondsValue(maxError * 1e-15) << ", spread: " << Cosmos::SecondsValue((maxError - minError) * 1e-15) << std::endl;
    fprintf (fp, "%sEnd of RuntimeManager::FixtureCal::debugDump()\n\n", EV_NS(ev_Indent(indent)));
}


//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
PatAllocator::PatAllocator(Core::HWContext &h, RuntimeManager::SequenceList &s, bool clear): 
    _hwc(h), _seqList(s), clearSeq(clear)
{
}

PatAllocator::~PatAllocator() 
{
    if (clearSeq)
        _seqList.clear(); // assure we clear-out the selected sequence list.
}

bool PatAllocator::validateSequences() 
{
    Helios::UserSequence *seq;
    for(unsigned int i(0); i<_seqList.size(); ++i) {

        if ((seq = _seqList[i]) != 0) { // Should not happen  but need to crash protect.

            DataImage *img(seq->getDataImage());
            if (img) {
                if (! img->validateImage(*seq) )
                    return false;
            }
            else {
                // FIXME throw user exception no data image for sequence.
                return false;
            }
        }
    }
    return true;
}

void PatAllocator::markRequestedSlots(Helios::DataImage *img, const Cosmos::BitMask &rxSlots, const Cosmos::BitMask &txSlots)
{
    if (!img) return;

    // First, recursively handle any nested images.
    for(unsigned int i(0); i < img->nestedImages().size(); ++i)
        markRequestedSlots(img->nestedImages()[i], rxSlots, txSlots);

    Helios::HwStorage *hstr(img->getHwStorage());
    if (hstr->isBuiltin()) return; // Built-in do not need memory.

    _rxMemReqSlots += rxSlots; // Slots requesting Rx pattern memory
    _txMemReqSlots += txSlots; // Slots requesting Tx pattern memory
}

void PatAllocator::findMemoryUsage() 
{
    // This method determines all slots that are referenced by the associated sequences using loaded sites.
    Core::SiteHelper forceLoadSites(Core::ResourceManager::Reference().getLoadedSites());

    Core::Resource rsrc;
    Helios::UserSequence *seq;
    for(unsigned int i(0); i<_seqList.size(); ++i)
        if ((seq = _seqList[i]) != 0) { // Should not happen  but need to crash protect.
    Cosmos::BitMask rxSlots;
    Cosmos::BitMask txSlots;

            // Use all rsrcs defined for sequence definition to find used memory slots.
            rsrc = seq->getPins().GetInternalTesterBusResourceId();  
            HELIOS_DRIVER *dvr(HeliosDriverMrg::getInstance()->getHeliosDriver(rsrc));
            rsrc &= dvr->getHWAttrAll().getTesterBusResource();

            bool usesRx(rsrc.hasIntersect(dvr->getHWAttrRX().getTesterBusResource()));
            bool usesTx(rsrc.hasIntersect(dvr->getHWAttrTX().getTesterBusResource()));
            for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
                if (usesRx) rxSlots += slotItr.getSlotId();
                if (usesTx) txSlots += slotItr.getSlotId();
            }
            markRequestedSlots(seq->getDataImage(), rxSlots, txSlots);
        }

    //Exit restores sites to the active sites.
}

bool PatAllocator::loadImage(Core::SitelessHwResource &lanes, Helios::DataImage *img, bool patImage, RuntimeManager::PatType ptype, bool digitalData)
{
    bool status = true;
    if (!img) return status;

    // access to PatternStore should be preceded by this call
    Helios::RuntimeManager::Reference().waitForCommitDataRate(); // call this method before any SV3D register read/write

    if (img->nestedImages().size() ==0)
        patImage = true;  // the data contained in the img is pattern data that needs to be loaded

    // First, recursively handle any nested images.
    for(unsigned int i(0); i < img->nestedImages().size(); ++i) {
        // true-> the image contains pattern data.
        status = loadImage(lanes, img->nestedImages()[i], true, ptype, digitalData);
        if (status  == false) return false;
    }

    Helios::HwStorage *hstr(img->getHwStorage());
    if (hstr->isBuiltin()) return status; // Built-in do not need allocation check / loading.
    if (patImage == false) return status; // The img data contains sequence data. do not load this to pattern memory.

    const Helios::ImageLaneMem &image(img->getImageLaneMap());
    for(Helios::ImageLaneMem::iterator imgLaneItr(image.findPerValue(lanes)); !imgLaneItr.atEnd(); ++imgLaneItr) { // For each unique image.
        RuntimeManager::PatternStore::LoadableImage ldImg(hstr->getName(), imgLaneItr.data(), hstr->getLoadedRepeats());
        for(Core::SegmentRsrcIter segLaneItr(imgLaneItr.getResource()); !segLaneItr.atEnd(); ++segLaneItr) {
            RuntimeManager::PatternStore *pstr
                (RuntimeManager::Reference().getPatStore(segLaneItr.getRegisterBus().getUid(), ptype));
            if (!pstr || (digitalData && (img->isDirty() == false) && (pstr->pinModesModified() == false))) continue; // Crash protect, make sure pinModes have not been modified

            Helios::UIntLaneMem::iterator idItr(hstr->getHwLaneIdMap().find(*segLaneItr));
            if (idItr.atEnd() || // Check if already loaded.
                !pstr->checkAndMarkLoaded(idItr.data(), ldImg.getImage())) {
                Helios::UIntLaneMem *hwLaneIdMap(hstr->accessHwLaneIdMap());
                if (hwLaneIdMap) {
                    Core::HWContext::ResourcePusher pushit(_hwc, *segLaneItr); // Load image and save hwLaneId.
                    int hwLaneId(pstr->loadImage(_hwc, ldImg, ptype, digitalData));
                    if (hwLaneId == -1) return false;
                    hwLaneIdMap->assign(*segLaneItr, hwLaneId); // Assign id
                }
            }
        }
    }
    if (digitalData) {
        img->clearDirtyFlag();
        
        // clear pin modes dirty flag
        for(Helios::ImageLaneMem::iterator imgLaneItr(image.findPerValue(lanes)); !imgLaneItr.atEnd(); ++imgLaneItr) { // For each unique image.
            for(Core::SegmentRsrcIter segLaneItr(imgLaneItr.getResource()); !segLaneItr.atEnd(); ++segLaneItr) {
                RuntimeManager::PatternStore *pstr
                    (RuntimeManager::Reference().getPatStore(segLaneItr.getRegisterBus().getUid(), ptype));
                pstr->setPinModesDirty(false);
            }
        }
    }
    return status;
}

bool PatAllocator::loadPatterns() 
{ // Memory usage valid if we get here.  Load all sequence pattern data for the active sites.
    bool status = true;
    Core::SitelessHwResource lanes;
    Helios::UserSequence *seq;
    for(unsigned int i(0); i<_seqList.size(); ++i)
        if ((seq = _seqList[i]) != 0) { // Should not happen  but need to crash protect.
            lanes  = _hwc.getResource();
            const Core::Resource &rsrc(seq->getPins().GetFilteredTesterBusResource());
            HELIOS_DRIVER *dvr(HeliosDriverMrg::getInstance()->getHeliosDriver(rsrc));
            lanes &= SV3DResourceConverter(rsrc);
            if (lanes.empty()) continue;
            Helios::RuntimeManager::PatType ptype(rsrc.hasIntersect(dvr->getHWAttrTX().getTesterBusResource())
                                                  ?Helios::RuntimeManager::Tx:Helios::RuntimeManager::Rx);
            bool digitalData = seq->isDigitalData();
            // false -> the image data is not a pattern image, it is a sequence, do not load sequence data in pattern memory
            status  = loadImage(lanes, seq->getDataImage(), false, ptype, digitalData);
            if (digitalData && status != true) return status;
        }
    return status;
}

bool PatAllocator::loadSequences() 
{ // All patterns loaded, now load all sequence tables.
    bool status = true;
    Core::Resource lanes;
    UserSequence *seq;
    for(unsigned int i(0); i<_seqList.size(); ++i) 
        if ((seq = _seqList[i]) != 0) { // Should not happen  but need to crash protect.
            lanes  = _hwc.getResource();
            lanes &= SV3DResourceConverter(seq->getPins().GetFilteredTesterBusResource());
            if (lanes.empty()) continue;
            Core::HWContext::ResourcePusher pushit(_hwc, lanes);
            bool digitalData = seq->isDigitalData();
             status = seq->getDataImage()->loadImage(_hwc, digitalData); // This loads the sequence table after all the patterns are loaded.
            if (digitalData && status != true) return status;
        }
    return status;
}


void PatAllocator::getPatternSlotsUsed(StringS targetPatName, std::map<int, std::vector<int>>* patSlots) 
{ // All patterns loaded, now load all sequence tables.
    if (patSlots == NULL) return;

    Core::Resource lanes;
    UserSequence *seq;
    for(unsigned int i(0); i<_seqList.size(); ++i) 
        if ((seq = _seqList[i]) != 0) { // Should not happen  but need to crash protect.
            lanes  = _hwc.getResource();
            lanes &= SV3DResourceConverter(seq->getPins().GetFilteredTesterBusResource());
            if (lanes.empty()) continue;
            
            const Core::Resource &lanes = _hwc.getResource();
            const std::map<int, int>& rscToPgid = seq->getRscNumToPgid();
            int largestPgid = seq->getLargestPgid();
            seq->getDataImage()->getPatternSlotsUsed(targetPatName, lanes, rscToPgid, largestPgid, *patSlots);
            
        }
}












