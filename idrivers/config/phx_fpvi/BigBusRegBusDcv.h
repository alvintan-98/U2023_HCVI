/*************************************************************************\
* (c) Copyright 2022-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "unordered_map"
#include "instrument_generic/generic/Instrument.h"

namespace LTXC {
  namespace PHX_FPVI {

    // For DCV use only:
    // legacy testscape DCV uses BigBus. FPVI provides a SW only BigBusRegisterBus delegating to Seg1 bus.
    class BigBusRegisterBus : public Core::RegisterBus {
    public:
      BigBusRegisterBus(Core::RegisterBus &segBus);
      virtual ~BigBusRegisterBus();
      void initBigBus2SegBusMap(); // Initialize SegBusFuncByBigBusFunc

      std::string getName(bool fullPath) const;
      void setResource(Core::Resource const &rsrc, Core::Register &reg);
      void write(unsigned int hwaddr, unsigned int);
      unsigned int read(unsigned int hwaddr);
      void dmaRead(unsigned int hwaddr, Cosmos::ArrayOfInt &arr);
      Core::HwStatus::TagPtr getTag(unsigned int usDly);

      // Data sequencer methods
      Core::DataSequencer* createDataSequencer();
      virtual const RegisterBus &wrappedBus() const { return seg1Bus;}
      virtual RegisterBus       &wrappedBus()       { return seg1Bus;}
    private:
      Core::RegisterBus &seg1Bus;

      struct SegBusInfo {
        unsigned int segBusFunc;
        Core::Resource rsrc;
        unsigned int segBusRegValue {0};

        SegBusInfo(){};
        SegBusInfo(unsigned int segBusFunc, Core::Resource rsrc,
          unsigned int segBusRegValue = 0);
      };

      // Use BigBus register's address as "Key"
      // and the SegBusInfo as "Value" including SegBus register's address and resource.
      using SegBusFuncByBigBusFunc = std::unordered_map<unsigned int, SegBusInfo>;
      SegBusFuncByBigBusFunc segBusFuncByBigBusFunc;
      SegBusInfo translateToSegBus(unsigned int bigBusFunc);
      // Update the SefBusInfo, which used in the write translation.
      void bigBusInfo2SegBusInfo(unsigned int bigBusFunc, unsigned int bigBusRegValue, SegBusInfo&);
      unsigned int segBusValue2bigBusValue(unsigned int bigBusFunc, unsigned int segBusRegValue);
      // Save QFVI_GATE_TIME_Lo to combine Hi/Lo data into one reg write operation
      unsigned int gateTimeLoValue;
      BigBusRegisterBus(BigBusRegisterBus const &) = delete;
      BigBusRegisterBus(BigBusRegisterBus &&) = delete;
      BigBusRegisterBus &operator=(BigBusRegisterBus const &) = delete;
    };
  }
}
    
