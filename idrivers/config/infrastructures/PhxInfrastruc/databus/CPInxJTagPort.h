#pragma once
/*************************************************************************\
* (c) Copyright 2022-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "instrument_generic/jtag/JTagPort.h"

namespace LTXC {
  namespace Phoenix {

    class CPInxExtJTagPort : public Core::JTagPort {
    public:
      // CPIxp uses register XMISC to control the MUX of JTag chain.
      // For CPInx (Data bus type is CPIn and HW is compatible for CPIxp),
      // there is the same MUX for JTag chain selection in HW.
      // Therefore, FW has also implemented this MUX control function in CPInxp.
      enum { // Valid port ID's.  Bit3=XMISC_JTAGEN, Bits7-4=XMISC_JTAGSEL
        Port_E0= 0x08, Port_E1= 0x18, Port_E2= 0x28, Port_E3= 0x38, 
        Port_E4= 0x48, Port_E5= 0x58, Port_E6= 0x68, Port_E7= 0x78, 
      };

      CPInxExtJTagPort(Core::JTagPort &parent, int pId, const std::string&);
      virtual ~CPInxExtJTagPort();

      bool isCompatible(Core::JTagPort*) const;
      int init(Core::HWContext&); // Returns MHz speed capability.
      bool init(Core::HWContext&, Core::JTagDeviceList&);
      void disable(Core::HWContext&);
      
      // Direct passthru to parent.
      bool hasError(Core::HWContext&, std::string *str=0);
      void write(Core::HWContext&, unsigned int data, bool fastFlg=false);
      unsigned int read(Core::HWContext&, int numBits) const;
      void blockWrite(Core::HWContext&, const Cosmos::ConstArrayOfInt&);
      int setSpeed(Core::HWContext&, int speedMhz);

    private:
      Core::JTagPort &_parent;
      int _xmiscCtl;

      // Disallow copies of any kind
      CPInxExtJTagPort(const CPInxExtJTagPort&) = delete;
      CPInxExtJTagPort &operator=(const CPInxExtJTagPort&) = delete;
    };
  }
}
