#pragma once
/*************************************************************************\
* (c) Copyright 2013-2014 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  GX1 SPEAR training interface.
 * 
*/
/*
 * History:
 *   20140416 Russ Poffenberger
*/

#include "testerbus/hwaccess/HWContext.h"

namespace LTXC {
namespace PHX_GX1 {

  // A GX1SpearTraining is associated with exactly 1 segment
  class GX1SpearTraining {
    const Core::Resource _rsrc;
    Cosmos::BitMask errRsrcs;
    Cosmos::ArrayOfInt saveMarkers; // Save the period and 8 drive/strobe/IOE for each of two time sets
    Cosmos::ArrayOfInt saveFmt[8];
    Cosmos::ArrayOfInt saveVernSpan[8];
    Cosmos::ArrayOfInt saveVernFixSpan[8];
    unsigned int saveSTB1A[8];
    unsigned int saveSTB0A[8];
    unsigned int saveTGSTB[8];
    unsigned int saveTG_MODE_STB[64];
    unsigned int saveTGMODE_DRV[64];
    unsigned int saveTGFMT[64];
    unsigned int savePwrCtl[8];
    unsigned int savePSR_MODE_STB[64];

  public:
    typedef std::vector<const Core::ResourceId*> RsrcList;

    GX1SpearTraining(const Core::ResourceId&);
    void Train(Core::HWContext&);
    ~GX1SpearTraining() {};
    
  private:
    void spearClock200Align(Core::HWContext&, const RsrcList&);
    void checkAlign(Core::HWContext&, const RsrcList&);
    void dumpAlign(Core::HWContext&, const RsrcList&);
    void doTxWordAlign(Core::HWContext&, const RsrcList&);
    void doRxWordAlign(Core::HWContext&, const RsrcList&);
    void saveTiming(Core::HWContext&, const RsrcList&, const RsrcList&);
    void restoreTiming(Core::HWContext&, const RsrcList&, const RsrcList&);

  private: // Disallow copies of any kind.
    GX1SpearTraining(const GX1SpearTraining&);
    GX1SpearTraining &operator=(const GX1SpearTraining&);
  };
}; // end namespace PHX_GX1
}; // end namespace LTXC
