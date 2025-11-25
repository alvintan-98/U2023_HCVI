#pragma once
/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "support_lib/rf_core/hwarea_brick/RFCommonBrick.h"
#include "UTLRFCommon.h"

namespace REDDRAGON {

  enum {
    RD_DSA_1 = 1, // 1 based dsaIndex
    RD_DSA_2,
    RD_DSA_3,
    RD_DSA_4,
    RD_DSA_5,
    RD_DSA_6,
    RD_DSA_7,
    RD_DSA_8,
    RD_DSA_9,
    RD_DSA_10,
    RD_DSA_11,
    RD_DSA_END };

  // REDDRAGON CPLD fs differs from Raven/Cardinal
  class REDDRAGON_MODULE : public LTXC::RFSystem::MsbModule 
  {
      std::map<int,double> _dsaCache;
      const UTL::RF_MODULE _modId;

  public:
      static double SWITCH_DELAY;
      static double DSA_DELAY;
      static const double DSA_ATTEN_MAX;
      static const double RF_DSA_IGNORE;

      REDDRAGON_MODULE(LTXC::Xseries::RF_BrickModule&, UTL::RF_MODULE);
      ~REDDRAGON_MODULE();

      UTL::RF_BRICK  GetBrick()  const;
      UTL::RF_MODULE GetModule() const;

      void setDigitalPotentiometer(LTXC::Core::Register&, unsigned pot, unsigned chan, unsigned val);
      void setSingleDSA(LTXC::Core::Register&, unsigned dsaIndex, double dsa);
      double GetDSA(int) const;
      void doTag(LTXC::Core::HWContext & hwc, int usDelay1, int usDelay2=0);
  };
}
