/*************************************************************************\
* (c) Copyright 2002-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// ***************************************************************************** 
// MP_digital_flags.cpp
// This is the physical driver for the flags syntax of the MP digital type. 
// ***************************************************************************** 

#include "mp_digital.h"
#include "dev/UTLDigitalSupport.h"
#include "UTL_CosmosExceptions.h"
#include "support_lib/mp_digital/burst_support/MP_PatHwAccess.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SiteRsrcIter.h"
#include "dev/UTLPatSetupSupport.h"  // for UTLDigitalSetupSupport
#include "UnisonDriver.h"

//#define DEBUG_PRINT 1

using namespace LTXC;
using namespace UTL;

namespace {

};

static UTL_PROPERTY_MANAGER *pMan = NULL;

// ***************************************************************************** 
// general service

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool CO, bool WCC, bool RND)
{
    int ret = UTL_PROPERTY_WITHOUT_GLOBAL_SS;
    if (RD == false)
        ret |= UTL_PROPERTY_WITHOUT_READ;
    if (WR == false)
        ret |= UTL_PROPERTY_WITHOUT_WRITE;
    if (VL == false)
        ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
    if (CO)
    {
        if ((RD != false) || (WR != false))
        {
            std::cout << "error!! with RD = " << RD << ", WR = " << WR << ", CO = " << CO << std::endl;
        }
        ret |= UTL_PROPERTY_CACHE_ONLY;
    }
    else if (DC)
        ret |= UTL_PROPERTY_WITHOUT_CACHE;
    if (WCC)
        ret |= UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS;


    if (RND)
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                                                "The Round property method is no longer supported.",
                                                NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}


// ***************************************************************************** 
// Properties classes
// ***************************************************************************** 


// ***************************************************************************** 

class MP_FL_GEXEC : public UTL_PROPERTY_STRUCT
{
public:
    MP_FL_GEXEC () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_FL_GEXEC, 
                        GetUsageFlags(true, false, false, true, false, false, false) )
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
};

// ReadCounter (Counter, SimulatedValue)
void MP_FL_GEXEC::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_RD_COUNTER_STRUCT* pValue((UTL_RD_COUNTER_STRUCT*)&value);
    UnsignedM& dtValueM = pValue->ValueM;

    // get digital setup pins of my instrument type
    UTLDigitalSetupSupport setupSupport(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    UTLDigitalSlice ref_slice = setupSupport.GetReferenceSlice();
    const PinML pins = setupSupport.GetPins(ref_slice);
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    iPins.SetFilter(MP_DIGITAL_DRIVER::GetHwAttrFilter());

    MP_PatSeqHwAccess pAcc;
    Core::Register &reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());

    switch(pValue->Counter)
    {
        case DIGITAL_CYCLE_COUNTER:
        {
            for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1) {
                utl_IPinMLIter iter = iPins.Begin(*si1);
                if (!iter.End()) {
                    // return the total cycle count from the instrument containing the first pin of my type on this site
                    reg.setResource( (*iter).GetTesterBusResourceItem() );
                    unsigned count = pAcc.getTotalCycleCount( reg );
                    dtValueM[*si1] = count;
                }
            }
        }
        break;
        case DIGITAL_INHIBIT_CYCLE_COUNTER:
        {
            for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1) {
                utl_IPinMLIter iter = iPins.Begin(*si1);
                if (!iter.End()) {
                    // return the inhibited cycle count from the instrument containing the first pin
                    // of my type on this site
                    reg.setResource( (*iter).GetTesterBusResourceItem() );
                    unsigned count = pAcc.getInhibitedCycleCount( reg );
                    dtValueM[*si1] = count;
                }
            }
        }
        break;
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "MP: ReadCounter(counter): Invalid counter type.",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
        break;
        }
}

// ***************************************************************************** 
// Properties classes
// ***************************************************************************** 

// ***************************************************************************** 

class MP_FL_FVAL : public UTL_PROPERTY_STRUCT
{
public:
    MP_FL_FVAL () : UTL_PROPERTY_STRUCT(        
                        DIGITAL_PR_DT_FL_FVAL, 
                        GetUsageFlags(true, true, false, true, false, false, false) )
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
    void Write(const UTL_GENERIC_STRUCT & value);
};

// ReadFlag(Flag)
void MP_FL_FVAL::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_FLAG_STRUCT& st = (UTL_FLAG_STRUCT&) value;
    UTL_DT_RD_FLAG_STRUCT& dt_res = st.GetResultStruct(MP_DIGITAL_DRIVER::GetDriver());
    DigitalFlagS Flag = st.GetFlag();
    BoolM& dtValue = dt_res.Value; // Update the dtValue in rest of the code

    int flagNum = 0;
    switch (Flag) {
        case DIGITAL_FLAG_CPU:  flagNum = 4; break;
        case DIGITAL_FLAG_F1:   flagNum = 5; break;
        case DIGITAL_FLAG_F2:   flagNum = 6; break;
        case DIGITAL_FLAG_F3:   flagNum = 7; break;
        case DIGITAL_FLAG_FAIL: flagNum = -1; break;
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "MP: ReadFlag(Flag): Invalid flag type.");
            return;
    }

    UTLDigitalSetupSupport setupSupport(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    try {
        // get digital setup pins of my instrument type
        const PinML pins = (Flag == DIGITAL_FLAG_FAIL) ? setupSupport.GetPatternPins() : setupSupport.GetPins(setupSupport.GetReferenceSlice());
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.SetFilter(MP_DIGITAL_DRIVER::GetHwAttrFilter());

        MP_PatSeqHwAccess pAcc;
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::ResourceManager &rmgr(Core::ResourceManager::Reference());                         
        Core::Register &reg(hwc.getRegister());
        if (flagNum >= 0) {
            for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1) {
                utl_IPinMLIter pIter = iPins.Begin(*si1);
                Core::Resource siteRsrcs(rmgr.getResourceId((*pIter).GetTesterBusResourceItem().getRsrcNum()));
                reg.setResource(siteRsrcs.getFirstResourceItem());
                // only get value of the 1st resource in the segment for the site
                dtValue[*si1] = pAcc.getSeqFlag( reg, flagNum );
            }
        }
        else {
            const Core::Resource &mpRsrcs(iPins.GetFilteredTesterBusResource());
            Cosmos::BitMask failRsrcs;
            for (Core::SegmentRsrcIter segItr(mpRsrcs); !segItr.atEnd(); ++segItr) {
                if (segItr->siteAny()) {
                    // Need to read 3 fail flag words per instrument
                    for (int i = 0; i < 3; i++) {      
                        int rsrcOffset = segItr.getIterId() + i * 32;
                        Core::Resource rsrc(rmgr.getResourceId(rsrcOffset));
                        reg.setResource(rsrc.getFirstResourceItem());
                        unsigned int failFlags = pAcc.getPinFailFlags(reg);
                        failRsrcs.insert(rsrcOffset, failFlags);
                    }
                }
            }
            // walk sites and set per-site result based on failing resources
            for (Core::SiteRsrcIter siteItr(mpRsrcs); !siteItr.atEnd(); ++siteItr) {
                SITE site = (UTL::SITE) (siteItr.getSiteId());
                if (site == NO_SITES) continue; // Skip the bad site
                if (failRsrcs.hasIntersect(siteItr.getCurrIterMask())) {
                    dtValue[site] = true;
                }
            }
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// SetFlag(Flag, Value)
void MP_FL_FVAL::Write(const UTL_GENERIC_STRUCT & value)
{
    SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
    UTL_FLAG_STRUCT& st = (UTL_FLAG_STRUCT &) value;
    UTL_DT_RD_FLAG_STRUCT& dt_res = st.GetResultStruct(MP_DIGITAL_DRIVER::GetDriver());
    DigitalFlagS Flag = st.GetFlag();
    BoolM dtData = st.GetData();

    int flagNum = -1;
    switch (Flag) {
        case DIGITAL_FLAG_CPU:  flagNum = 4; break;
        case DIGITAL_FLAG_F1:   flagNum = 5; break;
        case DIGITAL_FLAG_F2:   flagNum = 6; break;
        case DIGITAL_FLAG_F3:   flagNum = 7; break;
        default: // can't happen because validate error checks
            break;
    }

    UTLDigitalSetupSupport setupSupport(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    UTLDigitalSliceIter slice_iter(setupSupport);
    for (slice_iter.Begin(MP_DIGITAL_DRIVER::GetHwAttrFilter()); !slice_iter.End(); ++slice_iter) {
        // get pins of my instrument type
        const PinML pins = setupSupport.GetPins(*slice_iter);
        if (pins.GetNumPins() < 1)
            continue;
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.SetFilter( MP_DIGITAL_DRIVER::GetHwAttrFilter() );
    
        const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    
        MP_PatSeqHwAccess pAcc;
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
    
        for ( Core::SegmentRsrcIter segItr( groupRsrc ); !segItr.atEnd(); ++segItr ) {
            reg.setRegisterBus(segItr.getRegisterBus());
            if (flagNum >= 0) {
                pAcc.setSeqFlag( reg, flagNum, dtData[*(ActiveSites.Begin())] );
                hwc.usDelay() |= reg.getTag(0).get(); // Tag our write to the context.
            }
        }
    }
}

// ***************************************************************************** 

class MP_FL_EXEC : public UTL_PROPERTY_STRUCT_PINML
{
public:
    MP_FL_EXEC () : UTL_PROPERTY_STRUCT_PINML(        
                        DIGITAL_PR_DT_FL_EXEC, 
                        GetUsageFlags(true, false, false, true, false, false, false) )
    {
    }

    void Read(const utl_IPinML& iPins,UTL_GENERIC_STRUCT & value);
};

// ReadFlag (Pins, Flag)
void MP_FL_EXEC::Read(const utl_IPinML& iPins, UTL_GENERIC_STRUCT & value)
{
    UTL_DigitalFlagStruct* pValue((UTL_DigitalFlagStruct*) &value);
    DigitalFlagS Flag = pValue->Flag;

    if (Flag != DIGITAL_FLAG_FAIL) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "MP: ReadFlag(Pins, Flag): Invalid flag type.");
        return;
    }

    utl_IPinML tmpIPins = iPins; // remove this if global driver not passing by reference
    tmpIPins.SetFilter( MP_DIGITAL_DRIVER::GetHwAttrFilter() );

    MP_PatSeqHwAccess pAcc;
    Core::Register &reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());

    for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1) {
        for (utl_IPinMLIter iter = tmpIPins.Begin(*si1); !iter.End(); ++iter) {
            int pin = (*iter).GetPinIndex();
            reg.setResource( (*iter).GetTesterBusResourceItem() );
            unsigned int count = pAcc.getPinFailCount(reg);
            pValue->ValueBoolM1D[*si1][pin] = (count != 0);
        }
   }
}

// *****************************************************************************

class MP_FL_WVAL : public UTL_PROPERTY_STRUCT
{
public:
    MP_FL_WVAL () : UTL_PROPERTY_STRUCT(        
                        DIGITAL_PR_DT_FL_WVAL, 
                        GetUsageFlags(true, false, false, true, false, false, false) )
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
};

// WaitForFlag(Flag, Value)
void MP_FL_WVAL::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_WAIT_FLAG_STRUCT& dt_st = (UTL_WAIT_FLAG_STRUCT&) value;
    DigitalFlagS Flag = dt_st.GetFlag();
    const LTXC::Cosmos::CpuTickTime &startTime = dt_st.GetStartTime();
    UTL_DT_WAIT_FLAG_STRUCT& dt_res = dt_st.GetResultStruct(MP_DIGITAL_DRIVER::GetDriver());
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
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "MP: WaitForFlag(Flag, Value): Invalid flag type.");
            return;
    }

    dtValue = true;
    try {

        // get digital setup pins of my instrument type
        UTLDigitalSetupSupport setup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(!setup.Valid()) return;
        const PinML pins = setup.GetPatternPins();
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.SetFilter( MP_DIGITAL_DRIVER::GetHwAttrFilter() );

        MP_PatSeqHwAccess pAcc;
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::ResourceManager &rmgr(Core::ResourceManager::Reference());                         
        Core::Register &reg(hwc.getRegister());

        while (true) {
            // Loop through active sites. FLAG registers are one instance per
            // MP board.  This iterator selects one pin per board from the pin
            // (resource) list.
            for (UTL::SiteIter siteItr = UTL::ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                utl_IPinMLIter pIter = iPins.Begin(*siteItr);
                Core::Resource siteRsrcs(rmgr.getResourceId((*pIter).GetTesterBusResourceItem().getRsrcNum()));
                reg.setResource(siteRsrcs.getFirstResourceItem());
                if ( pAcc.getSeqFlag(reg, flagNum) == dtData[*siteItr] ) {
                    dtValue[*siteItr] = false;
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
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
}

// *****************************************************************************

class MP_FL_PCNTR : public UTL_PROPERTY_STRUCT_PINML
{
public:
    MP_FL_PCNTR () : UTL_PROPERTY_STRUCT_PINML(        
                        DIGITAL_PR_DT_FL_PCNTR, 
                        GetUsageFlags(true, false, false, true, false, false, false) )
    {
    }

    void Read(const utl_IPinML& iPins, UTL_GENERIC_STRUCT & value);
};

// ReadCounter (Pins, Counter, SimulatedValue) 
void MP_FL_PCNTR::Read(const utl_IPinML& iPins, UTL_GENERIC_STRUCT & value)
{
    UTL_DigitalFlagStruct* pValue((UTL_DigitalFlagStruct*) &value);
    DigitalCounterS Counter = pValue->Counter;

    utl_IPinML tmpIPins = iPins; // remove this if global driver not passing by reference
    tmpIPins.SetFilter( MP_DIGITAL_DRIVER::GetHwAttrFilter() );

    MP_PatSeqHwAccess pAcc;
    Core::Register &reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());

    switch(Counter)
    {
        case DIGITAL_CYCLE_COUNTER:
        {
            utl_IPinMLIter piter;
            utl_IRWUnsignedM1DIter diter(pValue->ValueM1D, piter);
            for (piter = tmpIPins.Begin(); !piter.End(); piter++) {
                reg.setResource( (*piter).GetTesterBusResourceItem() );
                unsigned count = pAcc.getTotalCycleCount(reg);
                (*diter) = count;
            }
        }
        break;

        case DIGITAL_FAIL_COUNTER:
        {
          for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1) {
            for ( utl_IPinMLIter iter = tmpIPins.Begin(*si1); !iter.End(); ++iter ) {
                int pin = (*iter).GetPinIndex();
                reg.setResource( (*iter).GetTesterBusResourceItem() );
                unsigned int count = pAcc.getPinFailCount(reg);
                pValue->ValueM1D[*si1][pin] = count;
            }
          }
          break;
        }
        default:
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "MP: ReadCounter(pins, counter): Invalid counter type",
                           NO_SITES, UTL_VOID, __FILE__, __LINE__ );
          break;
    }
}

// ***************************************************************************** 

void MP_DIGITAL_DRIVER::InitializeFlags()
{
    pMan = GetPropertyManager();

    RegisterProperty (new MP_FL_GEXEC ());
    RegisterProperty (new MP_FL_FVAL ());
    RegisterProperty (new MP_FL_EXEC ());
    RegisterProperty (new MP_FL_WVAL ());
    RegisterProperty (new MP_FL_PCNTR ());
}

