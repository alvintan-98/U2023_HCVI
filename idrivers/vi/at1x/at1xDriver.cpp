/*************************************************************************\
* (c) Copyright 2014-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence. Unless otherwise agreed to in  *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* AT1x VI Physical driver                                                 *
\*************************************************************************/
#include "at1xProperty.h"
#include "testerbus/manager/TesterBusIf.h"
#include "target_name.h" // for BUILD_ID
#include "at1xSequenceSupport.h"
#include "at1xAllocator.h"
#include "at1xGdt.h"
#include <support_lib/at1x/relay_control/at1xRelayControl.h>
#include <testerbus/resource/SitelessHwResource.h>
#include "testerbus/resource/SlotRsrcIter.h"                // for SlotRsrcIter
#include "testerbus/resource/RsrcItemIter.h"                // for RsrcItemIter
#include "testerbus/resource/SiteHelper.h"                  // for SiteHelper
#include <algorithm>    // std::sort
#include <support_lib/at1x_config_support/cal_applicator/AT1xCalApplicatorMrg.h>

//#define AT1x_DEBUG_IDXER
#ifdef AT1x_DEBUG_IDXER
#include <iomanip> // for std::setw
#endif

using namespace LTXC;
using namespace LTXC::PHX_AT1x;
using namespace LTXC::PHX_AT1x::SEG1::CPIN; // For EVMAP register
using namespace LTXC::PHX_AT1x::SEG1::CHEZ; // For all AT1x registers
using namespace AT1x_HELPER;
using namespace AT1x_RELAY_CONTROL;
using namespace std;
#define THREAD_SAFE    UTL_PROPERTY_THREAD_SAFE
extern bool LtxSoftwareUnitTest;
typedef std::map<int, double> SlotVForceValue;
typedef std::map<int, VI_RAILS_MODE> SlotRailModeValue;

//*************************************************************
namespace {
//  UTL_DELAY_MANAGER *delayMgr = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_PROPERTY_MANAGER *propMgr(0);
    AT1xSLMSSequenceMgr *pAT1xSLMSMgr(0);

    // AT1x is a plugin idriver. It is loaded by our instrument ConfigDriver.
    // This eliminates the "extern C get_<>_driver_instance() method.
    class AT1xFactory : public UTL_DRIVER_MANAGER::PluginFactory<AT1x_DRIVER> {
    public:
        AT1xFactory(): UTL_DRIVER_MANAGER::PluginFactory<AT1x_DRIVER>(DRIVER_NAME) {
            // Intentionally left blank
        }
        ~AT1xFactory() {}
    };
    //
    AT1xFactory Fac; // Our load-time instantiator. Replaces the extern C get_driver interface.

    bool skipDmaReadHydrant = false;
};

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Static pointers to manager instances
// ---------------------------------------------------------------------------
//**********************************
// Caching Variable Declarations
//**********************************
namespace LTXC {
    namespace PHX_AT1x {
        UTL_PROPERTY_PINBASE_INDEXER const *indexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
        UTL_PROPERTY_PINBASE_INDEXER const *indexerBoard(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
        UTL_PROPERTY_PINBASE_INDEXER const *indexerSegments(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());

        // Initialization
        AT1x_PR_INITIALIZE*                  prInitialize;

        // Config/Connect
        AT1x_PR_CONNECT_PATH*                prConnectPath;
        AT1x_PR_CONNECT_MODE*                prConnectMode;
        AT1x_PR_LS_CONNECT_MODE*             prLsConnectMode;
        AT1x_PR_CONNECT_SETUP*               prConnectSetup;
        AT1x_PR_SWITCH_MODE*                 prSwitchMode;
        AT1x_PR_GATE_STATE*                  prGateState;

        // Clamp/Force
        AT1x_PR_VFORCE*                      prVForce;
        AT1x_PR_VFORCE_RANGE*                prVForceRange;
        AT1x_PR_FORCE_TYPE*                  prForceType;
        AT1x_PR_FORCEV_SETUP*                prForceVSetup;
        AT1x_PR_FORCEI_SETUP*                prForceISetup;

        // Triggers
        AT1x_PR_MEASURE_TRIGGER_STATUS_START* prMeasTrigStateStart;
        UTL_PROPERTY_INT_PM1D*               prMeasTrigSyncLineStart;
        UTL_PROPERTY_STRING_PM1D*            prMeasTrigSyncRefStart;
        AT1x_PR_TRIGGER_CONNECT*             prTriggerSetup;

        // Measure
        AT1x_PR_MEASURE_TRIGGER_DELAY*       prMeasTriggerDelay;
        AT1x_PR_MEASURE_SETUP*               prMeasureSetup;
        AT1x_PR_MEASURE_CLEAR*               prMeasureClear;
        AT1x_PR_INVALID_MEASURE_VALUE*       prMeasureInvalid;
        AT1x_PR_MEASURE_INITIALIZE*          prMeasureInit;
        AT1x_PR_MEASURE_TYPE*                prMeasureType;
        AT1x_PR_MEASURE_IRANGE*              prMeasureIRange;
        AT1x_PR_MEASURE_MODE*                prMeasureMode;
        AT1x_PR_MEASURE_FILTER_TYPE*         prMeasureFilterType;
        AT1x_PR_MEASURE_METHOD*              prMeasureMethod;
        AT1x_PR_MEASURE_DELAY*               prMeasureDelay;
        AT1x_PR_MEASURE_SAMPLES*             prMeasureSample;
        AT1x_PR_MEASURE_SAMPLES_AVERAGE_COUNT *prMeasureSampleAvgCount;
        AT1x_PR_READ_MEASURE_SAMPLES*        prReadMeasureSamples;
        AT1x_PR_READ_MEASURE_AVERAGE*        prReadMeasureAverage;
        AT1x_PR_READ_MEASURE_COUNT*          prReadMeasureCount;
        AT1x_PR_READ_MEASURE_WAVEFORM*       prReadMeasureWaveform;
        AT1x_PR_READ_MEASURE_WAVEFORM_COUNT* prReadMeasureWaveformCount;

        AT1x_PR_LEAKAGE_RESULT*              prLeakageResult;
        AT1x_PR_LEAKAGE_CURRENT_RESULT*      prLeakageCurrentResult;
        AT1x_PR_LEAKAGE_VOLTAGE_RESULT*      prLeakageVoltageResult;
        AT1x_PR_LEAKAGE_TIME_RESULT*         prLeakageTimeResult;
        AT1x_PR_PEEK_CURRENT_RESULT*         prPeekCurrentResult;
        AT1x_PR_PEEK_VOLTAGE_RESULT*         prPeekVoltageResult;
        AT1x_PR_PEEK_TIME_RESULT*            prPeekTimeResult;

        AT1x_PR_READ_LEAKAGE_RESULT*         prReadLeakageResult;

        //Compensation

        //Transient Detect
        AT1x_PR_TRANSIENTDETECT_MODE*        prTransientDetectMode;
        AT1x_PR_TRANSIENTDETECT_TYPE*        prTransientDetectType;
        AT1x_PR_TRANSIENTDETECT_HILIM*       prTransientDetectHiLim;
        AT1x_PR_TRANSIENTDETECT_LOLIM*       prTransientDetectLoLim;
        AT1x_PR_TRANSIENTDETECT_SETUP*       prTransientDetectSetup;
        AT1x_PR_TRANSIENTDETECT_VOLTAGE_LIMIT* prTransientDetectVoltage;

        // Misc
        AT1x_PR_ALARM_STATUS*                prAlarmStatus;
        AT1x_PR_VRAIL_MAX*                   prRailMax;
        AT1x_PR_VRAIL_MIN*                   prRailMin;
        AT1x_PR_TIMEOUT*                     prTimeout;
        AT1x_PR_WAIT*                        prWait;
        AT1x_PR_ACCURACY*                    prAccuracy;
        AT1x_PR_RAILSV_SETUP*                prRailSetup;
        AT1x_PR_RAILS_MODE*                  prRailMode;
        AT1x_PR_READ_OUTPUT_RESISTANCE*      prOutputResistance;

        // Sequence Control
        AT1x_PR_SEQUENCE_CONTROL*            prSequenceCntrl;

        // Local
        UTL_PROPERTY_STRING_PM1D*            prLastExecutedSequence;
        UTL_PROPERTY_FLOAT_PM1D*             prLastSingleShotMeasure;

        Core::Resource                       AT1xSegResourceTimeout;
        // Pin/Cache indexer for the AT1x and PROTO_AT1x instruments.
        // The default UTL_Resource has 64 instances for only one instrument type but the property caches should handle both AT1x and PROTO_AT1x instrument types
        // This object handles this mapping. This object is based on VI16 indexer which supports VI16 and VI16B using single driver.
        // Warning: SERIALIZER still crashing with indexer other than default indexer so don't use SERIALIZER with this indexer
        class AT1xIndexer : public UTL_PROPERTY_PINBASE_INDEXER {
        public:
            AT1xIndexer(Core::InstrumentTypeInfo const &tInfoAT1x, int itemsPerInstr = MAX_RESOURCES_PER_BOARD) :
                slotOffset(tInfoAT1x.getSlotList().last() + 1, 0),
                itemsPerInstr(itemsPerInstr) {
                // AT1x caches followed by PROTO_AT1x caches
                // Depending on how many items per Instr, this slotOffset will be build, suppose
                // per pin cache, we will have 64 caches for AT1x follow by 64 caches for proto AT1x
                // per board cache, we will have 1 cache for AT1x and one for proto AT1x
                // per segment cache, we will have 4 caches for AT1x follow by 4 caches for proto AT1x
                int cacheOffs(0);
                for (Cosmos::BitMask::iterator itr(tInfoAT1x.getSlotList().begin()); !itr.atEnd(); ++itr, cacheOffs += itemsPerInstr)
                    slotOffset[*itr] = cacheOffs;

                cacheSize = cacheOffs;
#ifdef AT1x_DEBUG_IDXER
                std::cout<<"AT1xIndexer"<<itemsPerInstr<<" cacheSize"<<cacheSize<<", slotOffset size="<<slotOffset.size()<<std::endl;
                int idx(-1);
                for (IndexOffsetBySlot::const_iterator gtr(slotOffset.begin()), gEnd(slotOffset.end()); gtr != gEnd; ++gtr)
                    std::cout<<" ["<<std::setw(2)<<(++idx)<<"]="<<(*gtr)<<std::endl;
#endif
            }
            ~AT1xIndexer() { /* Intentionally left blank */ }

            virtual int GetPinInstance(utl_PinSRec const &pinSRec) const {
#ifdef AT1x_DEBUG_IDXER
                std::cout<<"AT1xIndexer"<<itemsPerInstr<<"::GetPinInstance(S"<<std::setw(2)<<pinSRec.GetBoardSlot()<<".C"<<std::setw(2)<<pinSRec.GetBoardChannel()<< ".Name:" << pinSRec.GetPinName() << ") = "<<std::setw(4)<< slotOffset[pinSRec.GetBoardSlot()] + (pinSRec.GetInstance() / (MAX_RESOURCES_PER_BOARD/itemsPerInstr)) << " vs "<<std::setw(4)<<UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer().GetPinInstance(pinSRec)<<std::endl;
#endif
                // find out which relative location of the channel in the cache depending on how many itemsPerInstr
                return slotOffset[pinSRec.GetBoardSlot()] + (pinSRec.GetInstance() / (MAX_RESOURCES_PER_BOARD/itemsPerInstr));
            }

            int GetNumInstances(int numInstances) const {
#ifdef AT1x_DEBUG_IDXER
                std::cout<<"AT1xIndexer"<<itemsPerInstr<<"::GetNumInstances("<<numInstances<<") "<<((!numInstances) ? numInstances : cacheSize)<<" vs "<<UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer().GetNumInstances(numInstances)<<std::endl;
#endif
                return (!numInstances) ? numInstances : cacheSize;
            }

        private:
            int itemsPerInstr;

            typedef std::vector<int> IndexOffsetBySlot; // [slot] = cache offset
            IndexOffsetBySlot slotOffset;
            int cacheSize;

            AT1xIndexer(AT1xIndexer const &) = delete;
            AT1xIndexer &operator=(AT1xIndexer const &) = delete;
        }; // class AT1xIndexer

        const std::string &getGroupName(int segmentNum, int groupNum) {
            static std::string groupName[NUM_SEGMENTS][numGroupPerSegment];
            static bool isFirst = true;
            if (isFirst) {
                char name[50];
                for (int seg = 0; seg < NUM_SEGMENTS; ++seg) {
                    for (int grp = 0; grp < numGroupPerSegment; ++grp) {
                        int start = seg * MAX_RESOURCES_PER_SEGMENT + grp + 1;
                        sprintf(name, "\'%s_%d, %s_%d, %s_%d, %s_%d\'", UTL_PHX_AT1x_NAME_PREFIX, start,
                                UTL_PHX_AT1x_NAME_PREFIX, start+numChannelsPerGroup,
                                UTL_PHX_AT1x_NAME_PREFIX, start+(numChannelsPerGroup*2),
                                UTL_PHX_AT1x_NAME_PREFIX, start+(numChannelsPerGroup*3));
                        groupName[seg][grp] = name;
                    }
                }
                isFirst = false;
            }
            return groupName[segmentNum][groupNum];
        }

        ////////////////////////////////////////////////////////////////////////////////////
        // Validate that all connected pins need to be participate in Force or StartSequence
        // because any update to force voltage of a participated pin in the same board will
        // effect other connected pins
        ////////////////////////////////////////////////////////////////////////////////////
        bool validatePinConnected(const utl_IPinML& iPins, std::stringstream &pinError) 
        {
            int numResourceError = 0;
            bool foundMaxError = false;
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
            Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
            for (Core::SlotRsrcIter slotIter(iPins.GetFilteredTesterBusResource()); !slotIter.atEnd() && !foundMaxError; ++slotIter){
                utl_IPinML slotPins(iPins); 
                int slotId = slotIter.getSlotId();
                const LTXC::Cosmos::BitMask &slotMask((*slotIter).constructMask());
                if (!slotMask.isInclusive(prConnectSetup->mConnectedSlotRscMask[slotId]))
                {
                    for(Cosmos::BitMask::iterator rsc = prConnectSetup->mConnectedSlotRscMask[slotId].begin(); !rsc.atEnd() && !foundMaxError; ++rsc)
                    {
                        if (!slotMask[*rsc]) 
                        {
                            const utl_PinSRec &pRec = prConnectSetup->mConnectedSlotRscInfo[std::make_pair(slotId, *rsc)];
                            // Under non data sequencer recording: Make sure this resource still connected then error else remove it from resouce mask
                            if (!UTL_DataSeqManager::getInstance().IsSeqRecording()) {
                                Core::Resource rsrc(rmgr.getResourceId(pRec.GetTesterBusResourceItem().getRsrcNum()));
                                Core::HWContext::ResourcePusher pushit(hwc, rsrc);
                                if (RelayControl::getInstance()->Read(hwc) & SUBSYS_VI) 
                                {
                                    pinError << "Pin \'" << pRec.GetPinName() << "\'"
                                             << ", Site_" << pRec.GetSite()
                                             << ", Resource \'" << pRec.GetResourceName() << "\'." << std::endl;
                                    if (++numResourceError >= 5) {
                                        pinError << "..." << std::endl << std::endl;
                                        foundMaxError = true;
                                    }
                                }
                                else
                                {
                                    int groupIndex = (pRec.GetBoardChannel() % MAX_RESOURCES_PER_SEGMENT) % numChannelsPerGroup;    // 0..3
                                    unsigned int segId = pRec.GetTesterBusResourceItem().getRegisterBus().getUid();
                                    prConnectSetup->mConnectedGroupChannelMask[std::make_pair(segId, groupIndex)] &= ~(1 << groupIndex);
                                    prConnectSetup->mConnectedSlotRscMask[slotId] -= *rsc;
                                    prConnectMode->SetCache(pRec.GetInstance(), VI_MODE_LOCAL);
                                }
                            } else {
                                pinError << "Pin \'" << pRec.GetPinName() << "\'"
                                         << ", Site_" << pRec.GetSite()
                                         << ", Resource \'" << pRec.GetResourceName() << "\'." << std::endl; 
                                if (++numResourceError >= 5) {
                                    pinError << "..." << std::endl << std::endl;
                                    foundMaxError = true;
                                }
                            }
                        } 
                    }
                }
            }
            if (numResourceError)
                return false;
            return true;
        }

        ///////////////////////////////////////////////////////////////////////////////////
        // Validate that only one channels of a defined subgroup can be connected at a time
        ///////////////////////////////////////////////////////////////////////////////////                
        bool validatePinGroup(const utl_IPinML& iPins)
        { 
            const Core::Resource &Rsrcs(iPins.GetFilteredTesterBusResource());
            int numResourceError = 0;
            std::stringstream pinError;
            bool foundMaxError = false;
            bool foundMaxWarning = false;
            int numResourceWarning = 0;
            UTL_PROPERTY_PINBASE_INDEXER const &forceIndexer(prVForce->GetIndexer());

            for (Core::SlotRsrcIter slotIter(iPins.GetFilteredTesterBusResource()); !slotIter.atEnd() && !foundMaxError; ++slotIter) 
            {
                utl_IPinML slotPins(iPins);
                slotPins.FilterToTesterBusRsrc(*slotIter);
                int slotId = slotIter.getSlotId();
                int instanceBoard = forceIndexer.GetPinInstance(*(slotPins.Begin()));
                LTXC::Cosmos::BitMask rscBitMask(prConnectSetup->mConnectedSlotRscMask[slotId]);
                // Extended validation: Warning the user if connected pins have forceV != 0.0 originally
                if (UTL_DRIVER_MANAGER::IsExtendedValidation())
                {
                    // Validate if the connected channel has forceV != 0
                    if (fabs(prVForce->GetCache(instanceBoard)) > at1xEpsilon) {
                        utl_IPinMLIter pinItr = slotPins.Begin();
                        for (; !pinItr.End() && !foundMaxWarning; ++pinItr) {
                            const utl_PinSRec &cRec = *pinItr;
                            pinError << "Pin \'" << cRec.GetPinName() << "\'"
                                    << ", Site_" << cRec.GetSite()
                                    << ", Resource \'" << cRec.GetResourceName() << "\' has force voltage value of "
                                    << prVForce->GetCache(instanceBoard) << "V." << std::endl;
                            if (++numResourceWarning >= 5) {
                                pinError << "..." << std::endl << std::endl;
                                foundMaxWarning = true;
                            }
                        }
                    }
                }
                for (Core::SegmentRsrcIter segItr(*slotIter); !segItr.atEnd() && !foundMaxError; ++segItr) {
                    unsigned int segId = segItr.getRegisterBus().getUid();
                    int groupMask(0);   // contains all connected group
                    std::map<int, utl_PinSRec> groupConnectedPinInfo;
                    utl_IPinML perSegmentPins(iPins);
                    perSegmentPins.FilterToTesterBusRsrc(*segItr);

                    for (utl_IPinMLIter pinItr = perSegmentPins.Begin(); !pinItr.End() && !foundMaxError; ++pinItr) {
                        const utl_PinSRec &cRec = *pinItr;
                        int channel = cRec.GetBoardChannel();                      // channel is from 0-63
                        int channelIndex =  channel % MAX_RESOURCES_PER_SEGMENT;   // channelIndex is from 0-15
                        int groupIndex = channelIndex % numChannelsPerGroup;       // groupIndex is from 0-3
                        int bit = 1 << groupIndex;                             // bit indicate which group is connected
                        // if there are same pin group in ipins but not the different resource then error
                        if ( (bit & groupMask) && (!rscBitMask[cRec.GetTesterBusResourceItem().getRsrcNum()]) ) {
                            const utl_PinSRec &pRec = groupConnectedPinInfo[groupIndex];
                            pinError << "Pin \'" << pRec.GetPinName() << "\'"
                                     << ", Site_" << pRec.GetSite()
                                     << ", Resource \'" << pRec.GetResourceName() << "\' can not be connected with "
                                     << "Pin \'" << cRec.GetPinName() << "\'"
                                     << ", Site_" << cRec.GetSite()
                                     << ", Resource \'" << cRec.GetResourceName() << "\' as only one resource from group "
                                     <<  getGroupName(channel/MAX_RESOURCES_PER_SEGMENT, groupIndex).c_str() << " can be connected." << std::endl;
                            if (++numResourceError >= 5) {
                                pinError << "..." << std::endl << std::endl;
                                foundMaxError = true;
                            }
                        } else {
                            int cConnectMask(prConnectSetup->mConnectedGroupChannelMask[std::make_pair(segId, groupIndex)]);
                            // if same group already has pin connected from previous connect() call then check if same pin, else error
                            if (bit & cConnectMask) 
                            { 
                                unsigned int rscNum = cRec.GetTesterBusResourceItem().getRsrcNum();
                                if (!prConnectSetup->mConnectedSlotRscMask[slotId][rscNum]) 
                                {
                                    const utl_PinSRec &pRec = prConnectSetup->mConnectedChannelGroupInfo[std::make_pair(segId, groupIndex)];
                                    std::string grpName(getGroupName(channel/MAX_RESOURCES_PER_SEGMENT, groupIndex));
                                    pinError << "Pin \'" << cRec.GetPinName() << "\'"
                                             << ", Site_" << cRec.GetSite()
                                             << ", Resource \'" << cRec.GetResourceName() << "\' can not be connected as "
                                             <<"Pin \'" << pRec.GetPinName() << "\'"
                                             << ", Site_" << pRec.GetSite()
                                             << ", Resource \'" << pRec.GetResourceName() << "\' is already connected from resource group "
                                             <<  getGroupName(channel/MAX_RESOURCES_PER_SEGMENT, groupIndex).c_str() << "." << std::endl;
                                    if (++numResourceError >= 5) {
                                        pinError << "..." << std::endl << std::endl;
                                        foundMaxError = true;
                                    }
                                }
                            } else {
                                groupMask |= bit;
                                rscBitMask += cRec.GetTesterBusResourceItem().getRsrcNum();
                                groupConnectedPinInfo[groupIndex] = cRec;
                            }
                        }
                    }
                }
            }
            if (numResourceError != 0) {
                stringstream msg;
                msg << UTL_PHX_HWTYPE_AT1x << ": Unable to connect pins \'" << *propMgr->GetCurrentPins() << "\'." << std::endl
                    << "Sequence leakage measurement system contains a connection matrix that allows"
                    << " only one resource from a group of resources to be connected at any given time:" << std::endl
                    << pinError.str().c_str();
                UTL_ReportError(UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return false;
            }
            if (UTL_DRIVER_MANAGER::IsExtendedValidation() && numResourceWarning != 0) {
                stringstream msg;
                msg << UTL_PHX_HWTYPE_AT1x << " Warning: Force voltage of non-zero value detected for one or more pins while performing VI.Connect() for \'" 
                    << *propMgr->GetCurrentPins() << "\'" << endl
                    << pinError.str().c_str();
                UTL_ReportExtValidationWarning(msg.str().c_str());
                return true;
            }
            return true;
        }
    }
}

int AT1x_DRIVER::hwTypeAT1x(UTL_INVALID_HARDWARE_TYPE);

/////////////////////////////////////////////////////////////////////////////////
/// Initialize
/////////////////////////////////////////////////////////////////////////////////
AT1x_PR_INITIALIZE::AT1x_PR_INITIALIZE() :
    UTL_PROPERTY_INT_PINML(VI_PR_INITIALIZE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_VALIDATE))
{
    /* Intentionally left blank */
}


void AT1x_PR_INITIALIZE::initHW(const Core::HWContext &hwc)
{
    Core::Register &reg(hwc.getRegister());
    for (Core::SlotRsrcIter slotIter(hwc.getResource()); !slotIter.atEnd(); ++slotIter) {
        // program per board information : default rail to positive rail
        reg.setResource(*slotIter);
        reg.write(BD_CSR, BD_CSR_DPOL_WE | 0);
        reg.write(BD_CSR, BD_CSR_ABORT);
        // program per segment information
        for (Core::SegmentRsrcIter segIter(*slotIter); !segIter.atEnd(); ++segIter) {
            reg.setResource(*segIter);
            // Disconnect all selected pins in the segment
            // reg.write(BD_PINS, (BD_PINS_ENABLE_WE | (0 & BD_PINS_ENABLE) << BD_PINS_ENABLE_OFFSET));

            reg.setRegisterBus(segIter->getRegisterBus()); // set first resource of the segment
            // force default voltage
            reg.write(BD_DAC_REF, BD_DAC_REF_VAL_WE | ((encodeDAC(DEFAULT_VOLTAGE, BD_DAC_REF_VAL_LSB) << BD_DAC_REF_VAL_OFFSET) & BD_DAC_REF_VAL));
            // Measure Section
            reg.write(BD_SAMP_SIZE, BD_SAMP_SIZE_VAL_WE | (DEFAULT_MEASURE_SAMPLES & BD_SAMP_SIZE_VAL));
            reg.write(BD_SAMP_INT, BD_SAMP_INT_VAL_WE | ((DEFAULT_SAMP_INT_VAL << BD_SAMP_INT_VAL_OFFSET) & BD_SAMP_INT_VAL));
            // Transition Detect Limit Force
            reg.write(TD_DAC_REF, ((encodeDAC(TD_MAX_VOLTAGE, TD_DAC_REF_VAL_LSB) << TD_DAC_REF_VAL_OFFSET) & TD_DAC_REF_VAL));
        }
    }
}

void AT1x_PR_INITIALIZE::initCache(const utl_IPinML& pins)
{
    // update the caches
    UTL_PROPERTY_PINBASE_INDEXER const &indexerBoard(prRailMode->GetIndexer());

    for (Core::SlotRsrcIter slotIter(pins.GetFilteredTesterBusResource()); !slotIter.atEnd(); ++slotIter) {
        utl_IPinML slotPins(pins);
        slotPins.FilterToTesterBusRsrc(*slotIter);

        // update per-board cache
        int instanceBoard = indexerBoard.GetPinInstance(*(slotPins.Begin()));
        prRailMode->SetCache(instanceBoard, VI_RAILS_POSITIVE);                 
        prVForce->SetCache (instanceBoard, prVForce->GetInitValue());           // DEFAULT_VOLTAGE
        prForceType->SetCache (instanceBoard, prForceType->GetInitValue());     // VI_FORCE_V
        prVForceRange->SetCache (instanceBoard, prVForceRange->GetInitValue()); // DEFAULT_VFORCE_RANGE
        prRailMax->SetCache(instanceBoard, MAX_VFORCE_RANGE);
        prRailMin->SetCache(instanceBoard, 0.0);        

        for (Core::SegmentRsrcIter segItr(*slotIter); !segItr.atEnd(); ++segItr) {
            utl_IPinML segPins(pins);
            segPins.FilterToTesterBusRsrc(*segItr);
            // remove the resource timeout information
            AT1xSegResourceTimeout -= segItr.getRsrcId();

            // update per-channel cache
            for (utl_IPinMLIter pinItr = segPins.Begin(); !pinItr.End(); pinItr++) {
                int inst = pinItr->GetInstance();
                // Config/Connect
                prConnectMode->SetCache(inst, prConnectMode->GetInitValue());            // VI_MODE_LOCAL
                prSwitchMode->SetCache (inst, prSwitchMode->GetInitValue());             // VI_SWITCH_HOT
                prGateState->SetCache (inst, prGateState->GetInitValue());               // VI_GATE_ON

                // Trigger
                prMeasTrigStateStart->SetCache(inst, prMeasTrigStateStart->GetInitValue());       // CONNECT_OFF
                prMeasTrigSyncRefStart->SetCache(inst, prMeasTrigSyncRefStart->GetInitValue());   // ""
                prMeasTrigSyncLineStart->SetCache(inst, prMeasTrigSyncLineStart->GetInitValue()); // -1

                // Measure
                prMeasureInvalid->SetCache(inst, prMeasureInvalid->GetInitValue());                // DEFAULT_INVALID_MEASURE_VALUE
                prMeasureType->SetCache(inst, prMeasureType->GetInitValue());                      // VI_MEASURE_I
                prMeasureIRange->SetCache(inst, prMeasureIRange->GetInitValue());                  // MAX_MI_RANGE
                prMeasureMode->SetCache(inst, prMeasureMode->GetInitValue());                      // VI_MEASURE_AVERAGE
                prMeasureDelay->SetCache(inst, prMeasureDelay->GetInitValue());                    // DEFAULT_SAMP_INTERVAL_DVAL
                prMeasureFilterType->SetCache(inst, prMeasureFilterType->GetInitValue());          // VI_FILTER_BYPASS
                prMeasureSample->SetCache(inst, prMeasureSample->GetInitValue());                  // DEFAULT_MEASURE_SAMPLES
                prMeasureSampleAvgCount->SetCache(inst, prMeasureSampleAvgCount->GetInitValue());  // DEFAULT_MEASURE_SAMPLE_AVERAGE_COUNT
                prMeasTriggerDelay->SetCache(inst, prMeasTriggerDelay->GetInitValue());            // 0.0
                prLeakageResult->SetCache(inst, prLeakageResult->GetInitValue());
                prLeakageCurrentResult->SetCache(inst, prLeakageCurrentResult->GetInitValue());
                prLeakageVoltageResult->SetCache(inst, prLeakageVoltageResult->GetInitValue());
                prLeakageTimeResult->SetCache(inst, prLeakageTimeResult->GetInitValue());
                prPeekCurrentResult->SetCache(inst, prPeekCurrentResult->GetInitValue());
                prPeekVoltageResult->SetCache(inst, prPeekVoltageResult->GetInitValue());
                prPeekTimeResult->SetCache(inst, prPeekTimeResult->GetInitValue());

                // Transient Detect
                prTransientDetectHiLim->SetCache(inst, prTransientDetectHiLim->GetInitValue());    // TD_MAX_VOLTAGE
                prTransientDetectLoLim->SetCache(inst, prTransientDetectLoLim->GetInitValue());    // TD_MIN_VOLTAGE
                prTransientDetectMode->SetCache(inst, prTransientDetectMode->GetInitValue());      // VI_TRANSIENT_TRIP_NONE

                // Miscellaneous
                prAccuracy->SetCache(inst, prAccuracy->GetInitValue());               // VI_ACCURACY_HIGH

                prLastSingleShotMeasure->SetCache(inst, prLastSingleShotMeasure->GetInitValue());     // DEFAULT_INVALID_MEASURE_VALUE
                prLastExecutedSequence->SetCache(inst, prLastExecutedSequence->GetInitValue());       // ""
            }
        }
    }

    // VI_PR_TIMEOUT property are set based on first instrument and only one cache will be maintain, therefore
    // setting the cache here like any others properties wont do the job.
    propMgr->WriteProperty(VI_PR_TIMEOUT, FloatS(1));

}
void AT1x_PR_INITIALIZE::Write (const utl_IPinML& pins, const int& /* value */)
{
    // Disconnect SLMS and TD
    int num_pins = pins.GetNumPins();
    VIConnectPathM1D pathM1D(num_pins, VI_DISCONNECTED);
    VIConnectModeM1D modeM1D(num_pins, VI_MODE_LOCAL);
    propMgr->WriteProperty(VI_PR_CONNECT_SETUP, pins, UTL_VI_CONNECT_STRUCT (UTL_VI_DISCONNECT_TASK, pathM1D, modeM1D, UTL_VOID, false));
    RelayControl::getInstance()->Disconnect(pins, SUBSYS_TRANSIENT, true);
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    const Core::Resource &Rsrcs(pins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher pushit(hwc, Rsrcs);
    initHW(hwc);
    initCache(pins);
}

/////////////////////////////////////////////////////////////////////////////
/// Trigger
/////////////////////////////////////////////////////////////////////////////

AT1x_PR_MEASURE_TRIGGER_STATUS_START::AT1x_PR_MEASURE_TRIGGER_STATUS_START(int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(VI_PR_MEASURE_TRIGGER_STATUS_START, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels, CONNECT_OFF)
{
    AddConstraint(CONNECT_ON);
    AddConstraint(CONNECT_OFF);
}


AT1x_PR_TRIGGER_CONNECT::AT1x_PR_TRIGGER_CONNECT(int maxChannels):
    UTL_PROPERTY_STRUCT_PINML(VI_PR_TRIGGER_CONNECT, UTL_PROPERTY_WRITE_ONLY)
{
    /* Intentionally left blank */
}

bool AT1x_PR_TRIGGER_CONNECT::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
                                       {
    UTL_VI_TRIGGER_CONNECT_STRUCT const &val(static_cast<UTL_VI_TRIGGER_CONNECT_STRUCT const &>(value));
    bool result = true;
    switch (val.Task)
    {
        case UTL_VI_SOURCE_TRIGGER_CONNECT_TASK:
        {
            stringstream s;
            s << UTL_PHX_HWTYPE_AT1x << ": VI.ConnectSourceTrigger() API is not supported.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return false;
        }
        case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
        {
            stringstream s;
            s << UTL_PHX_HWTYPE_AT1x << ": VI.DisconnectSourceTrigger() API is not supported.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return false;
        }
        case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
            return true;
        default:
            break;
    }
    switch (val.Type)
    {
        case VI_TRIGGER_START:
            break;
        case VI_TRIGGER_STEP:
        {
            stringstream s;
            s << UTL_PHX_HWTYPE_AT1x << ": Trigger type VI_TRIGGER_STEP is not supported.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str() );
            return false;
        }
        case VI_TRIGGER_GATE:
        {
            stringstream s;
            s << UTL_PHX_HWTYPE_AT1x << ": Trigger type VI_TRIGGER_GATE is not supported.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str() );
            return false;
        }
    }

    return true;
}

void AT1x_PR_TRIGGER_CONNECT::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
    UTL_VI_TRIGGER_CONNECT_STRUCT const &val(static_cast<UTL_VI_TRIGGER_CONNECT_STRUCT const &>(value));
    VI_TRIGGER_TYPE const type(val.Type);
    StringS const empty_str("");
    utl_IPinMLIter pinItr;

    switch (val.Task)
    {
        case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
        {
            utl_IRIntM1DIter liter(val.SyncRefLine, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
            {
                int instance = pinItr->GetInstance();
                if (type == VI_TRIGGER_START)
                {
                    prMeasTrigStateStart->SetCache(instance, CONNECT_ON);
                    prMeasTrigSyncRefStart->SetCache(instance, val.SyncRef);
                    prMeasTrigSyncLineStart->SetCache(instance, *liter);
                }
            }
            break;
        }
        case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
            {
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
            {
                int instance = pinItr->GetInstance();
                if (type == VI_TRIGGER_START)
                {
                    prMeasTrigStateStart->SetCache(instance, CONNECT_OFF);
                    prMeasTrigSyncRefStart->SetCache(instance, empty_str);
                    prMeasTrigSyncLineStart->SetCache(instance, -1);
                }
            }
            break;
        }
    }
}


/////////////////////////////////////////////////////////////////////////////
/// Connection
/////////////////////////////////////////////////////////////////////////////

AT1x_PR_CONNECT_PATH::AT1x_PR_CONNECT_PATH(int maxChannels)
     : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH>(VI_PR_CONNECT_PATH, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), maxChannels, VI_DISCONNECTED)
{
     AddConstraint(VI_TO_DUT);
     AddConstraint(VI_DISCONNECTED);
}


// NOTE: instead of calling Get() from RelayControl like TMU, Matrix subsystem in VI 
// we need to call Read() as the pin might be disconnected when over current is
// detected during sequencer running and RelayControl does not keep track of this in the cache
void AT1x_PR_CONNECT_PATH::Read(const utl_IPinML& pins, VIConnectPathM1D& connectPath)
{
    utl_IPinMLIter piter;
    utl_IRWEnumM1DIter connectPathItr(connectPath, piter);
    UnsignedM1D connectStatus(pins.GetNumPins());
    RelayControl *rly = RelayControl::getInstance();
    rly->Read(pins, connectStatus);
    utl_IRUnsignedM1DIter connectStatusItr(connectStatus, piter);
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        if ( (*connectStatusItr & SUBSYS_VI) || (*connectStatusItr & SUBSYS_DISCHARGE))
            *connectPathItr = VI_TO_DUT;
        else
            *connectPathItr = VI_DISCONNECTED;
    }
}


AT1x_PR_CONNECT_MODE::AT1x_PR_CONNECT_MODE(int maxChannels)
     : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (VI_PR_HS_CONNECT_MODE, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxChannels, VI_MODE_LOCAL)
{
     AddConstraint(VI_MODE_LOCAL);
     AddConstraint(VI_MODE_REMOTE);
     AddConstraint(VI_MODE_DISCHARGE);
}

AT1x_PR_LS_CONNECT_MODE::AT1x_PR_LS_CONNECT_MODE(int maxChannels)
     : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>(VI_PR_LS_CONNECT_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels, VI_MODE_LOCAL)
{
     AddConstraint(VI_MODE_LOCAL);
     AddConstraint(VI_MODE_REMOTE);
}

AT1x_PR_CONNECT_SETUP::AT1x_PR_CONNECT_SETUP() :
    UTL_PROPERTY_STRUCT_PINML(VI_PR_CONNECT_SETUP, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY))
{
    /* Intentionally left blank */
}



bool AT1x_PR_CONNECT_SETUP::Validate(const utl_IPinML &pins, UTL_GENERIC_STRUCT const &value) const  //
{
    UTL_VI_CONNECT_STRUCT const &val(static_cast<UTL_VI_CONNECT_STRUCT const &>(value));
    bool result = true;
    switch (val.Task)
    {
        case UTL_VI_DISCONNECT_TASK:
            result = result && propMgr->ValidateProperty(VI_PR_HS_CONNECT_MODE, pins, val.HSMode);
            break;
        case UTL_VI_CONNECT_TASK:
            result = result && propMgr->ValidateProperty(VI_PR_HS_CONNECT_MODE, pins, val.HSMode);
            result = result && propMgr->ValidateProperty(VI_PR_CONNECT_PATH, pins, val.Path);
            if ((val.Path == VI_TO_DUT) && ((val.HSMode == VI_MODE_LOCAL) || (val.HSMode == VI_MODE_REMOTE)))
            {
                // Check if more that one channel per subgroup is connected (1 every four)
                // In Extended validation:
                //     Check if connected resources will have forceV != 0
                result = result && validatePinGroup(pins);
            }
            break;
        case UTL_VI_CONNECT_DZ_TASK:
            result = result && propMgr->ValidateProperty(VI_PR_LS_CONNECT_MODE, pins, val.LSMode);
            break;
        default:
            stringstream s;
            s << UTL_PHX_HWTYPE_AT1x << ": Unsupported API VI.Connect().";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
            result = false;
    }

    return result;
}



void AT1x_PR_CONNECT_SETUP::updatePinCache(const utl_PinSRec* srec, bool isConnected)
{
    int instance = srec->GetInstance();
    int channel = srec->GetBoardChannel();
    int channelIndex = channel % MAX_RESOURCES_PER_SEGMENT; // 0..15
    int groupIndex = channelIndex % numChannelsPerGroup;    // 0..3
    unsigned int segId =srec->GetTesterBusResourceItem().getRegisterBus().getUid();
    int slotId = srec->GetBoardSlot();
    int rscNum = srec->GetTesterBusResourceItem().getRsrcNum();
    // Update caches and local variables that needed for pin validation
    if (isConnected)
    {
        prConnectSetup->mConnectedGroupChannelMask[std::make_pair(segId, groupIndex)] |= (1 << groupIndex);
        prConnectSetup->mConnectedChannelGroupInfo[std::make_pair(segId, groupIndex)] = *srec;
        prConnectSetup->mConnectedSlotRscMask[slotId] += rscNum;
        prConnectSetup->mConnectedSlotRscInfo[std::make_pair(slotId, rscNum)]= *srec;
    }
    else
    {
        prConnectSetup->mConnectedGroupChannelMask[std::make_pair(segId, groupIndex)] &= ~(1 << groupIndex);
        prConnectMode->SetCache(instance, VI_MODE_LOCAL);
        prConnectSetup->mConnectedSlotRscMask[slotId] -= rscNum;
    }
}

void AT1x_PR_CONNECT_SETUP::Write(const utl_IPinML &pins, UTL_GENERIC_STRUCT const &value)
{
    UTL_VI_CONNECT_STRUCT const &val(static_cast<UTL_VI_CONNECT_STRUCT const &>(value));
    utl_IPinMLIter pinItr;
    RelayControl *rly = RelayControl::getInstance();
    switch (val.Task)
    {
        case UTL_VI_DISCONNECT_TASK:  //
        {
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
            {
                int instance = pinItr->GetInstance();
                if (rly->GetCache(instance) & SUBSYS_DISCHARGE)
                {
                    rly->markForDisconnect(pinItr, SUBSYS_DISCHARGE, val.InstrToMatrixOnly);
                    prConnectMode->SetCache(instance, VI_MODE_LOCAL);
                }
                else
                {
                    rly->markForDisconnect(pinItr, SUBSYS_VI, val.InstrToMatrixOnly);
                    updatePinCache(pinItr, false);
                }
            }
            // update hardware
            rly->syncRelays(pins);
        }
        break;
        case UTL_VI_CONNECT_TASK:  //
        {
            bool isScalar = (val.Path.GetDataConfig() == SV_SCALAR_S) && (val.HSMode.GetDataConfig() == SV_SCALAR_S);
            if (isScalar)
            {
                VI_CONNECT_MODE mode = (VI_CONNECT_MODE) val.HSMode.GetScalarValue();
                VI_CONNECT_PATH path = (VI_CONNECT_PATH) val.Path.GetScalarValue();
                if (path == VI_DISCONNECTED)
                {
                    if (mode == VI_MODE_DISCHARGE) {
                        rly->Disconnect(pins, SUBSYS_DISCHARGE, val.InstrToMatrixOnly);
                        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
                            prConnectMode->SetCache((*pinItr).GetInstance(), VI_MODE_LOCAL);
                    }
                    else
                    {
                        rly->Disconnect(pins, SUBSYS_VI, val.InstrToMatrixOnly);
                        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
                            updatePinCache(pinItr, false);
                    }
                }
                else // VI_TO_DUT
                {
                    if (mode == VI_MODE_DISCHARGE)
                        rly->Connect(pins, SUBSYS_DISCHARGE);
                    else
                    {
                        rly->Connect(pins, SUBSYS_VI);
                        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
                            updatePinCache(pinItr, true);
                    }
                    prConnectMode->SetCache(pins, val.HSMode);
                }
            }
            else  // notScalar
            {
                utl_IREnumM1DIter pathItr(val.Path, pinItr);
                utl_IREnumM1DIter modeItr(val.HSMode, pinItr);
                for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
                {
                    VI_CONNECT_MODE mode =  (VI_CONNECT_MODE) *modeItr;
                    VI_CONNECT_PATH path =  (VI_CONNECT_PATH) *pathItr;
                    if (path == VI_DISCONNECTED)
                    {
                        if (mode == VI_MODE_DISCHARGE)
                        {
                            rly->markForDisconnect(pinItr, SUBSYS_DISCHARGE, val.InstrToMatrixOnly);
                            prConnectMode->SetCache((*pinItr).GetInstance(), VI_MODE_LOCAL);
                        }
                        else
                        {
                            rly->markForDisconnect(pinItr, SUBSYS_VI, val.InstrToMatrixOnly);
                            updatePinCache(pinItr, false);
                        }
                    }
                    else
                    {
                        if (mode == VI_MODE_DISCHARGE)
                            rly->markForConnect(pinItr, SUBSYS_DISCHARGE);
                        else
                        {
                            rly->markForConnect(pinItr, SUBSYS_VI);
                            updatePinCache(pinItr, true);
                        }
                        prConnectMode->SetCache((*pinItr).GetInstance(), mode);
                    }
                } // for pinloop
                // update hardware
                rly->syncRelays(pins);
            }
        }
        break;
        case UTL_VI_CONNECT_DZ_TASK:
        break;
    }
}


/////////////////////////////////////////////////////////////////////////////
/// Switch
/////////////////////////////////////////////////////////////////////////////
AT1x_PR_SWITCH_MODE::AT1x_PR_SWITCH_MODE(int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE> (VI_PR_SWITCH_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ), maxChannels, VI_SWITCH_HOT)
{
    AddConstraint(VI_SWITCH_AUTO);
    AddConstraint(VI_SWITCH_HOT);
}


/////////////////////////////////////////////////////////////////////////////
/// Gate
/////////////////////////////////////////////////////////////////////////////
AT1x_PR_GATE_STATE::AT1x_PR_GATE_STATE(int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE>(VI_PR_GATE_STATE, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ), maxChannels, VI_GATE_ON)
{
    AddConstraint(VI_GATE_ON);
    AddConstraint(VI_GATE_OFF_LOZ);
    AddConstraint(VI_GATE_OFF_HIZ);
}


/////////////////////////////////////////////////////////////////////////////
/// VForce
/////////////////////////////////////////////////////////////////////////////    
AT1x_PR_VFORCE::AT1x_PR_VFORCE(int maxChannels, UTL_PROPERTY_PINBASE_INDEXER const &brdIndexer)
    : UTL_PROPERTY_FLOAT_PM1D(VI_PR_VFORCE, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxChannels, DEFAULT_VOLTAGE, brdIndexer)
{
    // Intentionally left blank
}

void AT1x_PR_VFORCE::GetConstraints (double& min, double& max) const
{
    min = MIN_VFORCE;
    max = MAX_VFORCE;
}


AT1x_PR_VFORCE_RANGE::AT1x_PR_VFORCE_RANGE(int maxChannels, UTL_PROPERTY_PINBASE_INDEXER const &brdIndexer)
    : UTL_PROPERTY_FLOAT_PM1D(VI_PR_VFORCE_RANGE, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxChannels, DEFAULT_VFORCE_RANGE, brdIndexer)
{
}

void AT1x_PR_VFORCE_RANGE::GetConstraints(double& min, double& max) const
{
    min = MIN_VFORCE_RANGE;
    max = MAX_VFORCE_RANGE;
}

AT1x_PR_FORCE_TYPE::AT1x_PR_FORCE_TYPE(int maxChannels, UTL_PROPERTY_PINBASE_INDEXER const &brdIndexer)
    : UTL_PROPERTY_ENUM_PM1D <UTL::VI_FORCE_TYPE> (VI_PR_FORCE_TYPE, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxChannels, VI_FORCE_V, brdIndexer)
{
    AddConstraint(VI_FORCE_V);
}


/////////////////////////////////////////////////////////////////////////////
/// ForceI
/////////////////////////////////////////////////////////////////////////////

AT1x_PR_FORCEI_SETUP::AT1x_PR_FORCEI_SETUP()
    : UTL_PROPERTY_STRUCT_PINML(VI_PR_FORCEI_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY))
{
    // Intentionally left blank
}

bool AT1x_PR_FORCEI_SETUP::Validate(const utl_IPinML &pins, UTL_GENERIC_STRUCT const &value)  const //
{
    utl_IPinMLIter pinItr;
    UTL_VI_FORCEI_SETUP_STRUCT const &val(static_cast<UTL_VI_FORCEI_SETUP_STRUCT const &>(value));

    switch (val.Task)
    {
        case UTL_VI_FORCEI_TASK:  //
        case UTL_VI_FORCEI_WITH_RANGE_TASK:  //
        case UTL_VI_FORCEI_WITH_CLAMPS_TASK:  //
        {
            stringstream s;
            s << UTL_PHX_HWTYPE_AT1x << ": Forcing current is not supported.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str() );
            return false;
        }
        case UTL_VI_SET_ICLAMPS_TASK:  //
            break;
    }

    return true;
}

void AT1x_PR_FORCEI_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
    utl_IPinMLIter pinItr;
    UTL_VI_FORCEI_SETUP_STRUCT const &val(static_cast<UTL_VI_FORCEI_SETUP_STRUCT const &>(value));

    switch (val.Task)
    {
        case UTL_VI_FORCEI_TASK:  //
        case UTL_VI_FORCEI_WITH_RANGE_TASK:  //
        case UTL_VI_FORCEI_WITH_CLAMPS_TASK:  //
            break;

        case UTL_VI_SET_ICLAMPS_TASK:  //
            break;
    }
}


/////////////////////////////////////////////////////////////////////////////
/// ForceV
/////////////////////////////////////////////////////////////////////////////

AT1x_PR_FORCEV_SETUP::AT1x_PR_FORCEV_SETUP()
    : UTL_PROPERTY_STRUCT_PINML(VI_PR_FORCEV_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY))
{
}

bool AT1x_PR_FORCEV_SETUP::Validate(const utl_IPinML &pins, UTL_GENERIC_STRUCT const &value)  const //
{
    utl_IPinMLIter pinItr;
    UTL_VI_FORCEV_SETUP_STRUCT const &val(static_cast<UTL_VI_FORCEV_SETUP_STRUCT const &>(value));
    bool result = true;

    switch (val.Task)
    {
        case UTL_VI_FORCEV_TASK:  //
            result = result && propMgr->ValidateProperty(VI_PR_VFORCE, pins, val.Vforce);
            // inter-dependent validation will be defered until Write()
            break;

        case UTL_VI_FORCEV_WITH_RANGE_TASK:  //
            result = result && propMgr->ValidateProperty(VI_PR_VFORCE, pins, val.Vforce);
            result = result && propMgr->ValidateProperty(VI_PR_VFORCE_RANGE, pins, val.Vrange);
            break;

        case UTL_VI_FORCEV_WITH_CLAMPS_TASK:  //
            result = result && propMgr->ValidateProperty(VI_PR_VFORCE, pins, val.Vforce);
            result = result && propMgr->ValidateProperty(VI_PR_VFORCE_RANGE, pins, val.Vrange);
            break;

        case UTL_VI_SET_ICLAMPS_TASK:  // Not support
            // intentionally left blank
            break;
    }
    if ((val.Task != UTL_VI_SET_ICLAMPS_TASK) && (result == true))
    { 
        std::stringstream pinError;
        result = validatePinConnected(pins, pinError);
        if (result == false) {
            stringstream msg;
            msg << UTL_PHX_HWTYPE_AT1x << ": Unable to set force value \'" << val.Vforce << "\' for pins \'" << *propMgr->GetCurrentPins() << "\'." << std::endl
                << "Force value DAC is shared for all " << MAX_RESOURCES_PER_BOARD << " resources on the board. " 
                << "Any updates to force value DAC affects all connected resources of that DAC, requiring all connected resources to participate."  << std::endl
                << "Following resources of the board are found connected, but are not participating in the force value statement:" << std::endl
                << pinError.str().c_str();
            UTL_ReportError(UTL_ERR_INVALID_SETUP,
                            msg.str().c_str(),
                            *propMgr->GetCurrentPins(), NO_SITES,
                            "Property", this->GetName(),
                            propMgr->GetPropertyName(VI_PR_VFORCE), val.Vforce,
                            __FILE__, __LINE__);
            return result;
        } else {
            UTL_PROPERTY_PINBASE_INDEXER const &indexerBoard(prVForce->GetIndexer());
            utl_IPinMLIter pinItr;
            utl_IRFloatM1DIter vforceItr(val.Vforce, pinItr);
            bool isScalar = (val.Vforce.GetDataConfig() == SV_SCALAR_S);
            std::map<int, double>        slotVForceValues;
            std::map<int, VI_RAILS_MODE> slotRailModeValues;
            std::map<int, std::string>   slotFirstPinNameValues;            
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
            {
                int slot(pinItr->GetBoardSlot());
                int instanceBoard = indexerBoard.GetPinInstance(*pinItr);
                // current rail for slot
                VI_RAILS_MODE curSlotRailState = prRailMode->GetCache(instanceBoard);  
                // requested force voltage rail for slot
                VI_RAILS_MODE railState = (*vforceItr > 0.0) ? VI_RAILS_POSITIVE : ((*vforceItr < 0.0) ? VI_RAILS_NEGATIVE : curSlotRailState);
                // vForce for slot already recorded, check new value with the recorded one
                if (slotVForceValues.insert(std::make_pair(slot, *vforceItr)).second == false)
                {
                    if (isScalar) continue;
                    // Only need to check inconsistency among themself when not scalar
                    if (slotRailModeValues[slot] != railState)
                    {
                        stringstream msg;
                        msg << UTL_PHX_HWTYPE_AT1x << ": Unable to set force voltage. "
                            << "Combination of positive and negative force voltage is found in the same single shot force voltage.";                        
                        UTL_ReportError(UTL_ERR_INVALID_SETUP,
                                        msg.str().c_str(),
                                        *propMgr->GetCurrentPins(), NO_SITES,
                                        "Property", this->GetName(),
                                        propMgr->GetPropertyName(VI_PR_VFORCE), val.Vforce,
                                        __FILE__, __LINE__);
                        return false;
                    }                         
                    else if (fabs(slotVForceValues[slot] - *vforceItr) > at1xEpsilon) 
                    {
                        stringstream msg;
                        msg << UTL_PHX_HWTYPE_AT1x << ": Unable to set force voltage. "
                            << "Force voltage value must be the same for all resources on the board. Force voltage "
                            << *vforceItr << "V for pin: " << (*pinItr).GetPinName() << " does not match force voltage "
                            << slotVForceValues[slot] << "V for pin: " << slotFirstPinNameValues[slot] << ".";
                        UTL_ReportError(UTL_ERR_INVALID_SETUP,
                                        msg.str().c_str(),
                                        *propMgr->GetCurrentPins(), NO_SITES,
                                        "Property", this->GetName(),
                                        propMgr->GetPropertyName(VI_PR_VFORCE), val.Vforce,
                                        __FILE__, __LINE__);
                        return false;
                    }                                       
                }
                // first time come here for slot, need to record other info for slot
                else 
                {
                    slotFirstPinNameValues[slot] = (*pinItr).GetPinName();
                    slotRailModeValues[slot] = railState;
                    // Check rail with last slot setting
                    if (railState != curSlotRailState)
                    {
                        stringstream msg;
                        msg << UTL_PHX_HWTYPE_AT1x << ": Unable to set force voltage. "
                            << "Force voltage is out of rail range (" << prRailMin->GetCache(instanceBoard)
                            << ", " << prRailMax->GetCache(instanceBoard) << ").";
                        UTL_ReportError(UTL_ERR_INVALID_SETUP,
                                        msg.str().c_str(),
                                        *propMgr->GetCurrentPins(), NO_SITES,
                                        "Property", this->GetName(),
                                        propMgr->GetPropertyName(VI_PR_VFORCE), val.Vforce,
                                        __FILE__, __LINE__);
                        return false;
                    }                                        
                }                
            }
       }        
    }
    return result;
}

void AT1x_PR_FORCEV_SETUP::Write(const utl_IPinML &pins, UTL_GENERIC_STRUCT const &value)
{
    UTL_VI_FORCEV_SETUP_STRUCT const &val(static_cast<UTL_VI_FORCEV_SETUP_STRUCT const &>(value));
    UTL_PROPERTY_PINBASE_INDEXER const &indexerBrd(prVForce->GetIndexer());
    stringstream msg_str;
    switch (val.Task)
    {
        case UTL_VI_FORCEV_WITH_CLAMPS_TASK:  //
        case UTL_VI_FORCEV_TASK:  //
        case UTL_VI_FORCEV_WITH_RANGE_TASK:  //
        {        
            utl_IPinMLIter pinItr;
            utl_IRFloatM1DIter vforceItr(val.Vforce, pinItr);
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
            Core::Register &reg(hwc.getRegister());

            // program forceV to dac and update cache
            static std::string statusBusy("BDMS_BUSY");
            for (Core::SlotRsrcIter slotIter(pins.GetFilteredTesterBusResource()); !slotIter.atEnd(); ++slotIter) {
                utl_IPinML slotPins(pins);
                slotPins.FilterToTesterBusRsrc(*slotIter);
                pinItr = slotPins.Begin();
                int instanceBoard = indexerBrd.GetPinInstance(*slotPins.Begin()); // Denise, TODO : Use *pinItr instead
                double slotForceV = *vforceItr;
                int slot = (*slotIter).getSlotId();
                LTXC::Core::Instrument &instr(slotIter.getInstrument());
                // Update per board cache
                prVForce->SetCache(instanceBoard, slotForceV);
                prVForceRange->SetCache(instanceBoard, (prRailMode->GetCache(instanceBoard) == VI_RAILS_POSITIVE) ? MAX_VFORCE_RANGE : MIN_VFORCE_RANGE);                
                // Iterate through all 4 segments of the board to program the force
                for (int segmentIdx = NUM_SEGMENTS; segmentIdx >= 1; --segmentIdx)
                {
                    LTXC::Core::RegisterBus &regBus(instr.getRegisterBusByIndex(segmentIdx));
                    reg.setRegisterBus(regBus);
                    reg.write(BD_DAC_REF_PRIME, BD_DAC_REF_PRIME_VAL_WE | (encodeDAC(slotForceV, BD_DAC_REF_PRIME_VAL_LSB) & BD_DAC_REF_PRIME_VAL));
                    // arm BD_CSR DAC bit register
                    reg.write(BD_CSR, BD_CSR_ARM_WE | (0x2 << BD_CSR_ARM_OFFSET)); // ARM DAC
                    // Posting accumulated delay
                    Core::HwStatus::TagPtr tag(reg.getTag(0)); 
                    hwc.usDelay() |= tag.get();                  
                }            
                hwc.usDelay().wait();

                // firing to transfer from BD_DAC_REF_PRIME to BD_DAC_REF register on segment 1
                reg.write(BD_CSR, BD_CSR_SWTRIG);

                // posting accumulated delay
                for (int segmentIdx = 1; segmentIdx <= NUM_SEGMENTS; ++segmentIdx)
                {                
                    LTXC::Core::RegisterBus &regBus(instr.getRegisterBusByIndex(segmentIdx));
                    reg.setRegisterBus(regBus);                
                    Core::HwStatus::TagPtr tag(reg.getTag(0));
                    Core::HwStatus::ItemPtr isDacBusy(reg.getStatusItem(statusBusy));
                    tag->append(Core::HwStatus::Event(isDacBusy, Core::HwStatus::IsClear), AT1x_US_TIMEOUT);
                    hwc.usDelay() |= tag.get();
                }
          
            }
            if (UTL_DataSeqManager::getInstance().IsSeqRecording())  hwc.usDelay().wait();
        }
        break;
        case UTL_VI_SET_ICLAMPS_TASK:  // Ignored, return false
        break;
    }
}

/////////////////////////////////////////////////////////////////////////////
/// Measurement
/////////////////////////////////////////////////////////////////////////////

AT1x_PR_MEASURE_CLEAR::AT1x_PR_MEASURE_CLEAR()
    : UTL_PROPERTY_INT_PINML(VI_PR_MEASURE_CLEAR, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE))
{
    // Intentionally left blank
}

void AT1x_PR_MEASURE_CLEAR::Write(utl_IPinML const &pins, int const &value)
{
#if 0  // Confilcts with Connect/Disconnect
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segIter(pins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter) {
        // Reset: disable all channels in the segment
        Core::Resource rsrcSeg(segIter.getFirstResourceItem().getRegisterBus().getRsrcId()); // all resources of current segment
        reg.setResource(rsrcSeg);
        reg.write(BD_PINS, (BD_PINS_ENABLE_WE | 0));              // Deselects all the pins from participating in SLMS sequencer mode

        // Only enable the selected channels in the segment
        reg.setResource(*segIter);
        reg.write(BD_PINS, (BD_PINS_ENABLE_WE | BD_PINS_ENABLE)); // Enable the supplied pins in SLMS sequencer mode

        reg.setResource(segIter.getFirstResourceItem());
        // enable SLMS and Arm then disarm
        reg.write(BD_CSR, ((BD_CSR_BDMS_MODE_WE | 0         ) |   // Sequencer mode
                           (BD_CSR_ARM_WE       | BD_CSR_ARM)));  // ARM the resources with BD_PINS.ENABLE set (arming will reset the measurement counters / pointer)
        reg.write(BD_CSR, (BD_CSR_ARM_WE | 0));                   // DIS-ARM the resources with BD_PINS.ENABLE set
    }
#endif
}

AT1x_PR_MEASURE_SETUP::AT1x_PR_MEASURE_SETUP()
    : UTL_PROPERTY_STRUCT_PINML(VI_PR_MEASURE_SETUP, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY))
{
    // Intentionally left blank
}


bool AT1x_PR_MEASURE_SETUP::validateMeasureDelay(utl_IPinML const &pins, FloatM1D const &Delay, double &retDelay) const
{

    if (!propMgr->ValidateProperty(VI_PR_MEASURE_DELAY, pins, Delay)) return false;

    // Delay aka BD_SAMP_INT is measurement value, so need to validate if all values are the same
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter delayItr(Delay, pinItr);
    pinItr = pins.Begin();
    StringS firstPinName = (*pinItr).GetPinName();
    double firstOrgDelay = *delayItr;
    double firstPinDelay =  round(firstOrgDelay / BD_SAMP_INT_VAL_LSB) * BD_SAMP_INT_VAL_LSB;
    bool isDelayScalar = ((Delay.GetArrayConfig() == SV_SCALAR_S) ? true : false);
    if ( !isDelayScalar )
    {
        for (; !pinItr.End(); ++pinItr)
        {
            int instance = pinItr->GetInstance();
            double pinDelay = round(*delayItr / BD_SAMP_INT_VAL_LSB) * BD_SAMP_INT_VAL_LSB;
            // Check difference Measure delay violate
            if ( (fabs(firstPinDelay - pinDelay) > 1e-9) ) {
                stringstream msg;
                msg << UTL_PHX_HWTYPE_AT1x << ": Measure delay value must be the same for all AT1x pins in the same measurement. Measure delay = "
                    << Cosmos::SecondsValue((double)(*delayItr)) << " for pin: " << (*pinItr).GetPinName() << " does not match measure delay = "
                    << Cosmos::SecondsValue(firstOrgDelay) << " for pin: " << firstPinName << "." << std::endl;
                UTL_ReportError(UTL_ERR_INVALID_SETUP,
                    msg.str().c_str(),
                    *propMgr->GetCurrentPins(), NO_SITES,
                    "Property", this->GetName(),
                    propMgr->GetPropertyName(VI_PR_MEASURE_DELAY), Delay,
                    __FILE__, __LINE__);
                return false;
            }
        }
    }
    retDelay = firstPinDelay;
    return true;
}

bool AT1x_PR_MEASURE_SETUP::validateMeasureSamples(utl_IPinML const &pins, UnsignedM1D const &Samples) const
{
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES, pins, Samples)) return false;

    // Samples aka BD_SAMP_SIZE is per measurement value, so need to validate if all values are the same
    utl_IPinMLIter pinItr;
    utl_IRUnsignedM1DIter sampleItr(Samples, pinItr);
    pinItr = pins.Begin();
    StringS firstPinName = (*pinItr).GetPinName();
    unsigned int firstSamples = *sampleItr;
    bool isSamplesScalar = ((Samples.GetArrayConfig() == SV_SCALAR_S) ? true : false);

    if ( !isSamplesScalar )
    {
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        {
            int instance = pinItr->GetInstance();
            // Check difference Samples violate
            if ( (firstSamples != *sampleItr) ) {
                stringstream msg;
                msg << UTL_PHX_HWTYPE_AT1x << ": Measure Samples values must be the same for all AT1x pins in the same measurement. Measure samples = "
                    << *sampleItr << " for pin: " << (*pinItr).GetPinName() << " does not match measure samples = "
                    << firstSamples << " for pin: " << firstPinName << "." << std::endl;
                UTL_ReportError(UTL_ERR_INVALID_SETUP,
                    msg.str().c_str(),
                    *propMgr->GetCurrentPins(), NO_SITES,
                    "Property", this->GetName(),
                    propMgr->GetPropertyName(VI_PR_MEASURE_SAMPLES), Samples,
                    __FILE__, __LINE__);
                return false;
            }
        }
    }
    return true;
}

void AT1x_PR_MEASURE_SETUP::startSingleShotMeasurement(utl_IPinML const &pins)
{
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    bool const isSim(Core::TesterBus::TesterItf::isSimMode());
    unsigned int saveTriggerLine = -2;
    StringS saveTriggerSyncRef;
    StringS saveTriggerPinName;
    // constrain pins to AT1x pins
    double delay = 20e-6;
    unsigned int samples = 1;
    double measTrigDelay = 0.0;
    bool getFirst = true;

    unsigned int itrgCsrPRegValue = (ITRG_CSR_P_NUM_WE | ((0 << ITRG_CSR_P_NUM_OFFSET) & ITRG_CSR_P_NUM));  // 0 for BDMS event number
    unsigned int itrgCsrRegInitValue = ((ITRG_CSR_ERRB) |     // Clear  ERRB bit as part of DLY value programming
                                        (ITRG_CSR_ERRA) |     // Clear  ERRA bit as part of DLY value programming
                                        (ITRG_CSR_DLYIP) |    // Clear DLYIP bit as part of DLY value programming
                                        (ITRG_CSR_CTR_WE | ((1 << ITRG_CSR_CTRM_OFFSET) & ITRG_CSR_CTRM)));    // CTR mode = count events received when ARMED

    for (Core::SlotRsrcIter slotIter(pins.GetFilteredTesterBusResource()); !slotIter.atEnd(); ++slotIter) {
        // std::cout << "Enter single shot slot" << std::endl;
        // 1.0 Check trigger status and decide what to do with the trigger
        utl_IPinML slotPins(pins);
        slotPins.FilterToTesterBusRsrc(*slotIter);
        LTXC::Cosmos::BitMask pinMask;
        for (utl_IPinMLIter pinItr = slotPins.Begin(); !pinItr.End(); pinItr++) {
            // Query measure samples from AT1x_PR_MEASURE_SAMPLES cache
            // Query measure delay from AT1x_PR_MEASURE_DELAY cache
            int instance = pinItr->GetInstance();
            if (getFirst) {
                delay = prMeasureDelay->GetCache(instance);
                samples = prMeasureSample->GetCache(instance);
                measTrigDelay = prMeasTriggerDelay->GetCache(instance);
                // std::cout << "**** delay = " << delay << " samples = " << samples << " ***** " << std::endl;
                getFirst = false;
            }
            // Validation of per segment val
            // to ensure that all pins of a segment have the same trigger line value
            unsigned int measTrigSyncLineStart = prMeasTrigSyncLineStart->GetCache(instance);
            if (saveTriggerLine == -2) {
                saveTriggerLine = measTrigSyncLineStart;
                saveTriggerPinName = (*pinItr).GetPinName();
                saveTriggerSyncRef = (measTrigSyncLineStart != -1) ? prMeasTrigSyncRefStart->GetCache(instance) : "CPU";
            }
            if ((measTrigSyncLineStart != -2) && (measTrigSyncLineStart != saveTriggerLine)) {
                StringS pinSyncRef = (measTrigSyncLineStart != -1) ? prMeasTrigSyncRefStart->GetCache(instance) : "CPU";
                stringstream msg;
                msg << UTL_PHX_HWTYPE_AT1x << ": Failed to start single shot measurement due to mismatch in trigger setup detected on slot " << (*slotIter).getFirstResourceItem().getRegisterBus().getName() << "."
                    << " Pin \'" << saveTriggerPinName << "\' is setup to start using \'" << saveTriggerSyncRef << "\', whereas Pin \'" << (*pinItr).GetPinName() << "\' is setup to start using \'" << pinSyncRef << "\'."
                    << " All participating pins of the single shot measurement must have single trigger setup.";
                UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return;
            }
            if (prMeasTriggerDelay->GetCache(instance) != measTrigDelay)
            {
                stringstream msg;
                msg << UTL_PHX_HWTYPE_AT1x << ": Failed to start single shot measurement due to mismatch in measure trigger delay detected on slot " << (*slotIter).getFirstResourceItem().getRegisterBus().getName() << "."
                    << " Pin \'" << saveTriggerPinName << "\' is setup to define measure trigger delay = " << Cosmos::SecondsValue((double)measTrigDelay) << ", whereas Pin \'" << (*pinItr).GetPinName() << "\' is setup to define measure trigger delay = " << Cosmos::SecondsValue((double)(prMeasTriggerDelay->GetCache(instance))) << "."
                    << " All participating pins of the single shot measurement must have the same measure trigger delay setup.";
                UTL_ReportError(UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return;
            }
        }
        
        LTXC::Core::Instrument &instr(slotIter.getInstrument());
        static std::string statusBusy("BDMS_BUSY");
        unsigned int bd_csr_cmd = ((BD_CSR_BDMS_MODE_WE | BD_CSR_BDMS_MODE ) |  // Single shot mode
                                   (BD_CSR_ARM_WE       | (1 << BD_CSR_ARM_OFFSET)));  // ARM 
        unsigned int itrigDelayValue = encodeDAC(((saveTriggerLine != -1) ? measTrigDelay : 0.0), ITRG_CSR_DELAY_LSB);
        unsigned int itrgCsrRegValue = ((itrgCsrRegInitValue) |
                                        (ITRG_CSR_DLY_WE | ((itrigDelayValue << ITRG_CSR_DLY_OFFSET) & ITRG_CSR_DLY)));
        unsigned int evmap_cmd = (EVMAP_PTR_WE | (((0 << EVMAP_OUT_OFFSET) & EVMAP_OUT) |   // 0 for input event to the segment
                                                  ((0 << EVMAP_PTR_OFFSET) & EVMAP_PTR)));  // 0 for BDMS event number
        evmap_cmd |= (EVMAP_EV_WE | ((((saveTriggerLine != -1) ? saveTriggerLine : 7) << EVMAP_EV_OFFSET) & EVMAP_EV));  // Backplane trigger line or No trigger usage (7)

        // Iterate through all 4 segments of the board to program the numSamples, delay, arm of sequence cmd
        for (int segmentIdx = NUM_SEGMENTS; segmentIdx >= 1; --segmentIdx)
        {
            LTXC::Core::RegisterBus &regBus(instr.getRegisterBusByIndex(segmentIdx));
            reg.setRegisterBus(regBus);

            // 1.0 Program number of samples
            reg.write(BD_SAMP_SIZE, BD_SAMP_SIZE_VAL_WE | ((samples << BD_SAMP_SIZE_VAL_OFFSET) & BD_SAMP_SIZE_VAL));

            //2.0 Program measure delay
            int intDelay = round(delay / 20e-6);
            // std::cout << "delay = " << delay << " intDelay = " << intDelay << std::endl;
            reg.write(BD_SAMP_INT, (BD_SAMP_INT_VAL_WE) | (intDelay << BD_SAMP_INT_VAL_OFFSET) & BD_SAMP_INT_VAL);

            // 2.1  Program measure trigger delay
            reg.write(ITRG_CSR_P, itrgCsrPRegValue);
            reg.write(ITRG_CSR, itrgCsrRegValue);

            // 3.0 Arm the sequence and enable BDMS
            reg.write(EVMAP, evmap_cmd);
            reg.write(BD_CSR, bd_csr_cmd);

            // 4.0 Gettag to post accumulated delay, to make sure all segments are done priming prior to trigger
            Core::HwStatus::TagPtr tag(reg.getTag(0)); 
            hwc.usDelay() |= tag.get();
        }
        hwc.usDelay().wait();

        // 4.0 Start sequencer execution of the SLMS command sequence: either backplane trigger or sw trigger
        if (saveTriggerLine == -1) {
            reg.write(BD_CSR, BD_CSR_SWTRIG);       // CPU start
        }

        // 5.0 clear the resource timeout information
        AT1xSegResourceTimeout -= slotIter.getRsrcId();
    }
}

bool AT1x_PR_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const  //
{
    const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&) value;
    switch (st.Task)
    {
        case UTL_VI_MEASURE_START_TASK:  //
        {
            if (st.Range != UTL_VOID) {
                stringstream s;
                s << UTL_PHX_HWTYPE_AT1x << ": Voltage range (MeasureVRange) is not supported.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str() );
                return false;
            }
            if ( !validateMeasureSamples(pins, st.Samples) )
                 return false;
        }
        // break; // intentionally fall through; continue with atomic start task setup
        case UTL_VI_ATOMIC_MEASURE_START_TASK:  //
        {
            if (st.MeasType != VI_MEASURE_I)
            {
                stringstream s;
                s << UTL_PHX_HWTYPE_AT1x << ": Voltage measurements are not supported.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str() );
                return false;
            }
            if (!propMgr->ValidateProperty(VI_PR_MEASURE_MODE, pins, st.MeasMode)) return false;
        }
        break;

        case UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK:  //
        case UTL_VI_MEASURE_START_DIFF_TASK:  //
        case UTL_VI_MEASURE_VDIFF_AVERAGE_TASK:  //
        case UTL_VI_MEASURE_VDIFF_SAMPLES_TASK:  //
            {
                stringstream s;
                s << UTL_PHX_HWTYPE_AT1x << ": Differential measurements are not supported.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str() );
            }
            return false;

        case UTL_VI_MEASURE_VAVERAGE_TASK:  //
        case UTL_VI_MEASURE_VSAMPLES_TASK:  //
        case UTL_VI_MEASURE_VRANGE_TASK:  //
            {
                stringstream s;
                s << UTL_PHX_HWTYPE_AT1x << ": Voltage measurements are not supported.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str() );
            }
            return false;

        case UTL_VI_MEASURE_IRANGE_TASK:
            if (!propMgr->ValidateProperty(VI_PR_MEASURE_IRANGE, pins, st.Range)) return false;
            break;

        case UTL_VI_MEASURE_SAMPLES_TASK:
            if (!validateMeasureSamples(pins, st.Samples)) return false;
            break;

        case UTL_VI_MEASURE_DELAY_TASK:
            break;

        case UTL_VI_MEASURE_FILTER_TASK:
            // intentionally left blank
            break;

        case UTL_VI_MEASURE_IAVERAGE_TASK: //
        case UTL_VI_MEASURE_ISAMPLES_TASK: //
            // intentionally left blank
            break;

        case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
            // intentionally left blank
            break;

        default:
        {
            stringstream s;
            s << UTL_PHX_HWTYPE_AT1x << ": Unsupported API VI_PR_MEASURE_SETUP task = (" << IntS(st.Task) << ").";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return false;
        }
    }
    return true;
}

void AT1x_PR_MEASURE_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
    UTL_VI_MEASURE_SETUP_STRUCT const &val(static_cast<UTL_VI_MEASURE_SETUP_STRUCT const &>(value));
    double retDelay = MIN_SAMP_INTERVAL_DVAL;
    switch (val.Task)
    {
        case UTL_VI_MEASURE_START_TASK:
        {
            if (val.Samples != UTL_VOID)
                prMeasureSample->SetCache(pins, val.Samples);
            if (!validateMeasureDelay(pins, val.Delay, retDelay))
                return;
            FloatM1D setDelay(pins.GetNumPins(), retDelay);
            prMeasureDelay->SetCache(pins, setDelay);
        }
        // break; // intentionally fall through; continue with atomic start task setup
        case UTL_VI_ATOMIC_MEASURE_START_TASK:  //
        {
            utl_IPinMLIter pinItr;
            utl_IREnumM1DIter modeItr(val.MeasMode, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
            {
                int inst = (*pinItr).GetInstance();
                VI_MEASURE_MODE mode(static_cast<VI_MEASURE_MODE>(*modeItr));
                prMeasureMode->SetCache(inst, mode);
            }
            startSingleShotMeasurement(pins);
        }
        break;
        case UTL_VI_MEASURE_SAMPLES_TASK:  //
            if (val.Samples != UTL_VOID)
                prMeasureSample->SetCache(pins, val.Samples);
            break;
        case UTL_VI_MEASURE_DELAY_TASK:
            if (validateMeasureDelay(pins, val.Delay, retDelay))
            {
                FloatM1D setDelay(pins.GetNumPins(), retDelay);
                prMeasureDelay->SetCache(pins, setDelay);
            }
            break;
        case UTL_VI_MEASURE_IAVERAGE_TASK:
        case UTL_VI_MEASURE_ISAMPLES_TASK:
            for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); pinItr++)
            {
                int inst = (*pinItr).GetInstance();
                prMeasureMode->SetCache(inst, (val.Task == UTL_VI_MEASURE_ISAMPLES_TASK) ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE);
            }
            startSingleShotMeasurement(pins);
            break;
        case UTL_VI_MEASURE_VAVERAGE_TASK:
            break;
        case UTL_VI_MEASURE_VSAMPLES_TASK:
            break;
        case UTL_VI_MEASURE_VRANGE_TASK:
            break;
        case UTL_VI_MEASURE_IRANGE_TASK:
            // Intentionally left blank, as there is only single constant IRange (+/- 5mA)
            break;
        case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
            break;
        case UTL_VI_MEASURE_FILTER_TASK:
            default:
            break;
    }
}

AT1x_PR_MEASURE_INITIALIZE::AT1x_PR_MEASURE_INITIALIZE()
    : UTL_PROPERTY_INT_PINML(VI_PR_MEASURE_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE))
{
    // Intentionally left blank
}


AT1x_PR_MEASURE_TRIGGER_DELAY::AT1x_PR_MEASURE_TRIGGER_DELAY(int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D(VI_PR_MEASURE_TRIGGER_DELAY, static_cast<UTL_PROPERTY_DESCRIPTION> (UTL_PROPERTY_WITHOUT_READ), maxChannels, MIN_MEASURE_TRIGGER_DELAY)
{
    // Intentionally left blank
}

void AT1x_PR_MEASURE_TRIGGER_DELAY::GetConstraints(double& min, double& max) const
{
    min = MIN_MEASURE_TRIGGER_DELAY;
    max = MAX_MEASURE_TRIGGER_DELAY;
}

void AT1x_PR_MEASURE_TRIGGER_DELAY::Write(utl_IPinML const &pins, FloatM1D const &value)
{
    utl_IPinMLIter     piter;
    utl_IRFloatM1DIter time_iter (value, piter);
    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = (*piter).GetInstance();
        SetCache(instance,  encodeDAC(*time_iter, ITRG_CSR_DELAY_LSB) * ITRG_CSR_DELAY_LSB);
    }

}

void AT1x_PR_MEASURE_INITIALIZE::Write(utl_IPinML const &pins, int const &value)
{
    // TODO:::Need to verify again
    VI_MEASURE_MODE const mode(prMeasureMode->GetInitValue());
    VI_MEASURE_TYPE const type(prMeasureType->GetInitValue());
    unsigned const samples(prMeasureSample->GetInitValue());
    double const delay(prMeasureDelay->GetInitValue());
    double const measInvalid(prMeasureInvalid->GetInitValue());

    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    for (Core::SegmentRsrcIter segIter(pins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter)
    {
        reg.setResource(*segIter);

        // Measure Section
        reg.write(BD_SAMP_SIZE, BD_SAMP_SIZE_VAL_WE | (DEFAULT_MEASURE_SAMPLES & BD_SAMP_SIZE_VAL));
        reg.write(BD_SAMP_INT, BD_SAMP_INT_VAL_WE | ((DEFAULT_SAMP_INT_VAL << BD_SAMP_INT_VAL_OFFSET) & BD_SAMP_INT_VAL));
    }
    // update cache
    for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
    {
        int inst = (*pinItr).GetInstance();
        prMeasureMode->SetCache(inst, mode);
        prMeasureType->SetCache(inst, type);
        prMeasureDelay->SetCache(inst, delay);
        prMeasureSample->SetCache(inst, samples);
        prMeasureInvalid->SetCache(inst, measInvalid);
    }
}


AT1x_PR_INVALID_MEASURE_VALUE::AT1x_PR_INVALID_MEASURE_VALUE (int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D(VI_PR_INVALID_MEASURE_VALUE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels, DEFAULT_INVALID_MEASURE_VALUE)
{
    // Intentionally left blank
}

AT1x_PR_MEASURE_TYPE::AT1x_PR_MEASURE_TYPE(int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE> (VI_PR_MEASURE_TYPE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels, VI_MEASURE_I)
{
    AddConstraint(VI_MEASURE_I);
}

AT1x_PR_MEASURE_IRANGE::AT1x_PR_MEASURE_IRANGE(int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D(VI_PR_MEASURE_IRANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels, MAX_MI_RANGE)
{
    // Intentionally left blank
}

void AT1x_PR_MEASURE_IRANGE::GetConstraints(double& min, double& max) const
{
    min = MIN_MI_RANGE;
    max = MAX_MI_RANGE;
}

AT1x_PR_MEASURE_MODE::AT1x_PR_MEASURE_MODE(int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE> (VI_PR_MEASURE_MODE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels, VI_MEASURE_AVERAGE)
{
    AddConstraint(VI_MEASURE_AVERAGE);
    AddConstraint(VI_MEASURE_SAMPLES);
}

AT1x_PR_MEASURE_FILTER_TYPE::AT1x_PR_MEASURE_FILTER_TYPE(int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<UTL::VI_FILTER_TYPE> (VI_PR_MEASURE_FILTER_TYPE, static_cast<UTL_PROPERTY_DESCRIPTION> (UTL_PROPERTY_CACHE_ONLY), maxChannels, VI_FILTER_BYPASS)
{
    AddConstraint(VI_FILTER_BYPASS);   // ignore
    AddConstraint(VI_FILTER_LOW_PASS); // not supported but no fault
}

AT1x_PR_MEASURE_METHOD::AT1x_PR_MEASURE_METHOD(int maxChannels)
    : UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD>(VI_PR_MEASURE_METHOD, UTL_PROPERTY_CACHE_ONLY, MEASURE_PARALLEL)
{
    AddConstraint(MEASURE_PARALLEL);
    AddConstraint(MEASURE_SERIAL);
}

AT1x_PR_MEASURE_DELAY::AT1x_PR_MEASURE_DELAY(int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D(VI_PR_MEASURE_DELAY, static_cast<UTL_PROPERTY_DESCRIPTION> (UTL_PROPERTY_CACHE_ONLY), maxChannels, DEFAULT_SAMP_INTERVAL_DVAL)
{
    // Intentionally left blank
}

void AT1x_PR_MEASURE_DELAY::GetConstraints(double& min, double& max) const
{
    min = MIN_SAMP_INTERVAL_DVAL;
    max = MAX_SAMP_INTERVAL_DVAL;
}

AT1x_PR_MEASURE_SAMPLES_AVERAGE_COUNT::AT1x_PR_MEASURE_SAMPLES_AVERAGE_COUNT(int maxChannels)
    : UTL_PROPERTY_UNSIGNED_PM1D(VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ), maxChannels, 1)
{
    // Intentionally left blank
}

AT1x_PR_MEASURE_SAMPLES::AT1x_PR_MEASURE_SAMPLES(int maxChannels)
    : UTL_PROPERTY_UNSIGNED_PM1D(VI_PR_MEASURE_SAMPLES, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels, DEFAULT_MEASURE_SAMPLES)
{
    // Intentionally left blank
}


void AT1x_PR_MEASURE_SAMPLES::GetConstraints(unsigned int & min, unsigned int& max) const
{
    min = MIN_MEASURE_SAMPLES;
    max = MAX_MEASURE_SAMPLES;
}


AT1x_PR_READ_MEASURE_SAMPLES::AT1x_PR_READ_MEASURE_SAMPLES()
    : UTL_PROPERTY_FLOAT_PM2D(VI_PR_READ_MEASURE_SAMPLES, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | THREAD_SAFE))
{
    // Intentionally left blank
}

bool compareSRecsByBoardChannel(const utl_PinSRec* lhs, const utl_PinSRec* rhs)
{
    return lhs->GetBoardChannel()< rhs->GetBoardChannel();
}

void AT1x_PR_READ_MEASURE_SAMPLES::Read(utl_IPinML const &pins, FloatM2D &value)
{
    utl_IPinMLIter piter;
    // Reused buffer
    Cosmos::ArrayOfInt dataArr;
    std::vector<unsigned int> hwCountByPinIndex;

    // Wait for measurement complete or timeout reach
    BoolM1D timeoutOccured(pins.GetNumPins());
    prWait->Read(pins, timeoutOccured);

    UnsignedM1D sampleCount(pins.GetNumPins(), 0);
    prReadMeasureCount->Read(pins, sampleCount);

    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    unsigned int arraySize(value.GetSize(1));
    if (arraySize)
    {
        for (Core::SegmentRsrcIter segIter(pins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter)
        {
            // determine the hwsize for all selected channels in the segment
            unsigned int hwsize = 0;
            std::vector<const utl_PinSRec *> resMap;
            utl_IPinML segPins(pins);
            segPins.FilterToTesterBusRsrc(*segIter);
            // Build the resMap array, and also find the largest sample count for the segment
            for (piter = segPins.Begin(); !piter.End(); piter++)
            {
                const utl_PinSRec& pinSRec = (*piter);
                resMap.push_back(piter.operator->());
                SITE site = pinSRec.GetSite();
                int pinIndex = pinSRec.GetPinIndex();
                hwsize = std::max(hwsize, sampleCount[site][pinIndex]);
            }
            if (hwsize <= 0)
            {  // should never happen but if it does fill return buffer with invalidMeasurement
                for (piter = segPins.Begin(); !piter.End(); ++piter)
                {
                    const utl_PinSRec& pinSRec = (*piter);
                    int instance = pinSRec.GetInstance();
                    SITE site = pinSRec.GetSite();
                    int pinIndex = pinSRec.GetPinIndex();
                    double const measInvalid(prMeasureInvalid->GetCache(instance));
                    for (int sampleIdx = 0; sampleIdx < arraySize; ++sampleIdx)
                    {
                        value[site][pinIndex][sampleIdx] = measInvalid;
                    }
                }
            }
            else
            {
                if (hwsize > arraySize)
                {  // Errors, User passed smaller array than actual data sampled
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "The array size is insufficient to store the collected samples.",
                            UTL_VOID /* *piter */, NO_SITES,
                            "User array size: ", FloatS(arraySize),
                            "Max collected samples: ", UnsignedS(hwsize),
                            __FILE__, __LINE__);
                    return;
                }

                // Prepare buffer for dmaread
                int numChannelsRead = resMap.size();
                unsigned hwRawSize(hwsize * numChannelsRead);
                if (hwRawSize > dataArr.size())
                    dataArr.resize(hwRawSize);
                Cosmos::ArrayOfInt rawData(dataArr.getBuffer(), hwRawSize, false);

                // Reset: disable all channels in the segment
                Core::SitelessHwResource slRsrcSeg(segIter.getFirstResourceItem().getRegisterBus().getRsrcId());  // all resources of current segment
                reg.setResource(slRsrcSeg);
                reg.write(BD_SAMP_MEM_DMA_CHANS, (BD_SAMP_MEM_DMA_CHANS_ENABLE_WE | 0));  // Deselects all the pins from participating in BD_SAMP_MEM_DMA operation

                // loop to recover from dma interrupt
                long long TryLimit = 3;
                for (int tryCount(TryLimit); tryCount > 0; ) {
                    try {
                        // Only enable the selected channels in the segment
                        reg.setResource(*segIter);
                        reg.write(BD_SAMP_MEM_DMA_CHANS, (BD_SAMP_MEM_DMA_CHANS_ENABLE_WE | BD_SAMP_MEM_DMA_CHANS_ENABLE));  // Enable only the pins which are participating in BD_SAMP_MEM_DMA operation
                        
                        // Start the hydrant read, set the size, and read
                        reg.write(BD_SAMP_MEM_DMA_STADR, (BD_SAMP_MEM_DMA_STADR_VAL_WE | 0));  // Set the start address for DMA operation
                        reg.write(BD_SAMP_MEM_DMA_RDSIZE, ((BD_SAMP_MEM_DMA_RDSIZE_VAL_WE | (hwsize & BD_SAMP_MEM_DMA_RDSIZE_VAL)) |   // Set the amount of samples records to DMA
                                                           (BD_SAMP_MEM_DMA_RDSIZE_IONLY_WE | BD_SAMP_MEM_DMA_RDSIZE_IONLY)));           // Set to retrive only the MeasureI values pre samples
                        reg.dmaRead(BD_SAMP_MEM_DMA, rawData);  // Get the MeasureI samples from sample memory
                        tryCount = 0; // Good dma, terminate try loop.
                    }
                    catch (LTXC::Cosmos::DmaInterrupt& err) {
                        if (--tryCount <= 0) {
                            err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                            throw err;
                        }
                  }
                    Cosmos::BaseException::clearException();
                }
                

                // Post processing the data by filling in the user array
                sort(resMap.begin(), resMap.end(), compareSRecsByBoardChannel);
                for (int rscNo = 0; rscNo < resMap.size(); ++rscNo)
                {
                    const utl_PinSRec* pinSrec = resMap[rscNo];
                    int instance = pinSrec->GetInstance();
                    SITE site = pinSrec->GetSite();
                    int pinIndex = pinSrec->GetPinIndex();
                    int sampleIdx = 0;
                    int hwbufIdx = rscNo * hwsize;  // start point to new set of rawData for the current channel
                    int numSamplesCollectedByPin = sampleCount[site][pinIndex];
                    double const measInvalid(prMeasureInvalid->GetCache(instance));
                    double * array;
                    double * arrayEnd;
                    value[site][pinIndex].GetPointers(array, arrayEnd);

                    if (timeoutOccured[site][pinIndex] == true)
                    {
                        for (; sampleIdx < arraySize; ++sampleIdx)
                        {
                            array[sampleIdx] = measInvalid;
                        }
                    }
                    else
                    {
                        for (; sampleIdx < numSamplesCollectedByPin; ++sampleIdx, ++hwbufIdx)
                        {
                            // NOTE: In the following computation BD_HIST_MEM_DMA_IVAL is used instead of BD_SAMP_MEM_DMA_DATA, since only 18-bits are needed
                            if (rawData[hwbufIdx] & BD_HIST_MEM_OVERI) array[sampleIdx] = measInvalid;
                            else
                            {
                                double measuredData = decodeADC(rawData[hwbufIdx] & BD_HIST_MEM_DMA_IVAL, (static_cast<unsigned int>(static_cast<int>(BD_SAMP_MEM_DMA_DATA_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_SAMP_MEM_DMA_DATA_SIGN))) + BD_SAMP_MEM_DMA_DATA_OFFSET, BD_SAMP_MEM_DMA_DATA_LSB);
                                array[sampleIdx] = measuredData;
                            }
                        }
                        // pad the rest with invalidMeasureSample
                        for (; sampleIdx < arraySize; ++sampleIdx)
                            array[sampleIdx] = measInvalid;
                    }
                }
            }
        }
    }
}

AT1x_PR_READ_MEASURE_AVERAGE::AT1x_PR_READ_MEASURE_AVERAGE(int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D(VI_PR_READ_MEASURE_AVERAGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | THREAD_SAFE ), maxChannels, 0.0)
{
    // Intentionally left blank
}


void AT1x_PR_READ_MEASURE_AVERAGE::Read(const utl_IPinML& pins, FloatM1D& results)
{
    utl_IPinMLIter piter;

    // Wait for measurement complete or timeout reach
    BoolM1D timeoutOccured(pins.GetNumPins());
    prWait->Read(pins, timeoutOccured);

    std::map<int, unsigned> sampleCounts;
    std::map<int, unsigned> sampleAccumulate;
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::DmaAccessBuffer dmabuff(hwc.getRegister(), pins.GetNumSRecs());
    for (Core::SegmentRsrcIter segIter(pins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter) {
        for (Core::RsrcItemIter rsrcIter(*segIter); !rsrcIter.atEnd(); ++rsrcIter) {
            dmabuff.setResource(*rsrcIter);
            dmabuff.postRead(BD_SAMP_CNT, sampleCounts[rsrcIter.getIterId()]);
            dmabuff.postRead(BD_SAMP_ACC, sampleAccumulate[rsrcIter.getIterId()]);
        }
        dmabuff.doDma();
        dmabuff.clear();
    }
    utl_IRWFloatM1DIter resultsIter(results, piter);
    utl_IRBoolM1DIter timeoutIter(timeoutOccured, piter);

    for (piter = pins.Begin(); !piter.End(); ++piter) {
        int instance = (*piter).GetInstance();
        int cntIndex = (*piter).GetTesterBusResourceItem().getRsrcNum();
        double const measInvalid(prMeasureInvalid->GetCache(instance));
        if (*timeoutIter)
            *resultsIter = measInvalid;
        else {
            int sampCnt = (sampleCounts[cntIndex] & BD_SAMP_CNT_VAL) >> BD_SAMP_CNT_VAL_OFFSET;
            double accAverage = (sampCnt == 0) ? measInvalid : (decodeADC((sampleAccumulate[cntIndex] & BD_SAMP_ACC_VAL), (static_cast<unsigned int>(static_cast<int>(BD_SAMP_ACC_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_SAMP_ACC_VAL_SIGN))) + BD_SAMP_ACC_VAL_OFFSET, BD_SAMP_ACC_VAL_LSB) / sampCnt);
            *resultsIter = accAverage;
        }
        // update GDT lastMeasure
        prLastSingleShotMeasure->SetCache(instance, *resultsIter);
    }
}


AT1x_PR_READ_MEASURE_COUNT::AT1x_PR_READ_MEASURE_COUNT(int maxChannels)
    : UTL_PROPERTY_UNSIGNED_PM1D(VI_PR_READ_MEASURE_COUNT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS /*| THREAD_SAFE*/), maxChannels, 0)
{
    // Intentionally left blank
}

void AT1x_PR_READ_MEASURE_COUNT::Read(const utl_IPinML& pins, UnsignedM1D& results)
{
    Core::Register& reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
    utl_IPinMLIter pinIter;
    utl_IRWUnsignedM1DIter resultsIter(results, pinIter);
    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
        reg.setResource(pinIter->GetTesterBusResourceItem());
        *resultsIter = (reg.read(BD_SAMP_CNT) & BD_SAMP_CNT_VAL) >> BD_SAMP_CNT_VAL_OFFSET;
    }
}

AT1x_PR_READ_MEASURE_WAVEFORM::AT1x_PR_READ_MEASURE_WAVEFORM()
    : UTL_PROPERTY_STRUCT_PINML(VI_PR_READ_MEASURE_WAVEFORM, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | THREAD_SAFE))
{
    // Intentionally left blank
}

void AT1x_PR_READ_MEASURE_WAVEFORM::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& val)
{
    UTL_VI_READ_WAVEFORM_MEASURE_STRUCT& st = (UTL_VI_READ_WAVEFORM_MEASURE_STRUCT&) val;
    st.DataSampleRate = 20e-6; // AT1x has fixed Waveform DataSampleRate of 20us
    FloatM2D &value   = st.Waveform;

    switch (st.Task)
    {
        case UTL_VI_READ_WAVEFORM_MEASURE_TASK:  //
            break;

        default:  //
        {
            stringstream s;
            s << UTL_PHX_HWTYPE_AT1x <<  ": Unsupported API (UTL_VI_WAVEFORM_MEASURE_TASK task = " << IntS(st.Task) << ").";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        }
        return;
    }


    // Reused buffer
    Cosmos::ArrayOfInt dataArr;
    std::vector<unsigned int> hwCountByPinIndex;

    // Wait for measurement complete or timeout reach
    BoolM1D timeoutOccured(pins.GetNumPins());
    prWait->Read(pins, timeoutOccured);

    UnsignedM1D waveformCount(pins.GetNumPins(), 0);
    prReadMeasureWaveformCount->Read(pins, waveformCount);

    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    unsigned int arraySize(value.GetSize(1));
    if (arraySize)
    {
        for (Core::SegmentRsrcIter segIter(pins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter)
        {
            std::vector<const utl_PinSRec *> resMap;
            // determine the hwsize for all selected channels in the segment
            unsigned int hwsize = 0;
            utl_IPinML segPins(pins);
            segPins.FilterToTesterBusRsrc(*segIter);
            utl_IPinMLIter piter;
            for (piter = segPins.Begin(); !piter.End(); piter++)
            {
                resMap.push_back(piter.operator->());
                const utl_PinSRec& pinSRec = (*piter);
                SITE site = pinSRec.GetSite();
                int pinIndex = pinSRec.GetPinIndex();
                hwsize = std::max(hwsize, waveformCount[site][pinIndex]);
            }
            if (hwsize <= 0)
            {  // should never happen but when it does, we fill the buffer with invalid data
                for (piter = segPins.Begin(); !piter.End(); ++piter)
                {
                    const utl_PinSRec& pinSRec = (*piter);
                    int instance = pinSRec.GetInstance();
                    SITE site = pinSRec.GetSite();
                    int pinIndex = pinSRec.GetPinIndex();
                    double const measInvalid(prMeasureInvalid->GetCache(instance));
                    for (int sampleIdx = 0; sampleIdx < arraySize; ++sampleIdx)
                    {
                        value[site][pinIndex][sampleIdx] = measInvalid;
                    }
                }
            }
            else
            {
                if (hwsize > arraySize)
                {  // Errors, User passed smaller array than actual data collected
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "The array size is insufficient to store the collected waveform data.",
                            *propMgr->GetCurrentPins() /* *piter */, NO_SITES,
                            "User array size: ", FloatS(arraySize),
                            "Max collected waveform size: ", UnsignedS(hwsize),
                            __FILE__, __LINE__);
                    return;
                }

                // Prepare buffer for dmaread
                unsigned hwRawSize(hwsize * resMap.size());
                if (hwRawSize > dataArr.size())
                    dataArr.resize(hwRawSize);
                Cosmos::ArrayOfInt rawData(dataArr.getBuffer(), hwRawSize, false);

                // Reset: disable all channels in the segment
                Core::SitelessHwResource slRsrcSeg(segIter.getFirstResourceItem().getRegisterBus().getRsrcId());  // all resources of current segment
                reg.setResource(slRsrcSeg);
                reg.write(BD_HIST_MEM_DMA_CHANS, (BD_HIST_MEM_DMA_CHANS_ENABLE_WE | 0));  // Deselects all the pins from participating in BD_HIST_MEM_DMA operation
                
                
                // loop to recover from dma interrupt
                long long TryLimit = 3;
                for (int tryCount(TryLimit); tryCount > 0; ) {
                    try {
                        // Only enable the selected channels in the segment
                        reg.setResource(*segIter);
                        reg.write(BD_HIST_MEM_DMA_CHANS, (BD_HIST_MEM_DMA_CHANS_ENABLE_WE | BD_HIST_MEM_DMA_CHANS_ENABLE));  // Enable only the pins which are participating in BD_HIST_MEM_DMA operation
                        
                        // Start the hydrant read, set the size, and read
                        reg.write(BD_HIST_MEM_DMA_STADR, (BD_HIST_MEM_DMA_STADR_VAL_WE | 0));  // Set the start address for DMA operation
                        reg.write(BD_HIST_MEM_DMA_RDSIZE, (hwsize & BD_HIST_MEM_DMA_RDSIZE_VAL));   // Set the amount of history memory records to DMA
                        reg.dmaRead(BD_HIST_MEM_DMA, rawData);  // Get the MeasureI samples from history memory
                        tryCount = 0; // Good dma, terminate try loop.
                    }
                    catch (LTXC::Cosmos::DmaInterrupt& err) {
                        if (--tryCount <= 0) {
                            err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                            throw err;
                        }
                    }
                    Cosmos::BaseException::clearException();
                }


                // Post processing the data by filling in the user array
                sort(resMap.begin(), resMap.end(), compareSRecsByBoardChannel);
                for (int rscNo = 0; rscNo < resMap.size(); ++rscNo)
                {
                    const utl_PinSRec* pinSrec = resMap[rscNo];

                    int instance = pinSrec->GetInstance();
                    SITE site = pinSrec->GetSite();
                    int pinIndex = pinSrec->GetPinIndex();
                    int hwbufIdx = rscNo * hwsize;  // start point to new set of rawData for the current channel
                    int numSamplesCollectedByPin = waveformCount[site][pinIndex];
                    double const measInvalid(prMeasureInvalid->GetCache(instance));
                    int sampleIdx = 0;
                    double* array;
                    double* arrayEnd;
                    value[site][pinIndex].GetPointers(array, arrayEnd);

                    if (timeoutOccured[site][pinIndex] == true)
                    {
                        for (; sampleIdx < arraySize; ++sampleIdx)
                        {
                            array[sampleIdx] = measInvalid;
                        }
                    }
                    else
                    {
                        for (; sampleIdx < numSamplesCollectedByPin; ++sampleIdx, ++hwbufIdx)
                        {
                            double measuredData = decodeADC(rawData[hwbufIdx] & BD_HIST_MEM_DMA_IVAL, (static_cast<unsigned int>(static_cast<int>(BD_HIST_MEM_DMA_IVAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_HIST_MEM_DMA_IVAL_SIGN))) + BD_HIST_MEM_DMA_IVAL_OFFSET, BD_HIST_MEM_DMA_IVAL_LSB);
                            array[sampleIdx] = measuredData;
                        }
                        // pad the rest with invalidMeasureSample
                        for (; sampleIdx < arraySize; ++sampleIdx)
                            array[sampleIdx] = measInvalid;
                    }
                }
            }
        }
    }
}

AT1x_PR_READ_MEASURE_WAVEFORM_COUNT::AT1x_PR_READ_MEASURE_WAVEFORM_COUNT(int maxChannels)
    : UTL_PROPERTY_UNSIGNED_PM1D(VI_PR_READ_MEASURE_WAVEFORM_COUNT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS /*| THREAD_SAFE*/), maxChannels, 0)
{
    // Intentionally left blank
}


void AT1x_PR_READ_MEASURE_WAVEFORM_COUNT::Read(const utl_IPinML& pins, UnsignedM1D& results)
{
   Core::Register& reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
    utl_IPinMLIter pinIter;
    utl_IRWUnsignedM1DIter resultsIter(results, pinIter);
    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
        reg.setResource(pinIter->GetTesterBusResourceItem());
        *resultsIter = (reg.read(BD_HIST_MEM_CNT) & BD_HIST_MEM_CNT_VAL) >> BD_HIST_MEM_CNT_VAL_OFFSET;
    }
}

AT1x_PR_LEAKAGE_RESULT::AT1x_PR_LEAKAGE_RESULT(int maxResources) :
        UTL_PROPERTY_ENUM_PM1D<UTL::TM_RESULT>(0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY ), maxResources, UTL::TM_NOTEST)
{
    // Intentionally left blank
}

AT1x_PR_LEAKAGE_CURRENT_RESULT::AT1x_PR_LEAKAGE_CURRENT_RESULT(int maxResources) :
        UTL_PROPERTY_FLOAT_PM1D(0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResources, UTL_FAIL_VALUE)
{
    // Intentionally left blank
}

AT1x_PR_LEAKAGE_VOLTAGE_RESULT::AT1x_PR_LEAKAGE_VOLTAGE_RESULT(int maxResources) :
        UTL_PROPERTY_FLOAT_PM1D(0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResources, UTL_FAIL_VALUE)
{
    // Intentionally left blank
}

AT1x_PR_LEAKAGE_TIME_RESULT::AT1x_PR_LEAKAGE_TIME_RESULT(int maxResources) :
        UTL_PROPERTY_FLOAT_PM1D(0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResources, UTL_FAIL_VALUE)
{
    // Intentionally left blank
}

AT1x_PR_PEEK_CURRENT_RESULT::AT1x_PR_PEEK_CURRENT_RESULT(int maxResources) :
        UTL_PROPERTY_FLOAT_PM1D(0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResources, UTL_FAIL_VALUE)
{
    // Intentionally left blank
}

AT1x_PR_PEEK_VOLTAGE_RESULT::AT1x_PR_PEEK_VOLTAGE_RESULT(int maxResources) :
        UTL_PROPERTY_FLOAT_PM1D(0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResources, UTL_FAIL_VALUE)
{
    // Intentionally left blank
}

AT1x_PR_PEEK_TIME_RESULT::AT1x_PR_PEEK_TIME_RESULT(int maxResources) :
        UTL_PROPERTY_FLOAT_PM1D(0, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResources, UTL_FAIL_VALUE)
{
    // Intentionally left blank
}

AT1x_PR_READ_LEAKAGE_RESULT::AT1x_PR_READ_LEAKAGE_RESULT()
    : UTL_PROPERTY_STRUCT_PINML(UTL::VI_PR_READ_LEAKAGE_RESULT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | THREAD_SAFE))
{
    // Intentionally left blank
}

void AT1x_PR_READ_LEAKAGE_RESULT::Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
    UTL_VI_SLMS_RESULT& st       = (UTL_VI_SLMS_RESULT&)value;

    TMResultM1D &TestResult      = st.Results.TestResult;             ///< Leakage pass/fail test result

    std::map<int, unsigned int> brkdownCurrent;
    std::map<int, unsigned int> brkdownVoltage;
    std::map<int, unsigned int> brkdownTime;
    std::map<int, unsigned int> pkCurrent;
    std::map<int, unsigned int> pkCurrentVoltage;
    std::map<int, unsigned int> pkCurrentTime;

    // Wait for measurement complete or timeout reach
    BoolM1D timeoutOccured(pins.GetNumPins());
    prWait->Read(pins, timeoutOccured);

    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::DmaAccessBuffer dmabuff(hwc.getRegister(), pins.GetNumSRecs());
    for (Core::SegmentRsrcIter segIter(pins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter) {
        for (Core::RsrcItemIter rsrcIter(*segIter); !rsrcIter.atEnd(); ++rsrcIter) {
            dmabuff.setResource(*rsrcIter);
            int segId = rsrcIter.getIterId();
            dmabuff.postRead(BD_OVERI_MI, brkdownCurrent[segId]);
            dmabuff.postRead(BD_OVERI_FV, brkdownVoltage[segId]);
            dmabuff.postRead(BD_OVERI_TI, brkdownTime[segId]);
            dmabuff.postRead(BD_IPEAK_MI, pkCurrent[segId]);
            dmabuff.postRead(BD_IPEAK_FV, pkCurrentVoltage[segId]);
            dmabuff.postRead(BD_IPEAK_TI, pkCurrentTime[segId]);
        }
        dmabuff.doDma();
        dmabuff.clear();
    }

    utl_IPinMLIter pinIter;
    utl_IRWFloatM1DIter leakageCurrentItr(st.Results.LeakageCurrent, pinIter);
    utl_IRWFloatM1DIter leakageVoltageItr(st.Results.ForcedVoltage, pinIter);
    utl_IRWFloatM1DIter leakageTimeItr(st.Results.LeakageTime, pinIter);
    utl_IRWFloatM1DIter peakCurrentItr(st.Results.PeakCurrent, pinIter);
    utl_IRWFloatM1DIter peakCurrentVoltageItr(st.Results.PeakCurrentVoltage, pinIter);
    utl_IRWFloatM1DIter peakCurrentTimeItr(st.Results.PeakCurrentTime, pinIter);
    utl_IRWBoolM1DIter  timeoutIter(timeoutOccured, pinIter);

    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
        int instance = (*pinIter).GetInstance();
        int pinIdx =(*pinIter).GetPinIndex();
        SITE site = (*pinIter).GetSite();
        int pinRsrcId = (*pinIter).GetTesterBusResourceItem().getRsrcNum();
        double const measInvalid(prMeasureInvalid->GetCache(instance));
        // start out with TM_PASS
        TestResult[site][pinIdx] = (*timeoutIter) ? TM_TIMEOUT : TM_PASS;
        if (brkdownCurrent[pinRsrcId] & BD_OVERI_MI_OVERI) {
            if (TestResult[site][pinIdx] == TM_PASS) TestResult[site][pinIdx] = TM_FAIL;
            *leakageCurrentItr = decodeADC(brkdownCurrent[pinRsrcId] & BD_OVERI_MI_VAL, (static_cast<unsigned int>(static_cast<int>(BD_OVERI_MI_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_OVERI_MI_VAL_SIGN))) + BD_OVERI_MI_VAL_OFFSET, BD_OVERI_MI_VAL_LSB);
            *leakageVoltageItr = decodeADC(brkdownVoltage[pinRsrcId] & BD_OVERI_FV_VAL, (static_cast<unsigned int>(static_cast<int>(BD_OVERI_FV_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_OVERI_FV_VAL_SIGN))) + BD_OVERI_FV_VAL_OFFSET, BD_OVERI_FV_VAL_LSB);
            *leakageTimeItr    = (((brkdownTime[pinRsrcId] & BD_OVERI_TI_VAL) >> BD_OVERI_TI_VAL_OFFSET) * BD_OVERI_TI_VAL_LSB) + (BD_OVERI_TI_VAL_LSB / 2);
        } else {
            *leakageCurrentItr = measInvalid;
            *leakageVoltageItr = measInvalid;
            *leakageTimeItr    = measInvalid;
        }
        if (pkCurrent[(*pinIter).GetTesterBusResourceItem().getRsrcNum()] & BD_IPEAK_MI_VALID) {
            *peakCurrentItr        = decodeADC(pkCurrent[pinRsrcId]        & BD_IPEAK_MI_VAL, (static_cast<unsigned int>(static_cast<int>(BD_IPEAK_MI_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_IPEAK_MI_VAL_SIGN))) + BD_IPEAK_MI_VAL_OFFSET, BD_IPEAK_MI_VAL_LSB);
            *peakCurrentVoltageItr = decodeADC(pkCurrentVoltage[pinRsrcId] & BD_IPEAK_FV_VAL, (static_cast<unsigned int>(static_cast<int>(BD_IPEAK_FV_VAL_SIGN))), (static_cast<unsigned int>(static_cast<int>(BD_IPEAK_FV_VAL_SIGN))) + BD_IPEAK_FV_VAL_OFFSET, BD_IPEAK_FV_VAL_LSB);
            *peakCurrentTimeItr    = (((pkCurrentTime[pinRsrcId] & BD_IPEAK_TI_VAL) >> BD_IPEAK_TI_VAL_OFFSET) * BD_IPEAK_TI_VAL_LSB) + (BD_IPEAK_TI_VAL_LSB / 2);
        } else {
            *peakCurrentItr        = measInvalid;
            *peakCurrentVoltageItr = measInvalid;
            *peakCurrentTimeItr    = measInvalid;
        }

        prLeakageResult->SetCache(instance, TestResult[site][pinIdx]);
        prLeakageCurrentResult->SetCache(instance, *leakageCurrentItr);
        prLeakageVoltageResult->SetCache(instance, *leakageVoltageItr);
        prLeakageTimeResult->SetCache(instance, *leakageTimeItr);
        prPeekCurrentResult->SetCache(instance, *peakCurrentItr);
        prPeekVoltageResult->SetCache(instance, *peakCurrentVoltageItr);
        prPeekTimeResult->SetCache(instance, *peakCurrentTimeItr);
    }
}

///////////////////////////////////////////////////////////////////////////////
// Transient Detect section
///////////////////////////////////////////////////////////////////////////////

AT1x_PR_TRANSIENTDETECT_MODE::AT1x_PR_TRANSIENTDETECT_MODE(int maxResources)
    : UTL_PROPERTY_ENUM_PM1D<UTL::VI_TRANSIENT_STATUS> (
        VI_PR_TRANSIENTDETECT_MODE,
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY ),
        maxResources, VI_TRANSIENT_TRIP_NONE)
{
    AddConstraint (VI_TRANSIENT_TRIP_HIGH);
    AddConstraint (VI_TRANSIENT_TRIP_LOW);
    AddConstraint (VI_TRANSIENT_TRIP_NONE);
}


AT1x_PR_TRANSIENTDETECT_TYPE::AT1x_PR_TRANSIENTDETECT_TYPE(int maxResources)
    : UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE> (
        VI_PR_TRANSIENTDETECT_TYPE,
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY),
        maxResources, VI_MEASURE_V)
{
    AddConstraint (VI_MEASURE_V);
}


AT1x_PR_TRANSIENTDETECT_HILIM::AT1x_PR_TRANSIENTDETECT_HILIM (int maxResources)
    : UTL_PROPERTY_FLOAT_PM1D (
        VI_PR_TRANSIENTDETECT_HILIM,
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
        maxResources, TD_MAX_VOLTAGE)
{
    // Intentionally left blank
}

AT1x_PR_TRANSIENTDETECT_LOLIM::AT1x_PR_TRANSIENTDETECT_LOLIM (int maxResources)
    : UTL_PROPERTY_FLOAT_PM1D (
        VI_PR_TRANSIENTDETECT_LOLIM,
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS),
        maxResources, TD_MIN_VOLTAGE)
{
    // Intentionally left blank
}


AT1x_PR_TRANSIENTDETECT_ENABLE::AT1x_PR_TRANSIENTDETECT_ENABLE (int maxResources)
    : UTL_PROPERTY_BOOL_PM1D (
        VI_PR_TRANSIENTDETECT_ENABLE,
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE),
        maxResources, false)
{
    // Intentionally left blank
}

void AT1x_PR_TRANSIENTDETECT_ENABLE::Read(const utl_IPinML& pins, BoolM1D &state)
{
    utl_IPinMLIter piter;
    utl_IRWBoolM1DIter tdEnableStateItr(state, piter);

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        if (RelayControl::getInstance()->GetCache(piter->GetInstance()) & SUBSYS_TRANSIENT) *tdEnableStateItr = true ;
        else *tdEnableStateItr = false;
    }
}

AT1x_PR_TRANSIENTDETECT_SETUP::AT1x_PR_TRANSIENTDETECT_SETUP()
    : UTL_PROPERTY_STRUCT_PINML (VI_PR_TRANSIENTDETECT_SETUP, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY))
{
    // Intentionally left blank
}

bool AT1x_PR_TRANSIENTDETECT_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_TRANSIENTDETECT_SETUP_STRUCT& st = (const UTL_VI_TRANSIENTDETECT_SETUP_STRUCT&) value;

    switch (st.Task) {
        // SetTransientLimits
        case UTL_TRANSIENTDETECT_TASK: {
            VI_MEASURE_TYPE VImode = st.VIMode;
            if (VImode != VI_MEASURE_V) {
                stringstream s;
                s << UTL_PHX_HWTYPE_AT1x  << ": Transient detect type VI_MEASURE_I is not supported.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str() );
                return false;
            }

            VI_TRANSIENT_STATUS limMode = st.LimMode;
            if (limMode == VI_TRANSIENT_TRIP_BOTH) {
                stringstream s;
                s << UTL_PHX_HWTYPE_AT1x  << ": Transient detect mode VI_TRANSIENT_TRIP_BOTH is not supported.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str() );
                return false;
            }

            if (limMode < VI_TRANSIENT_TRIP_HIGH || limMode > VI_TRANSIENT_TRIP_NONE) {
                stringstream s;
                s << UTL_PHX_HWTYPE_AT1x << ": Invalid transient detect mode.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                return false;
            }

            bool isLimitScalar = false;
            if (limMode == VI_TRANSIENT_TRIP_HIGH)
                isLimitScalar = (st.HighLimit.GetDataConfig() == SV_SCALAR_S);
            else if (limMode == VI_TRANSIENT_TRIP_LOW)
                isLimitScalar =  (st.LowLimit.GetDataConfig() == SV_SCALAR_S);
            double vmin, vmax;
            prTransientDetectVoltage->GetConstraints(vmin, vmax);
            utl_IPinMLIter piter;
            utl_IRFloatM1DIter loliter(st.LowLimit, piter);
            utl_IRFloatM1DIter hiliter(st.HighLimit, piter);

            for (piter = pins.Begin(); !piter.End(); piter++) {
                if ((limMode == VI_TRANSIENT_TRIP_HIGH) && (*hiliter > vmax))
                {
                    stringstream msg;
                    msg << UTL_PHX_HWTYPE_AT1x << ": SetTransientLimits() HighLimit = " << *hiliter << "V is out of range (" << vmin << ", " << vmax << ") for pin: " << (*piter).GetPinName() << ".";
                    UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return false;
                }
                else if ((limMode == VI_TRANSIENT_TRIP_LOW) && (*loliter < vmin))
                {
                    stringstream msg;
                    msg << UTL_PHX_HWTYPE_AT1x << ": SetTransientLimits() LowLimit = " << *loliter << "V is out of range (" << vmin << ", " << vmax << ") for pin: " << (*piter).GetPinName() << ".";
                    UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return false;
                }
                if (isLimitScalar) break;
            }
            break;
        }

        // EnableTransientDetect / DisableTransientDetect
        case UTL_TRANSIENTDETECT_ENABLE_TASK: {
            bool enable = st.Enable;
            if (enable) {
                for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); piter++) {
                    int instance = piter->GetInstance();
                    const VI_TRANSIENT_STATUS limMode = prTransientDetectMode->GetCache(instance);
                    if (limMode == VI_TRANSIENT_TRIP_NONE) {
                        stringstream msg;
                        msg << UTL_PHX_HWTYPE_AT1x << ": VI.EnableTransientDetect() is ambiguous for LimitMode = VI_TRANSIENT_TRIP_NONE for pin: " << (*piter).GetPinName() << ".";
                        UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        return false;
                    }
                }
            }
            break;
        }
        default:
        {
            stringstream s;
            s << UTL_PHX_HWTYPE_AT1x  << ": Unsupported task for API (VI.SetTransientLimits/EnableTransientDetect/DisableTransientDetect).";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return false;
        }
    }
    return true;
}

void AT1x_PR_TRANSIENTDETECT_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_VI_TRANSIENTDETECT_SETUP_STRUCT& st = (const UTL_VI_TRANSIENTDETECT_SETUP_STRUCT&) value;
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    RelayControl *rly = RelayControl::getInstance();

    switch (st.Task) {
        // SetTransientLimits
        case UTL_TRANSIENTDETECT_TASK: {
            bool isScalar = false;
            VI_MEASURE_TYPE VImode = st.VIMode;
            VI_TRANSIENT_STATUS limMode = st.LimMode;
            double vmax(TD_MAX_VOLTAGE), vmin(TD_MIN_VOLTAGE);
            double vLimit = vmax;  // default to max
            if ( (limMode == VI_TRANSIENT_TRIP_LOW) && (st.LowLimit.GetDataConfig() == SV_SCALAR_S) ) {
                isScalar = true;
                vLimit = st.LowLimit.GetScalarValue();
            } else if ( (limMode == VI_TRANSIENT_TRIP_HIGH) && (st.HighLimit.GetDataConfig() == SV_SCALAR_S) ) {
                isScalar = true;
                vLimit = st.HighLimit.GetScalarValue();
            }

            // if transient is none program all channels the same high limit
            if (limMode == VI_TRANSIENT_TRIP_NONE) {
                // Update the hardware
                Core::Resource res = pins.GetFilteredTesterBusResource();
                for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(TD_DAC_REF, ((encodeDAC(vLimit, TD_DAC_REF_VAL_LSB) << TD_DAC_REF_VAL_OFFSET) & TD_DAC_REF_VAL));
                }
                rly->Disconnect(pins, SUBSYS_TRANSIENT, true);
                // Update the cache
                utl_IPinMLIter piter;
                for (piter = pins.Begin(); !piter.End(); piter++) {
                    int instance = piter->GetInstance();
                    // prTransientDetectType->SetCache(instance, VImode); should not be updated as only VI_MEASURE_V is supported
                    prTransientDetectMode->SetCache(instance, limMode);
                    prTransientDetectHiLim->SetCache(instance, vmax);
                    prTransientDetectLoLim->SetCache(instance, vmin);
                }
            }
            else { // Trip High or Trip Low
                const XDB::REG_ADDR_TYPE TD_TRANSIENT_REG_VALUE = (TD_TRANSIENT_DETECT_MODE_WE | (((limMode == VI_TRANSIENT_TRIP_LOW) ? 1 : 0) << TD_TRANSIENT_DETECT_MODE_OFFSET));
                if (isScalar)  // process Scalar (Low/High)
                {
                    for (Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                        reg.setResource(*segItr);
                        reg.write(TD_TRANSIENT, TD_TRANSIENT_REG_VALUE); // Set the detect level type
                        reg.write(TD_DAC_REF, ((encodeDAC(vLimit, TD_DAC_REF_VAL_LSB) << TD_DAC_REF_VAL_OFFSET) & TD_DAC_REF_VAL)); // Set the DAC level
                    }
                    // update cache
                    utl_IPinMLIter piter;
                    for (piter = pins.Begin(); !piter.End(); piter++) {
                        int instance = piter->GetInstance();
                        // prTransientDetectType->SetCache(instance, VImode); should not be updated as only VI_MEASURE_V is supported
                        prTransientDetectMode->SetCache(instance, limMode);
                        if (limMode == VI_TRANSIENT_TRIP_HIGH) {
                            prTransientDetectHiLim->SetCache(instance, vLimit);
                            prTransientDetectLoLim->SetCache(instance, vmin);
                        } else {
                            prTransientDetectHiLim->SetCache(instance, vmax);
                            prTransientDetectLoLim->SetCache(instance, vLimit);
                        }
                    }
                }
                else // not scalar
                {
                    utl_IPinMLIter piter;
                    utl_IRFloatM1DIter loliter(st.LowLimit, piter);
                    utl_IRFloatM1DIter hiliter(st.HighLimit, piter);
                    for (piter = pins.Begin(); !piter.End(); ++piter)
                    {
                        vLimit = (limMode == VI_TRANSIENT_TRIP_HIGH) ? *hiliter : *loliter;
                        reg.setResource(piter->GetTesterBusResourceItem());
                        reg.write(TD_TRANSIENT, TD_TRANSIENT_REG_VALUE); // Set the detect level type
                        reg.write(TD_DAC_REF, ((encodeDAC(vLimit, TD_DAC_REF_VAL_LSB) << TD_DAC_REF_VAL_OFFSET) & TD_DAC_REF_VAL)); // Set the DAC level
                        // update cache
                        int instance = piter->GetInstance();
                        prTransientDetectMode->SetCache(instance, limMode);
                        if (limMode == VI_TRANSIENT_TRIP_HIGH) {
                            prTransientDetectHiLim->SetCache(instance, vLimit);
                            prTransientDetectLoLim->SetCache(instance, vmin);
                        } else if (limMode == VI_TRANSIENT_TRIP_LOW) {
                            prTransientDetectHiLim->SetCache(instance, vmax);
                            prTransientDetectLoLim->SetCache(instance, vLimit);
                        }
                    }
                }
                rly->Connect(pins, SUBSYS_TRANSIENT);
            }
        }
        break;

        // EnableTransientDetect / DisableTransientDetect
        case UTL_TRANSIENTDETECT_ENABLE_TASK: {
            utl_IPinMLIter piter;
            bool enable = st.Enable;

            if (enable) {
                rly->Connect(pins, SUBSYS_TRANSIENT);
            }
            else {
                // Last clear the alarm
                rly->Disconnect(pins, SUBSYS_TRANSIENT, true);
                Core::Register &reg(hwc.getRegister());
                for (Core::SegmentRsrcIter segIter(pins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter) {
                    reg.setResource(*segIter);
                    reg.write(TD_TRANSIENT, TD_TRANSIENT_TRANSIENT_DETECTED); // clear alarm
                }
            }
        }
        break;
    }
}

AT1x_PR_TRANSIENTDETECT_VOLTAGE_LIMIT::AT1x_PR_TRANSIENTDETECT_VOLTAGE_LIMIT ( int maxChannels)
    : UTL_PROPERTY_FLOAT_PM1D(VI_PR_TRANSIENTDETECT_VOLTAGE_LIMIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels, TD_MAX_VOLTAGE)
{
    // Intentionally left blank
}

void AT1x_PR_TRANSIENTDETECT_VOLTAGE_LIMIT::GetConstraints (double& min, double& max) const {
    min = TD_MIN_VOLTAGE;
    max = TD_MAX_VOLTAGE;
}


// End of Transient Detect section

///////////////////////////////////////////////////////////////////////////////
// Alarm
///////////////////////////////////////////////////////////////////////////////

AT1x_PR_ALARM_STATUS::AT1x_PR_ALARM_STATUS (int maxChannels):
    UTL_PROPERTY_STRUCT_PINML(VI_PR_ALARM_STATUS, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | THREAD_SAFE))
{
    // Intentionally left blank
}

void AT1x_PR_ALARM_STATUS::Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
    UTL_VI_READALARM_STRUCT& st = (UTL_VI_READALARM_STRUCT&) value;
    int alarmToClear = st.AlarmsToClear;
    std::map<int, unsigned> tdTransientStatus;
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::DmaAccessBuffer dmabuff(hwc.getRegister(), pins.GetNumSRecs());
    for (Core::SegmentRsrcIter segIter(pins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter) {
        for (Core::RsrcItemIter rsrcIter(*segIter); !rsrcIter.atEnd(); ++rsrcIter) {
            dmabuff.setResource(*rsrcIter);
            dmabuff.postRead(TD_TRANSIENT, tdTransientStatus[rsrcIter.getIterId()]);
        }
        dmabuff.doDma();
        dmabuff.clear();
    }

    utl_IPinMLIter pinIter;
    utl_IRWIntM1DIter alarmIter(st.Alarms, pinIter);
    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
        int alarm = VI_ALARM_NONE;
        int cntIndex = (*pinIter).GetTesterBusResourceItem().getRsrcNum();
        unsigned int transientState = tdTransientStatus[cntIndex];
        if (transientState & TD_TRANSIENT_TRANSIENT_DETECTED) {
            alarm |= (((transientState & TD_TRANSIENT_DETECT_MODE) >> TD_TRANSIENT_DETECT_MODE_OFFSET) ? VI_ALARM_TRANSIENT_LOWLIMIT : VI_ALARM_TRANSIENT_HIGHLIMIT);

            // clear Transient Detect alarm (if alarm raised matches with alarmToClear)
            if (alarm & alarmToClear) {
                Core::Register &reg(hwc.getRegister());
                reg.setResource((*pinIter).GetTesterBusResourceItem());
                reg.write(TD_TRANSIENT, TD_TRANSIENT_TRANSIENT_DETECTED); // clear the TD alarm
            }
        }
        *alarmIter = alarm;
    }
}


///////////////////////////////////////////////////////////////////////////////
// Misc Section
///////////////////////////////////////////////////////////////////////////////

AT1x_PR_TIMEOUT::AT1x_PR_TIMEOUT ()
    : UTL_PROPERTY_FLOAT_S (VI_PR_TIMEOUT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), DEFAULT_TIMEOUT)
{
    // Intentionally left blank
}

void AT1x_PR_TIMEOUT::GetConstraints (double& min, double& max) const {
    min = MIN_TIMEOUT;
    max = MAX_TIMEOUT;
}

AT1x_PR_WAIT::AT1x_PR_WAIT (int maxChannels)
    : UTL_PROPERTY_BOOL_PM1D(VI_PR_WAIT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), maxChannels, false)
{
    // Intentionally left blank
}

void AT1x_PR_WAIT::Read (const utl_IPinML& pins, BoolM1D& value)
{
    // after StartSequence execute, the timeout cache for the selected segments (contains pins) will be reset, and
    // timeout result will be cached when the first Readxxx is called or will be checked again if nothing in the cache for the segment
    static std::string statusStr("BDMS_BUSY");
    bool const isSim(Core::TesterBus::TesterItf::isSimMode());
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    FloatS timeoutS;
    prTimeout->Get(timeoutS);
    int timeout = timeoutS * 1e6;

    if (UTL_DataSeqManager::getInstance().IsSeqRecording()) {
       if (timeout > AT1x_US_TIMEOUT) { // maxium timeout allow in Data Sequencer is 0.5sec
            stringstream msg;
            msg << UTL_PHX_HWTYPE_AT1x << ": Invalid timeout value of " << Cosmos::SecondsValue((double)timeoutS) << "detected during the data sequencer recording." << std::endl
                << "Valid maximum timeout for VI.SetTimeout() is " <<  Cosmos::SecondsValue((double)(AT1x_US_TIMEOUT*1e-6)) << " for the data sequencer." << std::endl;
            UTL_ReportError (UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, "Pin", *propMgr->GetCurrentPins(), __FILE__, __LINE__);
            return;
       }
    }
    for (Core::SlotRsrcIter slotIter(pins.GetFilteredTesterBusResource()); !slotIter.atEnd(); ++slotIter) {
        LTXC::Core::Instrument &instr(slotIter.getInstrument());
        // Iterate through all 4 segments to wait on staus poller
        for (int segmentIdx = 1; segmentIdx <= NUM_SEGMENTS; ++segmentIdx) {
            // posting accumulated delay
            LTXC::Core::RegisterBus &regBus(instr.getRegisterBusByIndex(segmentIdx));
            reg.setRegisterBus(regBus);
            Core::HwStatus::ItemPtr isSequenceBusy(reg.getStatusItem(statusStr));
            Core::HwStatus::TagPtr tag(reg.getTag(0));
            tag->append(Core::HwStatus::Event(isSequenceBusy, Core::HwStatus::IsClear), timeout);   // wait in us
            hwc.usDelay() |= tag.get();
        }
    }
    hwc.usDelay().wait();       // Wait for measurement done on all segment timeout to expired .
    bool doPolling = false;
    // Check for timeout, if so abort
    for (Core::SlotRsrcIter slotIter(pins.GetFilteredTesterBusResource()); !slotIter.atEnd(); ++slotIter) 
    {
        LTXC::Core::Instrument &instr(slotIter.getInstrument());
        bool needAbort = false;
        // Iterate through all 4 segments to wait on status poller
        for (int segmentIdx = NUM_SEGMENTS; segmentIdx >= 1; --segmentIdx) {
            // posting accumulated delay
            LTXC::Core::RegisterBus &regBus(instr.getRegisterBusByIndex(segmentIdx));
            reg.setRegisterBus(regBus);
            if ((reg.getStatusItem(statusStr)->isSet()) && (!isSim)) {
                 AT1xSegResourceTimeout += regBus.getRsrcId();
                 needAbort = true; 
            }
        }
        if (needAbort) {   // Abort if needed, no need to segRegisterBus as it is already at seg1 at end of loop
            reg.write(BD_CSR, BD_CSR_ABORT);
            doPolling = true;
            // Iterate through all 4 segments to post delay
            for (int segmentIdx = 1; segmentIdx <= NUM_SEGMENTS; ++segmentIdx) {
                // posting accumulated delay
                LTXC::Core::RegisterBus &regBus(instr.getRegisterBusByIndex(segmentIdx));
                reg.setRegisterBus(regBus);               
                Core::HwStatus::ItemPtr isSequenceRunning(reg.getStatusItem(statusStr));
                Core::HwStatus::TagPtr tag(reg.getTag(0));
                tag->append(Core::HwStatus::Event(isSequenceRunning, Core::HwStatus::IsClear), AT1x_US_TIMEOUT);
                hwc.usDelay() |= tag.get();
            }
        }
    }

    // Stop the sequencer running on pins, if timeout condition is detected
    if (doPolling && (UTL_DataSeqManager::getInstance().IsSeqRecording()))  hwc.usDelay().wait();

    // Fillin the result to passback
    utl_IPinMLIter pinIter;
    utl_IRWBoolM1DIter valueItr(value, pinIter);
    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
        if (AT1xSegResourceTimeout.contains(pinIter->GetTesterBusResourceItem()))
            *valueItr = true;
    }
}

//-----------------------------------------------------------------
//-----------------------           Read output resistance
//-----------------------------------------------------------------
AT1x_PR_READ_OUTPUT_RESISTANCE::AT1x_PR_READ_OUTPUT_RESISTANCE (int maxChannels)
   : UTL_PROPERTY_FLOAT_PM1D (VI_PR_READ_OUTPUT_RESISTANCE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS), maxChannels, 0.0 )
{
    // Intentionally left blank
}

void AT1x_PR_READ_OUTPUT_RESISTANCE::Read (const utl_IPinML& pins,   FloatM1D& invalue  )
{
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter viter (invalue, piter);

    AT1xCalApplicatorMrg* mgr = AT1xCalApplicatorMrg::getInstance();
    RelayControl *rly = RelayControl::getInstance();
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int connectStatus = rly->GetCache(piter->GetInstance());
        if (connectStatus & SUBSYS_DIGITAL)
            *viter = mgr->getDigitalPathResistance(piter->GetTesterBusResourceItem());
        else if (connectStatus & SUBSYS_DC)
            *viter = mgr->getDCPathResistance(piter->GetTesterBusResourceItem());
        else
            *viter = UTL_VOID_VALUE;
    }
}


AT1x_PR_VRAIL_MAX::AT1x_PR_VRAIL_MAX (int maxChannels, UTL_PROPERTY_PINBASE_INDEXER const &brdIndexer)
    : UTL_PROPERTY_FLOAT_PM1D (VI_PR_VRAIL_MAX, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels, MAX_VFORCE_RANGE, brdIndexer)
{
    // Intentionally left blank
}

AT1x_PR_VRAIL_MIN::AT1x_PR_VRAIL_MIN (int maxChannels, UTL_PROPERTY_PINBASE_INDEXER const &brdIndexer)
    : UTL_PROPERTY_FLOAT_PM1D (VI_PR_VRAIL_MIN, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels, 0, brdIndexer)
{
    // Intentionally left blank
}

AT1x_PR_RAILS_MODE::AT1x_PR_RAILS_MODE (int maxResources, UTL_PROPERTY_PINBASE_INDEXER const &idxer)
    : UTL_PROPERTY_ENUM_PM1D<UTL::VI_RAILS_MODE> (VI_PR_RAILS_MODE, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResources, (VI_RAILS_MODE)VI_RAILS_POSITIVE, idxer)
{
    AddConstraint (VI_RAILS_POSITIVE);
    AddConstraint (VI_RAILS_NEGATIVE);
}

AT1x_PR_RAILSV_SETUP::AT1x_PR_RAILSV_SETUP ()
    : UTL_PROPERTY_STRUCT_PINML(VI_PR_RAILSV_SETUP, (UTL_PROPERTY_DESCRIPTION) UTL_PROPERTY_WRITE_ONLY)
{
    // Intentionally left blank
}


bool AT1x_PR_RAILSV_SETUP::Validate (const utl_IPinML& iPins, const UTL_GENERIC_STRUCT& value) const
{
    // TODO:: To be implemented
    const UTL_VI_RAILS_SETUP_STRUCT& st = (const UTL_VI_RAILS_SETUP_STRUCT&)value;
    switch (st.Task) {
        case UTL_RAILSV_TASK: {
            UTL_PROPERTY_PINBASE_INDEXER const &indexerBoard(prRailMode->GetIndexer());
            // Get the 1st pin value to identify the rail setting
            bool firstPin = true;
            RailState firstPinRailState;
            StringS firstRailPinName;
            bool isScalarRailMin = (st.RailMin.GetDataConfig() == SV_SCALAR_S);            
            bool isScalarRailMax = (st.RailMax.GetDataConfig() == SV_SCALAR_S);
            bool isScalarRailMode = (st.RailMode.GetDataConfig() == SV_SCALAR_S);
            if (st.RailMode == UTL_VOID) 
            {
                if (!isScalarRailMin || !isScalarRailMax)
                {
                    stringstream s;
                    s << UTL_PHX_HWTYPE_AT1x << ": Unable to perform rail change. "
                      << "Non-scalar RailMin/RailMax setting is found." << endl;
                    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                                s.str().c_str(),
                                *propMgr->GetCurrentPins(), NO_SITES,
                                "Property", this->GetName(),
                                 propMgr->GetPropertyName(VI_PR_RAILSV_SETUP), st.RailMode,
                                 "RailMax", st.RailMax,
                                 "RailMin", st.RailMin,
                                 __FILE__, __LINE__);
                    return false;
                }
                double railMax = st.RailMax.GetScalarValue();
                double railMin = st.RailMin.GetScalarValue();
                if (!(railMax > 0.0 && railMin >= 0.0) && !(railMin < 0.0 && railMax <= 0.0))
                {
                    stringstream s;
                    s << UTL_PHX_HWTYPE_AT1x << ": Unable to perform rail change. "
                      << "RailMode is undefined." << endl;
                    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                                s.str().c_str(),
                                *propMgr->GetCurrentPins(), NO_SITES,
                                "Property", this->GetName(),
                                 propMgr->GetPropertyName(VI_PR_RAILSV_SETUP), st.RailMode,
                                 "RailMax", st.RailMax,
                                 "RailMin", st.RailMin,
                                 __FILE__, __LINE__);
                    return false;
                }
            } else {
                if (!isScalarRailMode) {
                    stringstream s;
                    s << UTL_PHX_HWTYPE_AT1x << ": Unable to perform rail change. "
                      << "Non-scalar RailMode setting is found." << endl;
                    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                                s.str().c_str(),
                                *propMgr->GetCurrentPins(), NO_SITES,
                                "Property", this->GetName(),
                                 propMgr->GetPropertyName(VI_PR_RAILSV_SETUP), st.RailMode,
                                 __FILE__, __LINE__);
                    
                    return false;
                }
                bool done = false;
                // Loop through to validate rail
                for (Core::SlotRsrcIter slotItr(iPins.GetFilteredTesterBusResource()); !slotItr.atEnd() && !done; ++slotItr) {
                    utl_IPinML slotPins(iPins);
                    slotPins.FilterToTesterBusRsrc(*slotItr);
                    const utl_PinSRec& pinSRec = (*slotPins.Begin());
                    int instanceBoard = indexerBoard.GetPinInstance(pinSRec);
                    // Validate if the connected channel has forceV != 0
                    if (fabs(prVForce->GetCache(instanceBoard)) > at1xEpsilon)
                    {
                        stringstream msg;
                        msg << UTL_PHX_HWTYPE_AT1x << ": Unable to perform SetRailsV(" << st.RailMode << " as current forceV is not equal to 0.0V.";
                        UTL_ReportError(UTL_ERR_INVALID_SETUP,
                                    msg.str().c_str(),
                                    *propMgr->GetCurrentPins(), NO_SITES,
                                    "Property", this->GetName(),
                                     propMgr->GetPropertyName(VI_PR_RAILSV_SETUP), st.RailMode,
                                     __FILE__, __LINE__);
                        return false;
                    }
                }
            } 
        }
        break;
        case UTL_AUTO_RAILS_TASK: {
            stringstream s;
            s << UTL_PHX_HWTYPE_AT1x << ": Unsupported API VI_PR_RAILSV_SETUP task = 'UTL_AUTO_RAILS_TASK'.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        }
        return false;
        default:
            break;
    } // switch
    return true;
}

void AT1x_PR_RAILSV_SETUP::UpdateRailSetup (const utl_IPinML& iPins, const VI_RAILS_MODE railMode)
{
    bool const isSim(Core::TesterBus::TesterItf::isSimMode());
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    UTL_PROPERTY_PINBASE_INDEXER const &indexerBoard(prRailMode->GetIndexer());
    static std::string statusBusy("BDMS_BUSY");

    for (Core::SlotRsrcIter slotIter(iPins.GetFilteredTesterBusResource()); !slotIter.atEnd(); ++slotIter) 
    {
        // wait for busy bit to drop prior to change rail
        LTXC::Core::Instrument &instr(slotIter.getInstrument());
        for (int segmentIdx = 1; segmentIdx <= NUM_SEGMENTS; ++segmentIdx) {
            // accumulated delay
            LTXC::Core::RegisterBus &regBus(instr.getRegisterBusByIndex(segmentIdx));
            reg.setRegisterBus(regBus);
            Core::HwStatus::ItemPtr isSequenceBusy(reg.getStatusItem(statusBusy));
            Core::HwStatus::TagPtr tag(reg.getTag(0));
            tag->append(Core::HwStatus::Event(isSequenceBusy, Core::HwStatus::IsClear), AT1x_US_TIMEOUT);   // wait in us
            hwc.usDelay() |= tag.get();
        }
    }
    hwc.usDelay().wait();       // Wait for busy bit to drop out

    // For segment one, Check whether timeout occured and give the error message else continue to set polarity
    for (Core::SlotRsrcIter slotIter(iPins.GetFilteredTesterBusResource()); !slotIter.atEnd(); ++slotIter) {
        utl_IPinML slotPins(iPins);
        slotPins.FilterToTesterBusRsrc(*slotIter);
        utl_IPinMLIter pinItr = slotPins.Begin();
        const utl_PinSRec& pinSRec = (*pinItr);   
        int instanceBoard = indexerBoard.GetPinInstance(*pinItr);
        LTXC::Core::Instrument &instr(slotIter.getInstrument());
        // Iterate through all 4 segments of the board to program the polarity
        for (int segmentIdx = 1; segmentIdx <= NUM_SEGMENTS; ++segmentIdx)
        {
            LTXC::Core::RegisterBus &regBus(instr.getRegisterBusByIndex(segmentIdx));
            reg.setRegisterBus(regBus);
            Core::HwStatus::ItemPtr isSequenceBusy(reg.getStatusItem(statusBusy));
            if (segmentIdx == 1)
            {
                if ((isSequenceBusy->isSet()) && (!isSim)) {
                    // Report error to user that rails can not be changed, as Slot=%d, Seg=%d is busy
                    stringstream msg;
                    msg << UTL_PHX_HWTYPE_AT1x << ": Failed to switch rail for Pin: " << pinSRec.GetPinName() << ". One or more pins on the slot are busy (BDMS_BUSY). Rail change can only be performed with all pins on an instrument which are in an idle state." << std::endl;
                    UTL_ReportError(UTL_ERR_INVALID_SETUP, msg.str().c_str(), *propMgr->GetCurrentPins(), NO_SITES, "Slot: ", IntS(pinSRec.GetBoardSlot()), "Segment: ", IntS(segmentIdx), __FILE__, __LINE__);
                    return;
                }
            }
            reg.write(BD_CSR, BD_CSR_DPOL_WE | ((railMode == VI_RAILS_POSITIVE) ? 0 : BD_CSR_DPOL));
            Core::HwStatus::TagPtr tag(reg.getTag(0));
            tag->append(Core::HwStatus::Event(isSequenceBusy, Core::HwStatus::IsClear), AT1x_US_TIMEOUT);   // wait in us
            hwc.usDelay() |= tag.get();  
        } 
        // Update per board Rail cache
        prRailMode->SetCache(instanceBoard, railMode);
        prRailMax->SetCache(instanceBoard, (railMode == VI_RAILS_POSITIVE) ? MAX_VFORCE_RANGE : 0.0);
        prRailMin->SetCache(instanceBoard, (railMode == VI_RAILS_NEGATIVE) ? MIN_VFORCE_RANGE : 0.0);        
    }   
    if (UTL_DataSeqManager::getInstance().IsSeqRecording())
        hwc.usDelay().wait();       // Wait for all rails to change across slots
}

void AT1x_PR_RAILSV_SETUP::Write(const utl_IPinML& iPins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_VI_RAILS_SETUP_STRUCT& st = (const UTL_VI_RAILS_SETUP_STRUCT&)value;

    switch (st.Task) {
    case UTL_RAILSV_TASK:
        // if rail is specified, ignore min, max
        if (st.RailMode != UTL_VOID) {
            if (st.RailMode == VI_RAILS_POSITIVE) {
                UpdateRailSetup (iPins, VI_RAILS_POSITIVE);
            }
            else if (st.RailMode == VI_RAILS_NEGATIVE) {
                UpdateRailSetup (iPins, VI_RAILS_NEGATIVE);
            }
            else {
                // Non supported RailMode
            }
        }
        // if rail is not specified, need to check the min, max value to determine the railMode
        else {
            if (st.RailMin >= 0.0 && st.RailMax > 0.0)
            {
                UpdateRailSetup (iPins, VI_RAILS_POSITIVE);
            }
            else if (st.RailMin < 0.0 && st.RailMax <= 0.0)
            {
                UpdateRailSetup (iPins, VI_RAILS_NEGATIVE);
            }
        }
        break;
    case UTL_AUTO_RAILS_TASK:
        // Not supported
        break;
    default:
        break;
    } // switch
}

AT1x_PR_ACCURACY::AT1x_PR_ACCURACY(int maxChannels)
    : UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE> (VI_PR_ACCURACY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY), maxChannels, VI_ACCURACY_HIGH)
{
    AddConstraint(VI_ACCURACY_HIGH);
    AddConstraint(VI_ACCURACY_LOW); // not support but no fault
}


// *****************************************************************************
// Properties classes

// ---------------------------------------------------------------------------
// I. Structure Properties
//

// ---------------------------------------------------------------------------
// AT1x_PR_SEQUENCE_CONTROL()
// ---------------------------------------------------------------------------
AT1x_PR_SEQUENCE_CONTROL::AT1x_PR_SEQUENCE_CONTROL ( )
   : UTL_PROPERTY_STRUCT_PINML(VI_PR_SEQUENCE_CONTROL, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE ))
{
    // Intentionally left blank
}

bool AT1x_PR_SEQUENCE_CONTROL::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    UTL_VI_SLMS_SEQUENCE_STRUCT& st = (UTL_VI_SLMS_SEQUENCE_STRUCT&)value;
    switch (st.Task) {
    case UTL_VI_SEQUENCE_START_TASK:
    {
        // 1. Validate that all connected pins need to participate on the sequence execution
        std::stringstream pinError;
        bool result = validatePinConnected(pins, pinError);
        if (result == false) {
            st.SetErrorStatus(true);
            stringstream msg;
            const char *sequence = st.Sequence->GetName();
            msg << UTL_PHX_HWTYPE_AT1x << ": Unable to start sequence leakage measurement \'" << sequence << "\' for pins \'" << *propMgr->GetCurrentPins() << "\'."  << std::endl
                << "Sequence leakage force voltage DAC is shared for all " << MAX_RESOURCES_PER_BOARD << " resources on the board. " 
                << "Any updates to force value DAC affects all connected resources of that DAC, requiring all connected resources to participate."  << std::endl
                << "Following resources are connected, but are not participating in starting of the leakage sequence:" << std::endl
                << pinError.str().c_str();
            UTL_ReportError(UTL_ERR_INVALID_SETUP,
                            msg.str().c_str(),
                            *propMgr->GetCurrentPins(), NO_SITES,
                            UTL_VOID,
                            __FILE__, __LINE__);
            return false;
        }
    }
    break;
    case UTL_VI_SEQUENCE_STOP_TASK:
       // No validate needed
        break;
    case UTL_VI_SEQUENCE_DELETE_TASK:
        if (UTL_DataSeqManager::getInstance().IsSeqRecording())
        {
            stringstream msg;
            msg << UTL_PHX_HWTYPE_AT1x << ": Property not supported in bus sequences." << std::endl
                << "Property: Delete Sequence Task" << std::endl;
            UTL_ReportError(UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }
        break;
    case UTL_VI_SEQUENCE_END_TASK:
        if (UTL_DataSeqManager::getInstance().IsSeqRecording())
        {
            stringstream msg;
            msg << UTL_PHX_HWTYPE_AT1x << ": Property not supported in bus sequences." << std::endl
                << "Property: End Sequence Task" << std::endl;
            UTL_ReportError(UTL_ERR_INVALID_SETUP, msg.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }
        break;
    default:
        return (false);
    }
    return (true);
}

// ---------------------------------------------------------------------------

void AT1x_PR_SEQUENCE_CONTROL::Write (const utl_IPinML& iPins, const UTL_GENERIC_STRUCT& value)
{
    UTL_VI_SLMS_SEQUENCE_STRUCT& st = (UTL_VI_SLMS_SEQUENCE_STRUCT&)value;
    switch (st.Task) {
    case UTL_VI_SEQUENCE_START_TASK:
        {
            if (pAT1xSLMSMgr-> startSequence (st.Sequence, iPins) == false)
                st.SetErrorStatus(true);
            else {
                prLastExecutedSequence->SetCache(iPins, StringM1D(iPins.GetNumPins(),st.Sequence->GetName()));
                // update vforce for single shot query as at the end of sequence execution, vforce = 0
                AT1xSLMSSequence *seq = pAT1xSLMSMgr->findSequence(st.Sequence->GetName());
                UTL_PROPERTY_PINBASE_INDEXER const &indexerBoard(prVForce->GetIndexer());
                for (Core::SlotRsrcIter slotIter(iPins.GetFilteredTesterBusResource()); !slotIter.atEnd(); ++slotIter) {
                    utl_IPinML slotPins(iPins);
                    int instanceBoard = indexerBoard.GetPinInstance(*(slotPins.Begin()));
                    // update per-board cache
                    prVForce->SetCache (instanceBoard, seq->getLastForceV());
                    prVForceRange->SetCache(instanceBoard, (seq->getLastForceV() > at1xEpsilon) ? MAX_VFORCE_RANGE : MIN_VFORCE_RANGE);                                                       
                }
            }
        }
        break;
    case UTL_VI_SEQUENCE_STOP_TASK:
        pAT1xSLMSMgr->stopSequence(iPins);
        break;
    case UTL_VI_SEQUENCE_DELETE_TASK:
        pAT1xSLMSMgr->deleteSequence (st.Sequence->GetName());
        break;
    case UTL_VI_SEQUENCE_END_TASK:
        {
            // Validate the sequence, Create sequence entries and load to hardware
            if (pAT1xSLMSMgr->endSequence (st.Sequence, iPins) == false)
                st.SetErrorStatus(true);
        }
        break;
    default:
        break; // should never reach here thanks to Validate
    }
} // VI_PR_SEQUENCE_CONTROL::Write ()



//********************************************************************

// constructor creates single object
AT1x_DRIVER::AT1x_DRIVER() :
    UTL_DRIVER(DRIVER_NAME, "vi", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // register all supported hardware types
    hwTypeAT1x = RegisterHardwareType(UTL_PHX_HWTYPE_AT1x);
}

AT1x_DRIVER::~AT1x_DRIVER()
{
    // intentionally left blank
}

void AT1x_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;

    // BoardIDs is defined in the driver base class.
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_PHX_BOARD_NAME_AT1x);
}

utl_HWAttr &AT1x_DRIVER::GetAT1xHWAttrFilter()
{
    static utl_HWAttr at1xFilter;
    if (at1xFilter.GetNumHWTypes() == 0) {
        at1xFilter.Add(hwTypeAT1x);
        at1xFilter.DisableInvalidPins();
    }
    return at1xFilter;
}

void AT1x_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
    // determine tester type
    // must be done only after board inventory in UTLDriverManager::bootTP()
    const std::string &testerType(Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty())
        return; // no tester type found (when no user_config)

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int maxChannels(translator.getMaxPhysicalSlotsPerCage() * MAX_RESOURCES_PER_BOARD);

    if (UTL_DRIVER_MODE_RUNTIME == mode) {
        // Register the resource descriptor:
        at1xResourceDesc = new UTL_RESOURCE_ANALOG_DESCRIPTOR(UTL_PHX_HWTYPE_AT1x, MAX_RESOURCES_PER_BOARD, 1, RESOURCE_CHANNEL_OFFSET, EVc_AnalogPin, PINTYPE_VI_PIN);
        UTL_RESOURCE_BOARD_INFO boardInfo;
        boardInfo.HardwareType = hwTypeAT1x;
        boardInfo.BoardName    = UTL_PHX_BOARD_NAME_AT1x;
        boardInfo.PartNumber   = "979-1697";
        boardInfo.Revision     = "";
        boardInfo.MinVariation = 0;
        boardInfo.MaxVariation = 255;
        at1xResourceDesc->AddHardwareType(hwTypeAT1x, boardInfo);
        at1xResourceDesc->SetPrefix(UTL_PHX_AT1x_NAME_PREFIX);
        RegisterResource(at1xResourceDesc);
    }

    Core::Resource rsrcsAT1x(UTL_PHX_HWTYPE_AT1x);
    indexer = new AT1xIndexer(rsrcsAT1x.getInstrTypeInfo());           // Default 64 channels per AT1x (per channel resource)
    indexerBoard = new AT1xIndexer(rsrcsAT1x.getInstrTypeInfo(), 1);   // 1 board per AT1x (used for rail)
    indexerSegments = new AT1xIndexer(rsrcsAT1x.getInstrTypeInfo(), NUM_SEGMENTS); // 4 segments per AT1x (for forceV)

    // Register Properties
    // criteria for a property to be THREAD_SAFE:
    //  - default is not thread safe
    //  - thread safe only for properties that modify hardware with (potentially) at least 2 register accesses
    // Thus not thread safe for noop props, sw only props (cache only...), one reg access props

    // register all required properties.

    // Initialization
    RegisterProperty(prInitialize = new AT1x_PR_INITIALIZE());

    // Ganging Configuration

    // Connection
    RegisterProperty(prConnectSetup = new AT1x_PR_CONNECT_SETUP());
    RegisterProperty(prConnectPath = new AT1x_PR_CONNECT_PATH(maxChannels));
    RegisterProperty(prConnectMode = new AT1x_PR_CONNECT_MODE(maxChannels));
    RegisterProperty(prLsConnectMode = new AT1x_PR_LS_CONNECT_MODE(maxChannels));
    RegisterProperty(prGateState = new AT1x_PR_GATE_STATE(maxChannels));
    RegisterProperty(prSwitchMode = new AT1x_PR_SWITCH_MODE(maxChannels));

    // Triggers
    RegisterProperty(prMeasTrigStateStart = new AT1x_PR_MEASURE_TRIGGER_STATUS_START(maxChannels));
    RegisterProperty(prMeasTrigSyncLineStart = new UTL_PROPERTY_INT_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START, UTL_PROPERTY_CACHE_ONLY,maxChannels, -1));
    RegisterProperty(prMeasTrigSyncRefStart = new UTL_PROPERTY_STRING_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_START, UTL_PROPERTY_CACHE_ONLY, maxChannels, ""));
    RegisterProperty(prTriggerSetup = new AT1x_PR_TRIGGER_CONNECT(maxChannels));

    // Clamps

    // Force
    // individual properties for Force
    RegisterProperty(prVForce = new AT1x_PR_VFORCE(maxChannels, *indexerBoard));
    RegisterProperty(prVForceRange = new AT1x_PR_VFORCE_RANGE(maxChannels, *indexerBoard));
    RegisterProperty(prForceType = new AT1x_PR_FORCE_TYPE(maxChannels, *indexerBoard));

    RegisterProperty(prForceVSetup = new AT1x_PR_FORCEV_SETUP());
    RegisterProperty(prForceISetup = new AT1x_PR_FORCEI_SETUP());

    // Measure: individual properties
    RegisterProperty(prMeasureSetup  = new AT1x_PR_MEASURE_SETUP());
    RegisterProperty(prMeasureClear  = new AT1x_PR_MEASURE_CLEAR());
    RegisterProperty(prMeasureInit = new AT1x_PR_MEASURE_INITIALIZE());
    RegisterProperty(prMeasureInvalid = new AT1x_PR_INVALID_MEASURE_VALUE(maxChannels));
    RegisterProperty(prMeasureIRange = new AT1x_PR_MEASURE_IRANGE(maxChannels));
    RegisterProperty(prMeasureType = new AT1x_PR_MEASURE_TYPE(maxChannels));
    RegisterProperty(prMeasureMode = new AT1x_PR_MEASURE_MODE(maxChannels));
    RegisterProperty(prMeasureDelay = new AT1x_PR_MEASURE_DELAY(maxChannels));
    RegisterProperty(prMeasureMethod = new AT1x_PR_MEASURE_METHOD(maxChannels));
    RegisterProperty(prMeasureFilterType = new AT1x_PR_MEASURE_FILTER_TYPE(maxChannels));
    RegisterProperty(prMeasureSample = new AT1x_PR_MEASURE_SAMPLES(maxChannels));
    RegisterProperty(prMeasureSampleAvgCount = new AT1x_PR_MEASURE_SAMPLES_AVERAGE_COUNT(maxChannels));
    RegisterProperty(prMeasTriggerDelay = new AT1x_PR_MEASURE_TRIGGER_DELAY(maxChannels));

    // Measure: structure properties
    RegisterProperty(prReadMeasureSamples = new AT1x_PR_READ_MEASURE_SAMPLES());
    RegisterProperty(prReadMeasureAverage = new AT1x_PR_READ_MEASURE_AVERAGE(maxChannels));
    RegisterProperty(prReadMeasureCount = new AT1x_PR_READ_MEASURE_COUNT(maxChannels));
    RegisterProperty(prReadMeasureWaveform = new AT1x_PR_READ_MEASURE_WAVEFORM());
    RegisterProperty(prReadMeasureWaveformCount = new AT1x_PR_READ_MEASURE_WAVEFORM_COUNT(maxChannels));

    prLeakageResult = new AT1x_PR_LEAKAGE_RESULT(maxChannels);
    prLeakageCurrentResult = new AT1x_PR_LEAKAGE_CURRENT_RESULT(maxChannels);
    prLeakageVoltageResult = new AT1x_PR_LEAKAGE_VOLTAGE_RESULT(maxChannels);
    prLeakageTimeResult = new AT1x_PR_LEAKAGE_TIME_RESULT(maxChannels);
    prPeekCurrentResult = new AT1x_PR_PEEK_CURRENT_RESULT(maxChannels);
    prPeekVoltageResult = new AT1x_PR_PEEK_VOLTAGE_RESULT(maxChannels);
    prPeekTimeResult = new AT1x_PR_PEEK_TIME_RESULT(maxChannels);

    RegisterProperty(prReadLeakageResult = new AT1x_PR_READ_LEAKAGE_RESULT());

    // Ripple (Modulation)

    // Ammeter and Load Compensation

    // Waveform

    // Transient Detect
    RegisterProperty(prTransientDetectMode = new AT1x_PR_TRANSIENTDETECT_MODE(maxChannels));
    RegisterProperty(prTransientDetectType = new AT1x_PR_TRANSIENTDETECT_TYPE(maxChannels));
    RegisterProperty(prTransientDetectHiLim = new AT1x_PR_TRANSIENTDETECT_HILIM(maxChannels));
    RegisterProperty(prTransientDetectLoLim = new AT1x_PR_TRANSIENTDETECT_LOLIM(maxChannels));
    RegisterProperty(new AT1x_PR_TRANSIENTDETECT_ENABLE(maxChannels));
    RegisterProperty(prTransientDetectVoltage = new AT1x_PR_TRANSIENTDETECT_VOLTAGE_LIMIT(maxChannels));
    RegisterProperty(prTransientDetectSetup = new AT1x_PR_TRANSIENTDETECT_SETUP());

    // Sequence Definition:
    // Sequence Control:
    // NOTE::: We dont want to have multithread safe handle by property (loadSequence will handle multi thread using bee/beehive method
    RegisterProperty(prSequenceCntrl = new AT1x_PR_SEQUENCE_CONTROL());

    // Miscellaneous Instructions
    RegisterProperty(prAlarmStatus = new AT1x_PR_ALARM_STATUS(maxChannels));
    RegisterProperty(prTimeout = new AT1x_PR_TIMEOUT());
    RegisterProperty(prWait    = new AT1x_PR_WAIT(maxChannels));
    RegisterProperty(prRailMax = new AT1x_PR_VRAIL_MAX(maxChannels, *indexerBoard));
    RegisterProperty(prRailMin = new AT1x_PR_VRAIL_MIN(maxChannels, *indexerBoard));
    RegisterProperty(prAccuracy = new AT1x_PR_ACCURACY(maxChannels));
    RegisterProperty(prRailSetup = new AT1x_PR_RAILSV_SETUP());
    RegisterProperty(prRailMode = new AT1x_PR_RAILS_MODE(maxChannels, *indexerBoard));
    RegisterProperty(prOutputResistance = new AT1x_PR_READ_OUTPUT_RESISTANCE(maxChannels));

    // Levels object and pin type support

    // Local
    prLastExecutedSequence = new UTL_PROPERTY_STRING_PM1D(0, UTL_PROPERTY_CACHE_ONLY, maxChannels, "");
    prLastSingleShotMeasure = new UTL_PROPERTY_FLOAT_PM1D(0, UTL_PROPERTY_CACHE_ONLY, maxChannels, UTL_FAIL_VALUE);

    propMgr = GetPropertyManager();
    pAT1xSLMSMgr = AT1xSLMSSequenceMgr::getInstance();

    // register the GDT instrument for the hardware type
    RegisterGDTInstrument(new AT1x_GDT_Instrument(*propMgr, hwTypeAT1x));
}


void AT1x_DRIVER::SetDUTSafeMode(bool enable)
{
    // use tester loadedSites for the duration of this scope
    LTXC::Core::SiteHelper siteHelper(Core::ResourceManager::Reference().getLoadedSites());
    utl_IPinML iPins(UTL_GetInternalPinML(UTL::TestProg.GetActiveAdapterboard().GetPinList()));
    if (iPins.Valid()) {
        iPins.SetFilter(GetAT1xHWAttrFilter());
        const LTXC::Core::Resource& allRsrcs = iPins.GetFilteredTesterBusResource();
        LTXC::Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
        unsigned int regValue = SW_DUT_CONNECT_DUT_SAFE_WE;
        if (enable) {
            regValue |= SW_DUT_CONNECT_DUT_SAFE;
        }
        for (LTXC::Core::SegmentRsrcIter segItr(allRsrcs); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            reg.write(SW_DUT_CONNECT, regValue);
        }
    }
}

void AT1x_DRIVER::init()
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::Resource const allAT1x(UTL_PHX_HWTYPE_AT1x);
    if (allAT1x.any()) 
    {
        // Disable all AT1x resources from VI, TD subsystems and Enable DUTSAFE for all AT1x resources
        unsigned int enableDUTSafeRegValue = SW_DUT_CONNECT_DUT_SAFE_WE | SW_DUT_CONNECT_DUT_SAFE;
        static std::string statusBusy("SW_BUSY");

        for (LTXC::Core::SegmentRsrcIter segItr(allAT1x); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            reg.write(SW_DUT_CONNECT, SW_DUT_CONNECT_VI_BDMS_WE | SW_DUT_CONNECT_VI_TRANSIENT_WE | enableDUTSafeRegValue);
            Core::HwStatus::ItemPtr busy(reg.getStatusItem(statusBusy));
            Core::HwStatus::TagPtr tag(reg.getTag(0));
            tag->append(Core::HwStatus::Event(busy, Core::HwStatus::IsClear), AT1x_US_TIMEOUT);   // wait in us
            hwc.usDelay() |= tag.get();
        }
        // Note that DUTSafe is not part of RelayControl cache, so don't care about reset all cache
        RelayControl::getInstance()->InitializeAllCache(RelayControl::getInstance()->GetInitValue());
        // initialize all property cache to match the hardware
        for (int idx = GetPropertiesNum(); --idx >= 0;) {
            if (GetProperty(idx))
                GetProperty(idx)->InitializeCache();
        }
        // Initialize Hardware for remaining registers
        if (prInitialize)  {
            Core::HWContext::ResourcePusher push(hwc, allAT1x);
            prInitialize->initHW(hwc);
        }
        // clean up connect pin/group setup 
        if (prConnectSetup)
        {
            prConnectSetup->mConnectedSlotRscMask.clear();
            prConnectSetup->mConnectedSlotRscInfo.clear();        
            prConnectSetup->mConnectedGroupChannelMask.clear();
            prConnectSetup->mConnectedChannelGroupInfo.clear();
        }
        // clear timeout resource
        AT1xSegResourceTimeout.clear();
    }
}


void AT1x_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
    switch (event) {
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
            break; // hw already inited with config fullreset
        case UTL_DRIVER_EVENT_PROGRAM_PINMAP: {
            // Disconnect all AT1x resources from BDMS, TD subsystems, and enable DUTSafe mode for all
            init();
            // Disable DUTSafe mode for all pins in new adapterboard
            SetDUTSafeMode(false);
            break;
        }
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
            break;
        // Background checking of Transient Detect alarms in automatic mode:
        //==================================================================
        case UTL_DRIVER_EVENT_TRANSIENT_DETECT: {
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
            Core::Register &reg(hwc.getRegister());
            Core::Resource const allAT1x(UTL_PHX_HWTYPE_AT1x);
            RelayControl *rlyCtrl = RelayControl::getInstance();
            for(Core::SegmentRsrcIter segIter(allAT1x); !segIter.atEnd(); ++segIter) {
                // Check if there is any resource on current segment having transient detected
                reg.setResource(segIter.getFirstResourceItem());
                unsigned int td_csr_value = reg.read(TD_CSR);
                if ((td_csr_value & TD_CSR_TRANSIENT_DETECTED) == 0)
                    continue; // with next segment
                for (Core::RsrcItemIter rsrciter(*segIter); !rsrciter.atEnd(); ++rsrciter) {
                    int instance = rsrciter.getInstrRelativeId();
                    // if Transient Detect enabled
                    if (rlyCtrl->GetCache(instance) & SUBSYS_TRANSIENT) {
                        reg.setResource(*rsrciter);
                        unsigned int transientState = reg.read(TD_TRANSIENT);
                        // if detect
                        if ( transientState & TD_TRANSIENT_TRANSIENT_DETECTED) {
                            reg.write(TD_TRANSIENT, TD_TRANSIENT_TRANSIENT_DETECTED); // clear the TD alarm

                            // print message of Transient Detect alarms
                            FlowNode activeFlowNode = RunTime.GetActiveFlowNode();
                            UTL::TestGroup activeTest = RunTime.GetActiveTest();

                            StringS FlowNodeName = activeFlowNode.GetName();
                            StringS TestGroupName = activeTest.GetName();
                            StringS TestBlockName = RunTime.GetActiveTestBlockName();
                            const char *pin_name = at1xResourceDesc->GetResourceNameFromInstance(instance);

                            std::cout << "*** Transient Detect Alarm in " << UTL_PHX_HWTYPE_AT1x << "***  Flow Node: " << FlowNodeName
                                      << " , Test Group: " << TestGroupName
                                      << " , Test Block: " << TestBlockName
                                      << " >>> Pin: " << pin_name << "  "
                                      << (((transientState & TD_TRANSIENT_DETECT_MODE) >> TD_TRANSIENT_DETECT_MODE_OFFSET) ? "Low alarm bit set" : "High alarm bit set")
                                      << std::endl;
                        }
                    }
                }
            }
            break;
        }
        case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
            SetDUTSafeMode(false);
            break;
        case UTL_DRIVER_EVENT_END_OF_TEST:   // = EOT
            SetDUTSafeMode(true);
            break;
        case UTL_DRIVER_MESSAGE_SYNCBUS_FREE:
            // Following is a hack to call the internal objects of plug-in drivers from unit test
            // It needs to be replaced with better solution of calling driver internal data structures from unit test infrastructure
            if (LtxSoftwareUnitTest) {
                AT1xAllocator::Instance()->DebugDump(stdout, 1);
                AT1xSLMSSequenceMgr::getInstance()->debugDump(stdout, 0);
            }
            break;
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
        case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
        case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:
        case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:
        case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:
        case UTL_DRIVER_EVENT_POST_INITIALIZE:
        default:
            break;
    }
}


