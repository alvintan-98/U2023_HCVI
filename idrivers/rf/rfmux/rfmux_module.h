#pragma once
/*************************************************************************\
* (c) Copyright 2023, Cohu Inc.                                           *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "support_lib/rf_core/hwarea_brick/RFCommonBrick.h"
#include "UTLRFCommon.h"
#include "rf/diag/RFDiag.h" // RF_MUX_MODE

namespace RFMUX
{
  enum
  {
    RFMUX_DSA_1 = 1, // 1 based dsaIndex
    RFMUX_DSA_2,
    RFMUX_DSA_3,
    RFMUX_DSA_4,
    RFMUX_DSA_5,
    RFMUX_DSA_6,
    RFMUX_DSA_7,
    RFMUX_DSA_8,
    RD_DSA_END 
  };

  enum RFMUX_MOD_SECTION
  {
      RFMUX_MOD_SECTION_NONE,
      RFMUX_MOD_SECTION_1,
      RFMUX_MOD_SECTION_2
  };

  class RFMUX_MODULE : public LTXC::RFSystem::MsbModule 
  {

  public:
      static const double SWITCH_DELAY;
      static const double DSA_DELAY;
      static const double DSA_ATTEN_MAX;
      static const double RF_DSA_IGNORE;
      static const short TOTAL_DSAS;

      RFMUX_MODULE(LTXC::Xseries::RF_BrickModule&);
      ~RFMUX_MODULE();
      
      // Reset module
      void reset(LTXC::Core::HWContext&, bool full=true);
      void reset(LTXC::Core::HWContext&, RFMUX_MOD_SECTION section, bool full=true);
      void resetPorts(LTXC::Core::HWContext&, RFMUX_MOD_SECTION section, std::vector<bool> portsSelected);
      void resetPort(LTXC::Core::HWContext&, RFMUX_MOD_SECTION section, UTL::RF_PORT port);

      UTL::RF_BRICK  GetBrick()  const;
      UTL::RF_MODULE GetModule() const;

      // programs entire path
      void setModSectionMux(LTXC::Core::HWContext& hwc, RFMUX_MOD_SECTION section, UTL::RF_PORT muxPort, double dsaVal = RF_DSA_IGNORE);
      void setModSectionSplit(LTXC::Core::HWContext& hwc, RFMUX_MOD_SECTION section, std::vector<bool> ports, std::vector<double> dsaVals);
      
      // change 4 to 1 input switch only
      void setModSectionInput(LTXC::Core::HWContext& hwc, RFMUX_MOD_SECTION section, UTL::RF_MUX_MODE inputMode);
      
      //set DSA
      void setDSA (LTXC::Core::HWContext&, RFMUX_MOD_SECTION section, UTL::RF_PORT port, double dsaVal);

      //dump
      void dump(LTXC::Core::HWContext&, std::ostream&, const std::string &offs="");

      //get DSA value (from cache)
      double GetDSA(int) const;
      
  private:
      void setSingleDSA(LTXC::Core::Register&, unsigned dsaIndex, double dsa);
      unsigned short getInput4to1SwitchBits (RFMUX_MOD_SECTION section, UTL::RF_MUX_MODE inputMode);
      unsigned short get2to1SwitchBits (RFMUX_MOD_SECTION section, UTL::RF_PORT port, bool usingSplitPath);
      unsigned short getMux4to1SwitchBits (RFMUX_MOD_SECTION section, UTL::RF_PORT port);

      // local cache			
      UTL::RF_MUX_MODE _inputMode;
      bool _gain[4];           // output gain selected.
      bool _terminated[4];     // Output terminated.
      std::map<int,double> _dsaCache;
  };
 }