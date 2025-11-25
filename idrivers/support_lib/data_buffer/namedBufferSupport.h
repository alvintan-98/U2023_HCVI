#pragma once
/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "data_buffer/DataBuffer.h" // /vobs/lc-comp/cosmos
#include "databuff/apps/DATABUFF.h" // /vobs/idrivers
#include "PinSupport.h" // /vobs/vars/include/dev
#include <string>

namespace LTXC {
  namespace NamedBuffer {
    class NamedBufferSupp {
    public:
      friend std::ostream &operator<<(std::ostream &stm, NamedBufferSupp const &self);

      static LTXC::DataBuffer::DataType const DATATYPE2DataType[];
      static UTL::DATABUFF_DATATYPE const DataType2DATATYPE[];
      static std::string const invalidBufNameErrMsg;

      static bool isValidBufName(const UTL::StringS &BufName);
      static void prependFuncNameErrMsg(const std::string &funcName, std::string &errMsg);
      static void readBuffer(char *dest, char const *src, unsigned long long sizeDest, unsigned long long sizeSrc, int failValue = 0xFF);

      static NamedBufferSupp &get();

      void clearPinMaps(); // Clear pinMaps at AdapterBoard build time.

      struct LessPinSRec { bool operator()(utl_PinSRec const &lhs, utl_PinSRec const &rhs) const; };
      typedef std::map<utl_PinSRec, DataBuffer::PinId const *, LessPinSRec> PinIdMap;

      class PinMapContext { // Contains user pin to instrument mappings  (for RF to Awg / Dig pin or similar mappings).
      public:
        friend std::ostream &operator<<(std::ostream &stm, PinMapContext const &self);

        PinMapContext();
        ~PinMapContext();

        void addMapping(utl_PinSRec const &usrPin, utl_PinSRec const &mapPin);

        void registerMap(); 
        void deRegisterMap();

        // Used by NamedBufferSupp::getPinId()
        DataBuffer::PinId const *findPin(utl_PinSRec const &psrec) const;

      private:
        PinIdMap _contextMap;

        PinMapContext(const PinMapContext&) = delete;
        PinMapContext &operator=(const PinMapContext&) = delete;
      };

      DataBuffer::PinId const &getPinId(utl_PinSRec const &psrec = utl_PinSRec::NullPinSRec()); // Creates / finds PinId.
      DataBuffer::PinId const *findPinId(utl_PinSRec const &psrec = utl_PinSRec::NullPinSRec()); // finds PinId or returns null.

    private:
      NamedBufferSupp(); // object can only be created by our singleton get interface
      ~NamedBufferSupp();

      // Pin lookup tables:  cleared on AdapterBoard rebuild.
      PinIdMap _pinSRecIdTable; // [utl_PinSRec]=PinId, [NullPinSRec()]=getNullId()
      std::vector<PinMapContext const *> _contextPinMappers;
      DataBuffer::PinId const *_findPinId(utl_PinSRec const &psrec) const; // this runs inside the lock
    };
  }
}
