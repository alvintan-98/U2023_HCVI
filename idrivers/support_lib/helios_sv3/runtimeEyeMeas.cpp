/****************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
// runtimeEyeMeas.cpp
// This is RuntimeManager EyeMeas implementation.
// *****************************************************************************
#include "manageHwRuntime.h" // First include to assure can compile standalone
#include "builtInPats.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SiteRsrcIter.h"

// For SV3D registers.
#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"

using namespace LTXC::Helios;
using namespace LTXC;
using namespace UTL;
using Helios::RuntimeManager;
using Helios::SV3DResourceConverter;

namespace {
    int dbgFlags(Cosmos::EnvAccess::getInt("HELIOS_DRIVER_DEBUG"));
    //--------------------------------------------------------
    // Stack based helper method to find eyeCenter for selected pins.
    //  implementation in runtimeEyeMeas.cpp
    class EyeHelper {
        struct UiScanControl {
            Helios::EyeMeasureTimeConverter cvtTime;
            unsigned int minStep;
            unsigned int numPoints; // Number points in scan.
            int bertScan[3]; // SV3D scan control: negPhs, posPhs, stepSize;
            unsigned int syncMsk; // Sync mask, 1 = pin is valid.  32bits for all lanes.
            UiScanControl(): cvtTime(0), minStep(0), numPoints(0), syncMsk(0) {}
            bool isValid(const Core::ResourceItem &rItm) const {
                return syncMsk & 1<<(rItm.getInstrRelativeId()%32);
            }
        };
        typedef std::map<Cosmos::ulong64, UiScanControl> DataRateTable;
        typedef std::map<int, UiScanControl*>    SlotControl; // Index is SlotId
        typedef std::map<int, Cosmos::ArrayOfInt> UiScanArray;   // Index is RsrcNum.
        DataRateTable _dRateTable;
        SlotControl   _slotTable;
        UiScanArray   _scanResults;
        std::vector<int> _phsOffsTable;
        int _centerLevel;
        RuntimeManager &_mgr;

        int _findEyeCenter(const Core::ResourceItem&, const UiScanControl&, const Cosmos::ArrayOfInt &scanArr);
    public:
        EyeHelper(Core::HWContext&, Helios::RuntimeManager&); 
        ~EyeHelper();
        bool verifySyncStatus(Core::HWContext&, double); // Verify (re)sync.
        void performEyeCenterMeasure(Core::HWContext&, const Helios::UserSequence&);
        int getCenterLevel() const;
        int adjustDelay(const Core::ResourceItem&, int) const;
        int convertTime(const Core::ResourceItem&, double, bool adj=false) const;
        unsigned int getMaxPhaseRange(const Core::ResourceItem&) const;
        bool hasFailCountValue(const Core::ResourceItem&, int vod, int phs, unsigned int &val) const;
        bool isValid(const Core::ResourceItem &rItm) const;
    private: // Disallow copies
        EyeHelper(const EyeHelper&);
        EyeHelper &operator=(const EyeHelper&);
    };
}

//--------------------------------------------------------------------------------
RuntimeManager::EyeMaskTest::EyeMaskTest()
{
}

RuntimeManager::EyeMaskTest::~EyeMaskTest() {
    // Intentionally kept blank
}

RuntimeManager::EyeMaskTest::EyeTestPoint::EyeTestPoint(int num): failResults(num) {
}

//--------------------------------------------------------------------------------
bool RuntimeManager::EyeMaskTest::hasSetup(const Core::Resource &chkLanes) const
{  // No testPoints == No setup.
    return !_numTestPointsLaneMem.findPerValue(chkLanes).atEnd();
}

Core::SitelessHwResource RuntimeManager::EyeMaskTest::getActiveResoures(const Core::Resource &chkRsrc) const
{
    Core::SitelessHwResource actLanes;
    for(UIntLaneMem::iterator tItr(_numTestPointsLaneMem.findPerValue(SV3DResourceConverter(chkRsrc))); !tItr.atEnd(); ++tItr)
        actLanes |= tItr.getResource();
    return actLanes;
}

void RuntimeManager::EyeMaskTest::clearSetup(const utl_IPinML& pins)
{  
    _numTestPointsLaneMem.clear(SV3DResourceConverter(pins.GetFilteredTesterBusResource())); // Clear all values for this channel
}

void RuntimeManager::EyeMaskTest::setupMask(const utl_IPinML& pins, const FloatM1D& timeTestPoint, const FloatM1D& levelTestPoint)
{ 
    const Core::Resource &allRsrc(pins.GetFilteredTesterBusResource());
    RuntimeManager &mgr(Reference()); // Get access to our parent manager.

    unsigned int numPoints = timeTestPoint.GetSize(); // Time & Level Arrays are of same length
    _numTestPointsLaneMem.assign(SV3DResourceConverter(allRsrc), numPoints);

    // TestPoint Table never shrinks, new tests re-used allocated space.
    while (_testPoints.size() < numPoints)  // Grow table for max # of points we will scan.
        _testPoints.push_back(EyeTestPoint(mgr._maxNumRxRsrcs));

    // We need to deal with shared resources
    std::map<int, LTXC::Cosmos::BitMask> mapRsrcToSharedSites;
    std::map<int, LTXC::Cosmos::BitMask>::iterator iterMap;
    int numPins = pins.GetNumPins();
    SiteIter site_iter = ActiveSites.Begin ();
    for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
        for (int pinIdx=0; pinIdx < numPins; pinIdx++) {
            utl_PinSRec pinRec = pins.GetPinRec((site_iter.GetValue()), pinIdx);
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

    Helios::LevelConverter cvtLevel;
    // all pins of site are assigned same values
    for(Core::SiteRsrcIter siteRsrcItr(allRsrc); !siteRsrcItr.atEnd(); ++siteRsrcItr) {
        Core::Resource siteRsrc(*siteRsrcItr);
        SV3DResourceConverter lanes(siteRsrc);
        SITE site((UTL::SITE)siteRsrcItr.getSiteId());
        if ( site == NO_SITES ) { // shared pin
            for (Core::RsrcItemIter rItr(*siteRsrcItr); !rItr.atEnd(); ++rItr) {
                const Core::ResourceItem &rItm(rItr.getResourceItem());
                iterMap = mapRsrcToSharedSites.find(rItm.getRsrcNum());
                if (iterMap != mapRsrcToSharedSites.end()) {
                    LTXC::Cosmos::BitMask::iterator bitMaskItr = iterMap->second.begin();
                    unsigned int sharedSite = (*bitMaskItr);
                    for (unsigned int point=0; point<numPoints; ++point) {
                        double uiTimeValue(timeTestPoint [(UTL::SITE) sharedSite][point]);
                        int hwLevelValue = cvtLevel.getHwVal(levelTestPoint[(UTL::SITE) sharedSite][point]);
                        _testPoints[point].timeLaneMem. assign( lanes, uiTimeValue  );
                        _testPoints[point].levelLaneMem.assign( lanes, hwLevelValue );
                    }
                } 
            }                
        } // shared pin
        else {
            for (unsigned int point=0; point<numPoints; ++point) {
                double uiTimeValue(timeTestPoint [site][point]);
                int hwLevelValue = cvtLevel.getHwVal(levelTestPoint[site][point]);
                _testPoints[point].timeLaneMem. assign( lanes, uiTimeValue  );
                _testPoints[point].levelLaneMem.assign( lanes, hwLevelValue );
            }
        }
    }
}

//--------------------------------------------------------------------------------
namespace {
    struct PhsPoint {
    private:
        const Core::ResourceItem *ritm;
    public:
        const Core::ResourceItem &rItem() { return *ritm; }
        enum { Init, Prog, Done } state;
        int lvlVal;
        int phsDly;
        int point;
        PhsPoint(const Core::ResourceItem &r, int l, int d, int p):
            ritm(&SV3DResourceConverter(r).getFirstResourceItem()), state(Init), lvlVal(l), phsDly(d), point(p) {}
        void write(Core::HWContext &hwc, EyeHelper &helper) {
            Helios::RuntimeManager::Reference().waitForCommitDataRate(); // call this method before any SV3D register read/write
            Core::Register &reg(hwc.getRegister());
            reg.setResource(rItem());
            reg.write(HELIOS::SV3D::RX_PHS_DELAY, helper.adjustDelay(rItem(), phsDly));
            if (dbgFlags & 0x20)
                std::cout << "PhsPoint.Write(), rsrc=" << (rItem().getRsrcNum()) << ", delay=" << helper.adjustDelay(rItem(), phsDly) << std::endl;
            hwc.usDelay() |= RuntimeManager::getSV3BusyTag(reg, 0).get();
            state = Prog;
        }
    };
    typedef std::vector<PhsPoint> PhasePointTable; 

    class BusPrioritizer {
        struct SegPoints {
            int busId;
            PhsPoint *ptbl[LANES_PER_SEGMENT];
            SegPoints(): busId(-1) {}
        };
        std::vector<SegPoints> _segTbl;
        int _numLoops;
    public:
        BusPrioritizer():_numLoops(0) {}
        ~BusPrioritizer() {}

        int numLoops() const { return _numLoops; }
        bool checkAppend(PhsPoint &pPnt) {
            int busId (pPnt.rItem().getRegisterBus().getUid());
            for(unsigned int i(0); i<_segTbl.size(); ++i)
                if (_segTbl[i].busId == busId) { // Append Item, bus already active.
                    _segTbl[i].ptbl[pPnt.rItem().getInstrRelativeId()%LANES_PER_SEGMENT] = &pPnt;
                    return true; // Item appended.
                }
            _segTbl.push_back(SegPoints()); // Bus not known, add new BusId entry but not this point.
            memset(_segTbl.back().ptbl, 0, sizeof(PhsPoint*[LANES_PER_SEGMENT]));
            _segTbl.back().busId = busId;
            return false;  // Item not appended, let insertion loop do the write.
        }
        int writeNextPoint(int sidx, Core::HWContext &hwc, EyeHelper &helper) {
            if (_segTbl.empty()) {
                ++_numLoops;
                return -1; // Done, nothing to process.
            }
            if ((sidx >= static_cast<int> (_segTbl.size())) || (sidx < 0)) sidx = 0; // Start over.
            bool clrItem(true);
            for(int i(0); i< LANES_PER_SEGMENT; ++i) 
                if (_segTbl[sidx].ptbl[i] != 0) {
                    _segTbl[sidx].ptbl[i]->write(hwc,helper); // Write next point.
                    _segTbl[sidx].ptbl[i] = 0; // Written, clear entry;
                    clrItem = false;
                    break; // Only write 1 item per call.
                }
            if (clrItem) _segTbl[sidx].busId = -1;

            while(!_segTbl.empty() && (_segTbl.back().busId < 0))
                _segTbl.pop_back(); // Clear empty entries without memory compression.

            return sidx+1; // Point to next element in table. Next entry will adjust as needed.
        }
    };
}
// EyeMaskTest is a CPU controlled process. It is performed here.
// lanes must be pushed into hwc by a caller
void RuntimeManager::EyeMaskTest::performTest(Core::HWContext &hwc, const Helios::UserSequence &seq)
{  
    const Core::SitelessHwResource allLanes(hwc.getResource());
    Cosmos::CpuTickTime sTim0;

    // find number of Test Points
    UIntLaneMem::iterator testPointNumItr(_numTestPointsLaneMem.findPerValue(allLanes));
    if (testPointNumItr.atEnd())  return;  // No data points stored, should never get here

    unsigned int numPoints(testPointNumItr.data());
    ++testPointNumItr;
    if (!testPointNumItr.atEnd()) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER , 
                        ("Unable to perform an EyeMeasurement. All lanes in sequence \""+seq.getName()+"\" need to have same number of test points.").c_str(), 
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }

    // cache system Vod(RX_CMP_THRESV) 
    const utl_IPinML & ipins(seq.getPins());
    HELIOS_DRIVER *dvr(HeliosDriverMrg::getInstance()->getHeliosDriver(ipins));
    FloatM1D vod(ipins.GetNumPins());
    dvr->GetPropertyManager()->GetProperty(UTL_SERDES_PR_VOD, ipins, vod);

    RuntimeManager &mgr(RuntimeManager::Reference());
    Core::Register &reg(hwc.getRegister());

    double userTimeOut(dvr->GetTimeout());
    if (userTimeOut < 0.2) userTimeOut = 0.2;
    double syncTOut(userTimeOut);
    if (syncTOut < 24) syncTOut = 24; // Strobe sync can have a very long timeout when marginal signals exist.
    mgr.waitForBusy(hwc, syncTOut, "EyeMask:StrobeSync"); // SW is ready, wait for HW ready before proceeding.

    Cosmos::CpuTickTime sTim1;
    EyeHelper eyeHelper(hwc, mgr);

    Core::Resource testLanes(allLanes);
    for(Core::RsrcItemIter rLaneItr(allLanes); !rLaneItr.atEnd(); ++rLaneItr) {
        const Core::ResourceItem &rLaneItm(rLaneItr.getResourceItem());
        PerInstrTable::const_iterator itr(mgr._instrTable.find(rLaneItm.getSlotId()));
        if (itr == mgr._instrTable.end()) continue;  // Should never happen, but crash protect.
        if (!itr->second->isClockLocked()) { // Non-valid (no period lock).
            testLanes -= rLaneItm; // Remove from resources to test.
            for (unsigned int point=0; point<numPoints; ++point) // Default failCount to -1
                _testPoints[point].failResults[mgr.calcRxIndex(rLaneItm)] = -1;
        }
    }
    if (testLanes.empty()) { // No resources left after removing PeriodLock failure resources
        return;
    }
    Core::HWContext::ResourcePusher p1(hwc, testLanes);

    if (eyeHelper.verifySyncStatus(hwc, syncTOut)) {
        for(Core::RsrcItemIter rLaneItr(allLanes); !rLaneItr.atEnd(); ++rLaneItr) {
            const Core::ResourceItem &rLaneItm(rLaneItr.getResourceItem());
            if (!eyeHelper.isValid(rLaneItm)) { // Non-valid (no sync).
                testLanes -= rLaneItm; // Remove from resources to test.
                for (unsigned int point=0; point<numPoints; ++point) // Default failCount to -1
                    _testPoints[point].failResults[mgr.calcRxIndex(rLaneItm)] = -1;
            }
        }
    }
    if (testLanes.empty()) { // No resources left after removing SyncTimeout failure resources
        return;
    }
    Core::HWContext::ResourcePusher p2(hwc, testLanes);

    Cosmos::CpuTickTime sTim2;
    eyeHelper.performEyeCenterMeasure(hwc, seq);
    Cosmos::CpuTickTime sTim3;

    //***** Build Level-RsrcMap and CenterLevel- rsrcPhsPointMap
    typedef std::map<int, Core::Resource> UIntRsrcMap; // Index is level, value is resource using level.
    UIntRsrcMap levelRsrcMap;
    for (unsigned int point=0; point<numPoints; ++point) 
        for(UIntLaneMem::iterator lvlItr(_testPoints[point].levelLaneMem.findPerValue(testLanes)); !lvlItr.atEnd(); ++lvlItr) 
            levelRsrcMap[lvlItr.data()] |= lvlItr.getResource();

    PhasePointTable phsPTbl;
    UIntRsrcMap::iterator lmapItr(levelRsrcMap.find(eyeHelper.getCenterLevel()));
    if (lmapItr != levelRsrcMap.end()) { // Usage of EyeCentering VOD level detected. Do those points here.
        for (unsigned int point=0; point<numPoints; ++point) 
            for(UIntLaneMem::iterator lvlItr(_testPoints[point].levelLaneMem.findPerValue(lmapItr->second)); !lvlItr.atEnd(); ++lvlItr) 
                if (lvlItr.data() == static_cast<unsigned int> (lmapItr->first))
                    for(DoubleLaneMem::iterator timItr(_testPoints[point].timeLaneMem.find(lvlItr.getResource())); !timItr.atEnd(); ++timItr) {
                        const Core::ResourceItem &rItem(timItr.getResource().getFirstResourceItem());
                        phsPTbl.push_back(PhsPoint(rItem, eyeHelper.getCenterLevel(), 
                                                   eyeHelper.convertTime(rItem, timItr.data()), point));
                    }

        levelRsrcMap.erase(lmapItr);
    }

    Cosmos::CpuTickTime sTim4;

    Core::Resource measRsrc;
    for(unsigned int i(0); i < phsPTbl.size(); ++i) {
        PhsPoint &pPnt(phsPTbl[i]); // Extract the phs points already measured by the EyeCentering process.
        unsigned int failCnt;
        if (eyeHelper.hasFailCountValue(pPnt.rItem(), eyeHelper.getCenterLevel(), pPnt.phsDly, failCnt)) {
            _testPoints[pPnt.point].failResults[mgr.calcRxIndex(pPnt.rItem())] = failCnt;
            pPnt.state = PhsPoint::Done; // This point is resolved.
            if (dbgFlags & 0x20)
                std::cout<<"    Extracted:"<<pPnt.rItem().getRsrcNum()
                         <<" Point:"<<pPnt.point
                         <<" LvlVal:"<<pPnt.lvlVal
                         <<" PhsDly:"<<pPnt.phsDly
                         <<" Adj("<<eyeHelper.adjustDelay(pPnt.rItem(), pPnt.phsDly)
                         <<")  Fails= "<<failCnt
                         <<std::endl;
        }
        else 
            measRsrc |= pPnt.rItem(); // Build up resources to measure in level/phase loop.
    }
    while(!phsPTbl.empty() && (phsPTbl.back().state == PhsPoint::Done)) // Pop the tail elements off the process table.
        phsPTbl.pop_back(); // This preserves the memory space for the next step.

    // ***** Start EyeMask measure process.  Outer loop == VOD level. 
    Cosmos::ArrayOfInt failRdArr(LANES_PER_SEGMENT);
    Core::Resource progRsrc;
    BusPrioritizer busPrioritizer;
    Cosmos::CpuTickTime sTim5, sTim6(0), sTim7(0), sTim8(0);
    while(!levelRsrcMap.empty() || !phsPTbl.empty()) {
        while (!phsPTbl.empty()) { // Measure all the phases that use this level.     
            sTim6.tag();
            progRsrc.clear();
            for(unsigned int i(0); i < phsPTbl.size(); ++i) {
                PhsPoint &pPnt(phsPTbl[i]);
                if (pPnt.state != PhsPoint::Init) continue; // Point already processed.
                if (progRsrc.contains(pPnt.rItem())) continue; // Rsrc already programmed with a value in this loop.
                if (!busPrioritizer.checkAppend(pPnt))
                    pPnt.write(hwc, eyeHelper);  // Prioritize segment writes to optimize speed.
                progRsrc |= pPnt.rItem();
            }
            for(int busId(0); busId >= 0; ) // Loop over remaining points.
                busId = busPrioritizer.writeNextPoint(busId,hwc,eyeHelper); // Alternating bus's for optimization

            hwc.usDelay().wait();  // Wait for Phase delay to settle.
            sTim7.tag();

            // Do the BertMeasure on all programmed rsrc's
            SV3DResourceConverter progLane(progRsrc);
            for(Core::SegmentRsrcIter segLaneItr(progLane); !segLaneItr.atEnd(); ++segLaneItr) {
                reg.setResource(*segLaneItr); // all lanes for each segment
                reg.write(HELIOS::SV3D::BRT_START, 0xff); // SW Trig BRT (RX side)
                hwc.usDelay() |= RuntimeManager::getSV3BusyTag(reg, 0).get();
            }
            mgr.waitForBusy(hwc, userTimeOut, "EyeMask:Point"); // Wait for Bert measure to complete.
            sTim8.tag(); 
            // read bit error count for programmed Rsrc's
            for(Core::SegmentRsrcIter segLaneItr(progLane); !segLaneItr.atEnd(); ++segLaneItr) {
                const Core::SitelessHwResource &segLanes(*segLaneItr);
                reg.setResource(segLanes); // all lanes for each segment
                reg.dmaRead(HELIOS::SV3D::BRT_ERRCNT, failRdArr);
                if (dbgFlags & 0x20) {
                    std::cout<<" EyeScan SegFails:"<<segLaneItr.getRegisterBus().getName()<<":";
                    for(int i(0); i<failRdArr.size(); ++i)
                        std::cout<<" "<<failRdArr[i];
                    std::cout<<std::endl;
                }

                for(unsigned int i(0); i < phsPTbl.size(); ++i) {
                    PhsPoint &pPnt(phsPTbl[i]);
                    if (pPnt.state != PhsPoint::Prog) continue; // Point was not programmed / is already processed
                    if (!segLanes.contains(pPnt.rItem())) continue; // Lanes not on this segment.
                    
                    unsigned int failCnt(failRdArr[pPnt.rItem().getInstrRelativeId() % LANES_PER_SEGMENT]);
                    _testPoints[pPnt.point].failResults[mgr.calcRxIndex(pPnt.rItem())] = failCnt;
                    pPnt.state = PhsPoint::Done; // This point is resolved.
                    if (dbgFlags & 0x20)
                        std::cout<<"    Measured :"<<pPnt.rItem().getRsrcNum()
                                 <<" Point:"<<pPnt.point
                                 <<" LvlVal:"<<pPnt.lvlVal
                                 <<" PhsDly:"<<pPnt.phsDly
                                 <<" Adj("<<eyeHelper.adjustDelay(pPnt.rItem(), pPnt.phsDly)
                                 <<")  Fails= "<<failCnt
                                 <<std::endl;
                }
            }
            while(!phsPTbl.empty() && (phsPTbl.back().state == PhsPoint::Done)) // Pop the tail elements off the process table.
                phsPTbl.pop_back(); // This preserves the memory space for the next step.
        }

        measRsrc.clear();     // Program next level for all resources.
        for(lmapItr=levelRsrcMap.begin(); lmapItr != levelRsrcMap.end(); ) {
            progRsrc = lmapItr->second;
            progRsrc -= measRsrc; // Remove overlap.
            if (progRsrc.empty()) {
                ++lmapItr;
                continue; // No pins for this level.
            }

            SV3DResourceConverter progLane(progRsrc);
            for(Core::SegmentRsrcIter segLaneItr(progLane); !segLaneItr.atEnd(); ++segLaneItr) {
                reg.setResource(*segLaneItr);
                reg.write(HELIOS::SV3D::RX_CMP_THRESV, lmapItr->first);
                hwc.usDelay() |= getSV3BusyTag(reg, 0).get();
            }

            for (unsigned int point=0; point<numPoints; ++point) 
                for(UIntLaneMem::iterator lvlItr(_testPoints[point].levelLaneMem.findPerValue(progRsrc)); !lvlItr.atEnd(); ++lvlItr) 
                    if (lvlItr.data() == static_cast<unsigned int> (lmapItr->first))
                        for(DoubleLaneMem::iterator timItr(_testPoints[point].timeLaneMem.find(lvlItr.getResource())); !timItr.atEnd(); ++timItr) {
                            const Core::ResourceItem &rItem(timItr.getResource().getFirstResourceItem());
                            phsPTbl.push_back(PhsPoint(rItem, lmapItr->first, eyeHelper.convertTime(rItem, timItr.data()), point));
                        }

            lmapItr->second -= progRsrc; // Remove programmed resource from list
            if (lmapItr->second.empty()) {
                UIntRsrcMap::iterator currItr(lmapItr);
                ++lmapItr;
                levelRsrcMap.erase(currItr);
            }
            else
                ++lmapItr;
            
            measRsrc |= progRsrc; // Add back for next loop of level.
            if (measRsrc.fullyContains(testLanes))
                break; // We have accumulated all the pins we can measure for the level setup.
        }

        hwc.usDelay().wait();  // Wait for level settling.
    }
    Cosmos::CpuTickTime sTim9;
    if (dbgFlags & 0x1) 
        std::cout<<" EyeMeas "<<seq.getName()<<" execTime:"<<Cosmos::SecondsValue(sTim9.time(sTim0))
                 <<" "<<Cosmos::SecondsValue(sTim1.time(sTim0))
                 <<" "<<Cosmos::SecondsValue(sTim2.time(sTim1))
                 <<" "<<Cosmos::SecondsValue(sTim3.time(sTim2))
                 <<" "<<Cosmos::SecondsValue(sTim4.time(sTim3))
                 <<" "<<Cosmos::SecondsValue(sTim5.time(sTim4))
                 <<" "<<Cosmos::SecondsValue(sTim9.time(sTim5))
                 <<" : "<<busPrioritizer.numLoops()<<" BertMeas :"
                 <<" "<<Cosmos::SecondsValue(sTim7.time(sTim6))
                 <<" "<<Cosmos::SecondsValue(sTim8.time(sTim7))
                 <<" "<<Cosmos::SecondsValue(sTim9.time(sTim8))
                 <<std::endl;

    // restore RX_PHS_DELAY to default value for all resources, including non-valid (no sync) pins.
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        reg.setResource(*segLaneItr); // all lanes for each segment
        reg.write(HELIOS::SV3D::RX_PHS_DELAY, 0);
        if (dbgFlags & 0x01) {
            unsigned int cdrLock(reg.read(HELIOS::SV3D::RX_CDR_STAT)); // CDR lock status.
            unsigned int syncVal(reg.read(HELIOS::SV3D::STB_SYNC_RSLT)); // EyeMeas= MeasPath-StbSync
            std::cout<<"  "<<segLaneItr.getRegisterBus().getName()<<":"
                     <<"  CDR/Sync="<<std::hex<<std::setfill('0')
                     <<std::setw(4)<<cdrLock<<" "<<std::setw(4)<<syncVal
                     <<std::dec<<std::setfill(' ')
                     <<std::endl;
        }
    }   

    // restore Vod (RX_CMP_THRESV) to value before EyeMeasure setup
    Helios::HelperMethods::doHwWrite(seq.getPins(), vod, HELIOS::SV3D::RX_CMP_THRESV, Helios::LevelConverter());
}

//--------------------------------------------------------------------------------
void RuntimeManager::EyeMaskTest::readResults(const utl_IPinML& pins, TMResultM& result, UnsignedM2D& failData) const
{
    // initialize 
    result = TM_NOTEST;  

    // find number of points
    const Core::Resource &allRsrc(pins.GetFilteredTesterBusResource());
    UIntLaneMem::iterator testPointNumItr(_numTestPointsLaneMem.findPerValue(SV3DResourceConverter(allRsrc)));
    if (testPointNumItr.atEnd()) {  // No data point/result exists for any pin
        if ( ! (failData != UTL_VOID) )
            failData = UTL_VOID;
        return; 
    }
    int numPoints(testPointNumItr.data());
    ++testPointNumItr;
    if (!testPointNumItr.atEnd()) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER , 
                        "Unable to perform ReadEyeMeasureResult() on lanes that utilize different number of test points.",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }
    
    int numPins = pins.GetNumPins();
    if ( ! (failData == UTL_VOID) )
        failData.Resize(numPins, numPoints, 0, SV_CONTENT_LOSE);
    
    RuntimeManager &mgr(RuntimeManager::Reference());
    for (utl_IPinMLIter pinItr=pins.Begin(); !pinItr.End(); ++pinItr) {
        int pinIndex(pinItr->GetPinIndex());
        SITE site(pinItr->GetSite());
        TMResultS tstat(result[site]);
        const Core::ResourceItem &laneItem(SV3DResourceConverter((*pinItr).GetTesterBusResourceItem()).getFirstResourceItem());
        int failIdx(mgr.calcRxIndex(laneItem));
     
        if (mgr.getCompareOffResource().fullyContains(laneItem)) { // COMPARE_OFF Pins faildata set to 0
            for (int point=0; point < numPoints; ++point) {
                if ( ! (failData == UTL_VOID) ) 
                    failData[site][pinIndex][point] = 0;
            }
            tstat = TM_PASS;
        }
        else {
            for (int point=0; point < numPoints; ++point) {
                unsigned int failCount(_testPoints[point].failResults[failIdx]);
                if ( ! (failData == UTL_VOID) ) 
                    failData[site][pinIndex][point] = failCount;
                
                if (failCount > 0) tstat = TM_FAIL;
                else if (tstat == TM_NOTEST) 
                    tstat = TM_PASS; // first time assignment
            } // point
        }
        result[site] = tstat;
    } // pinItr
}

bool RuntimeManager::EyeMaskTest::checkForFail(const Core::SitelessHwResource &chkLanes) const
{
    bool valid(false);
    RuntimeManager &mgr(RuntimeManager::Reference());
    for(UIntLaneMem::iterator tpItr(_numTestPointsLaneMem.findPerValue(chkLanes)); !tpItr.atEnd(); ++tpItr)
        for(Core::RsrcItemIter rLaneItr(tpItr.getResource()); !rLaneItr.atEnd(); ++rLaneItr) {
            int failIdx(mgr.calcRxIndex(rLaneItr.getResourceItem()));
            for (unsigned int point=0; point < tpItr.data(); ++point, valid = true) 
                if (_testPoints[point].failResults[failIdx] != 0)
                    return true; // We have a fail.
        }
    return !valid; // No fail found to get here.
}

void RuntimeManager::EyeMaskTest::getMaxFailCount(const utl_IPinML &pins, UnsignedM1D& failCnt) const
{
    utl_IPinMLIter pinItr;
    utl_IRWUnsignedM1DIter valItr(failCnt, pinItr);
    RuntimeManager &mgr(RuntimeManager::Reference());
    for(pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        bool valid(false);
        unsigned int maxFail(0);
        const Core::ResourceItem &laneItem(SV3DResourceConverter(pinItr->GetTesterBusResourceItem()).getFirstResourceItem());
        UIntLaneMem::iterator tpItr(_numTestPointsLaneMem.find(laneItem));
        if (!tpItr.atEnd()) {
            int failIdx(mgr.calcRxIndex(tpItr.getResource().getFirstResourceItem()));
            for (unsigned int point=0; point < tpItr.data(); ++point, valid = true) 
                if (maxFail < _testPoints[point].failResults[failIdx])
                    maxFail = _testPoints[point].failResults[failIdx];
        }
        *valItr = valid ? maxFail : -1;
    }
}

void RuntimeManager::EyeMaskTest::getMaxFailCount(const Core::ResourceItem& laneItm, unsigned& failCnt) const
{
    bool valid(false);
    unsigned int maxFail(0);
    RuntimeManager &mgr(RuntimeManager::Reference());
    UIntLaneMem::iterator tpItr(_numTestPointsLaneMem.find(laneItm));
    if (!tpItr.atEnd()) {
        int failIdx(mgr.calcRxIndex(tpItr.getResource().getFirstResourceItem()));
        for (unsigned int point=0; point < tpItr.data(); ++point, valid = true) 
            if (maxFail < _testPoints[point].failResults[failIdx])
                maxFail = _testPoints[point].failResults[failIdx];
    }
    failCnt = valid ? maxFail : -1;
}

//--------------------------------------------------------------------------------
void RuntimeManager::EyeMaskTest::getAllInfo(const utl_IPinML& pins, UTL_SERDES_EYE_MEASURE_RESULT_STRUCT& st) const
{
    UnsignedM2D& failData          = st.failData;
    FloatM2D& timeTestPoint        = st.timeTestPoint;
    UnsignedM1D& timeTestPointNum  = st.timeTestPointNum;
    FloatM2D& levelTestPoint       = st.levelTestPoint;
    UnsignedM1D& levelTestPointNum = st.levelTestPointNum;

    // initialize number of Test Point
    int numPins = pins.GetNumPins();
    if (timeTestPointNum  != UTL_VOID) timeTestPointNum .Resize(numPins, 0, SV_CONTENT_LOSE);
    if (levelTestPointNum != UTL_VOID) levelTestPointNum.Resize(numPins, 0, SV_CONTENT_LOSE);

    // find number of points
    const Core::Resource &allRsrc(pins.GetFilteredTesterBusResource());
    UIntLaneMem::iterator testPointNumItr(_numTestPointsLaneMem.findPerValue(SV3DResourceConverter(allRsrc)));
    if (testPointNumItr.atEnd()) // No test point exists for any pin
        return; 

    int numPoints(testPointNumItr.data());
    ++testPointNumItr;
    if (testPointNumItr.atEnd()) { // all pins have same number of test points           
        if (timeTestPoint  != UTL_VOID) timeTestPoint .Resize(numPins, numPoints, UTL_VOID_VALUE, SV_CONTENT_LOSE);
        if (levelTestPoint != UTL_VOID) levelTestPoint.Resize(numPins, numPoints, UTL_VOID_VALUE, SV_CONTENT_LOSE);
        if (failData       != UTL_VOID) failData      .Resize(numPins, numPoints, 0, SV_CONTENT_LOSE);
    }
    else { // Expand data to number of points that have been requested.
        if (timeTestPoint  != UTL_VOID) timeTestPoint .Resize(numPins, _testPoints.size(), UTL_VOID_VALUE, SV_CONTENT_LOSE);
        if (levelTestPoint != UTL_VOID) levelTestPoint.Resize(numPins, _testPoints.size(), UTL_VOID_VALUE, SV_CONTENT_LOSE);
        if (failData       != UTL_VOID) failData      .Resize(numPins, _testPoints.size(), 0,              SV_CONTENT_LOSE);
    }

    Helios::LevelConverter cvtLevel;
    RuntimeManager &mgr(Reference()); // Get access to our parent manager.
    for(utl_IPinMLIter pinItr(pins.Begin()); !pinItr.End(); ++pinItr) {
        const Core::ResourceItem &laneItem(SV3DResourceConverter((*pinItr).GetTesterBusResourceItem()).getFirstResourceItem());
        // find number of points stored for this pin
        UIntLaneMem::iterator testPointNumItr(_numTestPointsLaneMem.findPerValue(laneItem));
        if (mgr.getCompareOffResource().fullyContains(laneItem) ||  testPointNumItr.atEnd())
            continue;  // No data points stored for this pin or COMPARE_OFF Pins faildata set to 0

        SITE site(pinItr->GetSite());
        int pinIndex(pinItr->GetPinIndex());
        int failIdx(mgr.calcRxIndex(laneItem));

        int numPoints(testPointNumItr.data());
        if (timeTestPointNum  != UTL_VOID) timeTestPointNum .SetValue(pinIndex, numPoints);
        if (levelTestPointNum != UTL_VOID) levelTestPointNum.SetValue(pinIndex, numPoints);

        if (timeTestPoint  != UTL_VOID) 
            for (int point=0; point < numPoints; ++point) { // Only 1 rsrcItem in a iPinML iter.
                DoubleLaneMem::iterator timeItr (_testPoints[point].timeLaneMem .find(laneItem));
                if (!timeItr.atEnd()) timeTestPoint [site][pinIndex][point] = timeItr.data();
            }
        if (levelTestPoint != UTL_VOID) 
            for (int point=0; point < numPoints; ++point) { // Only 1 rsrcItem in a iPinML iter.
                UIntLaneMem::iterator levelItr(_testPoints[point].levelLaneMem.find(laneItem));
                if (!levelItr.atEnd()) levelTestPoint[site][pinIndex][point] = cvtLevel.getDbl(levelItr.data());
            }

        if (failData != UTL_VOID) {
            for (int point=0; point < numPoints; ++point)
                failData[site][pinIndex][point] = _testPoints[point].failResults[failIdx];
        }
    } // pinItr
}

//--------------------------------------------------------------------------------
void RuntimeManager::EyeMaskTest::debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sStart of EyeMaskTest::debugDump()\n%sthis = 0x%x\n", EV_NS(ev_Indent(indent)), EV_NS(ev_Indent(indent+1)), this);  // compressed the code to not negatively impact GCOV

    std::stringstream sstr_1;   _numTestPointsLaneMem.print(sstr_1);  fprintf(fp, "%sNumTestPoints: %s\n\n", EV_NS(ev_Indent(indent+1)), sstr_1.str().c_str());

    for (unsigned int point = 0; point < _testPoints.size(); ++point) {
        if (! _testPoints[point].timeLaneMem.empty()) {
            fprintf(fp, "%sTimeValue Point = %d\n%s=========================\n", EV_NS(ev_Indent(indent+1)), point+1, EV_NS(ev_Indent(indent+1)));
            std::stringstream sstr; _testPoints[point].timeLaneMem.print(sstr); fprintf(fp, "%s%s\n\n", EV_NS(ev_Indent(indent+1)), sstr.str().c_str());
        }
    }
    for (unsigned int point = 0; point < _testPoints.size(); ++point) {
        if (! _testPoints[point].levelLaneMem.empty()) {
            fprintf(fp, "%sLevelValue Point = %d\n%s=========================\n", EV_NS(ev_Indent(indent+1)), point+1, EV_NS(ev_Indent(indent+1)));
            std::stringstream sstr; _testPoints[point].levelLaneMem.print(sstr); fprintf(fp, "%s%s\n\n", EV_NS(ev_Indent(indent+1)), sstr.str().c_str());
        }
    }

    fprintf(fp, "%sEnd of EyeMaskTest::debugDump()\n", EV_NS(ev_Indent(indent)));
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
RuntimeManager::EyeScanTest::EyeScanTest():
    _numTimePoints(0), _numLevelPoints(0)
{
}

RuntimeManager::EyeScanTest::~EyeScanTest()
{
}

void RuntimeManager::EyeScanTest::clearSetup(const utl_IPinML& pins)
{
    _startTimeLaneMem.clear(SV3DResourceConverter(pins.GetFilteredTesterBusResource())); // Clear startTime values.
}

bool RuntimeManager::EyeScanTest::hasSetup(const Core::Resource &chkLanes) const
{  // No StartTime == No setup.
    return !_startTimeLaneMem.findPerValue(chkLanes).atEnd();
}

Core::SitelessHwResource RuntimeManager::EyeScanTest::getActiveResoures(const Core::Resource &chkRsrc) const
{
    Core::SitelessHwResource actLanes;
    for(DoubleLaneMem::iterator tItr(_startTimeLaneMem.findPerValue(SV3DResourceConverter(chkRsrc))); !tItr.atEnd(); ++tItr)
        actLanes |= tItr.getResource();
    return actLanes;
}

void RuntimeManager::EyeScanTest::_stuffTime(const Core::SitelessHwResource &lanes, const double startT, double stopT)
{
    double stepT ((stopT - startT) / (_numTimePoints -1));
    _startTimeLaneMem.assign(lanes, startT);
    _stepTimeLaneMem.assign (lanes, stepT);
}

void RuntimeManager::EyeScanTest::_stuffLevel(const Core::SitelessHwResource &lanes, const double startL, double stopL)
{
    Helios::LevelConverter cvtLevel;
    double stepL ((stopL - startL) / (_numLevelPoints -1));

    int hwStart(cvtLevel.getHwVal(startL));
    int hwStep (cvtLevel.getHwVal(stepL));
    _startLevelLaneMem.assign(lanes, hwStart);
    _stepLevelLaneMem.assign (lanes, hwStep);
}

void RuntimeManager::EyeScanTest::setupScan(const utl_IPinML& pins, const UTL_SERDES_EYE_MEASURE_STRUCT &eyeCtrl)
{
    SV3DResourceConverter allLanes(pins.GetFilteredTesterBusResource());
    SITE site(SITE_1);
    {
        utl_IPinMLIter pinIter;
        pinIter = pins.Begin();
        if (!pinIter.End()) 
            site = pinIter->GetSite();
    }
    int numT(eyeCtrl.numberOfTimingPoints[site][0]);
    int numL(eyeCtrl.numberOfLevelPoints[site][0]);
    if (numT <2) numT = 2; // Crash protect: Start/Stop is a min of 2 points.
    if (numL <2) numL = 2;

    if ((numT != _numTimePoints) || (numL != _numLevelPoints)) {
        _startTimeLaneMem.erase(); // Clear out old setup, all setups must have same numPoints.
        _stepTimeLaneMem.erase();
        _startLevelLaneMem.erase();
        _stepLevelLaneMem.erase();
        _numTimePoints  = numT;
        _numLevelPoints = numL;
    }

    if ((eyeCtrl.startPointTiming.GetDataConfig() == SV_SCALAR_S) &&
        (eyeCtrl.stopPointTiming.GetDataConfig()  == SV_SCALAR_S)) 
        _stuffTime(allLanes, eyeCtrl.startPointTiming.GetScalarValue(), eyeCtrl.stopPointTiming.GetScalarValue());
    else {
        utl_IPinMLIter pinIter;
        utl_IRFloatM1DIter startIter(eyeCtrl.startPointTiming, pinIter);
        utl_IRFloatM1DIter stopIter(eyeCtrl.stopPointTiming, pinIter);
        for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
            _stuffTime(SV3DResourceConverter(pinIter->GetTesterBusResourceItem()), *startIter, *stopIter);
    }

    if ((eyeCtrl.startPointLevel.GetDataConfig() == SV_SCALAR_S) &&
        (eyeCtrl.stopPointLevel.GetDataConfig()  == SV_SCALAR_S)) 
        _stuffLevel(allLanes, eyeCtrl.startPointLevel.GetScalarValue(), eyeCtrl.stopPointLevel.GetScalarValue());
    else {
        utl_IPinMLIter pinIter;
        utl_IRFloatM1DIter startIter(eyeCtrl.startPointLevel, pinIter);
        utl_IRFloatM1DIter stopIter(eyeCtrl.stopPointLevel, pinIter);
        for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
            _stuffLevel(SV3DResourceConverter(pinIter->GetTesterBusResourceItem()).getFirstResourceItem(), *startIter, *stopIter);
    }
}

// EyeMaskTest is a CPU controlled process. It is performed here.
// lanes must be pushed into hwc by a caller
void RuntimeManager::EyeScanTest::performScan(Core::HWContext &hwc, const Helios::UserSequence &seq)
{
    const Core::SitelessHwResource allLanes(hwc.getResource());
    Cosmos::CpuTickTime sTim0;

    // find number of Test Points
    DoubleLaneMem::iterator startTimeItr(_startTimeLaneMem.findPerValue(allLanes));
    if (startTimeItr.atEnd())  return;  // No StartPoint, should never get here

    // cache system Vod(RX_CMP_THRESV) 
    const utl_IPinML & ipins(seq.getPins());
    HELIOS_DRIVER *dvr(HeliosDriverMrg::getInstance()->getHeliosDriver(ipins));
    FloatM1D vod(ipins.GetNumPins());
    dvr->GetPropertyManager()->GetProperty(UTL_SERDES_PR_VOD, ipins, vod);

    RuntimeManager &mgr(RuntimeManager::Reference());
    Core::Register &reg(hwc.getRegister());

    double userTimeOut(dvr->GetTimeout());
    if (userTimeOut < 0.2) userTimeOut = 0.2;
    double syncTOut(userTimeOut);
    if (syncTOut < 24) syncTOut = 24; // Strobe sync can have a very long timeout when marginal signals exist.
    mgr.waitForBusy(hwc, syncTOut, "EyeScan:Sync"); // SW is ready, wait for HW ready before proceeding.

    Cosmos::CpuTickTime sTim1;
    EyeHelper eyeHelper(hwc, mgr);

    int asize(_numLevelPoints * _numTimePoints);
    Core::SitelessHwResource scanLanes(allLanes);
    for(Core::RsrcItemIter rLaneItr(allLanes); !rLaneItr.atEnd(); ++rLaneItr) {
        const Core::ResourceItem &rLaneItm(rLaneItr.getResourceItem());
        PerInstrTable::const_iterator itr(mgr._instrTable.find(rLaneItm.getSlotId()));
        if (itr == mgr._instrTable.end()) continue;  // Should never happen, but crash protect.
        if (!itr->second->isClockLocked()) { // Non-valid (no period lock).
            Cosmos::ArrayOfInt &fArr(_failCountRslts[rLaneItm.getRsrcNum()]);
            fArr.resize(asize);
            scanLanes -= rLaneItm; // Remove from resources to measure.
            for(int i(0); i < asize; ++i) fArr[i] = -1; // Fill -1 for failcount.
        }
    }
    if (scanLanes.empty()) { // No resources left after removing PeriodLock failure resources
        return;
    }
    Core::HWContext::ResourcePusher p1(hwc, scanLanes);

    if (eyeHelper.verifySyncStatus(hwc, syncTOut))
        for(Core::RsrcItemIter rLaneItr(allLanes); !rLaneItr.atEnd(); ++rLaneItr) {
            const Core::ResourceItem &rLaneItm(rLaneItr.getResourceItem());
            if (!eyeHelper.isValid(rLaneItm)) { // Non-valid (no sync).
                Cosmos::ArrayOfInt &fArr(_failCountRslts[rLaneItm.getRsrcNum()]);
                fArr.resize(asize);
                scanLanes -= rLaneItm; // Remove from resources to measure.
                for(int i(0); i < asize; ++i) fArr[i] = -1; // Fill -1 for failcount.
            }
        }
    if (scanLanes.empty()) { // No resources left after removing SyncTimeout failure resources
        return;
    }
    Core::HWContext::ResourcePusher p2(hwc, scanLanes);

    Cosmos::CpuTickTime sTim2;
    eyeHelper.performEyeCenterMeasure(hwc, seq);
    Cosmos::CpuTickTime sTim3;

    UIntLaneMem swapMem0(_startLevelLaneMem);
    UIntLaneMem swapMem1;
    UIntLaneMem *nextLev(&swapMem0);
    UIntLaneMem *currLev(&swapMem1);
    UIntLaneMem adjStartTime;
    UIntLaneMem phsStepTime;
    UIntLaneMem phsMaxTime;
    for(Core::RsrcItemIter rLaneItr(scanLanes); !rLaneItr.atEnd(); ++rLaneItr) {
        const Core::ResourceItem &rLaneItm(rLaneItr.getResourceItem());
        _failCountRslts[rLaneItm.getRsrcNum()].resize(asize);
    }
    for(Core::SegmentRsrcIter segLaneItr(scanLanes); !segLaneItr.atEnd(); ++segLaneItr)
        for(DoubleLaneMem::iterator timLaneItr(_stepTimeLaneMem.findPerValue(*segLaneItr)); !timLaneItr.atEnd(); ++timLaneItr) {

            const Core::ResourceItem &rLaneItem(timLaneItr.getResource().getFirstResourceItem());
            phsStepTime.assign(timLaneItr.getResource(), eyeHelper.convertTime(rLaneItem, timLaneItr.data()+0.5));
        }

    Cosmos::ArrayOfInt failRdArr(LANES_PER_SEGMENT);
    Cosmos::CpuTickTime sTim5(0), sTim6a(0), sTim6(0), sTim7(0), sTim8(0), sTim9(0);
    Cosmos::CpuTickTime sTim4;
    // ***** Start EyeScan process.  Outer loop == VOD level. 
    for(int lvlPoint(0), pntIdx(0); lvlPoint < _numLevelPoints; ++lvlPoint) {
        HelperMethods::writeUIntRMem(hwc, *nextLev, HELIOS::SV3D::RX_CMP_THRESV);
        sTim5.tag();

        UIntLaneMem *tmpLev(currLev); // Determine next level while settling.
        currLev = nextLev;
        nextLev = tmpLev;
        for(UIntLaneMem::iterator levItr(currLev->findPerValue(scanLanes)); !levItr.atEnd(); ++levItr)
            for(UIntLaneMem::iterator stepItr(_stepLevelLaneMem.findPerValue(levItr.getResource())); !stepItr.atEnd(); ++stepItr)
                nextLev->assign(stepItr.getResource(), levItr.data() + stepItr.data());

        if (lvlPoint == 0) { // Create startTime mem.  Same start for each level.
            sTim6a.tag();
            for(Core::RsrcItemIter rLaneItr(scanLanes); !rLaneItr.atEnd(); ++rLaneItr) {
                DoubleLaneMem::iterator sLaneTim(_startTimeLaneMem.find(*rLaneItr));
                if (sLaneTim.atEnd()) continue; // Crash protect.
                adjStartTime.assign(*rLaneItr, eyeHelper.convertTime(rLaneItr.getResourceItem(), sLaneTim.data(), true));
                phsMaxTime.assign(*rLaneItr, eyeHelper.getMaxPhaseRange(rLaneItr.getResourceItem())); // Create maximum phase delay for each pin
            }
            sTim6.tag();
        }

        sTim7.tag();
        // Set Starting Phase delay.
        HelperMethods::writeUIntRMem(hwc, adjStartTime, HELIOS::SV3D::RX_PHS_DELAY);

        for(int timPoint(0); timPoint < _numTimePoints; ++timPoint, ++pntIdx) {
            hwc.usDelay().wait();  // Wait for Phase delay to settle.
            sTim8.tag();
            // Do the BertMeasure 
            for(Core::SegmentRsrcIter segLaneItr(scanLanes); !segLaneItr.atEnd(); ++segLaneItr) {
                reg.setResource(*segLaneItr); // all lanes for each segment
                reg.write(HELIOS::SV3D::BRT_START, 0xff); // SW Trig BRT (RX side)
                hwc.usDelay() |= RuntimeManager::getSV3BusyTag(reg, 0).get();
            }
            mgr.waitForBusy(hwc, userTimeOut, "EyeScan:Point"); // Wait for Bert measure to complete.
            sTim9.tag();

            // read bit error counts for all Rsrc's
            for(Core::SegmentRsrcIter segLaneItr(scanLanes); !segLaneItr.atEnd(); ++segLaneItr) {
                const Core::Resource &segLanes(*segLaneItr);
                reg.setResource(segLanes); // all lanes for each segment
                reg.dmaRead(HELIOS::SV3D::BRT_ERRCNT, failRdArr);

                // PHS inc does not support dma so do locally.
                for(UIntLaneMem::iterator pLaneItr(phsStepTime.findPerValue(segLanes)); !pLaneItr.atEnd(); ++pLaneItr) {
                    bool isOutOfRange(false);  // determine if next step will put any pin in outOfRange value for RX_PHS_DELAY
                    for(Core::RsrcItemIter rLaneItr(pLaneItr.getResource()); !rLaneItr.atEnd(); ++rLaneItr) {
                        UIntLaneMem::iterator startLaneItr(adjStartTime.find(*rLaneItr));
                        UIntLaneMem::iterator phsMaxLaneItr(phsMaxTime.find(*rLaneItr));
                        if (startLaneItr.atEnd() || phsMaxLaneItr.atEnd()) continue; // Crash protect.
                        if ( (int) (startLaneItr.data() + pLaneItr.data() * (timPoint+1) ) > (int) phsMaxLaneItr.data() ) {
                            isOutOfRange = true; 
                            break;
                        }
                    }

                    if (isOutOfRange) {
                        for(Core::RsrcItemIter rLaneItr(pLaneItr.getResource()); !rLaneItr.atEnd(); ++rLaneItr) {
                            UIntLaneMem::iterator startLaneItr(adjStartTime.find(*rLaneItr));
                            UIntLaneMem::iterator phsMaxLaneItr(phsMaxTime.find(*rLaneItr));
                            if (startLaneItr.atEnd() || phsMaxLaneItr.atEnd()) continue; // Crash protect.
                            if ( (startLaneItr.data() + pLaneItr.data() * (timPoint+1) ) > phsMaxLaneItr.data() ) continue; // next step will exceed max RX_PHS_DELAY range for pin
                            reg.setResource(*rLaneItr);
                            reg.write(HELIOS::SV3D::RX_PHS_DINC, pLaneItr.data());
                        }
                    }
                    else {
                      reg.setResource(pLaneItr.getResource());
                      reg.write(HELIOS::SV3D::RX_PHS_DINC, pLaneItr.data());
                    }
                    hwc.usDelay() |= RuntimeManager::getSV3BusyTag(reg, 0).get();
                }

                if (dbgFlags & 0x20) {
                    std::cout<<" EyeScan SegFails:"<<segLaneItr.getRegisterBus().getName()<<":";
                    for(int i(0); i<failRdArr.size(); ++i)
                        std::cout<<" "<<failRdArr[i];
                    std::cout<<std::endl;
                }
                for(Core::RsrcItemIter rLaneItr(segLanes); !rLaneItr.atEnd(); ++rLaneItr) {
                    const Core::ResourceItem &rLaneItm(rLaneItr.getResourceItem());
                    unsigned int failCnt(failRdArr[rLaneItm.getInstrRelativeId() % LANES_PER_SEGMENT]);
                    _failCountRslts[rLaneItm.getRsrcNum()][pntIdx] = failCnt;
                    if (dbgFlags & 0x20) {
                        UIntLaneMem::iterator lvItr(currLev->find(rLaneItm));
                        int lVal(lvItr.atEnd()? -999999 : lvItr.data());
                        DoubleLaneMem::iterator tsItr(_startTimeLaneMem.find(rLaneItm));
                        DoubleLaneMem::iterator tpItr(_stepTimeLaneMem.find(rLaneItm));
                        double tVal(tsItr.atEnd()||tpItr.atEnd()? -9999999 : (tsItr.data()+tpItr.data()*timPoint));
                        UIntLaneMem::iterator asItr(adjStartTime.find(rLaneItm));
                        UIntLaneMem::iterator apItr(phsStepTime.find(rLaneItm));
                        int iVal(asItr.atEnd()||apItr.atEnd()? -9999999 : (asItr.data()+apItr.data()*timPoint));
                        std::cout<<"    Measured :"<<rLaneItm.getRsrcNum()
                                 <<" Point:"<<pntIdx
                                 <<" TimePoint:"<<timPoint
                                 <<" LvlVal:"<<lVal
                                 <<" PhsDly:"<<tVal
                                 <<" Adj("<<eyeHelper.convertTime(rLaneItm, tVal, true)
                                 <<" "<<iVal
                                 <<")  Fails= "<<failCnt
                                 <<std::endl;
                    }
                } // rLaneItr
            } // segLaneItr
        } // timPoint
    } // lvlPoint
    
    Cosmos::CpuTickTime sTim10;
    if (dbgFlags & 0x1) 
        std::cout<<" EyeScan "<<seq.getName()<<" execTime:"<<Cosmos::SecondsValue(sTim10.time(sTim0))
                 <<" "<<Cosmos::SecondsValue(sTim1.time(sTim0))
                 <<" "<<Cosmos::SecondsValue(sTim2.time(sTim1))
                 <<" "<<Cosmos::SecondsValue(sTim3.time(sTim2))
                 <<" "<<Cosmos::SecondsValue(sTim4.time(sTim3))
                 <<" "<<Cosmos::SecondsValue(sTim10.time(sTim4))
                 <<" : "<<Cosmos::SecondsValue(sTim6.time(sTim6a))
                 <<" : "<<_numTimePoints<<" BertMeas :"
                 <<" "<<Cosmos::SecondsValue(sTim5.time(sTim4))
                 <<" "<<Cosmos::SecondsValue(sTim7.time(sTim5))
                 <<" "<<Cosmos::SecondsValue(sTim8.time(sTim7))
                 <<" "<<Cosmos::SecondsValue(sTim9.time(sTim8))
                 <<" "<<Cosmos::SecondsValue(sTim10.time(sTim9))
                 <<std::endl;
    
    // restore RX_PHS_DELAY to default value for all resources, including non-valid (no sync) pins.
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        reg.setResource(*segLaneItr); // all lanes for each segment
        reg.write(HELIOS::SV3D::RX_PHS_DELAY, 0);
        if (dbgFlags & 0x01) {
            unsigned int cdrLock(reg.read(HELIOS::SV3D::RX_CDR_STAT)); // CDR lock status.
            unsigned int syncVal(reg.read(HELIOS::SV3D::STB_SYNC_RSLT));
            std::cout<<"  "<<segLaneItr.getRegisterBus().getName()<<":"
                     <<"  CDR/Sync="<<std::hex<<std::setfill('0')
                     <<std::setw(4)<<cdrLock<<" "<<std::setw(4)<<syncVal
                     <<std::dec<<std::setfill(' ')
                     <<std::endl;
        }
    }   

    // restore Vod (RX_CMP_THRESV) to value before EyeMeasure setup
    Helios::HelperMethods::doHwWrite(seq.getPins(), vod, HELIOS::SV3D::RX_CMP_THRESV, Helios::LevelConverter());
}

//--------------------------------------------------------------------------------
void RuntimeManager::EyeScanTest::readResults(const utl_IPinML& pins, TMResultM& result, UnsignedM2D& failData) const
{
    // initialize 
    result = TM_NOTEST;  
    SV3DResourceConverter allLanes(pins.GetFilteredTesterBusResource());

    DoubleLaneMem::iterator startTimeItr(_startTimeLaneMem.findPerValue(allLanes));
    if (startTimeItr.atEnd()) {  // No data point/result exists for any pin
        if ( ! (failData != UTL_VOID) )
           failData = UTL_VOID;
        return; 
    }

    int numPoints(_numTimePoints * _numLevelPoints);
    int numPins = pins.GetNumPins();
    if ( ! (failData == UTL_VOID) )
        failData.Resize(numPins, numPoints, 0, SV_CONTENT_LOSE);


    RuntimeManager &mgr(RuntimeManager::Reference());
    for (utl_IPinMLIter pinItr=pins.Begin(); !pinItr.End(); ++pinItr) {
        int pinIndex(pinItr->GetPinIndex());
        SITE site(pinItr->GetSite());
        TMResultS tstat(result[site]);

        // get the raw data_ptr to UnsignedM2D data
        unsigned int *dataPtr(0), *dummy(0);
        if (failData != UTL_VOID) {
            UnsignedS2DRef tmpRref = failData[site];
            tmpRref.GetPointers(dataPtr, dummy);
            dataPtr += (pinIndex * numPoints);
        }
        else if (result[site] == TM_FAIL) 
            continue; // Already detected fail, no data request, continue to next pin.


        const Core::ResourceItem &laneItem(SV3DResourceConverter((*pinItr).GetTesterBusResourceItem()).getFirstResourceItem());
        ScanFailCounts::const_iterator fItr(_failCountRslts.find(laneItem.getRsrcNum()));
        if (fItr == _failCountRslts.end()) {
            continue; // No data for pin. Should not occur, skip rather than crash.
        } 

        int chkPoints(numPoints);
        if (fItr->second.size() < chkPoints)
            chkPoints = fItr->second.size(); // Should not happen, but limit to available size.

        if (mgr.getCompareOffResource().fullyContains(laneItem)) { // COMPARE_OFF Pins faildata set to 0
            if (failData != UTL_VOID) {
                for (int point(0); point < chkPoints; ++point) {
                    *dataPtr++ = 0;
                }
            }
            tstat = TM_PASS;
        }
        else {
            TMResultS tstat(result[site]);
            for (int point(0); point < chkPoints; ++point) {
                int failCount(fItr->second[point]);
                if (failData != UTL_VOID) *dataPtr++ = failCount;
                if (failCount > 0) {
                    tstat = TM_FAIL;
                    if (failData == UTL_VOID) break; // found fail, no data to save, skip scanning rest of values.
                }
                else if (tstat == TM_NOTEST) 
                    tstat = TM_PASS; // first time assignment
            }
            result[site] = tstat;
        } 
    }
}

bool RuntimeManager::EyeScanTest::checkForFail(const Core::SitelessHwResource &chkLanes) const
{
    bool valid(false);
    int numPoints(_numTimePoints * _numLevelPoints);
    for(Core::RsrcItemIter rLaneItr(chkLanes); !rLaneItr.atEnd(); ++rLaneItr) {
        ScanFailCounts::const_iterator fItr(_failCountRslts.find(rLaneItr.getResourceItem().getRsrcNum()));
        if (fItr == _failCountRslts.end())
            continue; // No data for pin. Should not occur, skip rather than crash.

        int chkPoints(numPoints);
        if (fItr->second.size() < chkPoints)
            chkPoints = fItr->second.size(); // Should not happen, but limit to available size.

        for (int point(0); point < chkPoints; ++point, valid = true) 
            if (fItr->second[point] != 0)
                return true; // We have a fail.
    }
    return !valid; // No fail found to get here.
}

void RuntimeManager::EyeScanTest::getMaxFailCount(const utl_IPinML &pins, UnsignedM1D& failCnt) const
{
    utl_IPinMLIter pinItr;
    utl_IRWUnsignedM1DIter valItr(failCnt, pinItr);
    int numPoints(_numTimePoints * _numLevelPoints);
    for(pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        bool valid(false);
        int maxFail(0);
        const Core::ResourceItem &laneItem(SV3DResourceConverter((*pinItr).GetTesterBusResourceItem()).getFirstResourceItem());
        ScanFailCounts::const_iterator fItr(_failCountRslts.find(laneItem.getRsrcNum()));
        if (fItr != _failCountRslts.end()) {
            int chkPoints(numPoints);
            if (fItr->second.size() < chkPoints)
                chkPoints = fItr->second.size(); // Should not happen, but limit to available size.
            for (int point(0); point < chkPoints; ++point, valid = true) 
                if (maxFail < fItr->second[point])
                    maxFail = fItr->second[point];
        }
        *valItr = valid ? maxFail : -1;
    }
}

void RuntimeManager::EyeScanTest::getMaxFailCount(const Core::ResourceItem& laneItm, unsigned& failCnt) const
{
    bool valid(false);
    int maxFail(0);
    int numPoints(_numTimePoints * _numLevelPoints);
    ScanFailCounts::const_iterator fItr(_failCountRslts.find(laneItm.getRsrcNum()));
    if (fItr != _failCountRslts.end()) {
        int chkPoints(numPoints);
        if (fItr->second.size() < chkPoints)
            chkPoints = fItr->second.size(); // Should not happen, but limit to available size.
        for (int point(0); point < chkPoints; ++point, valid = true) 
            if (maxFail < fItr->second[point])
                maxFail = fItr->second[point];
    }
    failCnt = valid ? maxFail : -1;
}

void RuntimeManager::EyeScanTest::getAllInfo(const utl_IPinML& pins, UTL_SERDES_EYE_MEASURE_RESULT_STRUCT& st) const
{
    UnsignedM2D& failData          = st.failData;
    FloatM2D& timeTestPoint        = st.timeTestPoint;
    UnsignedM1D& timeTestPointNum  = st.timeTestPointNum;
    FloatM2D& levelTestPoint       = st.levelTestPoint;
    UnsignedM1D& levelTestPointNum = st.levelTestPointNum;

    // initialize number of Test Point
    int numPins = pins.GetNumPins();
    if (timeTestPointNum  != UTL_VOID) timeTestPointNum .Resize(numPins, 0, SV_CONTENT_LOSE);
    if (levelTestPointNum != UTL_VOID) levelTestPointNum.Resize(numPins, 0, SV_CONTENT_LOSE);

    SV3DResourceConverter allLanes(pins.GetFilteredTesterBusResource());
    if (_startTimeLaneMem.findPerValue(allLanes).atEnd())
        return;  // No test point exists for any pin

    int numPoints(_numTimePoints * _numLevelPoints);
    if (failData          != UTL_VOID) failData         .Resize(numPins, numPoints,       0, SV_CONTENT_LOSE);
    if (timeTestPoint     != UTL_VOID) timeTestPoint    .Resize(numPins, _numTimePoints,  UTL_VOID_VALUE, SV_CONTENT_LOSE);
    if (levelTestPoint    != UTL_VOID) levelTestPoint   .Resize(numPins, _numLevelPoints, UTL_VOID_VALUE, SV_CONTENT_LOSE);

    Helios::LevelConverter cvtLevel;
    RuntimeManager &mgr(Reference()); // Get access to our parent manager.
    for(utl_IPinMLIter pinItr(pins.Begin()); !pinItr.End(); ++pinItr) {
        Core::Resource pinRsrc(pinItr->GetTesterBusResourceItem());
        SITE site(pinItr->GetSite());
        int pinIndex(pinItr->GetPinIndex());

        if (mgr.getCompareOffResource().fullyContains(SV3DResourceConverter(pinRsrc)))
            continue; // COMPARE_OFF Pins faildata set to 0

        if (levelTestPointNum != UTL_VOID)
            levelTestPointNum[site][pinIndex] = _numLevelPoints;
        if (timeTestPointNum != UTL_VOID)
            timeTestPointNum[site][pinIndex] = _numTimePoints;
        
        if (levelTestPoint != UTL_VOID) {
            SV3DResourceConverter lanes(pinRsrc);
            UIntLaneMem::iterator lsItr(_startLevelLaneMem.find(lanes));
            UIntLaneMem::iterator lpItr(_stepLevelLaneMem.find(lanes));
            if (!lsItr.atEnd() && !lpItr.atEnd()) 
                for(int point(0), lval(lsItr.data()); point<_numLevelPoints; ++point, lval+=lpItr.data())
                    levelTestPoint[site][pinIndex][point] = cvtLevel.getDbl(lval);
        }
        if (timeTestPoint != UTL_VOID) {
            Helios::EyeMeasureTimeConverter cvtTime(mgr._instrTable[pinItr->GetBoardSlot()]->getDataRate()*0.1);
            SV3DResourceConverter lanes(pinRsrc);
            DoubleLaneMem::iterator tsItr(_startTimeLaneMem.find(lanes));
            DoubleLaneMem::iterator tpItr(_stepTimeLaneMem.find(lanes));
            if (!tsItr.atEnd() && !tpItr.atEnd())
                for(double point(0), tval(tsItr.data()); point<_numTimePoints; ++point, tval+=tpItr.data())
                    timeTestPoint[site][pinIndex][point] = tval;
        }
        if (failData != UTL_VOID) {
            const Core::ResourceItem &laneItem(SV3DResourceConverter((*pinItr).GetTesterBusResourceItem()).getFirstResourceItem());
            ScanFailCounts::const_iterator fItr(_failCountRslts.find(laneItem.getRsrcNum()));
            if (fItr != _failCountRslts.end()) {
                int chkPoints(numPoints);
                if (fItr->second.size() < chkPoints) {
                    chkPoints = fItr->second.size(); // Should not happen, but limit to available size.
                }
                for (int point(0); point < chkPoints; ++point) {
                    failData[site][pinIndex][point] = fItr->second[point];
                }
            }
        }
    } // pinItr
}

void RuntimeManager::EyeScanTest::debugDump(FILE* fp, int indent) const
{
    fprintf(fp, "%sStart of EyeMaskTest::debugDump() \n%sthis = 0x%x \n%sNumTimePoints=%d NumLevelPoints=%x \n\n", 
	    EV_NS(ev_Indent(indent)), EV_NS(ev_Indent(indent+1)), this, EV_NS(ev_Indent(indent+1)), _numTimePoints, _numLevelPoints); // compressed the code to not negatively impact GCOV
    { std::stringstream sstr;  _startTimeLaneMem.print(sstr);  fprintf(fp, "%sStartTimeMem: %s\n", EV_NS(ev_Indent(indent+1)), sstr.str().c_str());  }
    { std::stringstream sstr;  _stepTimeLaneMem.print(sstr);   fprintf(fp, "%sStepTimeMem: %s\n\n", EV_NS(ev_Indent(indent+1)), sstr.str().c_str()); }
    { std::stringstream sstr;  _startLevelLaneMem.print(sstr); fprintf(fp, "%sStartLevelMem: %s\n", EV_NS(ev_Indent(indent+1)), sstr.str().c_str()); }
    { std::stringstream sstr;  _stepLevelLaneMem.print(sstr);  fprintf(fp, "%sStepLevelMem: %s\n", EV_NS(ev_Indent(indent+1)), sstr.str().c_str());  }
    fprintf(fp, "%sEnd of EyeScanTest::debugDump()\n", EV_NS(ev_Indent(indent)));
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
namespace {
    char getPrintChar(unsigned int fcnt) {
        if (fcnt == 0) return '*';
        if (fcnt > 5000) return '^';
        if (fcnt < 1000) return 'o';
        return '.';
    }
}

// lanes must be pushed into hwc by a caller
EyeHelper::EyeHelper(Core::HWContext &hwc, Helios::RuntimeManager &m): 
    _phsOffsTable(m.getMaxRxIndex()), _centerLevel(0), _mgr(m)
{
    Core::Register &reg(hwc.getRegister());
    SV3DResourceConverter lanes(hwc.getResource());

    Helios::RuntimeManager::Reference().waitForCommitDataRate(); // call this method before any SV3D register read/write

    for(Core::SlotRsrcIter slotLaneItr(lanes); !slotLaneItr.atEnd(); ++slotLaneItr) {
        Cosmos::ulong64 iDRate(_mgr.getDataRate(slotLaneItr.getFirstResourceItem()));
        if (iDRate == 0) iDRate = ((Cosmos::ulong64)1e10);
        struct UiScanControl &uiCtl(_dRateTable[iDRate]);
        if (uiCtl.minStep == 0) { // New dataRate, fill in control structure.
            double dataRate(iDRate / 10.0);
            uiCtl.cvtTime.setDataRate(dataRate);
            reg.setResource(slotLaneItr.getFirstResourceItem());
            if (reg.isSimMode()) uiCtl.minStep = 2500; // Nominal min step is 2.5ps 
            else uiCtl.minStep = reg.read(HELIOS::SV3D::RX_PHS_STEP);
            if (uiCtl.minStep < 128) uiCtl.minStep = 128;
            int scanLim((int)((uiCtl.cvtTime.uiSize() * 1.2) / 1e-15));
            int dstep  ((int)((uiCtl.cvtTime.uiSize() / 21.0) / 1e-15)); // Walk across Eye in 5% steps.
            int xbits((dstep + (uiCtl.minStep * 0.8)) / uiCtl.minStep);
            if (xbits == 0) xbits = 1;
            int xstep(xbits * uiCtl.minStep);
            int endVal((((int)(scanLim / xstep))+1) * xstep);
            uiCtl.bertScan[0] = -endVal; // ScanStart with negative phase
            uiCtl.bertScan[1] =  endVal; // ScanStop
            uiCtl.bertScan[2] =  xstep;  // ScanStep size.
            uiCtl.numPoints = ((endVal / xstep) *2) +1;
            if (dbgFlags & 0x01) {
                std::cout<<" DataRate="<<Cosmos::RealValue(dataRate, "Bps")
                         <<",  UiSize="<<Cosmos::SecondsValue(uiCtl.cvtTime.uiSize())
                         <<",  MinStep="<<Cosmos::SecondsValue(uiCtl.minStep*1e-15)
                         <<",  Scan="<<Cosmos::SecondsValue(uiCtl.bertScan[0]*1e-15)
                         <<" to "<<Cosmos::SecondsValue(uiCtl.bertScan[1]*1e-15)
                         <<", Step="<<Cosmos::SecondsValue(uiCtl.bertScan[2]*1e-15)
                         <<",  numPoints="<<uiCtl.numPoints;
                int rateRatio = reg.read(HELIOS::SV3D::PAT_RATIO_RD);                
                if (rateRatio > 1) {
                    double ratioSize(uiCtl.cvtTime.uiSize()/rateRatio);
                    std::cout<<",  Ratio="<<rateRatio<<" "<<Cosmos::SecondsValue(ratioSize)
                             <<",  MLsb="<<ratioSize/(uiCtl.minStep*1e-15)
                             <<",  SLsb="<<ratioSize/(uiCtl.bertScan[2]*1e-15);
                }
                std::cout<<std::endl;
            }
        }
        _slotTable[slotLaneItr.getSlotId()] = &uiCtl;
    }
}

EyeHelper::~EyeHelper()
{
}

//---------------------------
int EyeHelper::getCenterLevel() const 
{
    return _centerLevel;
}

int EyeHelper::adjustDelay(const Core::ResourceItem &rItm, int usrDly) const
{
    int rxIndex(_mgr.calcRxIndex(rItm));
    usrDly += _phsOffsTable[rxIndex];
    return usrDly;
}

int EyeHelper::convertTime(const Core::ResourceItem &rItm, double uiOffs, bool adj) const
{
    SlotControl::const_iterator itr(_slotTable.find(rItm.getSlotId()));
    if (itr == _slotTable.end()) return -1;
    int hwVal(itr->second->cvtTime.getHwVal(uiOffs));
    return adj ? adjustDelay(rItm, hwVal) : hwVal;
}

unsigned int EyeHelper::getMaxPhaseRange(const Core::ResourceItem &rItm) const
{
    SlotControl::const_iterator itr(_slotTable.find(rItm.getSlotId()));
    if (itr != _slotTable.end()) return ( itr->second->cvtTime.getMaxDelay() );

    return 0; // Should never happen, but crash protect.
}

bool EyeHelper::hasFailCountValue(const Core::ResourceItem &rItm, int vod, int phs, unsigned int &val) const
{
    if (vod != _centerLevel) return false;

    SlotControl::const_iterator sCtl(_slotTable.find(rItm.getSlotId()));
    if (sCtl == _slotTable.end()) return false; // Should never happen, but crash protect.
    if (!sCtl->second->isValid(rItm)) return false;

    int rxIdx(_mgr.calcRxIndex(rItm));
    UiScanArray::const_iterator arrItr(_scanResults.find(rxIdx));
    if (arrItr == _scanResults.end()) return false; // Should never happen, but crash protect.

    phs += _phsOffsTable[rxIdx];
    phs -= sCtl->second->bertScan[0];
    if (phs < 0) { // Out of range negative, return max NegPhase value.
        val = arrItr->second[0];
        return true;
    }
    int idx(phs / sCtl->second->bertScan[2]); // Find index.
    if (idx >= static_cast<int> (sCtl->second->numPoints-1)) { // Out of range positive, return max PosPhase value.
        val = arrItr->second[arrItr->second.size()-1];
        return true;
    }
    int rem(phs % sCtl->second->bertScan[2]); // Find remainder
    if (rem <= 25) { // Within 25fSec of lower value. We have a match.
        val = arrItr->second[idx];
        return true;
    }
    if ((sCtl->second->bertScan[2] - rem) <= 25) { // Within 25fSec of upper value. We have a match.
        val = arrItr->second[idx+1];
        return true;
    }
    if (arrItr->second[idx] == arrItr->second[idx+1]) { // Upper/lower have same fail count, we have a match.
        val = arrItr->second[idx];
        return true;
    }
    if ((arrItr->second[idx] == 0) || (arrItr->second[idx+1] == 0))  // Between pass/fail boundary, needs to be measured.
        return false;

    // in fail region, interpolate between two fails.
    double fstep(arrItr->second[idx+1] - arrItr->second[idx]);
    fstep *= (rem / sCtl->second->bertScan[2]); // Percent to adjust.
    val = (arrItr->second[idx] + (int) fstep);
    return true;
}

bool EyeHelper::isValid(const Core::ResourceItem &rItm) const
{
    SlotControl::const_iterator sCtl(_slotTable.find(rItm.getSlotId()));
    if (sCtl == _slotTable.end()) return false; // Should never happen, but crash protect.
    return sCtl->second->isValid(rItm);
}

// lanes must be pushed into hwc by a caller
bool EyeHelper::verifySyncStatus(Core::HWContext &hwc, double syncTOut)
{
    Core::Register &reg(hwc.getRegister());
    Core::SitelessHwResource resyncLanes;
    Cosmos::CpuTickTime syncStart(0);
    SV3DResourceConverter lanes(hwc.getResource());

    Helios::RuntimeManager::Reference().waitForCommitDataRate(); // call this method before any SV3D register read/write

    for(Core::SegmentRsrcIter segLaneItr(lanes); !segLaneItr.atEnd(); ++segLaneItr) {
        SlotControl::const_iterator itr(_slotTable.find(segLaneItr.getSlotId()));
        if (itr == _slotTable.end()) continue; // Should never happen, but crash protect.

        Core::RegisterBus &rbus(segLaneItr.getRegisterBus());
        reg.setRegisterBus(rbus);
        unsigned int syncStat(reg.read(HELIOS::SV3D::STB_SYNC_RSLT)); // Get sync'd pins.

        Cosmos::BitMask tmpMsk(segLaneItr.getOrigSiteAdjMask());
        tmpMsk &= segLaneItr.getCurrIterMask();
        unsigned int rxMask(tmpMsk.extract(rbus.getBaseRsrc()));
        rxMask   &= 0xffff;
        if (hwc.isSimMode()) syncStat = rxMask;
        unsigned int nonSync((rxMask ^ syncStat) & rxMask);
        unsigned int validRsrcs(rxMask & syncStat); // Mask to selected sync pins and save as baseline
        itr->second->syncMsk = ((rbus.getBaseRsrc() == (segLaneItr.getInstrInfo().getBaseRsrc() + 128))  // getInstrInfo() is Resource based
                                ? ((itr->second->syncMsk & 0xffff0000) |  validRsrcs )
                                : ((itr->second->syncMsk & 0x0000ffff) | (validRsrcs << 16)));
        if (dbgFlags & 0x01) {
            unsigned int cdrLock(reg.read(HELIOS::SV3D::RX_CDR_STAT)); // CDR lock status.
            std::cout<<" EyeCenter "<<rbus.getName()<<std::hex<<std::setfill('0')
                     <<": Rsrcs="<<std::setw(4)<<rxMask
                     <<" CDR/Sync="<<std::setw(4)<<cdrLock<<" "<<std::setw(4)<<syncStat;
            if (nonSync) 
                std::cout<<", nonSync:"<<std::setw(4)<<nonSync
                         <<" validRsrcs:"<<std::setw(4)<<validRsrcs;
            std::cout<<std::dec<<std::setfill(' ')<<std::endl;
        }
        if ((nonSync != 0) && (syncStart.count() == 0)) 
            syncStart.tag();
        if ((nonSync != 0) && (validRsrcs != 0)) { // Need to skip totally failing segments.
            resyncLanes |= *segLaneItr; 
            reg.write(0x232,validRsrcs);  // Trigger resync with passing channels.
            reg.write(HELIOS::SV3D::STB_SYNC_STRT, 0xff);
            hwc.usDelay() |= _mgr.getSV3BusyTag(reg, 0).get();
        }
    }
    // The segments with partial sync will be resynced with passing channels (to avoid ackErrors) until we get All pass or No channels left
    // Note: once a channel fails sync, it is excluded from further sync, never tried again
    for(int trys(1); resyncLanes.any() && trys < 9; ++trys) {
        Core::Resource tryAgain;
        _mgr.waitForBusy(hwc, syncTOut, "EyeCenter:ReSync"); // Wait for HW ready before proceeding.
        for(Core::SegmentRsrcIter segLaneItr(resyncLanes); !segLaneItr.atEnd(); ++segLaneItr) {
            SlotControl::const_iterator itr(_slotTable.find(segLaneItr.getSlotId()));
            if (itr == _slotTable.end()) continue; // Should never happen, but crash protect.

            Core::RegisterBus &rbus(segLaneItr.getRegisterBus());
            reg.setRegisterBus(rbus);
            unsigned int syncStat(reg.read(HELIOS::SV3D::STB_SYNC_RSLT)); // Get sync'd pins.

            Cosmos::BitMask tmpMsk(segLaneItr.getOrigSiteAdjMask());
            tmpMsk &= segLaneItr.getCurrIterMask();
            unsigned int rxMask(tmpMsk.extract(rbus.getBaseRsrc()));
            rxMask   &= 0xffff;
            if (hwc.isSimMode()) syncStat = rxMask;
            unsigned int nonSync((rxMask ^ syncStat) & rxMask);
            unsigned int validRsrcs(rxMask & syncStat); // Mask to selected sync pins and update save info.
            itr->second->syncMsk = ((rbus.getBaseRsrc() == (segLaneItr.getInstrInfo().getBaseRsrc() + 128)) 
                                    ? ((itr->second->syncMsk & 0xffff0000) |  validRsrcs )
                                    : ((itr->second->syncMsk & 0x0000ffff) | (validRsrcs << 16)));
            if (dbgFlags & 0x01) {
                std::cout<<" reSync#"<<trys<<" "<<rbus.getName()<<std::hex<<std::setfill('0')
                         <<" Status:"<<std::setw(4)<<syncStat
                         <<" validRsrcs:"<<std::hex<<std::setw(4)<<validRsrcs;
                if (nonSync != 0)
                    std::cout<<" nonSync:"<<std::hex<<std::setw(4)<<nonSync;
                std::cout<<std::dec<<std::setfill(' ')<<std::endl;
            }
            if ((nonSync != 0) && (validRsrcs != 0)) { // Need to skip totally failing segments.
                tryAgain |= *segLaneItr;
                reg.write(0x232,validRsrcs); 
                reg.write(HELIOS::SV3D::STB_SYNC_STRT, 0xff); // Need to resync with passing channels.
                hwc.usDelay() |= _mgr.getSV3BusyTag(reg, 0).get();
            }
        }
        resyncLanes = tryAgain;
    }
    _mgr.waitForBusy(hwc, syncTOut, "EyeCenter:ReSync"); // Wait for HW ready before proceeding.

    if ((dbgFlags & 0x01) && (syncStart.count() != 0)) {
        Cosmos::CpuTickTime syncStop;
        std::cout<<" reSync time="<<Cosmos::SecondsValue(syncStop.time(syncStart))
                 <<std::endl;
    }
    return syncStart.count() != 0; // Indicate if resync needed (some channels need excluded).
}

//---------------------------
void EyeHelper::performEyeCenterMeasure(Core::HWContext &hwc, const Helios::UserSequence &seq)
{
    Core::Register &reg(hwc.getRegister());
    Core::Resource scanRsrc(hwc.getResource());
    SV3DResourceConverter lanes(hwc.getResource());

    Helios::RuntimeManager::Reference().waitForCommitDataRate(); // call this method before any SV3D register read/write

    for(Core::SegmentRsrcIter segLaneItr(lanes); !segLaneItr.atEnd(); ++segLaneItr) {
        reg.setResource(*segLaneItr);
        reg.write(HELIOS::SV3D::RX_CMP_THRESV, _centerLevel);
        reg.write(HELIOS::SV3D::BRT_SST_DUR, seq.getBitSize()); // Set measure duration.
        hwc.usDelay() |= _mgr.getSV3BusyTag(reg, 0).get();
    }
    hwc.usDelay().wait(); // Wait for centerLevel to settle

    int numTimePoints(0);
    // Set Starting Phase delay.
    for(Core::SegmentRsrcIter segLaneItr(lanes); !segLaneItr.atEnd(); ++segLaneItr) {
        SlotControl::const_iterator itr(_slotTable.find(segLaneItr.getSlotId()));
        if (itr == _slotTable.end()) continue; // Should never happen, but crash protect.
        if (numTimePoints < itr->second->numPoints)
            numTimePoints = itr->second->numPoints;
        reg.setResource(*segLaneItr);
        reg.write(HELIOS::SV3D::RX_PHS_DELAY, itr->second->bertScan[0]);
        hwc.usDelay() |= _mgr.getSV3BusyTag(reg, 0).get();
    }
    hwc.usDelay().wait(); // Wait for Phase delay to settle.

    // initialize failCounts to 0
    for(Core::RsrcItemIter rLaneItr(lanes); !rLaneItr.atEnd(); ++rLaneItr) {
        const Core::ResourceItem &rLaneItm(rLaneItr.getResourceItem());
        Cosmos::ArrayOfInt &fArr(_scanResults[rLaneItm.getRsrcNum()]);
        fArr.resize(numTimePoints);
        for(int i(0); i < numTimePoints; ++i) fArr[i] = 0; // Fill 0 for failcount.
    }

    RuntimeManager &mgr(RuntimeManager::Reference());
    HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(scanRsrc));
    double userTimeOut(heliosDriver->GetTimeout());
    double centerTOut(userTimeOut * 52); // EyeCenter needs 52 X user delay (1 for each scan step).

    Cosmos::ArrayOfInt failRdArr(LANES_PER_SEGMENT);
    int pntIdx(0);
    for (int timPoint(0); timPoint < numTimePoints; ++timPoint, ++pntIdx) {

        // Do the BertMeasure 
        for(Core::SegmentRsrcIter segLaneItr(lanes); !segLaneItr.atEnd(); ++segLaneItr) {
            reg.setResource(*segLaneItr); // all lanes for each segment
            reg.write(HELIOS::SV3D::BRT_START, 0xff); // SW Trig BRT (RX side)
            hwc.usDelay() |= RuntimeManager::getSV3BusyTag(reg, 0).get();
        }
        mgr.waitForBusy(hwc, userTimeOut, "EyeCenter:Point"); // Wait for Bert measure to complete.

        // read bit error counts for all Rsrc's 
        for(Core::SegmentRsrcIter segLaneItr(lanes); !segLaneItr.atEnd(); ++segLaneItr) {
            SlotControl::const_iterator itr(_slotTable.find(segLaneItr.getSlotId()));
            if (itr == _slotTable.end()) continue; // Should never happen, but crash protect.

            reg.setResource(*segLaneItr); // all lanes for each segment
            reg.dmaRead(HELIOS::SV3D::BRT_ERRCNT, failRdArr);

            // PHS inc does not support dma so do locally.
            for(Core::RsrcItemIter rLaneItr(*segLaneItr); !rLaneItr.atEnd(); ++rLaneItr) {
                reg.setResource(*rLaneItr);
                const Core::ResourceItem &rLaneItem(rLaneItr.getResourceItem());
                reg.write(HELIOS::SV3D::RX_PHS_DINC, itr->second->bertScan[2]);
                hwc.usDelay() |= RuntimeManager::getSV3BusyTag(reg, 0).get();
            }

            for(Core::RsrcItemIter rLaneItr(*segLaneItr); !rLaneItr.atEnd(); ++rLaneItr) {
                const Core::ResourceItem &rLaneItem(rLaneItr.getResourceItem());
                unsigned int failCnt(failRdArr[rLaneItem.getInstrRelativeId() % LANES_PER_SEGMENT]);
                _scanResults[rLaneItem.getRsrcNum()][pntIdx] = failCnt;
                if (dbgFlags & 0x20) {
                    int lVal(0.0);
                    int tVal(itr->second->bertScan[2] * 1e3);
                    std::cout<<"    EyeCenter :"<<rLaneItem.getRsrcNum()
                             <<" Point:"<<pntIdx
                             <<" TimePoint:"<<timPoint
                             <<" LvlVal:"<<lVal
                             <<" PhsDlyInc:"<<tVal
                             <<" Fails= "<<failCnt
                             <<std::endl;
                }
            }
        }
    } // numTimePoints

    for(Core::RsrcItemIter rLaneItr(lanes); !rLaneItr.atEnd(); ++rLaneItr) {
        SlotControl::const_iterator itr(_slotTable.find(rLaneItr.getSlotId()));
        if (itr == _slotTable.end()) continue; // Should never happen, but crash protect.

        const Core::ResourceItem &rLaneItem(rLaneItr.getResourceItem());
        int rxIndex(_mgr.calcRxIndex(rLaneItem));
        if (!itr->second->isValid(rLaneItem)) { // Do not try to read non-valid pins, they will have Ack errors.
            _phsOffsTable[rxIndex] = 0;
            continue;
        }

        reg.setResource(*rLaneItr);
        Cosmos::ArrayOfInt &rdArr(_scanResults[rLaneItem.getRsrcNum()]);
        _phsOffsTable[rxIndex] = _findEyeCenter(rLaneItem, *itr->second, rdArr);

        if ((dbgFlags & 0x30) == 0x30) {
            unsigned int fcnt(reg.read(HELIOS::SV3D::BRT_ERRCNT));
            std::cout<<"  EyeCenter Scan Ending ErrCount="<<fcnt<<"  "<<rdArr[rdArr.size()-1]
                     <<std::endl;
        }
    }
}

int EyeHelper::_findEyeCenter(const Core::ResourceItem &rItm, const UiScanControl &uiCtl, const Cosmos::ArrayOfInt &scanArr)
{
    enum { MaxFailRegions = 5 };
    struct {
        short strt;
        short end;
    } passRegions[MaxFailRegions];
    int aSiz(scanArr.size());
    bool infail(true);
    int region(-1);
    for(int i(0); i<aSiz; ++i) {
        if (scanArr[i] == 0) {
            if (infail) {
                if (region >= MaxFailRegions-1) break; // Do not go past last region.
                passRegions[++region].strt= i; // Inc to next region and set start.
                infail = false; // Set to passing region
            }
        }
        else if (!infail) {
            infail = true; // Set back to in fail region
            if (passRegions[region].strt == i-1)
                --region; // Disregard 1 point passing region.
            else
                passRegions[region].end = i-1;
        }
    }
    if (!infail) { // We ended on a pass, terminate last region
        if (passRegions[region].strt == aSiz-1)
            --region; // Disregard 1 point passing region.
        else
            passRegions[region].end = aSiz-1;
    }
    int numRegions(region+1);
    if (region >= 1) // Find largest pass region.
        for(int i(0), chkR(region); i<chkR; ++i) 
            if ((passRegions[i].end      - passRegions[i].strt) >
                (passRegions[region].end - passRegions[region].strt))
                region = i;

    int lIdx(aSiz/2);
    int rIdx(lIdx+1); 
    if (region >= 0) {
        lIdx = passRegions[region].strt;
        rIdx = passRegions[region].end;
    }
    int cIdx((lIdx + rIdx) / 2);
    
    int phsOffs = uiCtl.bertScan[0] + cIdx * uiCtl.bertScan[2];
    if (dbgFlags & 0x10) {
        std::cout<<" "<<std::setw(24)<<rItm.getRsrcNum()<<":";
        for(int i(0); i<scanArr.size(); ++i) std::cout<<getPrintChar(scanArr[i]);
        std::cout<<": L/RIdx="<<lIdx<<"/"<<rIdx<<"=="<<cIdx
                 <<" : PhsOffs="<<Cosmos::SecondsValue(phsOffs*1e-15)
                 <<", L/R edge="<<Cosmos::SecondsValue((uiCtl.bertScan[0] + lIdx * uiCtl.bertScan[2])*1e-15)
                 <<" / "<<Cosmos::SecondsValue((uiCtl.bertScan[0] + rIdx * uiCtl.bertScan[2])*1e-15);
        if (numRegions > 1) std::cout<<", NumRegions="<<numRegions<<" Used="<<region;
        std::cout<<std::endl;
    }
    return phsOffs;
}

//----------------------------------------------------------------------
RuntimeManager::GoNogoTest::GoNogoTest()
{
}

RuntimeManager::GoNogoTest::~GoNogoTest() 
{
    // Intentionally kept blank
}

RuntimeManager::GoNogoTest::MinFailPhase::MinFailPhase(): 
    stepOffs(0), minFail(0)
{ 
}

namespace {
    const double gngStepSize(0.2);
    const int SideGNG_Steps(((int)(1/gngStepSize))-1);
    const int NumGNG_Steps((2*SideGNG_Steps)+1);

    int calcStepOffs(int tryCount) {
        if (tryCount <= 0) return 0;
        int sideOffs(SideGNG_Steps - ((tryCount-1)/2));
        return (tryCount & 1) ? sideOffs : -sideOffs;
    }
}

// lanes must be pushed into the hwc by a caller
void RuntimeManager::GoNogoTest::performTest(Core::HWContext &hwc, const UserSequence &seq)
{
    Cosmos::CpuTickTime sTim0;
    RuntimeManager &mgr(RuntimeManager::Reference());
    Core::Register &reg(hwc.getRegister());
    const Core::SitelessHwResource allLanes(hwc.getResource());
    Core::SitelessHwResource doneLanes;

    // while waiting, init failRslt for all lanes we are looking at.
    for(Core::RsrcItemIter rLaneItr(allLanes); !rLaneItr.atEnd(); ++rLaneItr) {  
        unsigned int fIdx(mgr.calcRxIndex(rLaneItr.getResourceItem()));
        while(_minFailRslt.size() <= fIdx)
            _minFailRslt.push_back(MinFailPhase()); // Expand to include our resource.
        _minFailRslt[fIdx].stepOffs =  0;
        _minFailRslt[fIdx].minFail  = -1;
    }
    Cosmos::BitMask tmpMsk;
    int errCounts[Helios::LANES_PER_SEGMENT] = {0};
    Cosmos::ArrayOfInt rdArr(errCounts, Helios::LANES_PER_SEGMENT, false);
    Cosmos::CpuTickTime sTim2(0), sTim3(0), sTim4(0), lTim1(0), lTim2(0), lTim3(0), lTim4(0);

    const utl_IPinML & ipins(seq.getPins());
    HELIOS_DRIVER *dvr(HeliosDriverMrg::getInstance()->getHeliosDriver(ipins));

    Cosmos::CpuTickTime sTim1a; 
    double userTimeOut(dvr->GetTimeout());
    if (userTimeOut < 0.2) userTimeOut = 0.2;
    double syncTOut(userTimeOut);
    if (syncTOut < 5) syncTOut = 5; // Bert sync can have a long timeout when marginal signals exist.
    mgr.waitForBusy(hwc, syncTOut, "GoNogoTest:Sync"); // Wait for sync to finish.
    Cosmos::CpuTickTime sTim1; 

    Core::Resource testLanes(allLanes);
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        PerInstrTable::const_iterator laneItr(mgr._instrTable.find(segLaneItr.getSlotId()));
        if (laneItr == mgr._instrTable.end()) continue;  // Should never happen, but crash protect.
        if (! laneItr->second->isClockLocked() ) 
            testLanes -= laneItr->second->getInstrInfo().getRsrcId();  // remove resources with period lock failure
        Core::RegisterBus &rbus(segLaneItr.getRegisterBus());
        reg.setRegisterBus(rbus);
        unsigned int syncStat(reg.read(HELIOS::SV3D::STB_SYNC_RSLT)); // Get sync'd pins.
        Cosmos::BitMask tmpMsk(segLaneItr.getOrigSiteAdjMask());
        tmpMsk &= segLaneItr.getCurrIterMask();
        unsigned int rxMask(tmpMsk.extract(rbus.getBaseRsrc()));
        rxMask &= 0xffff;
        if (hwc.isSimMode()) syncStat = rxMask;
        unsigned int nonSync((rxMask ^ syncStat) & rxMask);
        if (nonSync) 
            for(Core::RsrcItemIter rLaneItr(*segLaneItr); !rLaneItr.atEnd(); ++rLaneItr) 
                if (nonSync & (1<<rLaneItr.getInstrRelativeId()%16))
                    testLanes -= *rLaneItr; // Eliminate non-sync channels from gonogo test.

        reg.write(HELIOS::SV3D::BRT_SST_DUR, seq.getBitSize()); // Set measure duration.

        if (dbgFlags & 0x01) {
            unsigned int cdrLock(reg.read(HELIOS::SV3D::RX_CDR_STAT)); // CDR lock status.
            std::cout<<" GoNogo "<<segLaneItr.getRegisterBus().getName()<<std::hex<<std::setfill('0')
                     <<": Rsrcs="<<std::setw(4)<<rxMask
                     <<" CDR/Sync="<<std::setw(4)<<cdrLock<<" "<<std::setw(4)<<syncStat;
            if (nonSync) 
                std::cout<<", nonSync:"<<std::setw(4)<<nonSync;
            std::cout<<std::dec<<std::setfill(' ')<<std::endl;
        }
    }

    int tryCount(0);
    for( ; tryCount < NumGNG_Steps; ++tryCount, testLanes -= doneLanes) {
        Core::SegmentRsrcIter segLaneItr(testLanes); // Seg iter used for:Dly,Exec,Read.
        if (segLaneItr.atEnd())
            break; // Done with all site enabled resources.
        lTim1.tag(); 
        // try sequence PhxDelay = 0, ... stepSize*calcStepOffs(tryCount)
        int stepOffs(calcStepOffs(tryCount));
        if (tryCount > 0) // PhaseDly of 0 programmed as part of Test Setup
            for(; !segLaneItr.atEnd(); ++segLaneItr) {
                reg.setResource(*segLaneItr);
                Cosmos::ulong64 iDRate(0);
                PerInstrTable::const_iterator itr(mgr._instrTable.find(segLaneItr.getSlotId()));
                if (itr != mgr._instrTable.end()) iDRate = itr->second->getDataRate();
                if (iDRate == 0) iDRate = ((Cosmos::ulong64)1e10); // Crash protect dummy 1GBit.
                double stepSize(((10.0 / ((double) iDRate)) * gngStepSize) / 1e-15);
                stepSize *= stepOffs;
                reg.write(HELIOS::SV3D::RX_PHS_DELAY, ((int)stepSize));
                hwc.usDelay() |= getSV3BusyTag(reg, 0).get();            
            }
        hwc.usDelay().wait();
        lTim2.tag();
        if (sTim2.count() == 0) sTim2 = lTim2;

        for(segLaneItr.setBegin(); !segLaneItr.atEnd(); ++segLaneItr) {
            reg.setResource(*segLaneItr);
            reg.write(HELIOS::SV3D::BRT_START, 0xff);
            hwc.usDelay() |= getSV3BusyTag(reg, 0).get();            
        }
        mgr.waitForBusy(hwc, userTimeOut, "GoNogoTest:Point"); // Wait for Bert measure to complete.
        lTim3.tag();
        if (sTim3.count() == 0) sTim3 = lTim3;

        for(segLaneItr.setBegin(); !segLaneItr.atEnd(); ++segLaneItr) { 
            segLaneItr->constructMask(tmpMsk, true); // Get site adjusted mask.
            if (tmpMsk.isSingle()) { // Single resource, do direct read.
                const Core::ResourceItem &rLaneItem(segLaneItr.getFirstResourceItem());
                reg.setResource(rLaneItem);
                int fIdx(mgr.calcRxIndex(rLaneItem));
                unsigned int failCount(reg.read(HELIOS::SV3D::BRT_ERRCNT));
                if (failCount < _minFailRslt[fIdx].minFail) {
                    _minFailRslt[fIdx].stepOffs = stepOffs;
                    _minFailRslt[fIdx].minFail  = failCount;
                    if (failCount == 0) 
                        doneLanes |= rLaneItem;
                }
                if (dbgFlags & 0x20)
                    std::cout<<"    GoNogo-Offs:"<<stepOffs<<" ReadSingle: "<<*segLaneItr
                             <<" RdDat: "<<failCount
                             <<std::endl;
            }
            else { // Multiple resources, do dmaRead.
                reg.setResource(*segLaneItr);
                reg.dmaRead(HELIOS::SV3D::BRT_ERRCNT, rdArr);
                for(Core::RsrcItemIter rLaneItr(*segLaneItr); !rLaneItr.atEnd(); ++rLaneItr) {
                    int fIdx(mgr.calcRxIndex(rLaneItr.getResourceItem()));
                    unsigned int failCount(rdArr[fIdx % Helios::LANES_PER_SEGMENT]);
                    if (failCount < _minFailRslt[fIdx].minFail) {
                        _minFailRslt[fIdx].stepOffs = stepOffs;
                        _minFailRslt[fIdx].minFail  = failCount;
                        if (failCount == 0) 
                            doneLanes |= rLaneItr.getResourceItem();
                    }
                }
                if (dbgFlags & 0x20) {
                    std::cout<<"    GoNogo-Offs:"<<stepOffs<<" ReadSingle: "<<*segLaneItr
                             <<" RdDat:";
                    for(int i(0); i<rdArr.size(); ++i)
                        std::cout<<" "<<rdArr[i];
                    std::cout<<std::endl;
                }
            }
            lTim4.tag();
            if (sTim4.count() == 0) sTim4 = lTim4;
        }
    }
    Cosmos::CpuTickTime sTim5;
    if (dbgFlags & 0x1) {
        std::cout<<" GoNogo "<<seq.getName()<<" execTime:"<<Cosmos::SecondsValue(sTim5.time(sTim1))
                 <<" neededSteps: "<<tryCount
                 <<" preWait: "<<Cosmos::SecondsValue(sTim1.time(sTim0))
                 <<","<<Cosmos::SecondsValue(sTim1a.time(sTim0))
                 <<" FirstStep: "<<Cosmos::SecondsValue(sTim4.time(sTim1))
                 <<" M:"<<Cosmos::SecondsValue(sTim3.time(sTim1))
                 <<" Rd:"<<Cosmos::SecondsValue(sTim4.time(sTim3));
        if (tryCount > 1)
            std::cout<<" LastStep: "<<Cosmos::SecondsValue(lTim4.time(lTim1))
                     <<" D: "<<Cosmos::SecondsValue(lTim2.time(lTim1))
                     <<"+M: "<<Cosmos::SecondsValue(lTim3.time(lTim1))
                     <<" Rd: "<<Cosmos::SecondsValue(sTim4.time(sTim3));
        std::cout<<std::endl;
    }
}

bool RuntimeManager::GoNogoTest::checkForFail(const Core::SitelessHwResource &lanes) const
{
    unsigned int idx(0);
    bool valid(false);
    RuntimeManager &mgr(RuntimeManager::Reference());
    for(Core::RsrcItemIter rLaneItr(lanes); !rLaneItr.atEnd(); ++rLaneItr)
        if ((idx = mgr.calcRxIndex(rLaneItr.getResourceItem())) < _minFailRslt.size()) {
            valid = true;
            if (_minFailRslt[idx].minFail > 0) {
                if (dbgFlags & 0x20) 
                    std::cout<<" GoNogo checkFail, hasFail="<<_minFailRslt[idx].minFail
                             <<", item="<<rLaneItr.getResourceItem()<<" idx="<<idx<<" Group:"<<lanes
                             <<std::endl;
                return true;
            }
        }
        else if (dbgFlags & 0x20) 
            std::cout<<" GoNogo checkFail, noResult"
                     <<", item="<<rLaneItr.getResourceItem()<<" idx="<<idx<<" Group:"<<lanes
                     <<std::endl;

    if (dbgFlags & 0x20) 
        std::cout<<" GoNogo checkFail, noFail"
                 <<" Group:"<<lanes
                 <<std::endl;
    return !valid; // No fail if we got here.
}

void RuntimeManager::GoNogoTest::getFailCount(const utl_IPinML &pins, UnsignedM1D& failCnt) const
{
    utl_IPinMLIter pinItr;
    utl_IRWUnsignedM1DIter valItr(failCnt, pinItr);
    RuntimeManager &mgr(RuntimeManager::Reference());
    for(pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        unsigned int const idx(mgr.calcRxIndex(pinItr->GetTesterBusResourceItem()));
        if (idx < _minFailRslt.size())
            *valItr = _minFailRslt[idx].minFail;
        else
            *valItr = -1;
    }
}

void RuntimeManager::GoNogoTest::getFailCount(const Core::ResourceItem& laneItm, unsigned& failCnt) const
{
    RuntimeManager &mgr(RuntimeManager::Reference());
    unsigned int const idx(mgr.calcRxIndex(laneItm));
    if (idx < _minFailRslt.size())
        failCnt = _minFailRslt[idx].minFail;
    else
        failCnt = -1;
}

//----------------------------------------------------------------------
//--------------------------------------------------------------------------------
RuntimeManager::BitStreamCapture::BitStreamCapture()
{
}

RuntimeManager::BitStreamCapture::~BitStreamCapture()
{
}

void RuntimeManager::BitStreamCapture::clearSetup(const utl_IPinML& pins)
{
    SV3DResourceConverter allLanes(pins.GetFilteredTesterBusResource());
    _numUILaneMem.clear(allLanes); // No numUI == No setup.
}

bool RuntimeManager::BitStreamCapture::hasSetup(const Core::Resource &chkLanes) const
{   // No numUI == No setup.
    return !_numUILaneMem.findPerValue(chkLanes).atEnd();
}

void RuntimeManager::BitStreamCapture::setupCapture(const utl_IPinML& pins, const UnsignedS& numUI)
{
    SV3DResourceConverter allLanes(pins.GetFilteredTesterBusResource());
    _numUILaneMem.assign (allLanes, numUI);
}

// BitStreamCapture is a CPU controlled process. It is performed here.
// lanes must be pushed into hwc by a caller
void RuntimeManager::BitStreamCapture::performCapture(Core::HWContext &hwc, const Helios::UserSequence &seq)
{
    Cosmos::CpuTickTime sTim0;

    const Core::Resource seqRsrc(seq.getPins().GetFilteredTesterBusResource());
    SV3DResourceConverter seqLanes(seqRsrc);
    HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(seqRsrc));

    // Step_1: check if any lane has capture setup
    if (! hasSetup(seqLanes) )
        return;

    RuntimeManager &mgr(RuntimeManager::Reference());
    Core::Register &reg(hwc.getRegister());

    // Step_2: wait for StrobeSync to finish and check status
    double userTimeOut(heliosDriver->GetTimeout());
    if (userTimeOut < 0.2) userTimeOut = 0.2;
    double syncTOut(userTimeOut);
    if (syncTOut < 24) syncTOut = 24; // Strobe sync can have a very long timeout when marginal signals exist.
    mgr.waitForBusy(hwc, syncTOut, "BitStreamCapture:StrobeSync"); // SW is ready, wait for HW ready before proceeding.

    // Step_3: waitForCommitDataRate
    Helios::RuntimeManager::Reference().waitForCommitDataRate(); // call this method before any SV3D register read/write

    int hwNumUI = 512; // Helios HW supports fixed size of 512
    Cosmos::ArrayOfInt hwCaptData(hwNumUI);

    // Step_4: perform capture
    Cosmos::CpuTickTime sTim1;
    for(Core::RsrcItemIter rLaneItr(seqLanes); !rLaneItr.atEnd(); ++rLaneItr) {
        const Core::ResourceItem &rLaneItm(rLaneItr.getResourceItem());
        reg.setResource(rLaneItm);

        // Step_4_1: check if lane has BitStream Capture setup
        UIntLaneMem::iterator numUIItr(_numUILaneMem.find(rLaneItm));
        if (numUIItr.atEnd()) continue; // KK_ToDo: handle shared pins

        int userNumUI = numUIItr.data();
        if (userNumUI > hwNumUI) { // should not happen, SetupBitStreamCapture() checks this
            userNumUI = hwNumUI;
        }
        _captureData[rLaneItm.getRsrcNum()].clear();
        _captureData[rLaneItm.getRsrcNum()].resize(userNumUI);

        // Step_2_2: set default value (UTL_VOID_VALUE) for rsrc with Period lock failure
        PerInstrTable::const_iterator itr(mgr._instrTable.find(rLaneItm.getSlotId()));
        if (itr == mgr._instrTable.end()) continue;  // Should never happen, but crash protect.
        if (!itr->second->isClockLocked()) { // Non-valid (no period lock).
            for(int idx(0); idx<userNumUI; ++idx) { 
                _captureData[rLaneItm.getRsrcNum()][idx] = UTL_VOID_VALUE;
            }
            continue;
        }

        // Step_4_3: start capture
        unsigned int chanbit = 1 << (rLaneItm.getInstrRelativeId()%Helios::LANES_PER_SEGMENT); 
        reg.write(HELIOS::SV3D::DCV_DCAP_TARG, chanbit);
        reg.write(HELIOS::SV3D::DCV_DCAP_STRT, 1);
        reg.write(HELIOS::SV3D::DCV_DCAP_STOP, 0);
        hwc.usDelay() |= RuntimeManager::getSV3BusyTag(reg, 0).get();
        mgr.waitForBusy(hwc, 2.0, "BitStreamCaptureData");

        // Step_4_4: read capture data
        reg.dmaRead(HELIOS::SV3D::DCV_DCAP_MEM, hwCaptData); 

        // Step_4_5: store capture data         
        _captureData[rLaneItm.getRsrcNum()].resize(userNumUI);
        for(int idx(0); idx<userNumUI; ++idx) { 
            _captureData[rLaneItm.getRsrcNum()][idx] = hwCaptData[idx];
        }
    }
    Cosmos::CpuTickTime sTim2;

    if (dbgFlags & 0x1) 
        std::cout<<" BitStreamCapture "<<seq.getName()<<" execTime:"<<Cosmos::SecondsValue(sTim2.time(sTim0))
                 <<" "<<Cosmos::SecondsValue(sTim1.time(sTim0))
                 <<" "<<Cosmos::SecondsValue(sTim2.time(sTim1))
                 <<std::endl;
}

void RuntimeManager::BitStreamCapture::readCaptureData(const utl_IPinML& pins, UnsignedM2D& captData) const
{
    // Step_1: if UTL_VOID is passed-in as user array return immediately
    if (captData == UTL_VOID)
        return;

    SV3DResourceConverter allLanes(pins.GetFilteredTesterBusResource());
    HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(pins));

    // Step_2: make sure all rsrcs have same number of UIs
    unsigned int numUI(0);
    std::stringstream errDetail;
    int errNum(0);
    Core::SitelessHwResource tempLanes(allLanes);
    UIntLaneMem::iterator numUIItr(_numUILaneMem.findPerValue(allLanes));
    if (numUIItr.atEnd()) {  // No capture setup exists for any rsrc
        errDetail << "Unable to read BitStream Capture data. One or more pins do not have BitStream Capture setup defined in " << (heliosDriver->GetDriverName()) << " instrument.";
        errNum=1;
    }
    else {
        numUI = numUIItr.data(); // assign first numUI as reference
        for( ; !numUIItr.atEnd(); ++numUIItr) {
            tempLanes -= numUIItr.getResource();
            if (numUI != numUIItr.data()) {
                errDetail << "Unable to read BitStream Capture data for pins that utilize different number of UIs in " << (heliosDriver->GetDriverName()) << " instrument.";
                errNum=2;
                break;
            }
        }
        if ( !errNum && tempLanes.any()) {
            errDetail << "Unable to read BitStream Capture data. One or more pins do not have BitStream Capture setup defined in " << (heliosDriver->GetDriverName()) << " instrument.";
            errNum=3;
        }
    }

    // Step_3: check if capture data exists for all rsrcs
    if (!errNum) {
        for(Core::RsrcItemIter rLaneItr(allLanes); !rLaneItr.atEnd(); ++rLaneItr) {
            const Core::ResourceItem &rLaneItm(rLaneItr.getResourceItem());

            BitStreamCaptureData::const_iterator captureDataItr(_captureData.find(rLaneItm.getRsrcNum()));
            if ( (captureDataItr == _captureData.end()) || (captureDataItr->second.size() != static_cast<int> (numUI)) ) {
                errDetail << "Unable to read BitStream Capture data. One or more pins do not have BitStream Capture data in " << (heliosDriver->GetDriverName()) << " instrument.";
                errNum=4;
                break;
            } 
        }
    }

    // print error if any    
    if (errNum) {
        std::string pinName(UTL_GetPinMLFromPgid(pins.GetPgid()).GetName());
        if (pinName.empty()) {
            int firstSite = 0;
            utl_IPinMLIter pinItr(pins.Begin());
            for (int errCount(0); !pinItr.End() && errCount < 6; ++pinItr) {
                if (pinItr ==  pins.Begin()) {
                    firstSite = pinItr->GetSite();
                }
                if (firstSite ==  pinItr->GetSite()) {
                    errCount++;
                    if (pinItr != pins.Begin()) {
                        pinName.append(", ");
                    }
                    pinName.append(pinItr->GetPinName());
                }
            }
            if (!pinItr.atEnd()) pinName.append("  ...\n");
        }
        errDetail<<" Pins: " << pinName;
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errDetail.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }

    // Step_4: resize user array
    int numPins = pins.GetNumPins();
    captData.Resize(numPins, numUI, 0, SV_CONTENT_LOSE);

    // Step_5: transfer stored data to user array
    for (utl_IPinMLIter pinItr=pins.Begin(); !pinItr.End(); ++pinItr) {
        int pinIndex(pinItr->GetPinIndex());
        SITE site(pinItr->GetSite());

        // Step_5_1: get the raw data_ptr for rsrc in user array
        unsigned int *dataPtr(0), *dummy(0);
        if (captData != UTL_VOID) {
            UnsignedS2DRef tmpRref = captData[site];
            tmpRref.GetPointers(dataPtr, dummy);
            dataPtr += (pinIndex * numUI);
        }

        // Step_5_2: access stored data for rsrc
        const Core::ResourceItem &laneItem(SV3DResourceConverter((*pinItr).GetTesterBusResourceItem()).getFirstResourceItem());
        BitStreamCaptureData::const_iterator captureDataItr(_captureData.find(laneItem.getRsrcNum()));
        if (captureDataItr == _captureData.end()) {
            continue; // crash protect
        } 

        // Step_5_3: copy data         
        for (unsigned int idx(0); idx<numUI; ++idx) {
            *dataPtr++ = captureDataItr->second[idx];
        }
    }
}

void RuntimeManager::BitStreamCapture::debugDump(FILE* fp, int indent) const
{
    fprintf(fp, "%sStart of BitStreamCapture::debugDump() \n%sthis = 0x%x \n", EV_NS(ev_Indent(indent)), EV_NS(ev_Indent(indent+1)), this);  // compressed the code to not negatively impact GCOV
    std::stringstream sstr; _numUILaneMem.print(sstr); fprintf(fp, "%sNumUIMem: %s\n", EV_NS(ev_Indent(indent+1)), sstr.str().c_str());
    fprintf(fp, "%sEnd of BitStreamCapture::debugDump()\n", EV_NS(ev_Indent(indent)));
}

//----------------------------------------------------------------------
//--------------------------------------------------------------------------------
RuntimeManager::AnalogCapture::AnalogCapture()
{
}

RuntimeManager::AnalogCapture::~AnalogCapture()
{
}

void RuntimeManager::AnalogCapture::clearSetup(const utl_IPinML& pins)
{
    SV3DResourceConverter allLanes(pins.GetFilteredTesterBusResource());
    _numUILaneMem.clear(allLanes); // No numUIs == No setup.
    _minVoltageLaneMem.clear(allLanes);
    _maxVoltageLaneMem.clear(allLanes);
    _uiOffsetLaneMem.clear(allLanes);
}

bool RuntimeManager::AnalogCapture::hasSetup(const Core::Resource &chkLanes) const
{   // No numUI == No setup.
    return !_numUILaneMem.findPerValue(chkLanes).atEnd();
}

void RuntimeManager::AnalogCapture::setupCapture(const utl_IPinML& pins, const UnsignedS& numUI, const FloatS& minVoltage, const FloatS& maxVoltage, const UnsignedS& uiOffset)
{
    SV3DResourceConverter allLanes(pins.GetFilteredTesterBusResource());
    _numUILaneMem.assign (allLanes, numUI);
    _minVoltageLaneMem.assign (allLanes, minVoltage);
    _maxVoltageLaneMem.assign (allLanes, maxVoltage);
    int offset(uiOffset.GetScalarValue());
    if (offset < 0) offset = 0;
    _uiOffsetLaneMem.assign (allLanes, offset);
}

// AnalogCapture is a CPU controlled process. It is performed here.
// lanes must be pushed into hwc by a caller
void RuntimeManager::AnalogCapture::performCapture(Core::HWContext &hwc, const Helios::UserSequence &seq)
{
    
    const Core::Resource seqRsrc(seq.getPins().GetFilteredTesterBusResource());
    SV3DResourceConverter seqLanes(seqRsrc);
    HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(seqRsrc));

    // Step_1: check if any lane has capture setup
    if (! hasSetup(seqLanes) )
        return;

    // Step_2: Analog Capture for PRBS>13 are not supported
    HwStorage *seqStore(seq.getHwStorage());
    const UIntLaneMem& BertSelectMem(seqStore->getHwLaneIdMap()); // BRT_PAT_SELCT
    UIntLaneMem::iterator bertSelectItr(BertSelectMem.findPerValue(seqLanes));
    if (bertSelectItr.atEnd()) { // should never happen
        std::stringstream errorDetail;
        errorDetail << "Internal error finding reference pattern during Analog Capture for \"" << (heliosDriver->GetDriverName()) << "\" instrument.";
        UTL_ReportError (UTL_ERR_INTERNAL, errorDetail.str().c_str());
        return;
    }
    if ( bertSelectItr.data() == (Helios::RuntimeManager::PatternStore::PrbsPType) ) {
        DataGen *dgen(static_cast<DataGen*>(seqStore));
        if (!dgen) { return; } // crash protect
        if (dgen->getPatLen() > 13) {
            std::stringstream errDetail;
            errDetail << "Unable to perform Analog Capture for one or more pins of Sequence \"" << seq.getName();
            errDetail << "\". Analog Capture for PRBS patterns greater than 13 are not supported in "; 
            errDetail << (heliosDriver->GetDriverName()) << " instrument.";

            const utl_IPinML  &seqPins(seq.getPins());
            std::string pinName(UTL_GetPinMLFromPgid(seqPins.GetPgid()).GetName());
            if (pinName.empty()) {
                int firstSite = 0;
                utl_IPinMLIter pinItr(seqPins.Begin());
                for (int errCount(0); !pinItr.End() && errCount < 6; ++pinItr) {
                    if (pinItr ==  seqPins.Begin()) {
                        firstSite = pinItr->GetSite();
                    }
                    if (firstSite ==  pinItr->GetSite()) {
                        errCount++;
                        if (pinItr != seqPins.Begin()) {
                            pinName.append(", ");
                        }
                        pinName.append(pinItr->GetPinName());
                    }
                }
                if (!pinItr.atEnd()) pinName.append("  ...\n");
            }
            errDetail << " Pins: " << pinName;
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errDetail.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        }
    }

    RuntimeManager &mgr(RuntimeManager::Reference());

    // Step_3: wait for StrobeSync to finish and check status
    double userTimeOut(heliosDriver->GetTimeout());
    if (userTimeOut < 0.2) userTimeOut = 0.2;
    double syncTOut(userTimeOut);
    if (syncTOut < 24) syncTOut = 24; // Strobe sync can have a very long timeout when marginal signals exist.
    mgr.waitForBusy(hwc, syncTOut, "AnalogCapture:StrobeSync"); // SW is ready, wait for HW ready before proceeding.

    EyeHelper eyeHelper(hwc, mgr);
    bool failInStrobeSync(eyeHelper.verifySyncStatus(hwc, syncTOut));

    // Step_4: get values common for all lanes
    int syncDur(seq.calcSyncDuration());
    int hwNumUI = 64; // fixed size in Helios hw
    int hwCaptDataSize = 4096; // For each capture, there are 2048/4096 32-bit integers result based on dataRatio

    // Step_5: waitForCommitDataRate
    Helios::RuntimeManager::Reference().waitForCommitDataRate(); // call this method before any SV3D register read/write

    // Step_6: perform capture
    Core::Register& reg(hwc.getRegister());
    Cosmos::CpuTickTime sTim0;
    for(Core::RsrcItemIter rLaneItr(seqLanes); !rLaneItr.atEnd(); ++rLaneItr) {
        const Core::ResourceItem &rLaneItm(rLaneItr.getResourceItem());
        reg.setResource(rLaneItm);

        // Step_6_1: check if lane has Analog Capture setup
        UIntLaneMem::iterator numUIItr(_numUILaneMem.find(rLaneItm));
        if (numUIItr.atEnd()) continue; // KK_ToDo: handle shared pins
        int userNumUI = numUIItr.data();

        // Step_6_2: convert MinVoltage and MaxVoltage to hw value
        LTXC::Helios::LevelConverter levelCvt;
        Cosmos::ArrayOfInt vod(2);
        DoubleLaneMem::iterator vItr(_minVoltageLaneMem.find(rLaneItm));
        if (vItr.atEnd()) continue; // no minVoltage setup for this lane, should never happen
        vod[0] = levelCvt.getHwVal(vItr.data());
        DoubleLaneMem::iterator vItr2(_maxVoltageLaneMem.find(rLaneItm));
        if (vItr2.atEnd()) continue; // no maxVoltage setup for this lane, should never happen
        vod[1] = levelCvt.getHwVal(vItr2.data());

        // Step_6_3: get uiOffset
        UIntLaneMem::iterator offsetItr(_uiOffsetLaneMem.find(rLaneItm));
        if (offsetItr.atEnd()) continue; // no offset setup for this lane, should never happen
        int uiOffset = offsetItr.data();

        // Step_6_4: get dataRate and dataRatio from cache
        PerInstrTable::const_iterator itr(mgr._instrTable.find(rLaneItm.getSlotId()));
        if (itr == mgr._instrTable.end()) continue;  // Should never happen, but crash protect.
        Cosmos::ulong64 iDRate(itr->second->getDataRate());
        double dataRate(iDRate / 10.0);
        unsigned dataRatio(itr->second->getRxDataRatio()); // RX_RATIO_RD

        // Step_6_5: determine how many berts we need to perform
        int numLoops = (userNumUI + hwNumUI-1)/hwNumUI;
        int captDataSize = (dataRatio>1 ? hwCaptDataSize : hwCaptDataSize/2); // For each capture, there are 2048/4096 32-bit int results based on dataRatio
        double sampleInterval = hwNumUI / (captDataSize * dataRate);
        int resultSize = ((userNumUI/hwNumUI)*captDataSize) + (userNumUI%hwNumUI)/(dataRate * sampleInterval);
        _captureData[rLaneItm.getRsrcNum()].clear();
        _captureData[rLaneItm.getRsrcNum()].resize(resultSize);

        // Step_6_6: store SampleInterval in result struct
        _captureSampleInterval.assign(rLaneItm, sampleInterval);

        // Step_6_7: set default value (UTL_VOID_VALUE) for rsrc with Period lock failure
        if (!itr->second->isClockLocked()) { // Non-valid (no period lock).
            for(int idx(0); idx<resultSize; ++idx) { 
                _captureData[rLaneItm.getRsrcNum()][idx] = UTL_VOID_VALUE;
            }
            continue;
        }

        // Step_6_8: set default value (UTL_VOID_VALUE) for rsrc with Strobe Sync failure
        if ( failInStrobeSync && (!eyeHelper.isValid(rLaneItm)) ) { // Non-valid (no sync).
            for(int idx(0); idx<resultSize; ++idx) { 
                _captureData[rLaneItm.getRsrcNum()][idx] = UTL_VOID_VALUE;
            }
            continue;
        }

        // Step_6_9: identify which Hw segment the lane belongs to, and get PatternStore for Hw segment
        const Core::SegmentRsrcIter segLaneItr(*rLaneItr);
        Helios::RuntimeManager::PatType ptype(Helios::RuntimeManager::Rx);
        RuntimeManager::PatternStore *pstr (mgr.getPatStore(segLaneItr.getRegisterBus().getUid(), ptype));
        if (!pstr) continue; // Crash protect, should never get a null PatternStore.

        // Step_6_10: perform Bert & Capture
        for (int loop=0; loop<numLoops; ++loop) {
            // Step_6_10_1: find bert mask 
            Cosmos::ArrayOfInt mask(2);
            switch (bertSelectItr.data()) {
                case (Helios::RuntimeManager::PatternStore::PrbsPType): { // PRBS
                    DataGen *dgen(static_cast<DataGen*>(seqStore));
                    if (!dgen) { continue; } // crash protect
                    dgen->getSignature(hwNumUI, (uiOffset+hwNumUI*loop), mask);          
                    break;
                }
                case (Helios::RuntimeManager::PatternStore::UserPType + Helios::RuntimeManager::PatternStore::BltInZeroIdx): // ALL_ZERO
                case (Helios::RuntimeManager::PatternStore::UserPType + Helios::RuntimeManager::PatternStore::BltInOneIdx):  // ALL_ONE
                case (Helios::RuntimeManager::PatternStore::UserPType + Helios::RuntimeManager::PatternStore::BltInToggIdx): // TOGGLE
                case (Helios::RuntimeManager::PatternStore::UserPType + Helios::RuntimeManager::PatternStore::BltInK28p5Idx): { // K28_5
                    DataGen *dgen(static_cast<DataGen*>(seqStore));
                    if (!dgen) { continue; } // crash protect
                    dgen->getSignature(hwNumUI, (uiOffset+hwNumUI*loop), mask);
                    break;
                }
                default: { // user data
                    const Helios::BitImage &bitImage(pstr->getImage(bertSelectItr.data())); // BRT_PAT_SELCT
                    const Cosmos::ConstArrayOfOctet bArr(bitImage.get());
                    int validBits = bitImage.validBits();
                    int genSize(0);
                    for(int idx(uiOffset+hwNumUI*loop); idx < (uiOffset+hwNumUI*(loop+1)); ++idx) {           
                        unsigned char userValue(bArr[(idx%validBits)/8]);
                        unsigned char userMsk(0x80 >> (idx%8));
                        unsigned int bmskMsb(0x1<<(genSize%32));
                        if (!(userValue & userMsk)) { mask[genSize/32] &= ~bmskMsb; } 
                        else                        { mask[genSize/32] |= bmskMsb;  }
                        genSize++;
                    }
                    break;
                }
            } // switch

            // mask is writtern in reverse order mask[1] followed by mask[0]
            // Due to some unknown restrictions, SV3 module requires that even though we capture one lane at a time,
            // we are forced to write bert mask value for all 16 lanes of the segment (16 lanes * 2 32-bit word)
            Cosmos::ArrayOfInt bertMask(32); 
            bertMask[ 0]=bertMask[ 2]=bertMask[ 4]=bertMask[ 6]=mask[1];
            bertMask[ 8]=bertMask[10]=bertMask[12]=bertMask[14]=mask[1];
            bertMask[16]=bertMask[18]=bertMask[20]=bertMask[22]=mask[1];
            bertMask[24]=bertMask[26]=bertMask[28]=bertMask[30]=mask[1];
            bertMask[ 1]=bertMask[ 3]=bertMask[ 5]=bertMask[ 7]=mask[0];
            bertMask[ 9]=bertMask[11]=bertMask[13]=bertMask[15]=mask[0];
            bertMask[17]=bertMask[19]=bertMask[21]=bertMask[23]=mask[0];
            bertMask[25]=bertMask[27]=bertMask[29]=bertMask[31]=mask[0];

            // Step_6_10_2: perform Bert
            reg.write(HELIOS::SV3D::BRT_CMP_MODE, 1); // BERT with generalized bit mask
            reg.write(HELIOS::SV3D::BRT_CNT_MODE, 0); // BERT with Single Shot
            reg.write(HELIOS::SV3D::BRT_SST_DUR, syncDur); // BERT Single Shot Duration

            reg.dmaWrite(HELIOS::SV3D::BRT_MASK, bertMask); // BERT mask
            hwc.usDelay() |= RuntimeManager::getSV3BusyTag(reg, 0).get();
            mgr.waitForBusy(hwc, 60, "AnalogCapBertMask"); // 1 minute wait

            // Step_6_10_3: start capture 
            reg.dmaWrite(HELIOS::SV3D::ANACAP_START, vod); // Analog Capture Start 
            hwc.usDelay() |= RuntimeManager::getSV3BusyTag(reg, 0).get();
            mgr.waitForBusy(hwc, 60, "AnalogCapStart"); // 1 minute wait

            if (!reg.isSimMode()) { hwc.usDelay().wait(5000000); }  // 5s hard wait for Analog Capture to finish.

            // Step_6_10_4: reset capture data read pointer
            reg.write(HELIOS::SV3D::ANACAP_RD_RST, 0); // Reset Capture read

            // Step_6_10_5: read capture data
            Cosmos::ArrayOfInt hwCaptData(captDataSize);
            reg.dmaRead(HELIOS::SV3D::ANACAP_RSLT, hwCaptData); 

            // Step_6_10_6: determine how much data needs to be stored in this bert/capture (hw capture is fixed size of 64 NumUI)
            int copyDataSize = hwNumUI/(dataRate * sampleInterval);
            if (userNumUI < (hwNumUI*(loop+1))) { 
                copyDataSize = (userNumUI-loop*hwNumUI) /(dataRate * sampleInterval); 
            }

            // Step_6_10_7: copy data to result struct
            for(int idx(0); idx<copyDataSize; ++idx) {
                _captureData[rLaneItm.getRsrcNum()][loop*captDataSize + idx] = ((double)hwCaptData[idx])/1000000; // convert uVolts to volts
            }
        } // for loop
    } // for rLaneItr
    Cosmos::CpuTickTime sTim1;

    if (dbgFlags & 0x1) 
        std::cout<<" AnalogCapture "<<seq.getName()<<" execTime:"<<Cosmos::SecondsValue(sTim1.time(sTim0))
                 <<std::endl;
}

void RuntimeManager::AnalogCapture::readCaptureData(const utl_IPinML& pins, FloatM2D& captData, FloatM1D& sampleInterval) const
{
    SV3DResourceConverter allLanes(pins.GetFilteredTesterBusResource());
    HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(pins));

    // Step_1: if UTL_VOID is passed-in as user array return immediately
    if (captData == UTL_VOID)
        return;

    // Step_2: make sure all rsrcs have same number of UIs
    unsigned int numUI(0);
    int resultSize(-1);
    std::stringstream errDetail;
    int errNum(0);
    UIntLaneMem::iterator numUIItr(_numUILaneMem.findPerValue(allLanes));
    if (numUIItr.atEnd()) {  // No analog setup exists for any rsrc
        errDetail << "Unable to read Analog Capture data. One or more pins do not have Analog Capture setup defined in " << (heliosDriver->GetDriverName()) << " instrument.";
        errNum=1;
    }
    else {
        Core::SitelessHwResource tempLanes(allLanes);
        numUI = numUIItr.data(); // assign first numUI as reference
        for( ; !numUIItr.atEnd(); ++numUIItr) {
            tempLanes -= numUIItr.getResource();
            if (numUI != numUIItr.data()) {
                errDetail << "Unable to read Analog Capture data for pins that utilize different number of UIs in " << (heliosDriver->GetDriverName()) << " instrument.";
                errNum=2;
                break;
            }
        }
        if ( !errNum && tempLanes.any()) {
            errDetail << "Unable to read Analog Capture data. One or more pins do not have Analog Capture setup defined in " << (heliosDriver->GetDriverName()) << " instrument.";
            errNum=3;
        }
    }

    // Step_3: verify result size is same for all rsrcs
    if (!errNum) {
        for (utl_IPinMLIter pinItr=pins.Begin(); !pinItr.End(); ++pinItr) {
            const Core::ResourceItem &laneItem(SV3DResourceConverter((*pinItr).GetTesterBusResourceItem()).getFirstResourceItem());
            AnalogCaptureData::const_iterator captureDataItr(_captureData.find(laneItem.getRsrcNum()));
            if (captureDataItr == _captureData.end()) {
                errDetail << "Unable to read Analog Capture data. One or more pins do not have Analog Capture data in " << (heliosDriver->GetDriverName()) << " instrument.";
                errNum=4;
                break;
            } 
            if (pinItr ==  pins.Begin()) {
                resultSize = captureDataItr->second.size();
            }
            if (resultSize != captureDataItr->second.size()) {
                errDetail << "Unable to read Analog Capture data. One or more pins have different size of Capture data in " << (heliosDriver->GetDriverName()) << " instrument.";
                errNum=5;
                break;
            }
        }
    }

    // print error if any    
    if (errNum) {
        std::string pinName(UTL_GetPinMLFromPgid(pins.GetPgid()).GetName());
        if (pinName.empty()) {
            int firstSite = 0;
            utl_IPinMLIter pinItr(pins.Begin());
            for (int errCount(0); !pinItr.End() && errCount < 6; ++pinItr) {
                if (pinItr ==  pins.Begin()) {
                    firstSite = pinItr->GetSite();
                }
                if (firstSite ==  pinItr->GetSite()) {
                    errCount++;
                    if (pinItr != pins.Begin()) {
                        pinName.append(", ");
                    }
                    pinName.append(pinItr->GetPinName());
                }
            }
            if (!pinItr.atEnd()) pinName.append("  ...\n");
        }
        errDetail<<" Pins: " << pinName;
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errDetail.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }

    // Step_4: resize user array
    int numPins = pins.GetNumPins();
    captData.Resize(numPins, resultSize, 0.0, SV_CONTENT_LOSE);

    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter intervalItr(sampleInterval, pinItr);

    // Step_5: transfer stored data to user array
    for (pinItr=pins.Begin(); !pinItr.End(); ++pinItr) {
        SITE site(pinItr->GetSite());

        // Step_5_1: get the raw data_ptr to FloatM2D data
        double *dataPtr(0), *dummy(0);
        if (captData != UTL_VOID) {
            FloatS2DRef tmpRref = captData[site];
            tmpRref.GetPointers(dataPtr, dummy);
            dataPtr += (pinItr->GetPinIndex() * resultSize);
        }

        // Step_5_2: access stored data for rsrc
        const Core::ResourceItem &laneItem(SV3DResourceConverter((*pinItr).GetTesterBusResourceItem()).getFirstResourceItem());
        AnalogCaptureData::const_iterator captureDataItr(_captureData.find(laneItem.getRsrcNum()));
        if (captureDataItr == _captureData.end()) {
            continue; // No data for rsrc. Should not occur, alredy checked.
        } 

        // Step_5_3: copy data         
        int chkPoints(resultSize);
        if (captureDataItr->second.size() < chkPoints)
            chkPoints = captureDataItr->second.size(); // Should not occur, but limit to available size.
        
        for (int point(0); point < chkPoints; ++point) {
            *dataPtr++ = captureDataItr->second[point];
        }

        // Step_5_4: copy SampleInterval data
        DoubleLaneMem::iterator dItr(_captureSampleInterval.find(laneItem));
        if (dItr.atEnd()) {  // No sample interval for rsrc
            continue; 
        }
        (*intervalItr) = dItr.data();
    }
}

void RuntimeManager::AnalogCapture::debugDump(FILE* fp, int indent) const
{
    fprintf(fp, "%sStart of AnalogCapture::debugDump()\n%sthis = 0x%x\n", EV_NS(ev_Indent(indent)), EV_NS(ev_Indent(indent+1)), this);  // compressed the code to not negatively impact GCOV
    { std::stringstream sstr; _numUILaneMem.print(sstr);      fprintf(fp, "%sNumUIMem: %s\n",      EV_NS(ev_Indent(indent+1)), sstr.str().c_str()); }
    { std::stringstream sstr; _minVoltageLaneMem.print(sstr); fprintf(fp, "%sMinVoltageMem: %s\n", EV_NS(ev_Indent(indent+1)), sstr.str().c_str()); }
    { std::stringstream sstr; _maxVoltageLaneMem.print(sstr); fprintf(fp, "%sMaxVoltageMem: %s\n", EV_NS(ev_Indent(indent+1)), sstr.str().c_str()); }
    { std::stringstream sstr; _uiOffsetLaneMem.print(sstr);   fprintf(fp, "%sUIOffsetMem: %s\n",   EV_NS(ev_Indent(indent+1)), sstr.str().c_str()); }
    fprintf(fp, "%sEnd of AnalogCapture::debugDump()\n", EV_NS(ev_Indent(indent)));
}

