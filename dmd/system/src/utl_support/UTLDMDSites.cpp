#include "UTLDMDSites.h"
#include <string>
#include "CInstrumentManager.h"
#include "CSCRM_ServicesResMapInterfaceImpl.h"
#include <map>                               //    STL map class

//#define DEBUG_UTL_DMDSITES
#ifdef DEBUG_UTL_DMDSITES
#include <iostream>
#include <iterator>
#endif

int const UTL_DMDSites::bitLength = csc::KMAXSYSTEMSITES;
int const UTL_DMDSites::wordLength = 32; // = 2^5

/**
 * Sites helper ctor
 *
 * @param isStore store current active sites if set
 */
UTL_DMDSites::UTL_DMDSites(bool isRestore) :
  wordCount((bitLength % wordLength) ? bitLength / wordLength : bitLength / wordLength + 1),
  instMgr(CSCInstrumentManager::getIMInstance()), isRestore(isRestore), siteMax(0), instrType(NULL)
{
  siteBits = new csc::UINT32[wordCount];
  clearSiteBits();

  // store current active sites
  // Faster to directly call ResMapItf for getQualifySite, unless it's preferred to rely on code in CSCInstrumentManager (for now no HW access)
  // No choice for setQualifySite, have to use CSCInstrumentManager to write to HW
  CSCRM_ServicesResMapInterface *srvResMap(CSCRM_ServicesResMapInterfaceImpl::getInterface());
  CSCRM_ResMapInterface *rsrcMap(srvResMap->getResMapInterface());
  storedSites = *rsrcMap->getQualifiedSites(); // storedSites memory space owned by rsrcMap
  std::sort(storedSites.begin(), storedSites.end());
  if (!storedSites.empty())
    siteMax = storedSites.back() + 1;
#ifdef DEBUG_UTL_DMDSITES
  std::cout << this;
  if (!isRestore) std::cout << " No";
  std::cout << " Store sites=" << storedSites.size() << "{";
  for (SiteList::const_iterator sItr(storedSites.begin()), sEnd(storedSites.end()); sItr != sEnd; ++sItr)
    std::cout << (*sItr) << ":SITE_" << getUnisonSite(*sItr) << ", ";
  std::cout << "}, siteMax=" << siteMax << std::endl;
#endif
}

UTL_DMDSites::UTL_DMDSites(CSCInstrumentType *itype, bool isRestore) :
  wordCount((bitLength % wordLength) ? bitLength / wordLength : bitLength / wordLength + 1),
  instMgr(CSCInstrumentManager::getIMInstance()), isRestore(isRestore), siteMax(0), instrType(itype)
{
  siteBits = new csc::UINT32[wordCount];
  clearSiteBits();

  // store current active sites
  // Faster to directly call ResMapItf for getQualifySite, unless it's preferred to rely on code in CSCInstrumentManager (for now no HW access)
  // No choice for setQualifySite, have to use CSCInstrumentManager to write to HW
  CSCRM_ServicesResMapInterface *srvResMap(CSCRM_ServicesResMapInterfaceImpl::getInterface());
  CSCRM_ResMapInterface *rsrcMap(srvResMap->getResMapInterface());
  storedSites = *rsrcMap->getQualifiedSites(); // storedSites memory space owned by rsrcMap
  std::sort(storedSites.begin(), storedSites.end());
  if (!storedSites.empty())
    siteMax = storedSites.back() + 1;
#ifdef DEBUG_UTL_DMDSITES
  std::cout << this;
  if (!isRestore) std::cout << " No";
  std::cout << " Store instTypeId=" << instrType->getInstrumentTypeId() << ", sites=" << storedSites.size() << "{";
  for (SiteList::const_iterator sItr(storedSites.begin()), sEnd(storedSites.end()); sItr != sEnd; ++sItr)
    std::cout << (*sItr) << ":SITE_" << getUnisonSite(*sItr) << ", ";
  std::cout << "}, siteMax=" << siteMax << std::endl;
#endif
}

// restore active sites if isStore was set
UTL_DMDSites::~UTL_DMDSites()
{
  delete [] siteBits;
  if (isRestore && !storedSites.empty()) {
    // restore original active sites
    csc::UINT32 *storedSiteBits = new csc::UINT32[wordCount];
    memset(storedSiteBits, 0, sizeof(csc::UINT32) * wordCount);
    for (SiteList::const_iterator sItr(storedSites.begin()), sEnd(storedSites.end()); sItr != sEnd; ++sItr) {
      int site = *sItr;
      storedSiteBits[site >> 5] |= 0x1 << (site & (wordLength - 1));
    }
    try {
      instMgr->setQualifySite(siteMax, storedSiteBits);
      //instMgr->updateQualifySite(instrType, siteMax, 0, (siteMax + (wordLength - 1))/wordLength, storedSiteBits);
    }
    catch (CSCErrorException &exc) {
      delete [] storedSiteBits;
      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,         // error code
                      exc.getMessage().c_str(), // message
                      NO_SITES, UTL_VOID,       // UTL SITE, value
                      __FILE__,  __LINE__);
      return;
    }
    delete [] storedSiteBits;

#ifdef DEBUG_UTL_DMDSITES
  std::cout << this << " Restore sites=" << storedSites.size() << "{";
  for (SiteList::const_iterator sItr(storedSites.begin()), sEnd(storedSites.end()); sItr != sEnd; ++sItr)
    std::cout << (*sItr) << ":SITE_" << getUnisonSite(*sItr) << ", ";
  std::cout << "}" << std::endl;
  }
  else {
    std::cout << this << " No Restore" << std::endl;
#endif
  }
}

// clear all sites selection
void UTL_DMDSites::clearSiteBits()
{
  memset(siteBits, 0, sizeof(csc::UINT32) * wordCount);
}

// select a site as active. Selected sites may be cummulated
// clearSiteBits() may be called to clear all selection
// apply() must be call for selected sties activation to take effect
// @param site DMD site to select
void UTL_DMDSites::setSiteBit(csc::Site site)
{
  // do not check (site >= bitLength) for performance
  siteBits[site >> 5] |= 0x1 << (site & (wordLength - 1));
  // do not store site count so as not to track if set or not, overflow...
}

// unselect a site as active. Selected sites may be cummulated
// clearSiteBits() may be called to clear all selection
// apply() must be call for selected sties activation to take effect
// @param site DMD site to select
void UTL_DMDSites::unsetSiteBit(csc::Site site)
{
  // do not check (site >= bitLength) for performance
  siteBits[site >> 5] &= ~(0x1 << (site & (wordLength - 1)));
}

// apply sites selection
// sites are selected with setSiteBit()
// @param siteCount number of sites to take into account
void UTL_DMDSites::apply(int siteCount)
{
  // do not check (siteCount > bitLength) for performance
  try {
    instMgr->setQualifySite(siteCount, siteBits);
    if (siteCount > siteMax)
        siteMax = siteCount;
#ifdef DEBUG_UTL_DMDSITES
    std::cout << "  set site count=" << siteCount << " siteBits=0x" <<std::hex << *siteBits <<std::dec << std::endl; //throw error
#endif
  }
  catch (CSCErrorException &exc) {
    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,         // error code
                    exc.getMessage().c_str(), // message
                    NO_SITES, UTL_VOID,       // UTL SITE, value
                    __FILE__,  __LINE__);
    return;
  }
}

void UTL_DMDSites::update(int siteCount, int wordOffset, int wordCount)
{
  try {
	// If they are going to restore than we can afford to isoloate on the instrument. But if they leave it after
	// the site iteration, it will be too dangerous to leave the change isolated to the specified instrument type.
    instMgr->updateQualifySite(isRestore ? instrType : NULL, siteCount, wordOffset, wordCount, siteBits);
    if (siteCount > siteMax)
        siteMax = siteCount;
  }
  catch (CSCErrorException &exc) {
    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,         // error code
                    exc.getMessage().c_str(), // message
                    NO_SITES, UTL_VOID,       // UTL SITE, value
                    __FILE__,  __LINE__);
    return;
  }
}

// select and apply one active site as current
// @param site DMD site to select and apply
void UTL_DMDSites::setSite(csc::Site site)
{
  clearSiteBits();
  setSiteBit(site);
  if (site >= siteMax)
    siteMax = site + 1;
  apply(siteMax);
}

// initialize site iterator
//@return current UTL single active site, NO_SITES = no active sites
SITE UTL_DMDSites::begin()
{
  if (atEnd())
    return NO_SITES;

  clearSiteBits();

  siteItr = storedSites.begin();
  setSiteBit(*siteItr);
  update(siteMax,0,(siteMax + (wordLength - 1))/wordLength);
#ifdef DEBUG_UTL_DMDSITES
  std::cout <<"begin:   first site=" << (*siteItr) << ":SITE_" << getUnisonSite(*siteItr) << " siteMax=" << siteMax << " wordOffset=0" << " wordCount=" << ((siteMax + (wordLength - 1))/wordLength) << std::endl;
#endif

  return getUnisonSite(*siteItr);
}

bool UTL_DMDSites::atEnd() const
{
  return siteItr == storedSites.end();
}

//@return current UTL single active site, NO_SITES = no active sites
SITE UTL_DMDSites::next()
{
  // we passed atEnd(), thus there is still at least one active site
  // no need to check against (siteItr = storedSites.end())
  unsetSiteBit(*siteItr);
  int wordOffset = (*siteItr >> 5);
  ++siteItr;
  if (atEnd())
    return NO_SITES;

  setSiteBit(*siteItr);
  int wordCount = (*siteItr >> 5) + 1 - wordOffset;
  update(siteMax, wordOffset, wordCount);
#ifdef DEBUG_UTL_DMDSITES
  std::cout << "next:    next  site=" << (*siteItr) << ":SITE_" << getUnisonSite(*siteItr) << " siteMax=" << siteMax << " wordOffset=" << wordOffset << " wordCount=" << wordCount << std::endl;
#endif

  return getUnisonSite(*siteItr);
}

static std::vector<int> unisonToDmdSiteMap;
static std::vector<int> dmdToUnisonSiteMap;

void UTL_DMDSites::clearUnisonToDmdSiteMap()
{
  unisonToDmdSiteMap.clear();
  dmdToUnisonSiteMap.clear();
#ifdef DEBUG_UTL_DMDSITES
  std::cout << "clearUnisonToDmdSiteMap" << std::endl;
#endif
}

void UTL_DMDSites::addUnisonToDmdMapEntry(SITE unisonSite, int dmdSite)
{
  int idx = unisonSite - SITE_1;
  if (idx >= 0) {
    if (idx >= unisonToDmdSiteMap.size())
      unisonToDmdSiteMap.resize(idx+1, -1);
    unisonToDmdSiteMap[idx] = dmdSite;
    if (dmdSite >= dmdToUnisonSiteMap.size())
      dmdToUnisonSiteMap.resize(dmdSite+1, -1);
    dmdToUnisonSiteMap[dmdSite] = unisonSite;
  }
#ifdef DEBUG_UTL_DMDSITES
  std::cout <<"addUnisonToDmdMapEntry(u"<<unisonSite<<", d"<<dmdSite<<") unisonToDmdSiteMap=";
  std::copy(unisonToDmdSiteMap.begin(), unisonToDmdSiteMap.end(), std::ostream_iterator<int>(std::cout, ","));
  std::cout <<" dmdToUnisonSiteMap=";
  std::copy(dmdToUnisonSiteMap.begin(), dmdToUnisonSiteMap.end(), std::ostream_iterator<int>(std::cout, ","));
  std::cout <<std::endl;
#endif
}

int UTL_DMDSites::getDMDSite(SITE unisonSite)
{
#ifdef DEBUG_UTL_DMDSITES
  std::cout <<"getDMDSite(u"<<unisonSite<<") unisonToDmdSiteMap={";
  std::copy(unisonToDmdSiteMap.begin(), unisonToDmdSiteMap.end(), std::ostream_iterator<int>(std::cout, ","));
  std::cout <<"}"<<std::endl;
#endif
  int idx = unisonSite - SITE_1;
  if (idx >= 0 && idx < unisonToDmdSiteMap.size())
    return unisonToDmdSiteMap[idx];
  char buf[256];
  sprintf(buf, "Invalid Conversion from Unison Site to Diamond Site : SITE_%d", unisonSite);
  UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, buf);
  return -1;
}

SITE UTL_DMDSites::getUnisonSite(int dmdSite)
{
  if (dmdSite >= 0 && dmdSite < dmdToUnisonSiteMap.size())
    return (SITE) dmdToUnisonSiteMap[dmdSite];
  sprintf(buf, "Invalid Conversion from Diamond Site to Unison Site : site_%d", dmdSite);
  UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, buf);
  return (SITE) -1;
}
