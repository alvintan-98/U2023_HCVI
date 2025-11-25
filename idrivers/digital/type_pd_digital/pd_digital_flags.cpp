// *******************************************************************************
// This is the physical driver for the Flags and Counter APIs for PD3x instrument.
// *******************************************************************************

#include <UnisonDriver.h>
#include <dev/UTLDigitalSupport.h>
#include "dev/UTLPatSetupSupport.h" // for UTLDigitalSetupSupport
#include "UTL_CosmosExceptions.h"

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SiteHelper.h"
#include "testerbus/resource/SiteRsrcIter.h"

#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include <config/phx_pd3x/PD3xGlobals.h>
#include "pd_digital.h"

using LTXC::Cosmos::MicroSecDelay;
using namespace LTXC;
using namespace UTL;
using namespace LTXC::PHX_PD3x::SEG1::PD3;

namespace
{
    UTL_PROPERTY_MANAGER *pMan = NULL;

    const unsigned int  maxFlagNum = 7;

    // Returns pin fail count for resources in the given Register.  If multiple resources (pins) are
    // specified in the Register resources, a broadcast read will be performed, where the read of
    // multiple resources are OR-ed together.  Only pins on a single sequencer can be OR-ed together
    // in this manner.
    unsigned int getPinFailCount(Core::HWContext &hwc)
    {
        // Get will only have one segment resource in the context; Caller will be responsible for filling this info
        Core::Register &reg(hwc.getRegister());
        const Core::ResourceItem &ritem(hwc.getResource().getFirstResourceItem());
        if (ritem.getMask().empty()) return 0;  
        reg.setResource(ritem);
        return reg.read(PFC_FAIL_CNTA);
    }

    // Set sequencer flag.  After the set operation, a resume trigger must be issued by the system global driver
    // to cause the set to take effect synchronously across all sequencers.  Throws exception if flagNum > 7.
    void setSeqFlag(Core::HWContext &hwc, unsigned int flagNum, bool state)
    {

#if PARAM_CHECK
    if (flagNum > maxFlagNum)
    {
        std::stringstream detail;
        detail << "flagNum > " << maxFlagNum;
        const char *pdHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_PD3x));
        std::stringstream errMsg;
        errMsg << pdHWType << "_PatSeqHwAccess::setSeqFlag() invalid parameters";
        COSMOS_USER_THROW(Cosmos::OutOfBounds, errMsg.str().c_str(), detail.str());
    }
#endif

        unsigned int regReg = ((state == true) ? SEQ_STAT_FLG_SET : SEQ_STAT_FLG_CLR);
        unsigned int regVal = 1 << flagNum;
        // write to hw
        Core::Register &reg(hwc.getRegister());
        for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
            reg.setResource(segItr.getFirstResourceItem());
            reg.write(regReg, regVal);
            hwc.usDelay() |= reg.getTag(0).get(); // Tag our write to the context.
        }
    }

    // Get sequencer flag state.  Throws exception if flagNum > 7.
    bool getSeqFlag(Core::HWContext &hwc, unsigned int flagNum)
    {

#if PARAM_CHECK
    if (flagNum > maxFlagNum)
    {
        std::stringstream detail;
        detail << "flagNum > " << maxFlagNum;
        const char *pdHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_PD3x));
        std::stringstream errMsg;
        errMsg << pdHWType << "_PatSeqHwAccess::setSeqFlag() invalid parameters";
        COSMOS_USER_THROW(Cosmos::OutOfBounds, errMsg.str().c_str(), detail.str());
    }
#endif

        // Get will only have one segment resource in the context; Caller will be responsible for filling this info
        Core::Register &reg(hwc.getRegister());
        const Core::ResourceItem &ritem(hwc.getResource().getFirstResourceItem());
        if (ritem.getMask().empty()) return false;
        reg.setResource(ritem);
        return ((reg.read(SEQ_STAT_FLG) & (1 << flagNum)) != 0);
    }

} // namespace

// *****************************************************************************
// PD_FL_GEXEC
// *****************************************************************************
class PD_FL_GEXEC : public UTL_PROPERTY_STRUCT
{
public:
    PD_FL_GEXEC () : 
        UTL_PROPERTY_STRUCT( DIGITAL_PR_DT_FL_GEXEC, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                                UTL_PROPERTY_WITHOUT_CACHE |
                                                                                UTL_PROPERTY_WITHOUT_VALIDATE |
                                                                                UTL_PROPERTY_WITHOUT_WRITE) )
    {
        // Intentionally left blank
    }
    void Read(UTL_GENERIC_STRUCT & value);
};

// ReadCounter (Counter, SimulatedValue)
void PD_FL_GEXEC::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_RD_COUNTER_STRUCT* pValue((UTL_RD_COUNTER_STRUCT*)&value);
    UnsignedM& dtValueM = pValue->ValueM;
    // get digital setup pins on PD instrument type
    UTLDigitalSetupSupport setupSupport(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    UTLDigitalSlice ref_slice = setupSupport.GetReferenceSlice();
    const PinML pins = setupSupport.GetPins(ref_slice);
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    iPins.SetFilter(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
    Core::Register& reg(hwc.getRegister());

    switch (pValue->Counter)
    {
        // getTotalCycleCount = Returns total number of user cycles executed. A pattern TC_OFF / TC_ON pair will affect this count.
        case DIGITAL_CYCLE_COUNTER:
        {             
            for (UTL::SiteIter siteItr = UTL::ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                utl_IPinMLIter pinItr = iPins.Begin(*siteItr);
                if (!pinItr.End()) {
                    // return the cycle count from the instrument containing the first pin of my type on this site
                    unsigned int count = 0;
                    if (! (*pinItr).GetTesterBusResourceItem().getMask().empty()) {
                        reg.setResource(pinItr->GetTesterBusResourceItem());
                        count = reg.read(FCC_TSTCB);
                    }
                    dtValueM[*siteItr] = count;
                }
            }            
        }
        break;

        // getInhibitedCycleCount - Returns number of "inhibited" user cycles executed. A pattern TC_OFF / TC_ON pair 
        // can suppress counting for a group of vectors.
        case DIGITAL_INHIBIT_CYCLE_COUNTER:
        {
            for (UTL::SiteIter siteItr = UTL::ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                utl_IPinMLIter pinItr = iPins.Begin(*siteItr);
                if (!pinItr.End()) {
                    // return the inhibited cycle count from the instrument containing the first pin of my type on this site
                    unsigned int count = 0;
                    if (! (*pinItr).GetTesterBusResourceItem().getMask().empty()) {
                        reg.setResource(pinItr->GetTesterBusResourceItem());
                        unsigned int tester_count = reg.read(FCC_TSTCA);
                        unsigned int user_count   = reg.read(FCC_TSTCB);
                        count = tester_count - user_count;
                    }
                    dtValueM[*siteItr] = count;
                }
            }
        }
        break;

        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ReadCounter(counter): Invalid counter type.",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
        break;
    }
}

// *****************************************************************************
// PD_FL_PCNTR
// *****************************************************************************
class PD_FL_PCNTR : public UTL_PROPERTY_STRUCT_PINML
{
public:
    PD_FL_PCNTR () : 
        UTL_PROPERTY_STRUCT_PINML( DIGITAL_PR_DT_FL_PCNTR, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                                        UTL_PROPERTY_WITHOUT_CACHE |
                                                                                        UTL_PROPERTY_WITHOUT_VALIDATE |
                                                                                        UTL_PROPERTY_WITHOUT_WRITE) )
    {
        // Intentionally left blank
    }

    void Read(const utl_IPinML& iPins, UTL_GENERIC_STRUCT & value);
};

// ReadCounter (Pins, Counter, SimulatedValue) 
void PD_FL_PCNTR::Read(const utl_IPinML& iPins, UTL_GENERIC_STRUCT & value)
{
    UTL_DigitalFlagStruct* pValue((UTL_DigitalFlagStruct*) &value);
    DigitalCounterS Counter = pValue->Counter;

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::ResourceManager &rmgr(Core::ResourceManager::Reference());

    if (Counter != DIGITAL_FAIL_COUNTER) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ReadCounter(pins, counter): Invalid counter type",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__ );
        return;
    }

    for (UTL::SiteIter siteItr = UTL::ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        for ( utl_IPinMLIter pinItr = iPins.Begin(*siteItr); !pinItr.End(); ++pinItr ) {
            int pin = (*pinItr).GetPinIndex();
            Core::Resource rsrc(rmgr.getResourceId((*pinItr).GetTesterBusResourceItem().getRsrcNum()));
            Core::HWContext::ResourcePusher pushit(hwc, rsrc);
            unsigned int count = getPinFailCount(hwc);
            pValue->ValueM1D[*siteItr][pin] = count;
        }
    }
}

// *****************************************************************************
// PD_DIGITAL_DRIVER
// *****************************************************************************
class PD_FL_FVAL : public UTL_PROPERTY_STRUCT
{
public:
    PD_FL_FVAL () : 
        UTL_PROPERTY_STRUCT( DIGITAL_PR_DT_FL_FVAL, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE |
										UTL_PROPERTY_WITHOUT_VALIDATE) )
    {
        // Intentionally left blank
    }

    void Read(UTL_GENERIC_STRUCT & value);
    void Write(const UTL_GENERIC_STRUCT & value);
};

// ReadFlag(Flag)
void PD_FL_FVAL::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_FLAG_STRUCT& st = (UTL_FLAG_STRUCT&) value;
    UTL_DT_RD_FLAG_STRUCT& dt_res = st.GetResultStruct(PD_DIGITAL_DRIVER::GetDriver());
    DigitalFlagS Flag = st.GetFlag();
    BoolM& dtValue = dt_res.Value; // Update the dtValue in rest of the code
    int flagNum;
    switch (Flag) {
        case DIGITAL_FLAG_CPU:  flagNum = 4; break;
        case DIGITAL_FLAG_F1:   flagNum = 5; break;
        case DIGITAL_FLAG_F2:   flagNum = 6; break;
        case DIGITAL_FLAG_F3:   flagNum = 7; break;
        case DIGITAL_FLAG_FAIL: flagNum = -1; break;
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ReadFlag(Flag): Invalid flag type.");
            return;
    }
    UTLDigitalSetupSupport setupSupport(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    try {
        // get digital setup pins of my instrument type
        const PinML pins = (Flag == DIGITAL_FLAG_FAIL) ? setupSupport.GetPatternPins() : setupSupport.GetPins(setupSupport.GetReferenceSlice());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.SetFilter(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register& reg(hwc.getRegister());
        Core::ResourceManager &rmgr(Core::ResourceManager::Reference());                         

        if (flagNum >= 0) {
            for (UTL::SiteIter siteItr = UTL::ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                utl_IPinMLIter pinItr = iPins.Begin(*siteItr);

                Core::Resource siteRsrcs(rmgr.getResourceId((*pinItr).GetTesterBusResourceItem().getRsrcNum()));
                Core::HWContext::ResourcePusher pushit(hwc, siteRsrcs);
                // only get value of the 1st resource in the segment for the site
                dtValue[*siteItr] = getSeqFlag( hwc, flagNum ); 
            }
        }
        else { // DIGITAL_FLAG_FAIL
            const Core::Resource &pd3xRsrcs(iPins.GetFilteredTesterBusResource());
            Cosmos::BitMask failRsrcs;

            for (Core::SegmentRsrcIter segItr(pd3xRsrcs); !segItr.atEnd(); ++segItr) {
                if (segItr->siteAny()) {
                    // Need to read 3 fail flag words per segment
                    for (int i = 0; i < 3; i++) {      
                        int rsrcOffset = segItr.getIterId() + i * 32;
                        Core::Resource rsrc(rmgr.getResourceId(rsrcOffset));
                        unsigned int failFlags = 0;
                        if (!  (rmgr.getResourceId(rsrcOffset)).getMask().empty() ) {
                            reg.setResource(rsrc);
                            failFlags = reg.read(PFC_FAIL);
                        }                        
                        failRsrcs.insert(rsrcOffset, failFlags);
                    }
                }
            }

            // walk sites and set per-site result based on failing resources
            for (Core::SiteRsrcIter siteItr(pd3xRsrcs); !siteItr.atEnd(); ++siteItr) {
                SITE site = (UTL::SITE) (siteItr.getSiteId());
                if (site == NO_SITES) continue; // Skip the bad site
                if (failRsrcs.hasIntersect(siteItr.getCurrIterMask())) {
                    dtValue[site] = true;
                }
            }
        } // flagNum
    } // try
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// SetFlag(Flag, Value)
void PD_FL_FVAL::Write(const UTL_GENERIC_STRUCT & value)
{
    UTL_FLAG_STRUCT& st = (UTL_FLAG_STRUCT &) value;
    UTL_DT_RD_FLAG_STRUCT& dt_res = st.GetResultStruct(PD_DIGITAL_DRIVER::GetDriver());
    DigitalFlagS Flag = st.GetFlag();
    BoolM dtData = st.GetData();

    int flagNum = -1;
    switch (Flag) {
        case DIGITAL_FLAG_CPU:  flagNum = 4; break;
        case DIGITAL_FLAG_F1:   flagNum = 5; break;
        case DIGITAL_FLAG_F2:   flagNum = 6; break;
        case DIGITAL_FLAG_F3:   flagNum = 7; break;
        default: // checked by generic layer
            break;
    }
    if (flagNum < 0) return;

    try {
        LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        UTLDigitalSetupSupport setupSupport(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(!setupSupport.Valid()) 
            return;

        bool hasHardwareMultisite(setupSupport.HasHardwareMultisite());
        UTLDigitalSliceIter sliceIter(setupSupport.GetDigitalSliceIter());
        bool flagState = dtData[*ActiveSites.Begin()]; // used for non multisite version
        for (sliceIter.Begin(PD_DIGITAL_DRIVER::GetPDHWAttrFilter()); !sliceIter.End(); ++sliceIter) {
            const PinML pins = setupSupport.GetPins(*sliceIter);
            if (pins.GetNumPins() < 1)
                continue;

            utl_IPinML iPins = UTL_GetInternalPinML(pins);
            iPins.SetFilter(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());
            const Core::Resource &pd3xRsrcs(iPins.GetFilteredTesterBusResource());
            if (pd3xRsrcs.empty())
                continue;

            Core::HWContext::ResourcePusher pushit(hwc, pd3xRsrcs );
            Core::Register& reg(hwc.getRegister());
            LTXC::Core::SiteHelper siteHelper;

            if (hasHardwareMultisite) {
                Cosmos::BitMask actSite;
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    actSite.clear();
                    actSite += *siteItr;
                    siteHelper.changeSites(actSite);
                    flagState = dtData[*siteItr];
                    setSeqFlag( hwc, flagNum, flagState );
                } // siteItr
            }
            else {
                siteHelper.changeSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());
                setSeqFlag( hwc, flagNum, flagState );
            }
        } // for sliceIter
    } // try
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// *****************************************************************************
// PD_FL_EXEC
// *****************************************************************************

class PD_FL_EXEC : public UTL_PROPERTY_STRUCT_PINML
{
public:
    PD_FL_EXEC () : 
        UTL_PROPERTY_STRUCT_PINML( DIGITAL_PR_DT_FL_EXEC, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                                    UTL_PROPERTY_WITHOUT_CACHE |
                                                                                    UTL_PROPERTY_WITHOUT_VALIDATE |
                                                                                    UTL_PROPERTY_WITHOUT_WRITE) )
    {
        // Intentionally left blank
    }

    void Read(const utl_IPinML &iPins, UTL_GENERIC_STRUCT & value);
};

// ReadFlag (Pins, Flag)
void PD_FL_EXEC::Read(const utl_IPinML& iPins, UTL_GENERIC_STRUCT & value)
{
    UTL_DigitalFlagStruct* pValue((UTL_DigitalFlagStruct*) &value);
    DigitalFlagS Flag = pValue->Flag;
    if ( Flag != DIGITAL_FLAG_FAIL) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ReadFlag(Pins, Flag): Invalid flag type.");
            return;
    }

    // filter pins to PD pins
    utl_IPinML tmpIPins = iPins; // remove this if global driver not passing by reference
    tmpIPins.SetFilter(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::ResourceManager &rmgr(Core::ResourceManager::Reference());

    for (UTL::SiteIter siteItr = UTL::ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        for (utl_IPinMLIter pinItr = tmpIPins.Begin(*siteItr); !pinItr.End(); ++pinItr) {
            int pin = (*pinItr).GetPinIndex();
            Core::Resource rsrc(rmgr.getResourceId((*pinItr).GetTesterBusResourceItem().getRsrcNum()));
            Core::HWContext::ResourcePusher pushit(hwc, rsrc);
            unsigned int count = getPinFailCount(hwc);
            pValue->ValueBoolM1D[*siteItr][pin] = (count != 0);
        }
    }
}

// *****************************************************************************
// PD_FL_WVAL
// *****************************************************************************
class PD_FL_WVAL : public UTL_PROPERTY_STRUCT
{
public:
    PD_FL_WVAL () : 
        UTL_PROPERTY_STRUCT( DIGITAL_PR_DT_FL_WVAL, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                                UTL_PROPERTY_WITHOUT_CACHE |
                                                                                UTL_PROPERTY_WITHOUT_VALIDATE |
                                                                                UTL_PROPERTY_WITHOUT_WRITE) )
    {
        // Intentionally left blank
    }

    void Read(UTL_GENERIC_STRUCT & value);
};

// WaitForFlag(Flag, Value)
void PD_FL_WVAL::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_WAIT_FLAG_STRUCT& dt_st = (UTL_WAIT_FLAG_STRUCT&) value;
    DigitalFlagS Flag = dt_st.GetFlag();
    UTL_DT_WAIT_FLAG_STRUCT& dt_res = dt_st.GetResultStruct(PD_DIGITAL_DRIVER::GetDriver());
    BoolM& dtValue = dt_res.Result;
    const BoolM& dtData = dt_st.GetFlagData();
  
    FloatS Timeout;
    pMan->GetProperty(DIGITAL_PR_TIMEOUT, Timeout);

    int flagNum;
    switch (Flag) {
        case DIGITAL_FLAG_CPU:  flagNum = 4; break;
        case DIGITAL_FLAG_F1:   flagNum = 5; break;
        case DIGITAL_FLAG_F2:   flagNum = 6; break;
        case DIGITAL_FLAG_F3:   flagNum = 7; break;
        default: // checked by generic layer
            return;
    }

    const LTXC::Cosmos::CpuTickTime &startTime = dt_st.GetStartTime();
    dtValue = true;

    try {
        // get digital setup pins of my instrument type
        UTLDigitalSetupSupport setup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(!setup.Valid()) return;
        const PinML pins = setup.GetPatternPins();
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.SetFilter(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
        while (true) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                utl_IPinMLIter iter = iPins.Begin(*siteItr);
                if (!iter.End()) {
                    Core::Resource rsrc(rmgr.getResourceId((*iter).GetTesterBusResourceItem().getRsrcNum()));
                    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
                    if (dtValue[*siteItr]) {
                        if ( getSeqFlag(hwc, flagNum) == dtData[*siteItr] )
                            dtValue[*siteItr] = false;
                    }
                }
            }
            if(UTL_PROPERTY_MANAGER::GetSimulation () == true) {
                dtValue = false;
                return;
            }
            if (dtValue == false)
                return;

            double elapsedTime = LTXC::Cosmos::CpuTickTime().time(startTime);
            if (elapsedTime >= Timeout)
                // timeout occurred - exit leaving return value 'true' for all sites still waiting
                return;

            UTL_DRIVER::CheckForReset();
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}


// *****************************************************************************
// PD_DIGITAL_DRIVER
// *****************************************************************************

void PD_DIGITAL_DRIVER::InitializeFlags()
{
    pMan = GetPropertyManager();

    RegisterProperty (new PD_FL_GEXEC ());
    RegisterProperty (new PD_FL_PCNTR ());

    RegisterProperty (new PD_FL_FVAL ());
    RegisterProperty (new PD_FL_EXEC ());
    RegisterProperty (new PD_FL_WVAL ());
}
