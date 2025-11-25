#pragma once
/*************************************************************************\
* (c) Copyright 2018-2019, LTX-Credence Corporation                       *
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
#include "/vobs/lc-comp/cosmos/cosmlib/array/ArrayDefinitions.h"  // for ArrayOfDouble
#include <map>
#include "cosmlib/token/Token.h"
#include "cosmlib/bitmask/BitMask.h"
#include "testerbus/resource/Resource.h" // For ResourceItemList
#include "support_lib/hsix/cal_data/HSI1xCalData.h"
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
  namespace Helios {

    int const TAB(11);
    std::string const blankLine("               ");
    std::string const dashLine (" -----------------");
    std::string const dashLine2(" ----------");

    // HSIxCalDumper and HSI2xCalData are simply both part of the same name space:
    // LTXC::Helios
    class HSIxCalDumper {

    public:
      // Default constuctor
      HSIxCalDumper(Core::Resource & rsrc, int adcId, int slotId);
      void dump(); // dump all channels on this ADC
      void dump(const Core::Resource & rsrc); // dump a specified channel resource
      void dump(int chanNum); // dump a specified channel (a 1 base number)

    private:
      HSIxCalDumper(const HSIxCalDumper&); // Disables the copy contructor
      HSIxCalDumper & operator=(const HSIxCalDumper&); // Disables the assignment operator

      const std::string getPadding(int chanNum);
      void printLine(
        std::string const & preStr,
        std::string const & perColStr,
        int numOfCol,
        std::string const & perColStr2 = "",
        int numOfCol2 = 0);

      void displayResistor(HSI2xCalData const & calData);

      void displayAdcMvFvCvCmDacHeader();
      void displayAdcMvFvCvCmDacSw(int chanId, HSI2xCalData const & calData);
      void displayAdcMvFvCvCmDacHw(int chanId, Core::Register & reg);

      void displayFiSrcFiSnkHeader();
      void displayFiSrcFiSnkSw(int chanId, HSI2xCalData const & calData);
      void displayFiSrcFiSnkHw(int chanId, Core::Register & reg);

      void displayMiHeader();
      void displayMiSw(int chanId, HSI2xCalData const & calData);
      void displayMiHw(int chanId, Core::Register & reg);

      // "Local" variables
      int adcId;
      int slotId;
      Core::Resource adcRsrc;
    };
  };
}

