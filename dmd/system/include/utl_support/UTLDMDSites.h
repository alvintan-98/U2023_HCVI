#ifndef UTLDMD_SITES_H
#define UTLDMD_SITES_H
// This file contains helpers to set/unset/iterate DMD active sites from UTL

#include <vector>
#include "CSCBasicTypes.h"
#include <UnisonDriver.h> // include this for simplicity to get SITE and UTL_ReportError

class CSCInstrumentManager;

/**
 * Sites helper to set/unset/iterate DMD active sites
 * 
 * site bits selection are initialized to all unselected
 * UTL_DMDSites modifies the current active site(s) on Diamond hardware.
 *
 * @param isStore store current active sites if set
 *
 * @example
 * { // example1: set first 2 sites as active without store/restore
 *   UTL_DMDSites sites(false); // do not store current active sites state
 *   sites.setSiteBit(SITE_1);  // select DMDSite 0 = UTL SITE_1
 *   sites.setSiteBit(SITE_2);  // select DMDSite 1 = UTL SITE_2
 *   sites.apply(2);            // apply sites selection for a total of 2 sites
 * }
 * { // example2: temporarely set site 2 (with store/restore)
 *   UTL_DMDSites sites;        // store current active sites state
 *   sites.setSite(SITE_3);     // set DMDSite 2 = UTL SITE_3
 * }                            // restore current active sites
 * // example3: iterate through each active site
 * { // loop through active sites and set DMD HW sites
 *   UTL_DMDSites sites;
 *   for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
 *     std::cout << "current active site is SITE_" << site << std::endl;
 *   }
 * } // original active sites restored in ~UTL_DMDSites()
 *
 * @warning
 * UTL_DMDSites is highly optimized for performance thus folowing usages are not allowed.
 * UTL_DMDSites iterators are fully contained, thus iterators are not reusable.
 * New UTL_DMDSites/~UTL_DMDSites block must be used to reiterate.
 * Following usage code are not allowed:
 * { // error: UTL_DMDSites.begin() can be called only once per UTL_DMDSites object
 *   UTL_DMDSites sites;
 *   SITE site;
 *   for (site = sites.begin(); !sites.atEnd(); site = sites.next()) {
 *     bool isFirstSite = (site == sites.begin()); // error: cannot call begin() again
 *   }
 *   // error: cannot call begin() again
 *   for (site = sites.begin(); !sites.atEnd(); site = sites.next()) {
 *     ;
 *   }
 * }
 * Above code may be corrected as follow:
 * { // UTL_DMDSites.begin() called only once per UTL_DMDSites object
 *   UTL_DMDSites sites;
 *   SITE site = sites.begin();
 *   SITE firstSite = site;
 *   for (; !sites.atEnd(); site = sites.next()) {
 *     bool isFirstSite = (site == firstSite);
 *   }
 * } // original active sites restored in ~UTL_DMDSites()
 * { // can call begin() again with a new UTL_DMDSites object
 *   UTL_DMDSites sites;
 *   for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
 *     ;
 *   }
 * } // original active sites restored in ~UTL_DMDSites()
 */

class CSCInstrumentType;		// forward reference 

class UTL_DMDSites
{
public:
  UTL_DMDSites(bool isRestore = true);
  UTL_DMDSites(CSCInstrumentType *instr, bool isRestore = true);
  ~UTL_DMDSites();

  void clearSiteBits();
  void setSiteBit(csc::Site site);
  void unsetSiteBit(csc::Site site);
  void apply(int siteCount);
  void update(int siteCount, int wordOffset, int wordCount);
  void setSite(csc::Site site);

  // for iteration: prefer wrapper macros below instead of calling these
  SITE begin();
  bool atEnd() const;
  SITE next();

  static void clearUnisonToDmdSiteMap();
  static void addUnisonToDmdMapEntry(SITE unisonSite, int dmdSite);
  static int getDMDSite(SITE unisonSite);
  static SITE getUnisonSite(int dmdSite);

private:
  static int const bitLength;
  static int const wordLength;
  int const wordCount;
  CSCInstrumentManager *instMgr;
  bool isRestore;
  csc::UINT32 *siteBits;
  typedef std::vector<csc::Site> SiteList;
  SiteList storedSites;
  int siteMax; // for iteration
  SiteList::const_iterator siteItr; // for iteration
  CSCInstrumentType *instrType;
};
#endif
