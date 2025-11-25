#pragma once
/*************************************************************************\
* (c) Copyright 2017,      LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// The following includes are needed to ensure self-capsulation.
// This means that the user need include only this .h file to use the objected defined herein.
// See NOTEA_h
#include <map>														// for std::map
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"
#include "support_lib/at1x_config_support/cal_data/AT1xDcvHwAccess.h"
#include "cosmlib/numeric/EngValue.h"  // for Cosmos::SecondsValue

#include <iostream>

namespace LTXC {
  namespace Core
  {
    class Register;
    class HWContext;
  }
  // Temporary code: will move this to /vobs/lc-comp/cosmos/cosmlib/numeric/EngValue.h in U1909 
  namespace Cosmos {  
    //! This can be used for Ohms values.
    class OhmsValue : public BaseEngValue {
    public:
        //! Sets the unit to be "O".
        OhmsValue(double val = 0.0) : BaseEngValue(val, "o") {}
        //! Parses a voltage value. See BaseEngValue for parsing info.
        OhmsValue(const std::string &val, double dflt=0.0, unsigned int *offs=0):
            BaseEngValue(val,dflt,offs,"o") {}

    private:
    };
  }
  namespace AT1x {

    int const maxChannels(LTXC::PHX_AT1x::MAX_RESOURCES_PER_SEGMENT); // 16 channels per segment
    int const TAB(11);

    // AT1xCalApplicator and AT1xCalData are simply both part of the same name space:
    // LTXC::Core::AT1x
    class AT1xCalApplicator {

    public:
      // Default constuctor
      AT1xCalApplicator(Core::HWContext & hwc, int segId, int slotId, int firstChanId, AT1xCalData & calData);
      void loadCalData(Core::HWContext& hwc, AT1xCalData& calData);
      void dump(int calTypeBits); // 1 for timingCal, 2 for dcCal, 3 for both
      void dump(int chanId, int calTypeBits); // 1 for timingCal, 2 for dcCal, 3 for both

      void setFixtureCalValue(const Core::ResourceItem & rsrcItem, double value);
      double getT_DUTdrv(const Core::ResourceItem & rsrcItem, bool isDifferential);
      double getT_DUTrcv(const Core::ResourceItem & rsrcItem, bool isDifferential);
      double getT_DUT2digP(const Core::ResourceItem & rsrcItem);
      double getT_tmu2DUT(const Core::ResourceItem & rsrcItem);
      double getT_tmu2TreP(const Core::ResourceItem & rsrcItem);
      double getR_dc2DUT(const Core::ResourceItem & rsrcItem);
      double getR_dig2DUT(const Core::ResourceItem & rsrcItem);

     enum { timingCal = 1, dcCal = 2 };

    private:
      AT1xCalApplicator(const AT1xCalApplicator&); // Disables the copy contructor
      AT1xCalApplicator & operator=(const AT1xCalApplicator&); // Disables the assignment operator
      void printLine(std::string const & preStr, std::string const & perChanStr, int numOfChans);
      void displayPerSegHeader();
      void displayPerPinMiLinHeader();
      void displayPerPinHwOffsetInVoltHeader();
      void displayPerPinWfmsAdcHeader();
      void displayPerSegSw(int segIdx, AT1x::AT1xCalData const & calData);
      void displayPerSegHw(int segIdx, Core::Register & reg);
      void displayPerPinMiLinSw(int slotId, int chanId, AT1x::AT1xCalData const & calData);
      void displayPerPinMiLinHw(int slotId, int chanId, Core::HWContext & hwc, Core::Register & reg);
      void displayPerPinHwOffsetInVoltSw(int slotId, int chanId, AT1x::AT1xCalData const & calData);
      void displayPerPinHwOffsetHw(int slotId, int chanId, Core::HWContext & hwc, Core::Register & reg);
      void displayPerPinWfmsAdcSw(int slotId, int chanId, AT1x::AT1xCalData const & calData);
      void displayPerPinWfmsAdcHw(int slotId, int chanId, Core::Register & reg);

      // "Local" variables
      int segId;
      int slotId;
      int firstChanId;
      int maxChanPerSeg;

      // per pin
      double t_digp2dig[maxChannels];
      double t_dig2ac[maxChannels];
      double t_dig2wfms[maxChannels];
      double t_p2ac[maxChannels];
      double t_wfms2ac[maxChannels];
      double t_ch2tref_tc[maxChannels];
      double r_dc2dut[maxChannels];
      double r_dig2dut[maxChannels];
      // per board
      double t_trp2tref;
      double t_wfms2fpga;
      double t_tref2fpga;

      // fixture cal value
      double t_dut2p[maxChannels];

      // intermediate calculated values
      double t_p2wfms[maxChannels];
      double t_digp2p[maxChannels];

      // dut cal values
      double t_dutdrv[maxChannels];
      double t_dutrcv[maxChannels];
      double t_dut2digp[maxChannels];
      double t_tmu2dut[maxChannels];
      double t_tmu2trep[maxChannels];

      Core::Resource segRsrc;
      const Core::ResourceItemList &instrRsrcList;

      LTXC::AT1x::AT1xDcvHwAccess * dcvHwAccess;
      std::map<int, LTXC::Core::Resource> perBoardFirstSegRsrcMap;
    };
  };
}

