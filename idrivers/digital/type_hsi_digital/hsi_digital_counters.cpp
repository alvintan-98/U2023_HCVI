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
// hsi_digital_flags.cpp
// This is the physical driver for the flags syntax of the MP digital type. 
// ***************************************************************************** 

#include <UnisonDriver.h>
#include <dev/UTLDigitalSupport.h>
#include "hsi_digital.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "dev/UTLPatSetupSupport.h"  // for UTLDigitalSetupSupport
#include <sstream>

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SiteHelper.h"
#include "testerbus/resource/SiteRsrcIter.h"


#include "HSI_PatternExec.h"

//#define DEBUG_PRINT 1
#undef DEBUG_PRINT


using LTXC::Cosmos::MicroSecDelay;
using namespace LTXC;
using namespace UTL;

static UTL_PROPERTY_MANAGER *pMan = NULL;

// ***************************************************************************** 
// general service

static const char *GetInstrumentName(int hwtype)
{
    UTL_RESOURCE_MANAGER *res_mngr = UTL_RESOURCE_MANAGER::instance();
    if (res_mngr != NULL) 
        return res_mngr -> GetHardwareTypeName (hwtype);

    return "UNDEF";
}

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
// Counters Properties
// ***************************************************************************** 

class HSI_FL_GEXEC : public UTL_PROPERTY_STRUCT
{
public:
    HSI_FL_GEXEC () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_FL_GEXEC, 
                         GetUsageFlags(true, false, false, true, false, false, false, false) )
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
};

void HSI_FL_GEXEC::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_RD_COUNTER_STRUCT* pValue((UTL_RD_COUNTER_STRUCT*)&value);
    UnsignedM& dtValueM = pValue->ValueM;

    switch(pValue->Counter)
    {
        case DIGITAL_CYCLE_COUNTER:
        {
            UTLDigitalSetupSupport setupSupport(UTLDigitalSetupSupport::GetActiveDigitalSetupId());

            const PinML pins = setupSupport.GetPatternPins();
            utl_IPinML iPins = UTL_GetInternalPinML(pins);
            iPins.SetFilter(HSI_DIGITAL_DRIVER::GetHSIHWAttrFilter());

            int activeBurstId = UTLBurstExecSupport::GetActiveBurstId();
            HSI_PatternExec &patExec = HSI_PatternExecMgr::getInstance()->getPatternExec(activeBurstId);
            unsigned int burstCount = patExec.GetBurstCount(iPins);

            for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1) {
                utl_IPinMLIter iter = iPins.Begin(*si1);
                if (!iter.End()) {
                    // return the cycle count from the instrument containing the first pin of my type on this site
                    dtValueM[*si1] = burstCount;
                }
            }
        }
            break;
        case DIGITAL_INHIBIT_CYCLE_COUNTER:
        case DIGITAL_COUNTER_CA:
        case DIGITAL_COUNTER_CB:
        case DIGITAL_COUNTER_CC:
        case DIGITAL_COUNTER_CD:
        {
            std::stringstream err_str;
            err_str << "Unable to ReadCounter(counter). This API is not supported on the " << GetInstrumentName (HSI_DIGITAL_DRIVER::Get_HSI_HWType()) << 
            " instrument for flag " << pValue->Counter << ".";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err_str.str().c_str());
        }
            break;
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ReadCounter(counter): Invalid counter type.",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
            break;
    }
}

class HSI_FL_PCNTR : public UTL_PROPERTY_STRUCT_PINML
{
public:
    HSI_FL_PCNTR () : UTL_PROPERTY_STRUCT_PINML(        
                        DIGITAL_PR_DT_FL_PCNTR, 
                        GetUsageFlags(true, false, false, true, false, false, false, false) )
    {
    }

    void Read(const utl_IPinML& iPins, UTL_GENERIC_STRUCT & value);
};

void HSI_FL_PCNTR::Read(const utl_IPinML& iPins, UTL_GENERIC_STRUCT & value)
{
    UTL_DigitalFlagStruct* pValue((UTL_DigitalFlagStruct*) &value);
    DigitalCounterS Counter = pValue->Counter;

    utl_IPinML tmpIPins = iPins; // remove this if global driver not passing by reference
    tmpIPins.SetFilter( HSI_DIGITAL_DRIVER::GetHSIHWAttrFilter() );

    switch(Counter)
    {   
        case DIGITAL_FAIL_COUNTER:
            for (UTL::SiteIter si1 = UTL::ActiveSites.Begin(); !si1.End(); ++si1) {
                for ( utl_IPinMLIter iter = tmpIPins.Begin(*si1); !iter.End(); ++iter ) {
                    int pin = (*iter).GetPinIndex();
                    pValue->ValueM1D[*si1][pin] = 0;
                }
            }
            break;
        case DIGITAL_CYCLE_COUNTER:
            {
                int activeBurstId = UTLBurstExecSupport::GetActiveBurstId();
                HSI_PatternExec &patExec = HSI_PatternExecMgr::getInstance()->getPatternExec(activeBurstId);
                unsigned int burstCount = patExec.GetBurstCount(tmpIPins); 

                utl_IPinMLIter piter;
                utl_IRWUnsignedM1DIter diter(pValue->ValueM1D, piter);
                for (piter = tmpIPins.Begin(); !piter.End(); piter++)  {
                    (*diter) = burstCount;
                }
            } 
            break;
        case DIGITAL_INHIBIT_CYCLE_COUNTER:
        {
            std::stringstream err_str;
            err_str << "Unable to ReadCounter(pins, counter). This API is not supported on the " << GetInstrumentName (HSI_DIGITAL_DRIVER::Get_HSI_HWType()) << 
            " instrument for flag " << Counter << ".";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err_str.str().c_str());
        }
            break;
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ReadCounter(pins, counter): Invalid counter type",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__ );
            break;
    }
}

// ***************************************************************************** 

void HSI_DIGITAL_DRIVER::InitializeFlags()
{
    pMan = GetPropertyManager();

    RegisterProperty (new HSI_FL_GEXEC ());
    RegisterProperty (new HSI_FL_PCNTR ());
}

