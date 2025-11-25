// ***************************************************************************** 
// xs_digital_misc.cpp
// This is the physical driver for the misc support of global digital driver. 
// ***************************************************************************** 


#include <FX1_tester_specific.hxx>
                                                         

#include <PatSetup.hxx>

#ifndef RUNTIMEDATA_HXX
#endif
#include "xs_digital.h"
#include "XS_Pattern.h"

#include <XS_Plid.h>
#include <dev/UTLDigitalSupport.h>

static UTL_PROPERTY_MANAGER *pMan = NULL;

// ***************************************************************************** 
// general service

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool CO, bool WCC, bool RND)
{
    int ret = (UTL_PROPERTY_WITHOUT_GLOBAL_SS);
    if (RD == false)
        ret |= UTL_PROPERTY_WITHOUT_READ;
    if (WR == false)
        ret |= UTL_PROPERTY_WITHOUT_WRITE;
    if (VL == false)
        ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
    if (CO)
    {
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
                                                                                          
const double MAX_TIMEOUT(600.0);
const double DEF_TIMEOUT(600.0);
class XS_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
public:
    XS_TIMEOUT () : UTL_PROPERTY_FLOAT_S(
                        DIGITAL_PR_TIMEOUT,
                        (UTL_PROPERTY_DESCRIPTION) (GetUsageFlags(false, false, true, false, true, false, false) |
                         UTL_PROPERTY_WITH_CONCURRENT_CACHE),
                        DEF_TIMEOUT)
    {
    }

    void GetConstraints(FloatS& mini, FloatS& maxi) const;
    bool Validate(const FloatS& value) const;
};

void XS_TIMEOUT::GetConstraints(FloatS& mini, FloatS& maxi) const
{
    mini = 0;	        // 0 sec
    maxi = MAX_TIMEOUT;		// 600 sec
}

bool XS_TIMEOUT:: Validate(const FloatS& value) const
{
  if (value < 0 || value > MAX_TIMEOUT) { // error
      char msg[128];
      sprintf(msg, "Digital timeout value is out of range. Valid timeout ranges from 0s to 600s.\n");
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg,
                      NO_SITES,
                      UTL_VOID,
                      __FILE__,
                      __LINE__);
      return false;
  }
  // otherwise
  return true;
}

// *****************************************************************************
// XS_MC_DATA Property
// *****************************************************************************


class XS_MC_DATA : public  UTL_PROPERTY_STRUCT
{
public:
    XS_MC_DATA () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_MC_DATA,
                        GetUsageFlags(false, true, true, true, false, false, false)
                        )
    {
    }
                                                                                              
    void Write(const UTL_GENERIC_STRUCT & value);    
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};

void XS_MC_DATA::Write(const UTL_GENERIC_STRUCT& value)
{
    const UTL_ModCounterStruct* pValue = dynamic_cast<const UTL_ModCounterStruct*>(&value);
    if (pValue->Task > 2) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                "Error with ModifyCounter(): Task is not supported by XS type.");
        return;
    }
    bool isRepeat = (pValue->Task == 1) ? false : true;
    // XS only supports Task1 and Task2  versions of this property.
    XS_Pattern* XS_pattern = XS_PatternManager::Instance()->GetPattern(pValue->PatternId);
    if ( XS_pattern == NULL)  {
        char errMsg[256];
        sprintf(errMsg, "In call to %s on XS digital, internal error, invalid patternId", (isRepeat) ? "\'ModifyRepeatCounter\'" : "\'ModifyLoopCounter\'" );
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);
        return;                                            
    }
    UTLPatternSupport utlpat(pValue->PatternId);
    UnsignedM count = pValue->Value;
    std::map<unsigned int, std::vector<int> > countSiteMap;
    SiteIter siteItr = ActiveSites.Begin();
    UTLBurstExecSupport burst(UTLBurstExecSupport::GetActiveBurstId());
    if (!burst.HasHardwareMultisite()) {
        if (count != count[*siteItr]) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Loop count must be the same for all sites in non-PerSite mode.");
            return ;
        }
        countSiteMap[count[*siteItr]].push_back(0);  // allsites
    } else {
        // group all sites with same loop count
        int nsites;
        const SITE *actSites = UTL_SiteInfo::GetActiveSites(nsites);
        for (int ii = 0; ii < nsites; ii++) {
            unsigned int loopCount = count[actSites[ii]];
            countSiteMap[loopCount].push_back(actSites[ii]);
        }
    }
    for (std::map<unsigned int, std::vector<int> >::iterator it1 = countSiteMap.begin(); it1 != countSiteMap.end(); ++it1) {
        std::vector<int> &sites = it1 -> second;
        if (sites.size() > 0) {
            UTLDigitalSliceIter dsIter = utlpat.GetDigitalSliceIter();
            for (dsIter.Begin(); !dsIter.End(); ++dsIter) { 
                UTLDigitalSlice slice = (*dsIter); 
                XS_Plid xsPlid(slice, pValue->LabelId);
                XS_PatternLV *XS_patlv = XS_pattern->GetXSPatternLV(slice, utlpat);
                if ( XS_patlv == NULL ) { 
                    char errMsg[256];
                    sprintf(errMsg, "In call to %s on XS digital, internal error, can not find pattern load variation", (isRepeat) ? "\'ModifyRepeatCounter\'" : "\'ModifyLoopCounter\'" );
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);
                    return;
                }
                int modCount = it1 -> first;
                if (XS_patlv->UpdateCounter(*pValue, slice, sites, modCount, isRepeat) == false)
                    return;
            }
        }
    }
    return;
}

bool XS_MC_DATA::Validate(const UTL_GENERIC_STRUCT& value) const
{

    UTL_ModCounterStruct* pValue = (UTL_ModCounterStruct*)&value;
    // Here do basic error checking

    bool retStatus = true;
    // Validate here..
    return retStatus;
}

// *****************************************************************************

void XS_DIGITAL_DRIVER::InitializeMisc()
{
    pMan = GetPropertyManager();
    // RegisterProperty calls should start here.
    RegisterProperty (new XS_TIMEOUT());     // GD
    RegisterProperty (new XS_MC_DATA());
}
