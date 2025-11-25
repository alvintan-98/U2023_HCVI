/*************************************************************************\
* (c) Copyright 2002-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// ***************************************************************************** 
// GX_digital_flags.cpp
// This is the physical driver for the flags syntax of the MP digital type. 
// ***************************************************************************** 
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "GX1Globals.h"
#include "gx_digital.h"
#include <dev/UTLDigitalSupport.h>
#include "dev/UTLPatSetupSupport.h" // for UTLDigitalSetupSupport
#include "UTL_CosmosExceptions.h"

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SiteHelper.h"
#include "testerbus/resource/SiteRsrcIter.h"

#include <UnisonDriver.h>
#include "GX_PatHwAccess.h"

//#define DEBUG_PRINT 1
#undef DEBUG_PRINT


using LTXC::Cosmos::MicroSecDelay;
using namespace LTXC;
using namespace UTL;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace LTXC::PHX_GX1::SEG1::PE;

static UTL_PROPERTY_MANAGER *pMan = NULL;

// ***************************************************************************** 
// general service

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool CO, bool WCC, bool RND, bool SupportSequences)
{
    int ret = 0;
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
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "The Round property method is no longer supported.",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);

    if (SupportSequences == false)
        ret |= UTL_PROPERTY_WITHOUT_GLOBAL_SS;

    return UTL_PROPERTY_DESCRIPTION(ret);
}


// ***************************************************************************** 
// Properties classes
// ***************************************************************************** 


// ***************************************************************************** 

class GX_FL_GEXEC : public UTL_PROPERTY_STRUCT
{
public:
    GX_FL_GEXEC () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_FL_GEXEC, 
                        GetUsageFlags(true, false, false, true, false, false, false, false) )
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
};

// ReadCounter (Counter, SimulatedValue)
void GX_FL_GEXEC::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_RD_COUNTER_STRUCT* pValue((UTL_RD_COUNTER_STRUCT*)&value);
    UnsignedM& dtValueM = pValue->ValueM;
    // get digital setup pins on GX1 instrument type
    UTLDigitalSetupSupport setupSupport(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    UTLDigitalSlice ref_slice = setupSupport.GetReferenceSlice();
    const PinML pins = setupSupport.GetPins(ref_slice);
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    iPins.SetFilter(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());

    GX_PatSeqHwAccess pAcc;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::ResourceManager &rmgr(Core::ResourceManager::Reference());

    switch (pValue->Counter)
    {
        case DIGITAL_CYCLE_COUNTER:
        {             
            for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1) {
                utl_IPinMLIter iter = iPins.Begin(*si1);
                if (!iter.End()) {
                    // return the cycle count from the instrument containing the first pin of my type on this site
                    Core::Resource rsrc(rmgr.getResourceId((*iter).GetTesterBusResourceItem().getRsrcNum()));
                    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
                    unsigned int count = pAcc.getTotalCycleCount( hwc );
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
                    Core::Resource rsrc(rmgr.getResourceId((*iter).GetTesterBusResourceItem().getRsrcNum()));
                    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
                    unsigned count = pAcc.getInhibitedCycleCount( hwc );
                    dtValueM[*si1] = count;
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
// Properties classes
// ***************************************************************************** 

// ***************************************************************************** 
class GX_FL_FVAL : public UTL_PROPERTY_STRUCT
{
public:
    GX_FL_FVAL () : UTL_PROPERTY_STRUCT(        
                        DIGITAL_PR_DT_FL_FVAL, 
                        GetUsageFlags(true, true, false, true, false, false, false, true) )
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
    void Write(const UTL_GENERIC_STRUCT & value);
};

// ReadFlag(Flag)
void GX_FL_FVAL::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_FLAG_STRUCT& st = (UTL_FLAG_STRUCT&) value;
    UTL_DT_RD_FLAG_STRUCT& dt_res = st.GetResultStruct(GX_DIGITAL_DRIVER::GetDriver());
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
        iPins.SetFilter(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());

        GX_PatSeqHwAccess pAcc;
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::ResourceManager &rmgr(Core::ResourceManager::Reference());                         
        if (flagNum >= 0) {
            for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1) {
                utl_IPinMLIter pIter = iPins.Begin(*si1);
                Core::Resource siteRsrcs(rmgr.getResourceId((*pIter).GetTesterBusResourceItem().getRsrcNum()));
                Core::HWContext::ResourcePusher pushit(hwc, siteRsrcs);
                // only get value of the 1st resource in the segment for the site
                dtValue[*si1] = pAcc.getSeqFlag( hwc, flagNum ); 
            }
        }
        else {
            const Core::Resource &gxRsrcs(iPins.GetFilteredTesterBusResource());
            Cosmos::BitMask failRsrcs;
            for (Core::SegmentRsrcIter segItr(gxRsrcs); !segItr.atEnd(); ++segItr) {
                if (segItr->siteAny()) {
                    // Need to read 2 fail flag words per segment
                    for (int i = 0; i < 2; i++) {      
                        int rsrcOffset = segItr.getIterId() + i * 32;
                        Core::Resource rsrc(rmgr.getResourceId(rsrcOffset));
                        Core::HWContext::ResourcePusher pushit(hwc, rsrc);
                        unsigned int failFlags = pAcc.getPinFailFlags(hwc);
                        failRsrcs.insert(rsrcOffset, failFlags);
                    }
                }
            }
            // walk sites and set per-site result based on failing resources
            for (Core::SiteRsrcIter siteItr(gxRsrcs); !siteItr.atEnd(); ++siteItr) {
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
void GX_FL_FVAL::Write(const UTL_GENERIC_STRUCT & value)
{
UTL_FLAG_STRUCT& st = (UTL_FLAG_STRUCT &) value;
UTL_DT_RD_FLAG_STRUCT& dt_res = st.GetResultStruct(GX_DIGITAL_DRIVER::GetDriver());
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
    if (flagNum < 0) return;

    try {
        LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        UTLDigitalSetupSupport setupSupport(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(!setupSupport.Valid()) 
            return;

        bool hasHardwareMultisite(setupSupport.HasHardwareMultisite());
        UTLDigitalSliceIter sliceIter(setupSupport.GetDigitalSliceIter());
        GX_PatSeqHwAccess pAcc;
        bool flagVal = dtData[*ActiveSites.Begin()]; // used for non multisite version
        for (sliceIter.Begin(GX_DIGITAL_DRIVER::GetGXHWAttrFilter()); !sliceIter.End(); ++sliceIter) {
            const PinML pins = setupSupport.GetPins(*sliceIter);
            if (pins.GetNumPins() < 1)
                continue;
            utl_IPinML iPins = UTL_GetInternalPinML(pins);
            iPins.SetFilter(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());
            const Core::Resource &gxRsrcs(iPins.GetFilteredTesterBusResource());
            if (gxRsrcs.empty())
                continue;
            Core::HWContext::ResourcePusher pushit(hwc, gxRsrcs );

            LTXC::Core::SiteHelper siteHelper;
            if (hasHardwareMultisite) {
                Cosmos::BitMask actSite;
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    actSite.clear();
                    actSite += *siteItr;
                    siteHelper.changeSites(actSite);
                    pAcc.setSeqFlag( hwc, flagNum, dtData[*siteItr] );
                }
            }
            else {
                siteHelper.changeSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());
                pAcc.setSeqFlag( hwc, flagNum, flagVal );
            }
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// ***************************************************************************** 

class GX_FL_EXEC : public UTL_PROPERTY_STRUCT_PINML
{
public:
    GX_FL_EXEC () : UTL_PROPERTY_STRUCT_PINML(        
                        DIGITAL_PR_DT_FL_EXEC, 
                        GetUsageFlags(true, false, false, true, false, false, false, false) )
    {
    }

    void Read(const utl_IPinML &iPins, UTL_GENERIC_STRUCT & value);
};

// ReadFlag (Pins, Flag)
void GX_FL_EXEC::Read(const utl_IPinML& iPins, UTL_GENERIC_STRUCT & value)
{
    UTL_DigitalFlagStruct* pValue((UTL_DigitalFlagStruct*) &value);
    DigitalFlagS Flag = pValue->Flag;

    int flagNum = -1;
    switch (Flag) {
        case DIGITAL_FLAG_USEQ_F1:   flagNum = 5; break;
        case DIGITAL_FLAG_USEQ_F2:   flagNum = 6; break;
        case DIGITAL_FLAG_USEQ_F3:   flagNum = 7; break;
        case DIGITAL_FLAG_FAIL: flagNum = -1; break;
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ReadFlag(Pins, Flag): Invalid flag type.");
            return;
    }

    // constrain pins to GX pins
    utl_IPinML tmpIPins = iPins; // remove this if global driver not passing by reference
    tmpIPins.SetFilter(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());

    GX_PatSeqHwAccess pAcc;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::ResourceManager &rmgr(Core::ResourceManager::Reference());

    if (flagNum < 0) { // FAIL
    for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1) {
        for (utl_IPinMLIter iter = tmpIPins.Begin(*si1); !iter.End(); ++iter) {
            int pin = (*iter).GetPinIndex();
            Core::Resource rsrc(rmgr.getResourceId((*iter).GetTesterBusResourceItem().getRsrcNum()));
            Core::HWContext::ResourcePusher pushit(hwc, rsrc);
            unsigned int count = pAcc.getPinFailCount(hwc);
            pValue->ValueBoolM1D[*si1][pin] = (count != 0);
        }
    }
}
    else {
/*
        const Core::Resource &gxRsrcs(iPins.GetFilteredTesterBusResource());
        Cosmos::BitMask mspgFlagStatus;
        for (Core::SegmentRsrcIter segIter(gxRsrcs); !segIter.atEnd(); ++segIter) {
            if (segIter->siteAny()) {
                // Need to read 8 MSPG flag words per segment
                for (int i = 0; i < 8; i++) {   
                    int rsrcOffset = segIter.getIterId() + i * 8;
                    Core::Resource rsrc(rmgr.getResourceId(rsrcOffset));
                    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
                    unsigned int mspSeqFlags = pAcc.getMSPSeqFlag(hwc, flagNum);
                    mspgFlagStatus.insert(rsrcOffset, mspSeqFlags);
                }

            }
        }
        // walk sites and set per-pin result based on Segment & MSPG resource
        pValue->ValueBoolM1D = false;
        for (UTL::SiteIter siteIter = UTL::ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
            for (utl_IPinMLIter pinIter = tmpIPins.Begin(*siteIter); !pinIter.End(); ++pinIter) {
                Core::Resource rsrc(rmgr.getResourceId((*pinIter).GetTesterBusResourceItem().getRsrcNum()));
                LTXC::Core::SegmentRsrcIter segIter(rsrc);
                int mspgId = (( (*pinIter).GetBoardChannel()%64 )/ 8);
                if (mspgFlagStatus[segIter.getIterId() + mspgId*8]) {             
                    int pin = (*pinIter).GetPinIndex();
                    pValue->ValueBoolM1D[*siteIter][pin] = true;
                }
            }
        }

        const Core::Resource &gxRsrcs(iPins.GetFilteredTesterBusResource());
        pValue->ValueBoolM1D = false;
        for (Core::SiteRsrcIter siteItr(gxRsrcs); !siteItr.atEnd(); ++siteItr) {
            SITE site = (UTL::SITE) (siteItr.getSiteId());
            if (site == NO_SITES) continue; // Skip the bad site
            // read the first resource for each site and assume any other site segments have same status 
            Core::Resource rsrc(siteItr.getFirstResourceItem()); // Make tempRsrc with lifetime longer than the scope usage.
            Core::HWContext::ResourcePusher pushit(hwc, rsrc); 
            pValue->ValueBoolM1D[site] = pAcc.getMSPSeqFlag(hwc, flagNum);    
        }
*/
        Core::Register &reg(hwc.getRegister());
        const Core::Resource &gxRsrcs(iPins.GetFilteredTesterBusResource());
        Cosmos::BitMask mspgFlagStatus, mspgIdRead;
        pValue->ValueBoolM1D = false;
        for (utl_IPinMLIter pinIter = tmpIPins.Begin(); !pinIter.End(); ++pinIter) {
            int instance = (*pinIter).GetInstance();
            int globalMspgId = (instance >> 3);
            if (mspgIdRead[globalMspgId] == false) {
                reg.setResource((*pinIter).GetTesterBusResourceItem());
                bool mspSeqFlags = ((reg.read(MSP_STAT) & (1 << flagNum)) != 0);
                mspgFlagStatus.insert(globalMspgId, mspSeqFlags);
                mspgIdRead.insert(globalMspgId, true);
            }
            if (mspgFlagStatus[globalMspgId]) {             
                //int pin = (*pinIter).GetPinIndex();
                pValue->ValueBoolM1D[pinIter->GetSite()][pinIter->GetPinIndex()] = true;
            }
        }

    } // flagNum
}

// *****************************************************************************

class GX_FL_WVAL : public UTL_PROPERTY_STRUCT
{
public:
    GX_FL_WVAL () : UTL_PROPERTY_STRUCT(        
                        DIGITAL_PR_DT_FL_WVAL, 
                        GetUsageFlags(true, false, false, true, false, false, false, false) )
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
};

// WaitForFlag(Flag, Value)
void GX_FL_WVAL::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_WAIT_FLAG_STRUCT& dt_st = (UTL_WAIT_FLAG_STRUCT&) value;
    DigitalFlagS Flag = dt_st.GetFlag();
    UTL_DT_WAIT_FLAG_STRUCT& dt_res = dt_st.GetResultStruct(GX_DIGITAL_DRIVER::GetDriver());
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
        default: // should never happen here as already taken by generic layer
//          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "WaitForFlag(Flag, Value): Invalid flag type.");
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
        iPins.SetFilter(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());

        GX_PatSeqHwAccess pAcc;
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
        while (true) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                utl_IPinMLIter iter = iPins.Begin(*siteItr);
                if (!iter.End()) {
                    Core::Resource rsrc(rmgr.getResourceId((*iter).GetTesterBusResourceItem().getRsrcNum()));
                    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
                    if (dtValue[*siteItr]) {
                        if ( pAcc.getSeqFlag(hwc, flagNum) == dtData[*siteItr] )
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

class GX_FL_PCNTR : public UTL_PROPERTY_STRUCT_PINML
{
public:
    GX_FL_PCNTR () : UTL_PROPERTY_STRUCT_PINML(        
                        DIGITAL_PR_DT_FL_PCNTR, 
                        GetUsageFlags(true, false, false, true, false, false, false, false) )
    {
    }

    void Read(const utl_IPinML& iPins, UTL_GENERIC_STRUCT & value);
};

// ReadCounter (Pins, Counter, SimulatedValue) 
void GX_FL_PCNTR::Read(const utl_IPinML& iPins, UTL_GENERIC_STRUCT & value)
{
    UTL_DigitalFlagStruct* pValue((UTL_DigitalFlagStruct*) &value);
    DigitalCounterS Counter = pValue->Counter;

    switch(Counter)
    {
        case DIGITAL_CYCLE_COUNTER:
        {
            // NOTE: The API document does NOT state this usage. Implemented in case MTD or DataRatio usage needs to use it.
            GX_PatSeqHwAccess pAcc;
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
            utl_IPinMLIter piter;
            utl_IRWUnsignedM1DIter diter(pValue->ValueM1D, piter);
            bool done = false;
            for (piter = iPins.Begin(); !done && !piter.End(); piter++)  {
                Core::Resource rsrc(rmgr.getResourceId((*piter).GetTesterBusResourceItem().getRsrcNum()));
                Core::HWContext::ResourcePusher pushit(hwc, rsrc);
                (*diter) = pAcc.getTotalCycleCount( hwc );
                done = true;
            }
        }
        break;
        case DIGITAL_INHIBIT_CYCLE_COUNTER:
        {
            // NOTE: The API document does NOT state this usage. Implemented in case MTD or DataRatio usage needs to use it.
            GX_PatSeqHwAccess pAcc;
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
            utl_IPinMLIter piter;
            utl_IRWUnsignedM1DIter diter(pValue->ValueM1D, piter);
            bool done = false;
            for (piter = iPins.Begin(); !done && !piter.End(); piter++)  {
                Core::Resource rsrc(rmgr.getResourceId((*piter).GetTesterBusResourceItem().getRsrcNum()));
                Core::HWContext::ResourcePusher pushit(hwc, rsrc);
                (*diter) = pAcc.getInhibitedCycleCount( hwc );
                done = true;
            }
        }
        case DIGITAL_FAIL_COUNTER:
        {
            GX_PatSeqHwAccess pAcc;
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
            for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1) {
                for ( utl_IPinMLIter iter = iPins.Begin(*si1); !iter.End(); ++iter ) {
                    int pin = (*iter).GetPinIndex();
                    Core::Resource rsrc(rmgr.getResourceId((*iter).GetTesterBusResourceItem().getRsrcNum()));
                    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
                    unsigned int count = pAcc.getPinFailCount(hwc);
                    pValue->ValueM1D[*si1][pin] = count;
                }
            }
            break;
        }
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ReadCounter(pins, counter): Invalid counter type",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__ );
            break;
    }
}

// ***************************************************************************** 

void GX_DIGITAL_DRIVER::InitializeFlags()
{
    pMan = GetPropertyManager();

    RegisterProperty (new GX_FL_GEXEC ());
    RegisterProperty (new GX_FL_FVAL ());
    RegisterProperty (new GX_FL_EXEC ());
    RegisterProperty (new GX_FL_WVAL ());
    RegisterProperty (new GX_FL_PCNTR ());
}

